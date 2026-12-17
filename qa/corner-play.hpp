#pragma once
#include "../src/mobility/crowd.hpp"

namespace village {
// Use the play loop and diagnostic queries in a visible, non-activating
// window. Drive only the app's own input state. No cursor lock or raw input.
inline bool cornerPlay(HWND wnd){
    auto& p=app.player;
    auto& w=app.world;
    const auto& visits=w.crowd->visits;
    if(visits[2].path.empty()||visits[4].path.empty()){
        std::cerr<<"Corner walks missing\n";
        return false;
    }
    int sx=GetSystemMetrics(SM_CXSCREEN),sy=GetSystemMetrics(SM_CYSCREEN);
    int width=min(1728,min(sx-110,(sy-145)*16/9));
    RECT r{0,0,width,width*9/16};
    AdjustWindowRect(&r,WS_OVERLAPPEDWINDOW,FALSE);
    SetWindowPos(wnd,nullptr,20,20,r.right-r.left,r.bottom-r.top,SWP_NOACTIVATE|SWP_NOZORDER);
    SetWindowTextW(wnd,L"Dongtan Plus   /   Corner walk   /   10 min");
    app.gpu.resize(width,width*9/16);
    app.gpu.minimal=false;
    app.paused=false;app.muted=true;
    p.reset(0);
    vector<double> gaps;
    gaps.reserve(38000);
    int scene=-1,changes=0,turns=0,problems=0,reached=0;
    float distance=0,rest=0;
    // A single unbroken walking loop. The shopper visits one corner, looks
    // along the pavement, then waits for green to reach the other corner.
    const auto& crossing=mobility::walks[19];
    struct Target {V p;bool crossing=false;};
    vector<Target> route;
    for(int i:{2,4}){
        const auto& v=visits[i];
        route.push_back({i==2?crossing.b:crossing.a,true});
        route.push_back({v.point(4.5f)});
        route.push_back({v.point(2.5f)});
        route.push_back({v.path.front()});
        route.push_back({v.point(2.5f)});
        route.push_back({v.point(5)});
        route.push_back({v.point(40)});
        route.push_back({v.point(4.5f)});
        route.push_back({i==2?crossing.b:crossing.a});
    }
    size_t waypoint=7;
    p.p=route[waypoint-1].p;
    p.yaw=-pi*.5f;
    bool waiting=false;
    int crossings=0;
    p.pitch=.07f;app.gpu.silent=app.muted;
    app.prepareView();
    ShowWindow(wnd,SW_SHOWNOACTIVATE);
    if(!IsWindowVisible(wnd))ShowWindow(wnd,SW_SHOWNOACTIVATE);
    std::cout<<"Corner walk, visible "<<width<<"x"<<width*9/16<<", 600 s, auto quality, muted\n";
    logbook.beginCase("Corner walk");
    Pacer cap;
    auto start=Clock::now(),last=start,sample=start;
    int frames=0;
    while(last-start<std::chrono::minutes(10)){
        MSG msg;
        while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){
            TranslateMessage(&msg);DispatchMessageW(&msg);
        }
        if(!IsWindowVisible(wnd)||IsIconic(wnd))return false;
        float seconds=std::chrono::duration<float>(last-start).count();
        int segment=int(seconds/20);
        if(segment!=scene){
            scene=segment;
            if(scene)app.action('G');
            if(scene&&scene%3==0)app.action('T');
        }
        const float dt=clamp(float(gaps.empty()?1./60:gaps.back()*.001),.0001f,.08f);
        bool arrived=(route[waypoint].p-p.p).len()<.45f;
        if(arrived){
            if(route[waypoint].crossing)++crossings;
            waypoint=(waypoint+1)%route.size();
            waiting=route[waypoint].crossing;
            rest=.45f;
            reached++;
        }
        V d=route[waypoint].p-p.p;
        float theta=atan2f(d.x,d.z)-p.yaw;
        float yaw=atan2f(sinf(theta),cosf(theta));
        if(arrived&&fabsf(yaw)>1.4f)turns++;
        p.yaw+=clamp(yaw,-dt*5.7f,dt*5.7f);
        p.pitch=.07f+.19f*sinf(seconds*1.27f);
        rest-=dt;
        float phase=fmodf(float(app.clock),40.f);
        if(waiting&&phase>=21.3f&&phase<25.5f)waiting=false;
        app.keys['W']=!waiting&&rest<=0&&fabsf(yaw)<.36f;
        app.keys[VK_SHIFT]=(route[waypoint].crossing||fmodf(seconds,8.f)<3.75f)&&d.len()>2;
        V old=p.p;
        app.tick(dt);
        distance+=(p.p-old).len();
        if(!w.clear(p.p,.288f)||w.touchesCar(p.p))problems++;
        for(auto& a:w.crowd->people)
            if((p.p-a.p).len()<.72f||w.touchesCar(a.p)||!w.clear(a.p,.29f))problems++;
        cap.wait();
        logbook.end(p);
        auto now=Clock::now();
        double gap=std::chrono::duration<double,std::milli>(now-last).count();
        gaps.push_back(gap);
        if(gap>25&&(gaps.size()==1||gaps[gaps.size()-2]<=25))app.action(VK_F9);
        ++frames;
        float elapsed=std::chrono::duration<float>(now-sample).count();
        if(elapsed>=.6f){
            p.fps=frames/elapsed;
            if(auto change=app.adaptive.sample(app.gpu,p.fps,logbook.recentGpuMs())){
                logbook.event(change);
                cap.next=Clock::now();
                changes++;
            }
            sample=now;frames=0;
        }
        if(int(seconds/60)!=int(std::chrono::duration<double>(now-start).count()/60))
            std::cout<<"Minute "<<int(seconds/60)+1<<" / "<<gaps.size()<<" frames, "
                     <<distance<<" m, contacts "<<problems<<", quality changes "<<changes<<std::endl;
        last=now;
    }
    double total=std::chrono::duration<double>(last-start).count();
    std::cout<<"First input frame "<<gaps.front()<<" ms"<<std::endl;
    std::sort(gaps.begin(),gaps.end());
    std::cout<<"Waypoints "<<reached<<", crossings "<<crossings<<", sharp turns "<<turns<<", weather changes "<<scene<<", light changes "<<scene/3<<"\n";
    std::cout<<gaps.size()<<" frames over "<<total<<" s, fps "<<gaps.size()/total
             <<", p95 "<<gaps[gaps.size()*95/100-1]<<" ms, p99 "<<gaps[gaps.size()*99/100-1]
             <<" ms, max "<<gaps.back()<<" ms, over 25ms "<<(gaps.end()-std::upper_bound(gaps.begin(),gaps.end(),25.0))<<std::endl;
    return !problems&&reached>=50&&crossings>=5;
}
}
