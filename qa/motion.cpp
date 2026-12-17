#include "../src/main.cpp"
#include <iostream>
using namespace village;
int main(){
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
    WNDCLASS wc{};wc.lpfnWndProc=DefWindowProcW;wc.hInstance=GetModuleHandleW(nullptr);wc.lpszClassName=L"DongtanRenderCheck";RegisterClass(&wc);
    auto wnd=CreateWindow(wc.lpszClassName,L"Dongtan checks",WS_OVERLAPPEDWINDOW,20,20,1230,768,nullptr,nullptr,wc.hInstance,nullptr);
    if(!wnd)return 1;
    app.window=wnd;
    app.world.build();app.gpu.init(wnd,app.world);

    app.gpu.resize(1920,1080);
    app.gpu.minimal=true;
    constexpr int count=600;
    std::cout<<"1920x1080 hidden window, moving with minimap, 10 warmup frames per stop, 600 frames measured per stop\n";
    std::cout<<"Stop  weather  light  distance_m  fps  p95_ms  p99_ms  max_ms  over_25ms\n";
    double total=0;
    vector<double> all;
    for(int k=0;k<9;k++){
        auto& p=app.player;
        p.reset(k);p.weather=(k+1)%3;p.seasonLight=(2+k/3)%3;
        auto draw=[&](){
            app.clock+=1.f/60;
            app.gpu.render(app.world,p,app.clock,false,false,true,true);
        };
        for(int i=0;i<10;i++)draw();
        vector<double> gaps;gaps.reserve(count);
        Pacer cap;
        auto start=Clock::now(),prev=start;
        float dist=0;
        for(int i=0;i<count;i++){
            auto pos=p.p;
            p.yaw+=6.2831853f/count;
            p.move(app.world,1.f/60.f,1,0,i>=180&&i<420);
            dist+=(p.p-pos).len();
            draw();cap.wait();
            auto now=Clock::now();
            gaps.push_back(std::chrono::duration<double,std::milli>(now-prev).count());
            prev=now;
        }
        double time=std::chrono::duration<double>(prev-start).count();
        total+=time;
        std::sort(gaps.begin(),gaps.end());
        all.insert(all.end(),gaps.begin(),gaps.end());
        std::cout<<k+1<<"  "<<(p.weather==1?"rain":p.weather==2?"snow":"clear")<<"  "
                 <<(p.seasonLight==2?"night":p.seasonLight==1?"dusk":"day")<<"  "<<dist<<"  "
                 <<count/time<<"  "<<gaps[count*95/100-1]<<"  "<<gaps[count*99/100-1]<<"  "
                 <<gaps.back()<<"  "<<(gaps.end()-std::upper_bound(gaps.begin(),gaps.end(),25.0))<<std::endl;
    }
    std::sort(all.begin(),all.end());
    std::cout<<all.size()<<" frames over "<<total<<" s, fps "<<all.size()/total
             <<", p95 "<<all[all.size()*95/100-1]<<" ms, p99 "<<all[all.size()*99/100-1]
             <<" ms, max "<<all.back()<<" ms, over 25ms "<<(all.end()-std::upper_bound(all.begin(),all.end(),25.0))<<std::endl;
    DestroyWindow(wnd);CoUninitialize();
    return 0;
}
