#include "draw.hpp"
#include "sound.hpp"
#include "diagnostics.hpp"
#include "mobility/crowd.hpp"
#include "mobility/display_lock.hpp"
#include <chrono>
#include <filesystem>
#include <cmath>
#include <dwmapi.h>
#pragma comment(lib,"dwmapi.lib")

namespace village {
using Clock=std::chrono::steady_clock;
static PerformanceLog logbook;
// DWM reports the primary display's clock. Only lock a window fully on
// that display, and only to an integer multiple of 60 (including 59.94).
// Other refresh rates, hidden paths and missing data retain the CPU cap.
struct DisplayTiming {
    using Ns=std::chrono::nanoseconds;
    Ns period{16666667};
    unsigned refreshes=0;
    bool tracking=false;
    bool early=false;
    static DisplayTiming choose(double tickNs){
        for(unsigned n=1;n<=4;++n){
            double ns=tickNs*n;
            if(ns>=1e9/60.15&&ns<=1e9/59.85)return {Ns(llround(ns)),n};
        }
        return {};
    }
    double phase(bool previous)const{
        // On ~120 Hz the old offset left less than 3.55 ms for drawing
        // and composition. Give the pair another quarter refresh (~2 ms).
        if(refreshes!=2||previous)return .575;
        return tracking&&!early?mobility::DisplayLock::phase:.325;
    }
    double phaseError(double delta,bool previous)const{
        if(!refreshes)return 0;
        double tick=double(period.count())/refreshes;
        return std::remainder(delta+tick*phase(previous),tick);
    }
    bool largeOffset(double errorNs)const{
        // If the first frame already lands within a quarter refresh of
        // the target, keep the normal gradual corrections from frame 1.
        return refreshes==2&&std::abs(errorNs)>period.count()/8.;
    }
    static constexpr unsigned acquisitionFrames=18;
    Ns trim(double delta,bool previous=false,unsigned remaining=0,double openingMs=0.)const{
        // A half-refresh of initial error at 120 Hz takes up to 112 frames
        // to correct at 150 us every fourth frame. Shorten only acquisition.
        double error=phaseError(delta,previous);
        const bool acquiring=remaining&&refreshes==2&&!previous;
        double limit=acquiring?250000.:150000.;
        // At a large positive offset, a slow approach can straddle the
        // composition deadline for several frames. Only delay the target
        // by up to 1 ms on the first two corrections, never on a sign flip.
        if(acquiring&&remaining>acquisitionFrames-2&&openingMs>2.6&&error>0)limit=1e6;
        return Ns(llround(clamp(error,-limit,limit)));
    }
    // Offset from the *actual* wake time to the next frame's time base.
    // A fixed 1 ms repayment can leave the new base right on a vblank
    // for dozens of frames. Keep the target on the same side of that
    // boundary as the wake and limit the change to one input interval.
    Ns wakeOffset(Ns late,bool locked)const{
        if(late<=Ns(1000000))return -late;
        if(!locked||refreshes!=2)return Ns(-1000000);
        const double tick=period.count()/2.;
        double offset=-std::fmod(double(late.count()),tick);
        if(offset<-(1.-phase(false))*tick)offset+=tick;
        return Ns(llround(clamp(offset,-2000000.,1000000.)));
    }
};
static bool previousPacing(){
    return wcsstr(GetCommandLineW(),L"--phase6")||wcsstr(GetCommandLineW(),L"--fixed-60");
}
// The first back buffer is ready before the window opens. Avoid stretching
// it through a desktop opening animation; leave later window transitions alone.
static void showPlayWindow(HWND wnd,int how){
    BOOL disable=TRUE;
    bool reset=!previousPacing()&&
        SUCCEEDED(DwmSetWindowAttribute(wnd,DWMWA_TRANSITIONS_FORCEDISABLED,&disable,sizeof disable));
    // A non-activating ShowWindow can still raise a test over other apps.
    // Show and lower it in one operation, before the first visible frame.
    if(how==SW_SHOWNOACTIVATE)
        SetWindowPos(wnd,HWND_BOTTOM,0,0,0,0,
                     SWP_SHOWWINDOW|SWP_NOACTIVATE|SWP_NOOWNERZORDER|SWP_NOMOVE|SWP_NOSIZE);
    else ShowWindow(wnd,how);
    UpdateWindow(wnd);
    if(reset){
        disable=FALSE;
        DwmSetWindowAttribute(wnd,DWMWA_TRANSITIONS_FORCEDISABLED,&disable,sizeof disable);
    }
}
// Keep the final busy wait local to this thread. On battery or in the
// control run, retain the original smaller margin. A slow wake increases
// the next margin immediately; in quiet periods it decays a few us/frame.
struct WakeGuard {
    bool responsive=false;
    int us=540;
    void start(bool enabled){
        responsive=enabled;
        us=enabled?840:540;
    }
    void observe(double excessMs){
        int late=int(clamp(excessMs*1000.,0.,2000.));
        if(responsive)us=max(us-2,clamp(late+140,820,1750));
        else us=max(us-3,clamp(late+85,470,1080));
    }
};
// When the first composition samples are unavailable, use the next frame
// for another try. Never block here or poll an unsupported display faster.
struct StartupRetry {
    unsigned remaining=8;
    unsigned interval(bool temporary){
        if(temporary&&remaining){
            --remaining;
            return 1;
        }
        remaining=0;
        return 30;
    }
};
struct Pacer {
    HANDLE timer=CreateWaitableTimerExW(nullptr,nullptr,CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,TIMER_ALL_ACCESS);
    Clock::time_point next=Clock::now();
    // One level above ordinary work while pacing. Never change process
    // priority, system timer resolution or another thread's settings.
    bool requestBoost=!wcsstr(GetCommandLineW(),L"--normal-priority");
    bool raised=false;
    Renderer* output=nullptr;
    DisplayTiming timing;
    unsigned poll=0;
    WakeGuard guard;
    const bool previous=previousPacing();
    unsigned acquire=0;
    const bool fastStart=!previous&&!wcsstr(GetCommandLineW(),L"--phase7");
    bool sampled=false;
    double initialErrorMs=0.;
    using QueryClock=decltype(&DwmGetCompositionTimingInfo);
    QueryClock queryClock;
    StartupRetry retry;
    enum class ClockRead { Skipped, Missing, Unsupported, Ready };
    ClockRead opening=ClockRead::Skipped;
    const bool quickRetry=fastStart&&!wcsstr(GetCommandLineW(),L"--phase8")&&
                          !wcsstr(GetCommandLineW(),L"--phase9");
    bool quickPhase=quickRetry&&!wcsstr(GetCommandLineW(),L"--phase10");
    const bool recoverWake=quickPhase&&!wcsstr(GetCommandLineW(),L"--phase11");
    const bool trackDisplay=recoverWake&&!wcsstr(GetCommandLineW(),L"--phase13")&&
                            !wcsstr(GetCommandLineW(),L"--gradual-phase");
    mobility::DisplayLock lock;
    mobility::RefreshMargin margin;
    explicit Pacer(Renderer* r=nullptr,QueryClock query=DwmGetCompositionTimingInfo):queryClock(query){
        SYSTEM_POWER_STATUS power{};
        guard.start(!previous&&timer&&GetSystemPowerStatus(&power)&&
                    power.ACLineStatus==1&&power.SystemStatusFlag==0);
        if(r&&!wcsstr(GetCommandLineW(),L"--fixed-60")){
            output=r;
            opening=alignDisplay(false);
            next=Clock::now();
        }
    }
    ClockRead alignDisplay(bool trim=true){
        if(!output)return ClockRead::Skipped;
        ClockRead status=ClockRead::Skipped;
        MONITORINFO m{};m.cbSize=sizeof m;
        RECT bounds{};
        auto wnd=output->window;
        auto monitor=MonitorFromWindow(wnd,MONITOR_DEFAULTTONULL);
        DWM_TIMING_INFO f{};f.cbSize=sizeof f;
        LARGE_INTEGER hz{},q{};
        DisplayTiming fresh;
        if(monitor&&GetMonitorInfoW(monitor,&m)&&(m.dwFlags&MONITORINFOF_PRIMARY)&&
           IsWindowVisible(wnd)&&!IsIconic(wnd)&&GetClientRect(wnd,&bounds)){
            MapWindowPoints(wnd,nullptr,reinterpret_cast<POINT*>(&bounds),2);
            RECT overlap{};
            if(IntersectRect(&overlap,&bounds,&m.rcMonitor)&&EqualRect(&overlap,&bounds)){
                if(SUCCEEDED(queryClock(nullptr,&f))&&f.qpcVBlank&&f.qpcRefreshPeriod&&
                   QueryPerformanceFrequency(&hz)&&hz.QuadPart>0){
                    fresh=DisplayTiming::choose(double(f.qpcRefreshPeriod)*1e9/hz.QuadPart);
                    status=fresh.refreshes?ClockRead::Ready:ClockRead::Unsupported;
                }else status=ClockRead::Missing;
            }
        }
        fresh.tracking=trackDisplay&&fresh.refreshes==2;
        if(!fresh.tracking){lock.clear();margin={};}
        else if(!timing.tracking||!sampled)lock.reset();
        fresh.early=margin.early;
        timing=fresh;
        // Present on the next refresh. The timer spaces frames; requesting
        // two mandatory refreshes here would amplify a single missed slot.
        output->syncInterval=timing.refreshes?1:0;
        if(trim&&timing.refreshes&&QueryPerformanceCounter(&q)){
            auto now=Clock::now();
            double offset=(double(f.qpcVBlank)-double(q.QuadPart))*1e9/hz.QuadPart;
            if(std::abs(offset)<1e8){
                auto delta=std::chrono::duration<double,std::nano>(now-next).count()+offset;
                if(!sampled){
                    auto error=timing.phaseError(delta,previous);
                    initialErrorMs=error*1e-6;
                    if(!timing.tracking&&fastStart&&timing.largeOffset(error))acquire=DisplayTiming::acquisitionFrames;
                    sampled=true;
                }
                next+=timing.tracking?lock.adjust(timing.phaseError(delta,false)):
                    timing.trim(delta,previous,acquire,quickPhase?initialErrorMs:0.);
            }
        }
        return status;
    }
    void describe(char (&line)[160])const{
        sprintf_s(line,"PLAY target_fps=%.4f refreshes=%u present_sync=%u timer=%s phase=%.3f wake_us=%d",
                  1e9/timing.period.count(),timing.refreshes,output?output->syncInterval:0,
                  timer?"high_resolution":"sleep",timing.refreshes?timing.phase(previous):0.,guard.us);
    }
    Pacer(const Pacer&)=delete;
    Pacer& operator=(const Pacer&)=delete;
    void suspend(){
        poll=0;
        lock.clear();
        margin={};
        timing.tracking=false;
        quickPhase=false;
        if(output)output->syncInterval=0;
        if(raised&&SetThreadPriority(GetCurrentThread(),THREAD_PRIORITY_NORMAL)){
            raised=false;
            requestBoost=true;
        }
    }
    ~Pacer(){suspend();if(timer)CloseHandle(timer);}
    void finishWait(Clock::time_point now){
        // Preserve the absolute target through ordinary timer jitter.
        if(now-next>std::chrono::milliseconds(1)){
            if(timing.tracking&&sampled){
                // The old deadline has passed. Measure against the new wake
                // before correcting, instead of shortening one frame by 2 ms.
                next=now;
                lock.reset();
                poll=0;
                return;
            }
            auto late=std::chrono::duration_cast<DisplayTiming::Ns>(now-next);
            next=now+timing.wakeOffset(late,recoverWake&&sampled&&!acquire);
        }
    }
    PaceSample wait(){
        using namespace std::chrono;
        if(requestBoost){
            requestBoost=false;
            if(GetThreadPriority(GetCurrentThread())==THREAD_PRIORITY_NORMAL)
                raised=SetThreadPriority(GetCurrentThread(),THREAD_PRIORITY_ABOVE_NORMAL)!=0;
        }
        if(output&&timing.tracking&&!margin.early){
            DXGI_FRAME_STATISTICS frame{};
            if(FAILED(output->swap->GetFrameStatistics(&frame)))frame={};
            if(margin.observe(frame.PresentCount,frame.PresentRefreshCount)){
                lock.reset();
                poll=0;
                logbook.event("PLAY compositor margin increased");
            }
        }
        if(output&&!poll){
            if(opening!=ClockRead::Ready)quickPhase=false;
            const bool missing=alignDisplay()==ClockRead::Missing;
            if(!sampled)quickPhase=false;
            if(lock.remaining){
                poll=1;
            }else if(acquire&&timing.refreshes==2){
                --acquire;
                poll=acquire?1:4;
            }else{
                acquire=0;
                poll=timing.refreshes?4:retry.interval(quickRetry&&!sampled&&missing);
            }
        }
        if(poll)--poll;
        auto step=timing.period;
        auto ms=[](Clock::duration value){return duration<double,std::milli>(value).count();};
        PaceSample p;
        next+=step;
        auto start=Clock::now();
        auto budget=next-start;
        if(budget>microseconds(guard.us+170)){
            LARGE_INTEGER due{};
            due.QuadPart=-duration_cast<nanoseconds>(budget-microseconds(guard.us)).count()/100;
            if(timer&&SetWaitableTimer(timer,&due,0,nullptr,nullptr,FALSE)){
                p.requested=-due.QuadPart*.0001;
                // The timeout protects against a missed signal. Never ask
                // for a 22 ms backup sleep inside a 16.67 ms frame.
                p.timeout=unsigned(ceil<milliseconds>(budget).count());
                DWORD status=WaitForSingleObject(timer,p.timeout);
                p.result=status==WAIT_FAILED?-4:long(status);
            }else{
                p.result=timer?-3:-2;
                if(budget>milliseconds(2)){
                    DWORD delay=DWORD(duration_cast<milliseconds>(budget).count()-1);
                    p.requested=double(delay);Sleep(delay);
                }
            }
        }
        auto wake=Clock::now();
        p.elapsed=ms(wake-start);
        if(p.result==WAIT_OBJECT_0)guard.observe(p.elapsed-p.requested);
        auto now=wake;
        while(now<next){YieldProcessor();now=Clock::now();}
        p.spin=ms(now-wake);
        p.late=ms(now-next);
        finishWait(now);
        return p;
    }
};
// Only sustained load should reduce detail. The first frame after loading,
// a modal window operation, and a single compile hitch are poor predictors.
struct Adaptive {
    int slow=0,stable=0,hold=0;
    void reset(){slow=stable=hold=0;}
    const char* sample(Renderer& gpu,float fps,double gpuMs=0){
        // A slow GPU can repeatedly miss the 60 Hz target without ever
        // crossing 54 fps. Require both evidence and four consecutive
        // periods in that narrow band so a single switch cannot trigger it.
        if(fps<54||(fps<58&&gpuMs>16.67)){
            ++slow;stable=0;
            if(slow<(fps<36?2:fps<54?3:4))return nullptr;
            slow=0;hold=25;
            gpu.geometry.checkPressure(gpu.device.Get());
            if(gpu.supersample){
                gpu.supersample=false;gpu.resize(gpu.width,gpu.height);
                return "AUTO sustained low FPS, supersample off";
            }
            if(!gpu.economy){
                // Avoid allocating a full-size single-sample buffer and
                // immediately discarding it under sustained severe load.
                if(fps<36&&gpuMs>25){
                    gpu.quality(true,70);
                    return "AUTO sustained GPU overload, single sample at 70 percent";
                }
                gpu.quality(true);
                return "AUTO sustained low FPS, economy on, single sample";
            }
            if(gpu.percent<=50)return nullptr;
            // Choose a conservative step, with a larger cut below 30 fps.
            int target=gpu.percent>85?85:gpu.percent>70?70:gpu.percent>60?60:50;
            if(fps<30)target=min(target,60);
            gpu.quality(true,target);
            return "AUTO sustained low FPS, reduced 3D resolution";
        }
        slow=0;
        if(hold>0){--hold;return nullptr;}
        if(gpu.percent>=100||fps<59||gpuMs<=0||gpuMs>10.5){stable=0;return nullptr;}
        if(++stable<12)return nullptr;
        stable=0;
        gpu.quality(true,gpu.percent<60?60:gpu.percent<70?70:gpu.percent<85?85:100);
        return "AUTO GPU headroom, raised 3D resolution";
    }
};
struct App {
    Adaptive adaptive;
    HWND window=nullptr;
    bool keys[256]{},paused=true,map=false,show=true,ready=false,quit=false,full=false;
    bool resizing=false;
    RECT saved{};
    World world;
    Renderer gpu;
    Sound sound;
    bool muted=false;
    Player player;
    int garageView=0;
    // Preserve elapsed time over multi-hour walks. Round only at the frame boundary.
    double clock=0;
    void capture(bool on){
        if(!ready)return;
        if(!on){ClipCursor(nullptr);SetCursor(LoadCursor(nullptr,IDC_ARROW));return;}
        RECT rc;GetClientRect(window,&rc);MapWindowPoints(window,nullptr,(POINT*)&rc,2);
        ClipCursor(&rc);SetCursor(nullptr);
    }
    void pause(bool on){
        paused=on;map=false;std::fill_n(keys,256,false);
        capture(!on);
    }
    void fullscreen(){
        if(!full){
            GetWindowRect(window,&saved);
            MONITORINFO m{sizeof(m)};GetMonitorInfo(MonitorFromWindow(window,MONITOR_DEFAULTTONEAREST),&m);
            RECT r=m.rcMonitor;
            SetWindowLongPtrW(window,GWL_STYLE,WS_POPUP|WS_VISIBLE);
            SetWindowPos(window,HWND_TOP,r.left,r.top,r.right-r.left,r.bottom-r.top,SWP_FRAMECHANGED);
        }else{
            SetWindowLongPtrW(window,GWL_STYLE,WS_OVERLAPPEDWINDOW|WS_VISIBLE);
            SetWindowPos(window,nullptr,saved.left,saved.top,saved.right-saved.left,saved.bottom-saved.top,SWP_FRAMECHANGED|SWP_NOZORDER);
        }
        full=!full;
        if(!paused)capture(true);
    }
    void action(UINT key){
        if(key==VK_F9){logbook.bookmark(player);return;}
        if(key==VK_F10){if(ready)pause(true);logbook.showFolder(window);return;}
        if(key=='G'){player.weather=(player.weather+1)%3;return;}
        if(key==VK_F7){
            adaptive.reset();gpu.supersample=false;gpu.quality(!gpu.economy);
            logbook.event("EVENT manual quality toggle");return;
        }
        if(key=='L'){world.live=!world.live;world.lastTime=-1;world.nearCars.clear();return;}
        if(key=='N'){muted=!muted;return;}
        if(key=='T'){player.seasonLight=(player.seasonLight+1)%3;return;}
        if(key==VK_F8){adaptive.reset();gpu.supersample=!gpu.supersample;gpu.resize(gpu.width,gpu.height);return;}
        if(key==VK_F11){fullscreen();return;}
        if(key==VK_ESCAPE){
            if(map)map=false;else pause(!paused);return;
        }
        if(paused&&key=='Q'){quit=true;return;}
        if(paused&&(key==VK_RETURN||key=='W'||key=='A'||key=='S'||key=='D'))pause(false);
        if(key=='M'){if(paused)pause(false);map=!map;}
        if(key=='J'){
            player.reset(0);
            player.layer=mobility::levels::viewpoint(world,garageView,player.p,player.yaw,player.pitch);
            garageView=(garageView+1)%3;map=false;pause(false);return;
        }
        if(key=='B'||key=='U'){
            garageView=0;
            player.approach(key=='B');map=false;pause(false);return;
        }
        if(key=='R'||(key>='1'&&key<='9')){
            player.reset(key=='R'?0:key-'1');pause(false);
        }
        if(key=='H'){
            if(!show){show=true;gpu.minimal=false;}
            else if(!gpu.minimal)gpu.minimal=true;
            else {show=false;gpu.minimal=false;}
        }
        if(key==VK_F12){
            logbook.event("EVENT screenshot");
            CreateDirectoryW(L"captures",nullptr);
            SYSTEMTIME t{};GetLocalTime(&t);wchar_t path[100];
            swprintf_s(path,L"captures\\%04d%02d%02d-%02d%02d%02d-%03d.png",t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,t.wSecond,t.wMilliseconds);
            bool cached=gpu.minimal;
            gpu.minimal=true;
            gpu.render(world,player,float(clock),false,false,false,keys[VK_SHIFT],path);
            gpu.minimal=cached;
        }
    }
    void update(float dt){
        if(!paused&&!map){
            clock+=dt;
            player.yaw+=(int(keys[VK_RIGHT])-int(keys[VK_LEFT]))*dt*1.9f;
            player.pitch=clamp(player.pitch+(int(keys[VK_UP])-int(keys[VK_DOWN]))*dt*1.34f,-1.45f,1.45f);
            player.move(world,dt,float(keys['W'])-keys['S'],float(keys['D'])-keys['A'],keys[VK_SHIFT]);
        }
    }
    void prepareMap(){
        const auto start=Clock::now();
        if(!gpu.prepareMap(world))return;
        char line[112];
        sprintf_s(line,"MAP background ms=%.3f bytes=%zu",
                  std::chrono::duration<double,std::milli>(Clock::now()-start).count(),
                  gpu.canvas->mapBase.size()*sizeof(uint32_t));
        logbook.event(line);
    }
    void prepareView(){
        logbook.event("LOAD first view");
        if(gpu.uiKey<0&&gpu.reuseHelp&&!wcsstr(GetCommandLineW(),L"--phase10")){
            const auto start=Clock::now();
            gpu.canvas->prepareLabels(gpu.prepareRoads?&world:nullptr);
            char line[80];
            sprintf_s(line,"LOAD HUD labels ms=%.3f",std::chrono::duration<double,std::milli>(Clock::now()-start).count());
            logbook.event(line);
        }
        prepareMap();
        // Preload the movement HUD and the second dynamic upload while
        // loading. No presentation, player motion or simulation time
        // elapses between this view and the real starting pose.
        Player walking=player;
        walking.speed=1.72f;
        gpu.render(world,walking,float(clock),false,false,true,true,nullptr,0,false);
        gpu.render(world,player,float(clock),false,false,true,true);
        logbook.event(("MESH "+gpu.geometry.report(gpu.geometry.settled)).c_str());
        // Present queues work asynchronously. Finish the initial uploads and
        // shadow/probe passes before accepting input, never in the play loop.
        D3D11_QUERY_DESC desc{D3D11_QUERY_EVENT,0};
        ComPtr<ID3D11Query> ready;
        if(FAILED(gpu.device->CreateQuery(&desc,&ready))){
            logbook.event("LOAD first view query unavailable");
            return;
        }
        gpu.ctx->End(ready.Get());
        gpu.ctx->Flush();
        const auto deadline=Clock::now()+std::chrono::milliseconds(250);
        BOOL complete=FALSE;
        while(gpu.ctx->GetData(ready.Get(),&complete,sizeof complete,0)==S_FALSE&&Clock::now()<deadline)
            Sleep(1);
        logbook.event(complete?"LOAD first view ready":"LOAD first view still pending");
    }
    void tick(float dt){
        auto* t=logbook.begin({paused,map,full,show,world.live,!muted&&sound.device},player);
        update(dt);
        player.simulate(world,float(clock));
        if(t)t->audio=Clock::now();
        sound.stream(world,player,!paused&&!map&&!muted);
        gpu.silent=muted||!sound.device;
        gpu.render(world,player,float(clock),map,paused,true,show,nullptr,0,true,t?&t->render:nullptr);
    }
    void test(bool snapshots,bool profile);
    void tour(bool audioOnly,bool storyboard);
};
static App app;
// Same frame path and 60 Hz pacer as play. Compare a reproducible route
// without mouse capture, automatic quality changes or a sound device.
static void diagnose(){
    app.paused=false;
    const bool initial=app.gpu.economy;
    struct Scene {int weather,width;bool light;const char* name;int percent=100;};
    const Scene cases[]={
        {0,1920,initial,"CASE 1 clear 1080p initial"},
        {1,1920,initial,"CASE 2 rain 1080p initial"},
        {1,1920,true,   "CASE 3 rain 1080p economy"},
        {1,1280,true,   "CASE 4 rain 720p economy"},
        {2,1920,initial,"CASE 5 snow 1080p initial"},
        {0,1728,initial,"CASE 6 intersection 972p initial"},
        {0,1728,true,   "CASE 7 intersection 972p economy"},
        {0,1728,true,   "CASE 8 intersection 972p economy 60%",60}
    };
    for(const auto& c:cases){
        logbook.beginCase(c.name);
        app.gpu.economy=c.light;
        app.gpu.percent=c.percent;
        app.gpu.resize(c.width,c.width*9/16);
        app.player.reset(0);app.player.p={44.f,3.55f};
        app.player.weather=c.weather;app.player.seasonLight=0;
        app.world.lastTime=-1;app.clock=0;
        app.gpu.lastLight=-1;
        bool fixed=c.width==1728;
        if(fixed){
            app.player.p={0,0};app.player.yaw=-58.10f*rad;app.player.pitch=-10.98f*rad;
        }else app.player.yaw=270*rad;
        // Settle first-use driver work before each timed section.
        for(int i=0;i<6;++i)app.gpu.render(app.world,app.player,0,false,false,true,true);
        logbook.event("CASE measurement begins");
        Pacer pacer;
        auto start=Clock::now(),last=start;
        do{
            auto now=Clock::now();
            float dt=std::chrono::duration<float>(now-last).count();
            last=now;
            app.keys['W']=app.keys[VK_SHIFT]=!fixed;
            if(!fixed)app.player.yaw=270*rad+.18f*sinf(float(app.clock)*1.6f);
            app.tick(min(dt,.08f));
            logbook.end(app.player,pacer.wait());
        }while(Clock::now()-start<std::chrono::milliseconds(3400));
    }
}
static LRESULT CALLBACK proc(HWND wnd,UINT m,WPARAM w,LPARAM l){
    if(!app.ready)return DefWindowProc(wnd,m,w,l);
    switch(m){
    case WM_SETCURSOR:if(!app.paused&&LOWORD(l)==HTCLIENT){SetCursor(nullptr);return TRUE;}break;
    case WM_INPUT:{
        RAWINPUT ri{};UINT size=sizeof ri;
        if(!app.paused&&!app.map&&GetRawInputData((HRAWINPUT)l,RID_INPUT,&ri,&size,sizeof(RAWINPUTHEADER))==sizeof(ri)&&ri.header.dwType==RIM_TYPEMOUSE&&!(ri.data.mouse.usFlags&MOUSE_MOVE_ABSOLUTE)){
            app.player.yaw+=ri.data.mouse.lLastX*.00178f;
            app.player.pitch=clamp(app.player.pitch-ri.data.mouse.lLastY*.00178f,-1.45f,1.45f);
        }
        break;
    }
    case WM_KEYDOWN:if(w<256){if(!(l&(1<<30)))app.action(UINT(w));app.keys[w]=true;}return 0;
    case WM_KEYUP:if(w<256)app.keys[w]=false;return 0;
    case WM_LBUTTONDOWN:if(app.paused)app.pause(false);return 0;
    case WM_KILLFOCUS:app.pause(true);return 0;
    case WM_ENTERSIZEMOVE:app.resizing=true;logbook.event("WINDOW move/resize begin");break;
    case WM_EXITSIZEMOVE:
        app.resizing=false;app.prepareMap();logbook.event("WINDOW move/resize end");break;
    case WM_ENTERMENULOOP:logbook.event("WINDOW menu begin");break;
    case WM_EXITMENULOOP:logbook.event("WINDOW menu end");break;
    case WM_SIZE:
        if(w!=SIZE_MINIMIZED){
            app.gpu.resize(LOWORD(l),HIWORD(l));
            if(!app.resizing)app.prepareMap();
            if(!app.paused)app.capture(true);
        }
        else app.pause(true);return 0;
    case WM_GETMINMAXINFO:((MINMAXINFO*)l)->ptMinTrackSize={864,542};return 0;
    case WM_CLOSE:case WM_DESTROY:app.quit=true;return 0;
    }
    return DefWindowProc(wnd,m,w,l);
}
void App::tour(bool audioOnly,bool storyboard){
    std::filesystem::create_directories(L"previews/frames");
    std::ofstream trace("previews/frames/path.txt");
    std::ofstream audio("previews/frames/sound.pcm",std::ios::binary);
    struct Take{V p;float heading,from,to,pitch,tilt;int sky,hour;float run,walk;};
    constexpr Take shots[]={
        {{0,0},270,26,-32,7,2,0,0,0,4.18f},
        {{.5f,18.22f},90,37,104,5,-3,1,2,0,4.55f},
        {{-6.16f,52},180,168,199,1,5,2,0,2.6f,4.93f},
        {{-5,6.92f},270,248,302,4,10,0,1,0,4.74f},
        {{-19.9f,16.11f},90,101,139,7,3,2,2,0,2.81f},
        {{-15,13.8f},270,305,351,5,-2,1,0,0,4.89f},
        {{-95,-119},266,228,270,2,4,1,2,0,4.91f},
        {{-12,9},0,324,387,5,4,1,2,0,3.24f}
    };
    constexpr int duration=330;
    constexpr int frames=int(std::size(shots))*duration;
    auto ease=[](float x){x=clamp(x,0.f,1.f);return x*x*(3-2*x);};
    std::ofstream movie;
    ComPtr<ID3D11Texture2D> staging;
    if(!audioOnly){
        gpu.minimal=true;gpu.supersample=!gpu.economy;gpu.resize(1920,1080);
        if(!storyboard){
            movie.open("previews/frames/walk.rgba",std::ios::binary);
            D3D11_TEXTURE2D_DESC d{};gpu.buffer->GetDesc(&d);
            d.BindFlags=0;d.MiscFlags=0;d.Usage=D3D11_USAGE_STAGING;d.CPUAccessFlags=D3D11_CPU_ACCESS_READ;
            if(FAILED(gpu.device->CreateTexture2D(&d,nullptr,&staging)))throw std::runtime_error("Video readback failed");
        }
    }
    for(int i=0;i<frames;++i){
        int cut=i/duration,j=i%duration;
        const auto& shot=shots[cut];
        const float dt=1.f/60,t=i*dt,s=j*dt;
        if(!j){
            player={};player.p=shot.p;player.seasonLight=shot.hour;player.weather=shot.sky;
            world.nearCars.clear();
            gpu.lastLight=-1;
        }
        player.yaw=rad*shot.heading;
        player.move(world,dt,s<shot.walk?1.f:0.f,0,s<shot.run);
        float pan=ease((s-.12f)/5.21f);
        player.yaw=rad*(shot.from+(shot.to-shot.from)*pan);
        player.pitch=rad*(shot.pitch+(shot.tilt-shot.pitch)*ease((s-.36f)/4.7f));
        int16_t samples[1600];player.simulate(world,t);
        sound.mix(world,player,true,samples,800);
        audio.write((char*)samples,sizeof(samples));
        if(i%30==0)trace<<i<<"  "<<player.p.x<<"  "<<player.p.z<<"   "<<player.speed<<'\n';
        if(audioOnly)continue;
        if(storyboard){
            if(j!=0&&j!=165&&j!=329)continue;
            wchar_t path[128];swprintf_s(path,L"previews/frames/board-%02d.png",cut*3+(j==0?0:j==165?1:2));
            gpu.render(world,player,t,false,false,false,true,path);continue;
        }
        gpu.render(world,player,t,false,false,false,true,nullptr,0,false);
        gpu.ctx->CopyResource(staging.Get(),gpu.buffer.Get());
        D3D11_MAPPED_SUBRESOURCE source{};
        if(FAILED(gpu.ctx->Map(staging.Get(),0,D3D11_MAP_READ,0,&source)))throw std::runtime_error("Tour capture failed");
        if(source.RowPitch==1920*4)movie.write((char*)source.pData,1920*1080*4);
        else for(int y=0;y<1080;y++)movie.write((char*)source.pData+size_t(y)*source.RowPitch,1920*4);
        gpu.ctx->Unmap(staging.Get(),0);
        if(!movie||!audio)throw std::runtime_error("Insufficient space to export the tour");
    }
}
void App::test(bool snapshots,bool profile){
    if(profile||snapshots)gpu.resize(1920,1080);
    std::ofstream log(profile?"performance.txt":"test-results.txt");
    char card[512]{};WideCharToMultiByte(CP_UTF8,0,gpu.adapter.c_str(),-1,card,sizeof card,nullptr,nullptr);
    log<<"Dongtan 8Q99632F+P4X, 37.2018625 N 127.072859375 E\n"<<card<<"  "<<gpu.width<<"x"<<gpu.height<<" MSAA "<<gpu.samples<<"x\n";
    log<<"buildings "<<(world.localBuildings?"local":"preview")<<" compact_textures "<<gpu.compactTextures<<"\n";
    log<<"triangles "<<gpu.triangles<<"  batches "<<world.batches.size()<<"  barriers "<<world.barriers.size()<<"  lights "<<world.lights.size()<<"\n";
    for(char type:std::string("BRFS"))log<<type<<" "<<std::count_if(world.data.begin(),world.data.end(),[&](auto& f){return f.type==type;})<<"  ";
    log<<std::endl;
    bool ok=true;
    for(int i=0;i<9;i++){
        player.reset(i);
        bool valid=world.validSpawn(player.p);
        log<<"spawn "<<i+1<<"  "<<player.p.x<<" "<<player.p.z<<(valid?" ok":" blocked")<<"\n";
        ok&=valid;
    }
    for(int i=0;i<2;i++){
        player.reset(1);player.yaw=0;
        for(int j=0;j<120;j++)player.move(world,1/60.f,1,0,i>0);
        float d=(player.p-spots[1].p).len();
        log<<(i?"run ":"walk ")<<d<<" m / 2 s\n";ok&=fabsf(d-(i?10.85f:3.33f))<.28f;
    }
    V a={-10,6};
    for(int i=0;i<390;i++)a=world.step(a,{.07f,.1f});
    log<<"wall collision "<<a.x<<" "<<a.z<<"\n";ok&=a.x<6;
    World edge;V p=edge.step({499.97f,0},{.08f,0});ok&=p.len()<=500;
    for(int k=0;k<3;k++){action('G');ok&=player.weather==(k+1)%3;}
    log<<"movement, collision, weather cycle, radius "<<(ok?"PASS":"FAIL")<<std::endl;
    if(snapshots){
        std::filesystem::create_directories("previews");
        for(int mode=0;mode<3;mode++)for(int j=0;j<9;j++){
            wchar_t path[100];swprintf_s(path,L"previews/view-%d.png",mode*9+j+1);
            player.reset(j);player.seasonLight=0;player.weather=mode;world.lastTime=-1;
            gpu.render(world,player,j==1||j==4?9.6f:4.2f,false,false,false,false,path);
        }
        player.reset(0);player.seasonLight=2;player.weather=1;
        gpu.render(world,player,4.21f,false,false,false,false,L"previews/night.png");
        gpu.render(world,player,4.21f,false,false,true,true,L"previews/hud.png");
        gpu.render(world,player,4.21f,true,false,true,true,L"previews/map.png");
        gpu.minimal=true;
        gpu.render(world,player,4.21f,false,false,false,true,L"previews/minimap.png");
        gpu.minimal=false;
    }
    D3D11_QUERY_DESC eventDesc{D3D11_QUERY_EVENT,0};ComPtr<ID3D11Query> sync;
    if(FAILED(gpu.device->CreateQuery(&eventDesc,&sync)))throw std::runtime_error("GPU sync query failed");
    auto drain=[&](){
        gpu.ctx->End(sync.Get());gpu.ctx->Flush();
        HRESULT hr=S_FALSE;
        while((hr=gpu.ctx->GetData(sync.Get(),nullptr,0,0))==S_FALSE)SwitchToThread();
        if(FAILED(hr))throw std::runtime_error("Render failed");
    };
    for(int sky=0;sky<3;sky++){
        player.reset(2);player.p={44,3.55f};player.weather=sky;player.seasonLight=0;
        vector<double> ms;int n=profile?300:8;
        for(int j=0;j<10;j++)gpu.render(world,player,float(j)/60,false,false,true,true,nullptr,0,false);
        drain();
        D3D11_QUERY_DESC qdesc{D3D11_QUERY_TIMESTAMP_DISJOINT,0};
        ComPtr<ID3D11Query> period;
        if(FAILED(gpu.device->CreateQuery(&qdesc,&period)))throw std::runtime_error("Missing GPU timer");
        qdesc.Query=D3D11_QUERY_TIMESTAMP;
        vector<ComPtr<ID3D11Query>> stamps(n*2);
        for(auto& q:stamps)if(FAILED(gpu.device->CreateQuery(&qdesc,&q)))throw std::runtime_error("Missing GPU timestamps");
        gpu.ctx->Begin(period.Get());
        vector<double> cpu,intervals;Pacer cap;
        auto start=Clock::now();
        for(int i=0;i<n;i++){
            auto a=Clock::now();
            player.yaw=270*rad;player.move(world,1/60.f,1,0,true);player.yaw+=.47f*sinf(i*.024f);
            gpu.ctx->End(stamps[i*2].Get());
            gpu.render(world,player,(10+i)/60.f,false,false,true,true,nullptr,0,false);
            gpu.ctx->End(stamps[i*2+1].Get());
            if(profile&&FAILED(gpu.swap->Present(0,0)))throw std::runtime_error("Present failed");
            cpu.push_back(std::chrono::duration<double,std::milli>(Clock::now()-a).count());
            if(profile)cap.wait();
            intervals.push_back(std::chrono::duration<double,std::milli>(Clock::now()-a).count());
        }
        gpu.ctx->End(period.Get());drain();
        double elapsed=std::chrono::duration<double>(Clock::now()-start).count(),sum=0;
        D3D11_QUERY_DATA_TIMESTAMP_DISJOINT periodInfo{};
        if(gpu.ctx->GetData(period.Get(),&periodInfo,sizeof(periodInfo),0)!=S_OK||periodInfo.Disjoint)
            throw std::runtime_error("Unstable GPU timestamp");
        for(int i=0;i<n;++i){
            UINT64 t1=0,t2=0;
            if(gpu.ctx->GetData(stamps[2*i].Get(),&t1,sizeof t1,0)!=S_OK||
               gpu.ctx->GetData(stamps[2*i+1].Get(),&t2,sizeof t2,0)!=S_OK)throw std::runtime_error("Could not read GPU time");
            ms.push_back(1000.*(t2-t1)/periodInfo.Frequency);
        }
        for(double v:ms)sum+=v;
        std::sort(ms.begin(),ms.end());std::sort(cpu.begin(),cpu.end());std::sort(intervals.begin(),intervals.end());
        log<<(sky==0?"clear":sky==1?"rain":"snow")<<" n="<<n<<" GPU ms mean "<<sum/n<<" p95 "<<ms[n*95/100]<<" p99 "<<ms[n*99/100]<<" max "<<ms.back()<<" over 16.67ms "<<std::count_if(ms.begin(),ms.end(),[](double v){return v>16.66667;})<<" CPU submit p95 "<<cpu[n*95/100];
        if(profile)log<<" frame interval p95 "<<intervals[n*95/100]<<" p99 "<<intervals[n*99/100]<<" max "<<intervals.back()<<"  paced fps "<<n/elapsed;
        log<<std::endl;
    }
    if(!ok)throw std::runtime_error("Scene test failed. See test-results.txt");
}
}

int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,LPWSTR args,int){
    using namespace village;
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
    bool bake=wcsstr(args,L"--pack-shaders")!=nullptr;
    bool tour=wcsstr(args,L"--tour")!=nullptr;
    bool profile=wcsstr(args,L"--perf")!=nullptr;
    bool study=wcsstr(args,L"--study")!=nullptr;
    bool diagnostic=wcsstr(args,L"--diagnose")!=nullptr;
    bool shots=wcsstr(args,L"--shots")!=nullptr,test=diagnostic||bake||study||tour||shots||profile||wcsstr(args,L"--test")!=nullptr;
    wchar_t exe[32768]{};GetModuleFileNameW(nullptr,exe,32768);
    int result=0;
    try{
        std::filesystem::current_path(std::filesystem::path(exe).parent_path());
        if(bake){packShaders();CoUninitialize();return 0;}
        if(diagnostic){if(!logbook.open("diagnose"))throw std::runtime_error("Cannot write diagnostics");}
        else if(!test&&!wcsstr(args,L"--no-log"))logbook.open("play");
        WNDCLASS wc{};wc.lpfnWndProc=proc;wc.hInstance=instance;wc.lpszClassName=L"DongtanPlus";
        wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.hIcon=LoadIcon(nullptr,IDI_APPLICATION);
        RegisterClass(&wc);
        int sx=GetSystemMetrics(SM_CXSCREEN),sy=GetSystemMetrics(SM_CYSCREEN);
        int width=test?1920:min(1728,min(sx-110,(sy-145)*16/9));
        RECT r{0,0,width,width*9/16};AdjustWindowRect(&r,WS_OVERLAPPEDWINDOW,FALSE);
        auto wnd=CreateWindowW(wc.lpszClassName,L"동탄   ·   메타폴리스로     /     Dongtan Plus",WS_OVERLAPPEDWINDOW,
            (sx-width)/2,(sy-width*9/16)/2-20,r.right-r.left,r.bottom-r.top,nullptr,nullptr,instance,nullptr);
        if(!wnd)throw std::runtime_error("Could not create window");
        app.window=wnd;
        logbook.event("LOAD building world");
        app.world.build();
        logbook.event(app.world.localBuildings?"MAP local buildings":"MAP preview buildings");
        logbook.event("LOAD creating graphics device and resources");
        app.gpu.init(wnd,app.world,[](Renderer& gpu){logbook.device(gpu);});
        logbook.event("LOAD graphics ready");
        app.player.reset(0);
        // Advance actual lane traffic to the first handover. The same
        // starting instant is available for interactive play and QA shots.
        bool twoBays=wcsstr(args,L"--two-bays")!=nullptr;
        auto pairStart=[&](){
            auto& lot=app.world.crowd->aisle;
            if(lot.shopper.shop.art!=53)return false;
            app.world.lastTime=-1;
            for(int i=0;i<1200;i++){
                float t=i*.5f;
                app.world.simulate(t,app.player.p);
                if(lot.second&&lot.staged>=0&&lot.phase==mobility::ParkingPhase::Reverse&&
                   lot.plan.reverse.length()-lot.s<5.1f){
                    app.clock=t;
                    return true;
                }
            }
            app.world.lastTime=-1;
            return false;
        };
        if(study){
            std::filesystem::create_directories("previews");
            std::ifstream input("study.txt");
            int id,weather,tod; float x,z,yaw,pitch,h,time;
            while(input>>id>>x>>z>>yaw>>pitch>>h>>weather>>tod>>time){
                app.player.p={x,z};app.player.seasonLight=tod;app.player.weather=weather;
                app.player.yaw=yaw*rad;app.player.pitch=pitch*rad;
                wchar_t path[100];swprintf_s(path,L"previews/s-%d.png",id);
                app.gpu.lastLight=-1;
                app.gpu.minimal=id>=200;
                if(twoBays){
                    if(!pairStart())throw std::runtime_error("No second parking reservation");
                    time+=float(app.clock);
                    while(app.world.lastTime+.5f<time)
                        app.world.simulate(app.world.lastTime+.5f,app.player.p);
                }
                app.gpu.render(app.world,app.player,time,false,false,id>=100,id>=100,path,h);
            }
        }
        else if(tour)app.tour(wcsstr(args,L"--tour-audio")!=nullptr,wcsstr(args,L"--tour-board")!=nullptr);
        else if(diagnostic)diagnose();
        else if(test)app.test(shots,profile);
        else{
            RAWINPUTDEVICE rid{1,2,0,wnd};
            if(!RegisterRawInputDevices(&rid,1,sizeof rid))throw std::runtime_error("Raw mouse unavailable");
            // This optional start leaves the normal map and traffic clock intact.
            if(twoBays){
                app.player.p={-34.24f,-24.08f};
                app.player.yaw=121*rad;app.player.pitch=-10*rad;
                if(!pairStart())logbook.event("VIEW two bays unavailable, starting at lot");
            }else if(wcsstr(args,L"--market-visit")&&app.world.crowd->aisle.shopper.shop.art==53){
                // Seek through normal traffic to the first visitor.
                app.player.p=mobility::lot2::visitorView;
                app.player.yaw=118*rad;app.player.pitch=-11*rad;
                app.clock=52;
            }else if(wcsstr(args,L"--lot2")){
                app.player.p={-24.65f,-14.72f};
                app.player.yaw=111*rad;app.player.pitch=-8*rad;
            }else if(wcsstr(args,L"--gate-front")){
                const auto& gate=*app.world.crowd->gate.portal;
                app.player.p=gate.frontView();
                app.player.yaw=atan2f(gate.road.axis.x,gate.road.axis.z);
                app.player.pitch=9*rad;
            }else if(wcsstr(args,L"--estate-gate")){
                app.player.p={-249.6f,-3.24f};
                app.player.yaw=289*rad;app.player.pitch=-6*rad;
            }
            app.prepareView();
            logbook.event(app.sound.start()?"LOAD audio ready":"LOAD audio unavailable");
            app.ready=true;showPlayWindow(wnd,SW_SHOW);
            app.pause(GetForegroundWindow()!=wnd);
            auto last=std::chrono::steady_clock::now();
            Pacer cap(&app.gpu);int frames=0;auto sample=last;bool first=true;
            char target[160]{};cap.describe(target);logbook.event(target);
            while(!app.quit){
                MSG msg{};
                auto pump=Clock::now();
                double longest=0;unsigned slowMessage=0,messages=0;
                while(PeekMessage(&msg,nullptr,0,0,PM_REMOVE)){
                    if(msg.message==WM_QUIT)app.quit=true;
                    auto dispatch=Clock::now();
                    TranslateMessage(&msg);DispatchMessage(&msg);
                    auto after=Clock::now();
                    double cost=std::chrono::duration<double,std::milli>(after-dispatch).count();
                    if(cost>longest){longest=cost;slowMessage=msg.message;}
                    // Bound input dispatch time without discarding any queued input.
                    ++messages;
                    if(after-pump>=std::chrono::milliseconds(2))break;
                }
                if(app.quit)break;
                if(IsIconic(wnd)){cap.suspend();logbook.minimized();WaitMessage();first=true;continue;}
                auto now=Clock::now();
                double pumpMs=std::chrono::duration<double,std::milli>(now-pump).count();
                if(pumpMs>15){
                    char event[160]{};
                    sprintf_s(event,"PUMP ms=%.2f messages=%u longest_message=0x%04X dispatch_ms=%.2f",
                              pumpMs,messages,slowMessage,longest);
                    logbook.event(event);
                }
                float dt=std::chrono::duration<float>(now-last).count();last=now;
                app.tick(min(.08f,dt));
                if(app.paused){cap.suspend();Sleep(36);sample=cap.next=Clock::now();frames=0;first=true;continue;}
                logbook.end(app.player,cap.wait());
                if(app.map||first||pumpMs>100){
                    sample=Clock::now();frames=0;first=false;app.adaptive.reset();continue;
                }
                ++frames;
                float duration=std::chrono::duration<float>(Clock::now()-sample).count();
                if(duration>=.6f){
                    app.player.fps=frames/duration;
                    if(auto change=app.adaptive.sample(app.gpu,app.player.fps,logbook.recentGpuMs())){
                        logbook.event(change);
                        cap.next=Clock::now();
                    }
                    sample=Clock::now();frames=0;
                }
            }
            app.sound.close();app.capture(false);
        }
        logbook.finish(false,diagnostic&&wcsstr(args,L"--open-logs")?wnd:nullptr);
        app.ready=false;DestroyWindow(wnd);
    }catch(const std::exception& e){
        if(!test)ClipCursor(nullptr);
        logbook.event("ERROR");
        logbook.event(e.what());
        if(app.gpu.device){
            char reason[96]{};
            sprintf_s(reason,"device_removed_reason=0x%08X",(unsigned)app.gpu.device->GetDeviceRemovedReason());
            logbook.event(reason);
        }
        logbook.finish(true);
        std::ofstream("last-error.txt")<<e.what();
        if(!test)MessageBoxA(nullptr,e.what(),"Dongtan Plus",MB_ICONERROR);
        result=1;
    }
    CoUninitialize();return result;
}
