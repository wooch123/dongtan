#pragma once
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

// Exercise the same App::tick, presentation, diagnostics and 60 Hz timer
// as play. No cursor capture or injected desktop input.
inline bool parkingPlay(HWND wnd,int minutes,bool hidden,bool residential,SouthWalk* south,bool firstSouth=false){
    using namespace mobility;
    using Phase=ParkingPhase;
    auto& p=app.player; auto& w=app.world; auto& aisle=residential?w.crowd->gate:w.crowd->aisle;
    parkingQA::GateWalk walk;
    if(!hidden){
        int width=min(1728,min(GetSystemMetrics(SM_CXSCREEN)-110,(GetSystemMetrics(SM_CYSCREEN)-145)*16/9));
        RECT r{0,0,width,width*9/16};
        AdjustWindowRect(&r,WS_OVERLAPPEDWINDOW,FALSE);
        SetWindowPos(wnd,nullptr,20,20,r.right-r.left,r.bottom-r.top,SWP_NOACTIVATE|SWP_NOZORDER);
        SetWindowTextW(wnd,residential?L"Dongtan Plus   /   Estate gate   /   Walking test":
                           south?L"Dongtan Plus   /   South shops   /   Walking test":
                                 L"Dongtan Plus   /   Lot 2   /   Walking test");
        app.gpu.resize(width,width*9/16);
    }
    app.gpu.minimal=false;app.paused=false;app.muted=app.gpu.silent=true;
    p.reset(0);p.p={lot2::walkX,-10.27f};p.yaw=pi;p.pitch=-.14f;
    if(residential){p.p=walk.route[0];p.yaw=.26f;}
    if(south)p.p=south->route.front().p;
    app.prepareView();
    if(!hidden)ShowWindow(wnd,SW_SHOWNOACTIVATE);
    std::cout<<(residential?"Estate gate ":south?"South shops ":"Lot 2 ")<<(hidden?"hidden":"visible")<<" "<<app.gpu.width<<"x"<<app.gpu.height
             <<" minutes "<<minutes<<" auto quality, muted"<<std::endl;
    logbook.beginCase(residential?"Estate gate walk":south?"South shops walk":"Lot 2 walk");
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
    double worst=0,slowest=1000;
    Pacer cap;
    auto start=Clock::now(),last=start,sample=start,since=start;
    size_t first=0;
    while(firstSouth?gaps.size()<120:last-start<std::chrono::minutes(minutes)){
        MSG msg;
        while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){
            TranslateMessage(&msg);DispatchMessageW(&msg);
        }
        if(!IsWindow(wnd)||(!hidden&&(!IsWindowVisible(wnd)||IsIconic(wnd))))return false;
        float elapsed=std::chrono::duration<float>(last-start).count();
        int scene=int(elapsed/20.f);
        if(scene!=sky){
            if(scene)app.action('G');
            if(scene&&scene%3==0)app.action('T');
            sky=scene;
        }
        float dt=clamp(float(gaps.empty()?1./60:gaps.back()*.001),.0001f,.08f);
        if(!residential&&!south&&(route[stage]-p.p).len()<.29f){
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
        V d=goal-p.p;
        if(residential)trips=walk.trips;
        if(south)trips=south->trips;
        p.pitch=south&&d.len()<.155f&&south->stage>1?.31f:-.139f+.062f*sinf(elapsed*.93f);
        app.keys['W']=parkingQA::steer(p,d,look,dt,south?.155f:.29f);
        app.keys[VK_SHIFT]=south?(d.len()>3&&trips%2):d.len()>2.5f&&(residential||stage>1||trips%2);
        auto prev=p.p;
        app.tick(dt);
        distance+=(p.p-prev).len();
        audit.inspect(w,dt);other.inspect(w,dt);
        fleet.inspect(w,p.p,dt);
        if(!hidden)display.observe(app.gpu,w,p);
        logbook.end(p,cap.wait());
        auto now=Clock::now();
        double gap=std::chrono::duration<double,std::milli>(now-last).count();
        gaps.push_back(gap);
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
    std::cout<<"First input frame "<<gaps.front()<<" ms, min minute fps "<<slowest
             <<", weather changes "<<sky<<", light changes "<<sky/3<<std::endl;
    std::sort(gaps.begin(),gaps.end());
    std::cout<<gaps.size()<<" frames over "<<total<<" s, fps "<<gaps.size()/total
             <<", p95 "<<gaps[gaps.size()*95/100-1]<<" ms, p99 "<<gaps[gaps.size()*99/100-1]
             <<" ms, max "<<gaps.back()<<" ms, over 25ms "<<late<<std::endl;
    if(!hidden)display.report();
    if(firstSouth)return gaps.size()==120&&!late&&!changes&&!audit.errors&&!other.errors;
    bool ok=minutes<8?!audit.errors:audit.report();
    ok&=minutes<8?!other.errors:other.report();
    if(south)ok&=south->report(minutes);
    int required=residential?minutes/3:minutes/2;
    return fleet.report()&&ok&&audit.rejoined>=required&&(south||trips>=max(residential?0:1,minutes/3));
}
}
