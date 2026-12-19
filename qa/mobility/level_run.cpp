#include "../../src/main.cpp"
#include "../../src/mobility/sections.hpp"
#include <iostream>
#include "../../src/mobility/crowd.hpp"

using namespace village;
namespace lv=mobility::levels;
namespace {
int errors=0;
void require(bool ok,const char* label){
    if(!ok){std::cout<<"FAILED "<<label<<"\n";++errors;}
}
void photos(){
    CreateDirectoryW(L"local",nullptr);
    auto& w=app.world;
    auto& p=app.player;
    int i=0;
    auto shot=[&](lv::Layer layer,V pos,V towards,float pitch,int tod=0,int weather=0){
        wchar_t path[72];swprintf_s(path,L"local/level-%02d.png",++i);
        p={};p.p=pos;p.layer=layer;
        V v=towards-pos;p.yaw=atan2f(v.x,v.z);p.pitch=pitch*rad;p.seasonLight=tod;p.weather=weather;
        app.gpu.lastLight=-1;
        app.gpu.render(w,p,8,false,false,false,false,path,0,false);
    };
    using namespace lv;
    auto ground=Layer::street,high=Layer::bridge,low=Layer::garage;
    shot(ground,approach(true),stair(-1,0),21);
    shot(high,stair(-1,9),stair(-1,0),18);
    shot(high,bridgePoint(.1f,0),bridgePoint(span,0),0);
    shot(high,bridgePoint(22,-1),bridgePoint(16,-18),-21);
    shot(high,stair(1,1),stair(1,16),-24);
    shot(high,bridgePoint(span,0),bridgePoint(0,0),2,2,1);
    shot(ground,bridgePoint(18,23),bridgePoint(22,0),14);
    shot(ground,ramp(-9,1),ramp(8,0),1);
    shot(ground,approach(false),ramp(20,-1.7f),-6);
    shot(low,ramp(10,-1.65f),ramp(32,-1.65f),-10);
    shot(low,ramp(27,-1.6f),ramp(50,1),-3);
    shot(low,ramp(34,-2.2f),ramp(62,6),-3);
    shot(low,ramp(32,5),ramp(40,12),-4);
    shot(low,ramp(115,17),ramp(88,11),-6,2,1);
    shot(low,ramp(32,1.74f),ramp(4,1.74f),7);
    shot(low,ramp(5,1.74f),ramp(-10,1.74f),4);
}
void operation(bool timed){
    using namespace lv;
    auto& w=app.world;auto& p=app.player;auto& g=w.crowd->garage;
    if(!timed)CreateDirectoryW(L"local",nullptr);
    int photo=0,view=-1;
    auto watch=[&](int index){
        p.reset(0);view=index;
        p.layer=viewpoint(w,index,p.p,p.yaw,p.pitch);
        if(p.layer==Layer::street)require(w.validSpawn(p.p),"garage street camera");
        else require(!g.obstructs(w,p.p),"garage indoor camera");
    };
    watch(0);
    p.seasonLight=2;p.weather=1;
    if(timed)app.prepareView();
    Pacer cap;
    vector<double> gaps;gaps.reserve(7200);
    double total=0;
    auto last=Clock::now();
    int frames=0,paid=0,simultaneous=0,peak=0;
    for(int i=0;i<7200;i++){
        int index=i<16*60?0:i<45*60?1:i<48*60?0:i<64*60?1:i<91*60?2:i<95*60?0:i<111*60?1:2;
        if(index!=view)watch(index);
        float time=float(i)/60;
        p.simulate(w,time);
        if(g.out.screen==Display::Price)paid++;
        int count=0;bool in=false,reverse=false,out=false;
        for(const auto& r:g.slots)if(r.controlled()){
            ++count;
            in|=r.phase==village::mobility::ParkingPhase::Enter;
            reverse|=r.phase==village::mobility::ParkingPhase::Reverse;
            out|=r.phase==village::mobility::ParkingPhase::Depart;
        }
        peak=max(peak,count);
        simultaneous+=in&&reverse&&out;
        if(timed){
            app.gpu.render(w,p,time,false,false,true,true);cap.wait();
            auto now=Clock::now();
            double ms=std::chrono::duration<double,std::milli>(now-last).count();
            gaps.push_back(ms);total+=ms;last=now;
        }else{
            auto shot=[&](float x,float z,float tx,float tz,float pitch,int light=0,int weather=0){
                auto cam=p;
                if(x!=0){
                    cam.layer=x>0?Layer::garage:Layer::street;
                    cam.p=ramp(x,z);V d=ramp(tx,tz)-cam.p;
                    cam.yaw=atan2f(d.x,d.z);cam.pitch=pitch*rad;
                }
                cam.seasonLight=light;cam.weather=weather;
                wchar_t path[72];swprintf_s(path,L"local/multi-%02d.png",++photo);
                app.gpu.lastLight=-1;
                app.gpu.render(w,cam,time,false,false,false,false,path,0,false);
            };
            if(i==420)shot(0,0,0,0,0);
            if(i==690)shot(-.58f,-2.99f,5,-1,-11);
            if(i==805)shot(0,0,0,0,0);
            if(i==1090)shot(24,2.83f,9,-2,5);
            if(i==1790)shot(0,0,0,0,0);
            if(i==2180)shot(0,0,0,0,0);
            if(i==2330)shot(57,1,50,4,-7);
            if(i==2720)shot(49.9f,-2.89f,49.9f,5,-8);
            if(i==3260)shot(0,0,0,0,0);
            if(i==3410)shot(44,-2.90f,60,1.35f,-4);
            if(i==3545)shot(74,-2.9f,61,1.8f,-4);
            if(i==3710)shot(24,-2.97f,38,.6f,-5);
            if(paid==26&&g.out.screen==Display::Price)shot(0,0,0,0,0);
            if(paid==54&&g.out.screen==Display::Price)shot(4.39f,1.37f,7.25f,0,-10);
            if(paid==102&&g.out.screen==Display::Price)shot(0,0,0,0,0,2,1);
            if(i==5110)shot(-2.7f,-3.03f,4,1,0,2,1);
            if(i==5260)shot(0,0,0,0,0);
            if(i==5830)shot(92,-2.92f,106,.9f,-4);
            if(i==6040)shot(97,-2.84f,105,1.12f,-4,2,1);
            if(i==6540)shot(102.9f,-2.8f,102.9f,5,-6);
        }
        ++frames;
    }
    std::cout<<"Garage trips "<<g.visit<<" entries "<<g.issued<<" paid "<<g.settled<<" fee frames "<<paid<<" photos "<<photo
             <<" peak "<<peak<<" simultaneous frames "<<simultaneous<<std::endl;
    require(g.visit>=1&&g.issued>=4&&g.settled>=2&&paid>260&&peak==4&&simultaneous>60,"parallel ticket cycles");
    if(timed){
        double first=gaps[0];std::sort(gaps.begin(),gaps.end());
        std::cout<<"Payment frames "<<frames<<" first "<<first<<" fps "<<frames*1000/total
                 <<" p99 "<<gaps[frames*99/100-1]<<" max "<<gaps.back()
                 <<" over16.67 "<<gaps.end()-std::upper_bound(gaps.begin(),gaps.end(),16.67)
                 <<" over25 "<<gaps.end()-std::upper_bound(gaps.begin(),gaps.end(),25.)<<std::endl;
    }
}
void trip(bool high,bool render){
    using namespace lv;
    Player& p=app.player;
    World& w=app.world;
    p.approach(high);
    p.seasonLight=high?0:2;p.weather=high?0:1;
    auto mode=high?Layer::bridge:Layer::garage;
    require(w.validSpawn(p.p),"shortcut not clear");
    if(render)app.prepareView();
    int count=0,changes=0;
    double total=0;
    float maxStep=0;
    vector<double> gaps;
    gaps.reserve(7200);
    Pacer cap;
    auto last=Clock::now();
    auto go=[&](V dst,Layer expected,float pitch){
        V a=p.p;
        int limit=int(((dst-a).len()+2)*60);
        for(int i=0;i<limit;i++){
            V delta=dst-p.p;
            if(delta.len()<.119f)break;
            float y=p.feet(w);auto before=p.layer;
            p.yaw=atan2f(delta.x,delta.z);p.pitch=pitch*rad;
            p.move(w,1/60.f,1,0,delta.len()>.88f);
            maxStep=max(maxStep,fabsf(p.feet(w)-y));
            if(p.layer!=before)changes++;
            if(render){
                app.clock+=1.f/60;
                app.gpu.render(w,p,float(app.clock),false,false,true,true);cap.wait();
                auto now=Clock::now();
                double ms=std::chrono::duration<double,std::milli>(now-last).count();
                gaps.push_back(ms);total+=ms;last=now;
            }
            ++count;
            if(i>16&&p.speed<.001f)break;
        }
        if((dst-p.p).len()>.12f||p.layer!=expected){
            V pos=high?bridgeLocal(p.p):garageLocal(p.p);
            std::cout<<"stop "<<pos.x<<" "<<pos.z<<" layer "<<int(p.layer)<<" gap "<<(dst-p.p).len()<<'\n';
            require(false,"continuous walk");
        }
    };
    if(high){
        go(stair(-1,0),mode,19);
        go(stair(1,0),mode,-2);
        go(stair(1,bottom+1.6f),Layer::street,-25);
        go(stair(1,0),mode,19);
        go(stair(-1,0),mode,1);
        go(approach(true),Layer::street,-25);
    }else{
        go(ramp(31,-2.99f),mode,-10);
        go(ramp(121,-1.7f),mode,-3);
        go(ramp(121,16),mode,-4);
        go(ramp(33,16),mode,-4);
        go(ramp(33,2.99f),mode,-3);
        go(ramp(-1.92f,2.99f),Layer::street,8);
    }
    require(changes==(high?4:2),"street transitions");
    require(maxStep<.09f,"floor discontinuity");
    std::cout<<(high?"Bridge":"Garage")<<" frames "<<count<<" transitions "<<changes<<" max dy "<<maxStep;
    if(render&&!gaps.empty()){
        std::cout<<" first "<<gaps.front();
        std::sort(gaps.begin(),gaps.end());
        std::cout<<" fps "<<count*1000/total<<" p99 "<<gaps[count*99/100-1]<<" max "<<gaps.back()
                 <<" over16.67 "<<gaps.end()-std::upper_bound(gaps.begin(),gaps.end(),16.67)
                 <<" over25 "<<gaps.end()-std::upper_bound(gaps.begin(),gaps.end(),25.);
    }
    std::cout<<std::endl;
    p.reset(0);require(p.layer==Layer::street,"reset layer");
}
}
int main(int argc,char** argv){
    bool photo=argc>1&&!strcmp(argv[1],"--photos");
    bool move=argc>1&&!strcmp(argv[1],"--motion");
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
    WNDCLASS wc{};wc.lpfnWndProc=DefWindowProcW;wc.hInstance=GetModuleHandleW(nullptr);
    wc.lpszClassName=L"HeightCheck";RegisterClass(&wc);
    auto wnd=CreateWindowEx(WS_EX_NOACTIVATE,wc.lpszClassName,L"HeightCheck",WS_OVERLAPPEDWINDOW,
                            20,20,1230,768,nullptr,nullptr,wc.hInstance,nullptr);
    if(!wnd)return 1;
    app.window=wnd;
    app.world.build();
    bool cycle=argc>1&&!strcmp(argv[1],"--operation");
    bool garage=argc>1&&!strcmp(argv[1],"--garage-photos");
    if(move||photo||cycle||garage){
        app.gpu.init(wnd,app.world,[](Renderer& r){logbook.device(r);});
        app.gpu.resize(1920,1080);app.gpu.minimal=true;
        std::cout<<"local "<<app.world.localBuildings<<" compact "<<app.gpu.compactTextures<<" samples "<<app.gpu.samples<<std::endl;
    }
    if(cycle||garage)operation(cycle);else if(photo)photos();else{trip(true,move);trip(false,move);}
    DestroyWindow(wnd);CoUninitialize();
    return errors?1:0;
}
