#pragma once
#include <optional>
#include "south-walk.hpp"
#include "presentation.hpp"

namespace village {
// One process per trial. Include the first input and the walk-to-run
// transition in the 120 presented frames, with no discarded samples.
inline bool startupPlay(){
    app.gpu.minimal=false;app.paused=false;app.muted=app.gpu.silent=true;
    auto& p=app.player;
    p.reset(0);p.p={mobility::lot2::walkX,-10.27f};p.yaw=pi;p.pitch=-.14f;
    V origin=p.p;
    auto ready=Clock::now();
    app.prepareView();
    if((p.p-origin).len()>.001f||p.speed!=0||app.clock!=0||app.world.lastTime!=0)return false;
    logbook.beginCase("First movement");
    Pacer cap;
    auto begin=Clock::now(),prev=begin;
    int late=0;
    double maximum=0,first=0;
    for(int i=0;i<120;i++){
        app.keys['W']=true;
        app.keys[VK_SHIFT]=i>=60;
        app.tick(1.f/60);
        logbook.end(p,cap.wait());
        auto now=Clock::now();
        double gap=std::chrono::duration<double,std::milli>(now-prev).count();
        if(i==0)first=gap;
        if(gap>25)++late;
        maximum=max(maximum,gap);
        prev=now;
    }
    std::cout<<"Start "<<GetCurrentProcessId()<<" ready "<<std::chrono::duration<double,std::milli>(begin-ready).count()
             <<" ms, first "<<first<<" ms, max "<<maximum<<" ms, over25 "<<late<<"\n";
    return !late&&(p.p-origin).len()>6;
}

// QA-only, one process per run. Drop the constructor sample and the
// first post-Present sample. Keep the real monitor, clock and OS settings.
inline unsigned forcedMisses=0;
inline HRESULT WINAPI skipOpeningClock(HWND wnd,DWM_TIMING_INFO* data){
    if(forcedMisses<2){++forcedMisses;return E_FAIL;}
    return DwmGetCompositionTimingInfo(wnd,data);
}

// QA-only. Start within one refresh of the requested offset, before
// timing the first input. Keep the real DWM samples and all 120 frames.
inline bool positionProbe(const Pacer& cap,int us){
    if(cap.timing.refreshes!=2)return false;
    std::cout<<"Target phase us "<<us<<std::endl;
    DWM_TIMING_INFO f{};f.cbSize=sizeof f;
    LARGE_INTEGER hz{},q{};
    if(FAILED(DwmGetCompositionTimingInfo(nullptr,&f))||!f.qpcVBlank||
       !QueryPerformanceFrequency(&hz)||hz.QuadPart<=0||!QueryPerformanceCounter(&q))return false;
    auto tick=static_cast<LONGLONG>(f.qpcRefreshPeriod);
    auto delta=static_cast<LONGLONG>(f.qpcVBlank)-q.QuadPart;
    if(DisplayTiming::choose(tick*1e9/hz.QuadPart).refreshes!=2||
       std::abs(delta)>hz.QuadPart/10)return false;
    auto ahead=delta+llround(tick*cap.timing.phase(cap.previous)-us*1e-6*hz.QuadPart);
    auto target=q.QuadPart+(ahead%tick+tick)%tick;
    while(q.QuadPart<target){
        YieldProcessor();
        if(!QueryPerformanceCounter(&q))return false;
    }
    return true;
}

// QA only. Reproduce a late return to the game thread without changing
// the system clock or delaying the game executable. Leave 139 ordinary
// frames between trials. Rotate the second pass along the walking route.
struct WakeTrial {
    static constexpr int delays[]={2400,3900,4200,4450,4850,5250,5565,5700,6000,6500,7000,13500};
    static constexpr size_t n=std::size(delays);
    static constexpr size_t frame(size_t i){return 180+140*i;}
    static constexpr int target(size_t i){return delays[(i+(i<n?0:5))%n];}
    double actual[2*n]{};
    size_t count=0;
    bool advance(size_t id,Pacer& cap,PaceSample& sample){
        if(count>=std::size(actual)||id!=frame(count))return true;
        // If wait already moved the target, the trial would pay twice.
        if(sample.late>1.||cap.timing.refreshes!=2||!cap.sampled||cap.acquire)return false;
        const auto release=cap.next+std::chrono::microseconds(target(count));
        auto now=Clock::now();
        while(now<release){YieldProcessor();now=Clock::now();}
        double elapsed=std::chrono::duration<double,std::milli>(now-cap.next).count();
        sample.spin+=elapsed-sample.late;
        sample.late=actual[count++]=elapsed;
        cap.finishWait(now);
        return true;
    }
    bool report()const{
        for(size_t i=0;i<count;++i)
            printf("Forced after=%zu late_ms=%.6f target_us=%d\n",frame(i),actual[i],target(i));
        return count==std::size(actual);
    }
};

struct ProbeOptions {
    bool monitor=false,afterShow=false,forceLate=false,mapTest=false;
    std::optional<int> phase;
};

// Exercise the same App::tick, presentation, diagnostics and 60 Hz timer
// as play. No cursor capture or injected desktop input.
inline bool parkingPlay(HWND wnd,int minutes,bool hidden,bool residential,SouthWalk* south,bool firstOnly=false,
                        bool driver=false,bool audio=false,int interval=20,ProbeOptions options={}){
    using namespace mobility;
    using Phase=ParkingPhase;
    auto& p=app.player; auto& w=app.world; auto& aisle=residential?w.crowd->gate:w.crowd->aisle;
    parkingQA::GateWalk walk;
    if(!hidden){
        int width=min(1728,min(GetSystemMetrics(SM_CXSCREEN)-110,(GetSystemMetrics(SM_CYSCREEN)-145)*16/9));
        if(wcsstr(GetCommandLineW(),L"--test-strip"))width=min(width,1024);
        RECT r{0,0,width,width*9/16};
        AdjustWindowRect(&r,WS_OVERLAPPEDWINDOW,FALSE);
        const bool right=wcsstr(GetCommandLineW(),L"--test-strip")||wcsstr(GetCommandLineW(),L"--probe-window");
        SetWindowPos(wnd,nullptr,right?GetSystemMetrics(SM_CXSCREEN)-width-40:20,right?64:20,
                     r.right-r.left,r.bottom-r.top,SWP_NOACTIVATE|SWP_NOZORDER);
        SetWindowTextW(wnd,driver?L"Dongtan Plus   /   Market visit   /   Walking test":
                           residential?L"Dongtan Plus   /   Estate gate   /   Walking test":
                           south?L"Dongtan Plus   /   South shops   /   Walking test":
                                 L"Dongtan Plus   /   Lot 2   /   Walking test");
        app.gpu.resize(width,width*9/16);
    }
    app.gpu.minimal=false;app.paused=false;app.muted=app.gpu.silent=true;
    p.reset(0);p.p={lot2::walkX,-10.27f};p.yaw=pi;p.pitch=-.14f;
    if(residential){p.p=walk.route[0];p.yaw=.26f;}
    if(south)p.p=south->route.front().p;
    if(driver){
        if(aisle.shopper.shop.art!=53)return false;
        // Audit from time zero, including the first apartment arrival.
        p.p=lot2::visitorView;p.yaw=118*rad;p.pitch=-11*rad;
    }
    if(audio){
        if(!app.sound.start())return false;
        app.gpu.silent=app.muted=false;
    }
    const auto& [monitor,afterShow,forceLate,mapTest,probePhase]=options;
    OutputProbe probe;
    if(monitor&&!afterShow){
        auto hr=probe.prepare(app.gpu);
        if(FAILED(hr)){std::cerr<<"Probe preparation failed "<<std::hex<<hr<<"\n";return false;}
    }
    app.prepareView();
    if(!hidden){
        showPlayWindow(wnd,SW_SHOWNOACTIVATE);
        if(monitor)QueryPerformanceCounter(&probe.shown);
    }
    std::cout<<(driver?"Market visit ":residential?"Estate gate ":south?"South shops ":"Lot 2 ")<<(hidden?"hidden":"visible")<<" "<<app.gpu.width<<"x"<<app.gpu.height
             <<(firstOnly?" frames ":" minutes ")<<(firstOnly?120:minutes)<<" auto quality, "<<(audio?"sound on":"muted")<<std::endl;
    logbook.beginCase(driver?"Market visit":residential?"Estate gate walk":south?"South shops walk":"Lot 2 walk");
    parkingQA::FleetAudit fleet;
    parkingQA::Audit audit,other;
    audit.residential=residential;other.residential=!residential;
    vector<double> gaps;
    gaps.reserve(size_t(minutes)*3650);
    float distance=0;
    int changes=0,sky=-1,stage=0,trips=0;
    // Approach along the stripes, walk down the north edge to watch
    // the reverse, then return to watch the gap in the public lane.
    const V route[]={{lot2::walkX,-27.2f},{lot2::walkX,-14.74f},{-24.62f,-14.74f},
                     {-29.3f,-14.22f},{-25.23f,-14.66f},{-18.14f,-14.74f},
                     {lot2::walkX,-14.74f}};
    int frames=0,minute=0,late=0;
    Presentation display;
    if(monitor)display.pairs.byTag.reserve(size_t(minutes)*3650);
    if(monitor){
        auto hr=probe.open(app.gpu,minutes);
        if(FAILED(hr)){std::cerr<<"Probe setup failed "<<std::hex<<hr<<"\n";return false;}
    }
    // Include delayed Present stalls in the first twelve frames following
    // each change. The fixed-sky control uses exactly the same walk.
    struct Switch {size_t start;bool light;};
    vector<Switch> switches;
    switches.reserve(minutes*30);
    int farBakes=0,maxFaces=0,overlap=0,cuts=0,completed=0,lag=-1,maxLag=0;
    uint64_t triangles=0,culled=0;
    double worst=0,slowest=1000;
    const bool simulate=wcsstr(GetCommandLineW(),L"--simulate-clock-miss")!=nullptr;
    WakeTrial trial;
    if(forceLate)logbook.event("QA synthetic late wake");
    Pacer cap(hidden?nullptr:&app.gpu,simulate?skipOpeningClock:DwmGetCompositionTimingInfo);
    if(wcsstr(GetCommandLineW(),L"--gradual-phase"))cap.quickPhase=false;
    // Delay only the retry in the control. Leave HUD and rendering identical.
    const bool delayRetry=simulate&&wcsstr(GetCommandLineW(),L"--delay-retry");
    if(delayRetry)cap.retry.remaining=0;
    size_t firstSync=0,firstTrim=0,synced=0,changesSync=0;
    bool lastSync=false;
    char target[160]{};cap.describe(target);logbook.event(target);
    std::cout<<target<<std::endl;
    if(probePhase&&!positionProbe(cap,*probePhase)){
        std::cerr<<"A phase trial needs the primary display running at about 120 Hz\n";
        return false;
    }
    cap.next=Clock::now();
    vector<double> lates;lates.reserve(size_t(minutes)*3650);
    double spinTotal=0;
    auto start=Clock::now(),last=start,sample=start,since=start;
    size_t first=0;
    // Measure the QA-only work separately. Slow desktop messages,
    // collision checks and display counters are outside the renderer.
    struct LateFrame {size_t frame;double lead,pump,steer,audit,display,log;};
    struct Pump {size_t frame;unsigned count,id;double dispatch,peek;};
    vector<Pump> pumps;pumps.reserve(128);
    int mapChanges=0;
    vector<LateFrame> context;context.reserve(128);
    auto ms=[](auto elapsed){return std::chrono::duration<double,std::milli>(elapsed).count();};
    while(firstOnly?gaps.size()<120:last-start<std::chrono::minutes(minutes)){
        auto pumping=Clock::now();
        MSG msg;
        unsigned count=0,longId=0;double dispatch=0,peek=0;
        auto began=pumping;
        while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){
            auto call=Clock::now();peek=max(peek,ms(call-began));++count;
            TranslateMessage(&msg);DispatchMessageW(&msg);
            began=Clock::now();if(ms(began-call)>dispatch){dispatch=ms(began-call);longId=msg.message;}
            if(began-pumping>std::chrono::milliseconds(2))break;
        }
        if(!IsWindow(wnd)||(!hidden&&(!IsWindowVisible(wnd)||IsIconic(wnd))))return false;
        if(monitor)probe.beginInput();
        auto input=Clock::now();
        if(mapTest&&mapChanges<12){
            // Use the ordinary M key handler after the input timestamp.
            size_t id=180+540*(mapChanges/2)+90*(mapChanges%2);
            if(gaps.size()+1==id){
                app.action('M');++mapChanges;
                if(app.map!=(mapChanges%2==1))return false;
            }
        }
        if(ms(input-pumping)>12&&pumps.size()<128)
            pumps.push_back({gaps.size()+1,count,longId,dispatch,max(peek,ms(input-began))});
        float elapsed=std::chrono::duration<float>(last-start).count();
        int scene=interval?int(elapsed/interval):0;
        if(scene!=sky){
            if(scene)switches.push_back({gaps.size(),scene%3==0});
            if(scene)app.action('G');
            if(scene&&scene%3==0)app.action('T');
            sky=scene;
        }
        float dt=clamp(float(gaps.empty()?1./60:gaps.back()*.001),.0001f,.08f);
        if(!driver&&!residential&&!south&&(route[stage]-p.p).len()<.29f){
            if(stage==0){++trips;++stage;}
            else if(stage==1)++stage;
            else if(stage==2&&aisle.phase==Phase::Enter&&aisle.s>10)++stage;
            else if(stage==3&&aisle.phase==Phase::Parked)++stage;
            else if(stage==4&&aisle.phase==Phase::Depart)++stage;
            else if(stage==5&&aisle.phase==Phase::Free)++stage;
            else if(stage==6)stage=0;
        }
        V look=aisle.owner>=0?w.fleet[aisle.owner].center():residential?V{-257,-9}:V{-12,-17};
        V goal=residential?walk.target(w,p.p):south?south->target(w,p.p,dt,look):route[stage];
        if(driver){
            auto& s=aisle.shopper;
            goal=lot2::visitorView;
            if(s.id>=0){
                const auto& pose=s.pose;
                look=pose.visible()?pose.p:s.car;
                float progress=clamp((pose.metres-.25f)/2.f,0.f,1.f);
                if(s.time>s.arrival()+s.dwell)
                    progress=clamp((s.duration()-s.time-Shopper::transfer-.45f)/1.9f,0.f,1.f);
                goal.z-=progress*2.68f;
            }else if(aisle.phase==Phase::Free)look=s.shop.centre;
            trips=audit.boarded;
        }
        V d=goal-p.p;
        if(residential)trips=walk.trips;
        if(south)trips=south->trips;
        p.pitch=south&&d.len()<.155f&&south->stage>1?.31f:-.139f+.062f*sinf(elapsed*.93f);
        app.keys['W']=!driver&&parkingQA::steer(p,d,look,dt,south?.155f:.29f);
        app.keys[VK_SHIFT]=south?(d.len()>3&&trips%2):d.len()>2.5f&&(residential||stage>1||trips%2);
        if(driver){
            // Strafe along the free side of the bay while keeping the
            // visitor in view. No direct writes to the player position.
            parkingQA::steer(p,{},look,dt);
            p.pitch=-.184f+.046f*sinf(elapsed*.71f);
            float a=dot(p.forward(),d),b=dot(-p.forward().left(),d);
            app.keys['W']=a>.097f;app.keys['S']=a<-.097f;
            app.keys['D']=b>.097f;app.keys['A']=b<-.097f;
            app.keys[VK_SHIFT]=false;
        }
        auto prev=p.p;
        auto update=Clock::now();
        // Record the actual sync request for this Present, before wait()
        // can change the request for the next frame.
        const bool sync=app.gpu.syncInterval!=0;
        if(!firstSync&&sync)firstSync=gaps.size()+1;
        if(!gaps.empty()&&sync!=lastSync)++changesSync;
        lastSync=sync;
        synced+=sync;
        app.tick(dt);
        auto inspect=Clock::now();
        const auto& work=app.gpu.work;
        if(mapTest&&app.map&&(p.p-prev).len()>.0001f)return false;
        farBakes+=work.farBakes;
        maxFaces=max(maxFaces,work.faces);
        overlap+=work.faces&&(work.localBakes||work.farBakes);
        cuts+=work.cut;
        triangles+=work.staticTriangles;culled+=work.culledTriangles;
        if(work.changed)lag=0;
        if(lag>=0){
            if(app.gpu.probeFace==6){
                maxLag=max(maxLag,lag);lag=-1;++completed;
            }else ++lag;
        }
        distance+=(p.p-prev).len();
        audit.inspect(w,dt);other.inspect(w,dt);
        fleet.inspect(w,p.p,dt);
        auto counters=Clock::now();
        if(!hidden)display.observe(app.gpu,w,p,monitor?probe.issued:0);
        auto pace=Clock::now();
        auto result=cap.wait();
        if(forceLate&&!trial.advance(gaps.size()+1,cap,result)){
            std::cerr<<"Late wake trial needs stable 120 Hz timing and an undelayed sample\n";
            return false;
        }
        if(!firstTrim&&cap.sampled)firstTrim=gaps.size()+1;
        lates.push_back(result.late);spinTotal+=result.spin;
        auto logging=Clock::now();
        logbook.end(p,result);
        auto now=Clock::now();
        double gap=std::chrono::duration<double,std::milli>(now-last).count();
        gaps.push_back(gap);
        if(gap>20&&context.size()<128)context.push_back({gaps.size(),ms(pumping-last),ms(input-pumping),
            ms(update-input),ms(counters-inspect),ms(pace-counters),ms(now-logging)});
        worst=max(gap,worst);
        if(gap>25){++late;if(gaps.size()==1||gaps[gaps.size()-2]<=25)app.action(VK_F9);}
        ++frames;
        float period=std::chrono::duration<float>(now-sample).count();
        if(period>=.6f){
            p.fps=frames/period;
            if(auto change=app.adaptive.sample(app.gpu,p.fps,logbook.recentGpuMs())){
                logbook.event(change);cap.next=Clock::now();++changes;
            }
            sample=now;frames=0;
        }
        if(now-start>=std::chrono::minutes(minute+1)){
            double fps=(gaps.size()-first)/std::chrono::duration<double>(now-since).count();
            slowest=min(slowest,fps);
            std::cout<<"Minute "<<++minute<<" fps "<<fps<<" frames "<<gaps.size()<<" m "<<distance
                     <<" trips "<<trips<<" merged "<<audit.rejoined<<" contacts "<<fleet.contacts+fleet.overlaps
                     <<" errors "<<audit.errors+other.errors<<" quality "<<changes<<" over25 "<<late<<" worst "<<worst<<std::endl;
            first=gaps.size();since=now;
        }
        last=now;
    }
    double total=std::chrono::duration<double>(last-start).count();
    for(auto& e:pumps)std::cout<<"Pump frame "<<e.frame<<" count "<<e.count<<" message "<<e.id
        <<" dispatch "<<e.dispatch<<" peek "<<e.peek<<"\n";
    for(auto& f:context)std::cout<<"Timing frame "<<f.frame<<" pre="<<f.lead<<" pump="<<f.pump
        <<" steer="<<f.steer<<" audit="<<f.audit<<" display="<<f.display<<" log="<<f.log<<"\n";
    const size_t intro=min(gaps.size(),size_t(120));
    std::cout<<"First "<<intro<<" frames max "<<*std::max_element(gaps.begin(),gaps.begin()+intro)
             <<" ms over25 "<<std::count_if(gaps.begin(),gaps.begin()+intro,[](double x){return x>25;})<<std::endl;
    std::cout<<"First input frame "<<gaps.front()<<" ms, min minute fps "<<(minute?slowest:0)
             <<", weather changes "<<sky<<", light changes "<<sky/3<<std::endl;
    std::cout<<"Budget sun_cache "<<app.gpu.cacheSun<<" far_bakes "<<farBakes
        <<" max_faces "<<maxFaces<<" overlap "<<overlap<<" cuts "<<cuts<<" switches_ready "<<completed
        <<" max_lag "<<maxLag<<" triangles_per_frame "<<(triangles-culled)/gaps.size()
        <<" rejected_pct "<<(triangles?100.*culled/triangles:0.)<<std::endl;
    for(bool light:{false,true}){
        vector<double> windows;
        int spikes=0;
        for(auto trigger:switches)if(trigger.light==light){
            auto lo=gaps.begin()+trigger.start;
            auto hi=gaps.begin()+min(gaps.size(),trigger.start+12);
            double peak=*std::max_element(lo,hi);
            windows.push_back(peak);
            spikes+=peak>25;
        }
        if(!windows.empty()){
            std::sort(windows.begin(),windows.end());
            std::cout<<"Transition "<<(light?"combined":"weather")<<" count "<<windows.size()
                <<" peak median "<<windows[windows.size()/2]<<" p95 "<<windows[(windows.size()*95-1)/100]
                <<" max "<<windows.back()<<" windows over25 "<<spikes<<"\n";
        }
    }
    size_t run=0,longest=0;
    for(double gap:gaps){
        run=gap>20?run+1:0;
        longest=max(longest,run);
    }
    std::sort(gaps.begin(),gaps.end());
    std::cout<<gaps.size()<<" frames over "<<total<<" s, fps "<<gaps.size()/total
             <<", p95 "<<gaps[gaps.size()*95/100-1]<<" ms, p99 "<<gaps[gaps.size()*99/100-1]
             <<" ms, max "<<gaps.back()<<" ms, over 25ms "<<late<<std::endl;
    // Keep rare delays visible even when the 99th percentile is stable.
    auto above=[&](double ms){return gaps.end()-std::upper_bound(gaps.begin(),gaps.end(),ms);};
    std::cout<<"Pacing over16.67 "<<above(16.67)<<" over17 "<<above(17.)
             <<" longest consecutive over20 "<<longest<<std::endl;
    std::cout<<"Tail p99.9 "<<gaps[(gaps.size()*999-1)/1000]<<" ms, over20 "<<above(20.)
             <<", over33.33 "<<above(100./3)<<std::endl;
    std::cout<<"Pacing thread raised "<<cap.raised<<std::endl;
    const char* opening=cap.opening==Pacer::ClockRead::Ready?"ready":
                        cap.opening==Pacer::ClockRead::Missing?"missing":
                        cap.opening==Pacer::ClockRead::Unsupported?"unsupported":"skipped";
    std::cout<<"Opening clock "<<opening<<"\n";
    std::cout<<"Sync first_frame="<<firstSync<<" first_trim_after="<<firstTrim
             <<" requested="<<synced<<" changes="<<changesSync<<" simulated_misses="<<forcedMisses<<"\n";
    if(cap.sampled)std::cout<<"Initial phase error "<<cap.initialErrorMs<<" ms\n";
    if(cap.timing.tracking)
        std::cout<<"Display phase final "<<cap.timing.phase(false)<<" extra margin "<<cap.margin.early<<"\n";
    std::sort(lates.begin(),lates.end());
    std::cout<<"Wake p99 "<<lates[(lates.size()*99-1)/100]<<" p999 "<<lates[(lates.size()*999-1)/1000]
             <<" max "<<lates.back()<<" over0.25 "<<lates.end()-std::upper_bound(lates.begin(),lates.end(),.25)
             <<" over1 "<<lates.end()-std::upper_bound(lates.begin(),lates.end(),1.)
             <<" mean_spin "<<spinTotal/lates.size()<<"\n";
    if(!hidden)display.report();
    if(mapTest){
        std::cout<<"Map exercise changes "<<mapChanges<<" active "<<app.map<<"\n";
        if(mapChanges!=12||app.map)return false;
    }
    if(monitor){
        std::cout<<"Output preparation "<<(afterShow?"after-show":"before-view")<<"\n";
        if(!probe.report(firstOnly,display.pairs.byTag))return false;
    }
    if(forceLate&&(!trial.report()||synced!=gaps.size()||changes))return false;
    if(probePhase&&(firstTrim!=1||synced!=120||cap.timing.refreshes!=2)){
        std::cerr<<"A phase trial needs uninterrupted display timing for all 120 frames\n";
        return false;
    }
    if(simulate){
        const size_t expected=cap.quickRetry&&!delayRetry?3:32;
        if(cap.opening!=Pacer::ClockRead::Missing||forcedMisses!=2||firstSync!=expected||firstTrim+1!=firstSync||
           changesSync!=1||synced+firstSync-1!=gaps.size()){
            std::cerr<<"Clock recovery check requires a stable supported primary display after two misses\n";
            return false;
        }
    }
    if(firstOnly)return fleet.report()&&gaps.size()==120&&!late&&!changes&&!audit.errors&&!other.errors;
    bool ok=minutes<8?!audit.errors:audit.report();
    ok&=minutes<8?!other.errors:other.report();
    if(residential&&app.gpu.stagedLighting)
        ok&=maxFaces<=1&&!overlap&&!cuts&&(!app.gpu.cacheSun||!farBakes)&&
            maxLag<=8&&completed+(lag>=0)==int(switches.size());
    if(south)ok&=south->report(minutes);
    if(driver)ok&=audit.boarded>=max(1,minutes/3)&&audit.visits>=audit.boarded;
    int required=residential?minutes/3:minutes/2;
    return fleet.report()&&ok&&audit.rejoined>=required&&(south||trips>=max(residential?0:1,minutes/3));
}
}
