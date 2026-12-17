#pragma once
#include "mobility/parking.hpp"

namespace village {
// Exercise the same App::tick, presentation, diagnostics and 60 Hz timer
// as play. No cursor capture or injected desktop input.
inline bool parkingPlay(HWND wnd,int minutes,bool hidden){
    using namespace mobility;
    using Phase=ParkingPhase;
    auto& p=app.player; auto& w=app.world; auto& aisle=w.crowd->aisle;
    if(!hidden){
        int width=min(1728,min(GetSystemMetrics(SM_CXSCREEN)-110,(GetSystemMetrics(SM_CYSCREEN)-145)*16/9));
        RECT r{0,0,width,width*9/16};
        AdjustWindowRect(&r,WS_OVERLAPPEDWINDOW,FALSE);
        SetWindowPos(wnd,nullptr,20,20,r.right-r.left,r.bottom-r.top,SWP_NOACTIVATE|SWP_NOZORDER);
        SetWindowTextW(wnd,L"Dongtan Plus   /   Lot 2   /   Walking test");
        app.gpu.resize(width,width*9/16);
    }
    app.gpu.minimal=false;app.paused=false;app.muted=app.gpu.silent=true;
    p.reset(0);p.p={lot2::walkX,-10.27f};p.yaw=pi;p.pitch=-.14f;
    app.prepareView();
    if(!hidden)ShowWindow(wnd,SW_SHOWNOACTIVATE);
    std::cout<<"Lot 2 "<<(hidden?"hidden":"visible")<<" "<<app.gpu.width<<"x"<<app.gpu.height
             <<" minutes "<<minutes<<" auto quality, muted"<<std::endl;
    logbook.beginCase("Lot 2 walk");
    parkingQA::Audit audit;
    vector<double> gaps;
    gaps.reserve(size_t(minutes)*3650);
    float distance=0;
    int contacts=0,changes=0,sky=-1,stage=0,trips=0;
    // Approach along the stripes, walk down the north edge to watch
    // the reverse, then return to watch the gap in the public lane.
    const V route[]={{lot2::walkX,-27.2f},{lot2::walkX,-14.74f},{-24.62f,-14.74f},
                     {-29.3f,-14.22f},{-25.23f,-14.66f},{-18.14f,-14.74f},
                     {lot2::walkX,-14.74f}};
    int frames=0,minute=0,late=0;
    double worst=0,slowest=1000;
    Pacer cap;
    auto start=Clock::now(),last=start,sample=start,since=start;
    size_t first=0;
    while(last-start<std::chrono::minutes(minutes)){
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
        bool reached=(route[stage]-p.p).len()<.29f;
        if(reached){
            if(stage==0){++trips;++stage;}
            else if(stage==1)++stage;
            else if(stage==2&&aisle.phase==Phase::Enter&&aisle.s>10)++stage;
            else if(stage==3&&aisle.phase==Phase::Parked)++stage;
            else if(stage==4&&aisle.phase==Phase::Depart)++stage;
            else if(stage==5&&aisle.phase==Phase::Free)++stage;
            else if(stage==6)stage=0;
        }
        V d=route[stage]-p.p;
        bool move=d.len()>=.29f;
        V look=aisle.owner>=0?w.fleet[aisle.owner].center():V{-12,-17};
        V aim=move?d:look-p.p;
        float angle=atan2f(aim.x,aim.z)-p.yaw;
        float yaw=atan2f(sinf(angle),cosf(angle));
        p.yaw+=clamp(yaw,-dt*4.64f,dt*4.64f);
        p.pitch=-.139f+.062f*sinf(elapsed*.93f);
        app.keys['W']=move&&fabsf(yaw)<.31f;
        app.keys[VK_SHIFT]=d.len()>2.5f&&(stage>1||trips%2);
        auto prev=p.p;
        app.tick(dt);
        distance+=(p.p-prev).len();
        audit.inspect(w,dt);
        if(!w.clear(p.p,.288f)||w.touchesCar(p.p))++contacts;
        for(auto& person:w.crowd->people)
            if((person.p-p.p).len()<.76f||w.touchesCar(person.p)||!w.clear(person.p,.29f))++contacts;
        cap.wait();
        logbook.end(p);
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
                     <<" trips "<<trips<<" merged "<<audit.rejoined<<" contacts "<<contacts
                     <<" errors "<<audit.errors<<" quality "<<changes<<" over25 "<<late<<" worst "<<worst<<std::endl;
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
    bool ok=minutes<6?!audit.errors:audit.report();
    return !contacts&&ok&&audit.rejoined>=minutes/2&&trips>=max(1,minutes/3);
}
}
