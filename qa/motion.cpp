#include "../src/main.cpp"
#include <iostream>
#include <charconv>
#include <string_view>
#include "corner-play.hpp"
#include "scanout.hpp"
#include "parking-play.hpp"
#include "mobility/shoproute.hpp"
#include "mobility/display_lock.hpp"
#include "mobility/frontage_routes.hpp"
using namespace village;
// Query between timed routes only. A process-wide nonlocal memory spike
// cannot tell us which mesh pages, if any, moved.
static void geometryMemory(Renderer& gpu,int stop){
    std::cout<<"Geometry stop="<<stop<<" "
             <<gpu.geometry.report(gpu.geometry.inspect(gpu.device.Get()))<<std::endl;
}
static bool checkDisplay(){
    if(!mobility::checkDisplayLock())return false;
    StartupRetry cold,unsupported;
    for(int i=0;i<8;i++)if(cold.interval(true)!=1)return false;
    if(cold.interval(true)!=30||cold.interval(true)!=30||
       unsupported.interval(false)!=30||unsupported.interval(true)!=30)return false;
    auto primary=DisplayTiming::choose(8341700.);
    using Ns=DisplayTiming::Ns;
    {
        Pacer cap;
        cap.timing=primary;
        cap.timing.tracking=true;
        cap.sampled=true;
        cap.poll=3;
        const auto target=cap.next;
        cap.finishWait(target+Ns(1000000));
        if(cap.next!=target||cap.lock.remaining||cap.poll!=3)return false;
        const auto wake=target+Ns(5700000);
        cap.finishWait(wake);
        if(cap.next!=wake||!cap.lock.remaining||cap.poll)return false;
        cap.suspend();
        if(cap.lock.remaining||cap.timing.tracking)return false;
    }
    // Test both sides of the refresh boundary, whole missed refreshes
    // and bounded recovery after stalls much longer than a game frame.
    if(primary.wakeOffset(Ns(900000),true)!=Ns(-900000)||
       primary.wakeOffset(Ns(1000001),false)!=Ns(-1000000)||
       primary.wakeOffset(Ns(5565000),true)!=Ns(-2000000)||
       primary.wakeOffset(Ns(5630647),true)!=Ns(-2000000)||
       primary.wakeOffset(Ns(5630648),true)!=Ns(1000000)||
       primary.wakeOffset(Ns(8341700),true)!=Ns(0)||
       primary.wakeOffset(Ns(8341700*2+350000),true)!=Ns(-350000))return false;
    for(double hz:{60.,144.,180.,240.})
        if(DisplayTiming::choose(1e9/hz).wakeOffset(Ns(5565000),true)!=Ns(-1000000))return false;
    for(int i=0;i<=100000000;i+=1000){
        auto offset=primary.wakeOffset(Ns(i),true).count();
        if(offset < -2000000||offset>1000000||offset < -i)return false;
        if(i<=2000000&&offset != -i)return false;
    }
    if(primary.largeOffset(2085425.)||!primary.largeOffset(-2085426.)||
       !primary.largeOffset(2085426.)||DisplayTiming::choose(1e9/60).largeOffset(6000000.))return false;
    // Sweep initial offsets through a full refresh, including the wrap.
    // With no other jitter the bounded acquisition must finish in 18 steps.
    for(bool quick:{false,true})for(int i=-500;i<=500;++i){
        double delta=i*8341.7;
        double opening=quick?primary.phaseError(delta,false)*1e-6:0.;
        for(unsigned frame=0;frame<DisplayTiming::acquisitionFrames;++frame){
            auto step=primary.trim(delta,false,DisplayTiming::acquisitionFrames-frame,opening).count();
            if(frame<2&&opening>2.6){
                if(step!=1000000)return false;
            }else if(std::abs(step)>250000)return false;
            delta-=step;
        }
        if(std::abs(primary.phaseError(delta,false))>.51)return false;
    }
    WakeGuard guard;
    guard.start(true);guard.observe(.9);
    if(guard.us!=1040)return false;
    guard.observe(6.);
    if(guard.us!=1750)return false;
    guard.observe(0.);
    if(guard.us!=1748)return false;
    for(int i=0;i<500;i++)guard.observe(.1);
    if(guard.us!=820)return false;
    guard.start(false);guard.observe(6.);
    if(guard.us!=1080)return false;
    return primary.refreshes==2&&primary.period.count()==16683400&&
           DisplayTiming::choose(1e9/59.94).refreshes==1&&DisplayTiming::choose(1e9/60).refreshes==1&&
           DisplayTiming::choose(1e9/120).refreshes==2&&DisplayTiming::choose(1e9/180).refreshes==3&&
           DisplayTiming::choose(1e9/240).refreshes==4&&!DisplayTiming::choose(1e9/144).refreshes&&
           !DisplayTiming::choose(1e9/165).refreshes&&!DisplayTiming::choose(0).refreshes&&
           DisplayTiming::choose(1e9/60).phase(false)==.575&&primary.phase(false)==.325&&
           primary.phase(true)==.575&&primary.trim(0,true).count()==-150000&&
           primary.trim(0,false,18,2.6).count()==250000&&primary.trim(2000000,false,18,3.).count()==-250000&&
           primary.trim(0,false,17,2.601).count()==1000000&&primary.trim(0,false,16,4.).count()==250000&&
           primary.trim(0,true,18,3.).count()==-150000&&DisplayTiming::choose(1e9/60).trim(0,false,18,3.).count()==-150000&&
           DisplayTiming::choose(0).period.count()==16666667&&primary.trim(0).count()==150000&&
           primary.trim(2000000).count()==-150000&&primary.trim(-4000000).count()==-150000&&
           primary.trim(-2711053).count()==primary.trim(8341700-2711053).count();
}
int main(int argc,char** argv){
    if(!checkPresentation()||!checkDisplay()||!OutputProbe::check()){std::cerr<<"Presentation counters failed\n";return 1;}
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
    WNDCLASS wc{};wc.lpfnWndProc=DefWindowProcW;wc.hInstance=GetModuleHandleW(nullptr);wc.lpszClassName=L"DongtanRenderCheck";RegisterClass(&wc);
    auto wnd=CreateWindowEx(WS_EX_NOACTIVATE,wc.lpszClassName,L"Dongtan checks",WS_OVERLAPPEDWINDOW,
                            20,20,1230,768,nullptr,nullptr,wc.hInstance,nullptr);
    if(!wnd)return 1;
    app.window=wnd;
    auto flag=[&](const char* name){
        for(int i=1;i<argc;i++)if(std::string(argv[i])==name)return true;
        return false;
    };
    bool play=flag("--corner-play"),estates=flag("--estates"),closeups=flag("--closeups");
    bool gate=flag("--gate-play"),south=flag("--south-play"),startup=flag("--startup-play");
    bool firstSouth=flag("--startup-south"),firstGate=flag("--startup-gate"),driver=flag("--driver-play");
    ProbeOptions probeOptions{flag("--output-probe"),flag("--probe-after-show"),flag("--simulate-late-wake"),flag("--map-onoff"),{}};
    if(probeOptions.afterShow&&!probeOptions.monitor)return 2;
    auto& probePhase=probeOptions.phase;
    for(int i=1;i<argc;++i){
        std::string_view arg=argv[i];
        constexpr std::string_view option="--probe-phase-us=";
        if(!arg.starts_with("--probe-phase-us"))continue;
        if(probePhase||!arg.starts_with(option)||!firstGate||!flag("--probe-window")||
           flag("--simulate-clock-miss")||flag("--fixed-60"))return 2;
        int us=0;
        const char* end=arg.data()+arg.size();
        auto parsed=std::from_chars(arg.data()+option.size(),end,us);
        if(parsed.ec!=std::errc{}||parsed.ptr!=end||us < -4100||us > 4100)return 2;
        probePhase=us;
    }
    bool memory=flag("--geometry-memory"),fromFirst=flag("--from-first");
    bool exercise=flag("--exercise-repair");
    if(flag("--delay-retry")&&!flag("--simulate-clock-miss"))return 2;
    if(flag("--simulate-clock-miss")&&(!firstGate||!flag("--probe-window")||flag("--fixed-60")))return 2;
    if(firstSouth)south=true;
    if(firstGate){
        if(play||gate||flag("--parking-play")||flag("--rapid-sky"))return 2;
        gate=true;
    }
    if(flag("--sound")&&(play||startup||flag("--hidden")))return 2;
    bool fixed=flag("--fixed-sky"),rapid=flag("--rapid-sky");
    if((fixed&&rapid)||((fixed||rapid)&&!gate))return 2;
    bool parking=flag("--parking-play")||gate||south||startup||driver;
    bool traceGaps=flag("--trace-gaps");
    struct Route {
        const char* option;
        const char* label;
        vector<mobility::ShopStop> (*build)(const World&);
        float pitch=-9.f;
    };
    constexpr Route routes[]={
        {"--shopfronts","shopfronts",[](const World& w){return mobility::shopRoute(w);}},
        {"--driveways","driveways",[](const World& w){return mobility::shopRoute(w,true);}},
        {"--east-crossing","east crossing",mobility::eastRoute},
        {"--jiseong","jiseong",mobility::jiseongRoute},
        {"--hotel-j","Hotel J passage",mobility::hotelRoute,-14.f},
        {"--fire-apron","fire apron",mobility::fireRoute},
        {"--fire-crossing","fire crossing",mobility::fireCrossingRoute},
        {"--fire-west","fire west",mobility::fireWestRoute},
        {"--fire-rear","fire rear",mobility::fireRearRoute},
        {"--bank-walk","bank walk",mobility::bankWalkRoute},
        {"--bank-turn","bank turn",mobility::bankTurnRoute},
        {"--civic-gate","civic gate",mobility::civicGateRoute},
        {"--west-apron","west apron",mobility::westApronRoute},
        {"--taxi-rank","taxi rank",mobility::taxiRankRoute},
        {"--rank-median","civic median",mobility::rankMedianRoute,-13.f},
        {"--plaza-booth","plaza booth",mobility::plazaBoothRoute,-14.f},
        {"--north-booth","north booth",mobility::northBoothRoute,-6.f},
        {"--north-bay","north bay approach",mobility::northBayRoute,-3.f},
        {"--north-return","north return",mobility::northReturnRoute},
        {"--plaza-guide","plaza guide",mobility::plazaGuideRoute},
        {"--plaza-pair","plaza pair",mobility::plazaPairRoute},
        {"--leaders-bay","leaders bay",mobility::leadersBayRoute},
        {"--city-apron","city apron",mobility::cityApronRoute},
        {"--city-diner","diner close",mobility::dinerRoute,-10.f},
        {"--city-bin","bin close",mobility::binRoute,-21.f},
        {"--city-collection","pickup close",mobility::crateRoute,-21.f},
        {"--south-bays","south bays",mobility::southBaysRoute},
        {"--civic-landing","civic landing",mobility::civicLandingRoute},
        {"--civic-hall","civic forecourt",mobility::civicHallRoute,-4.f},
        {"--west-corner","west corner",mobility::westCornerRoute},
        {"--tower-walk","tower walk",mobility::towerWalkRoute}
    };
    const Route* shopfronts=nullptr;
    for(auto& route:routes)if(flag(route.option)){
        if(shopfronts)return 2;
        shopfronts=&route;
    }
    if(shopfronts&&(parking||play||estates||closeups))return 2;
    if(flag("--probe-window")&&(!probeOptions.monitor||flag("--test-strip")))return 2;
    if((probeOptions.monitor||flag("--test-strip")||flag("--probe-window"))&&
       (!parking||startup||play||flag("--hidden")))return 2;
    if(exercise&&(!fromFirst||!memory||!estates||closeups||play||parking))return 2;
    if((driver&&(gate||south||startup))||(gate&&south)||(startup&&(south||gate)))return 2;
    int minutes=10;
    for(int i=1;i<argc;i++)if(std::string(argv[i]).starts_with("--minutes="))minutes=atoi(argv[i]+10);
    if(minutes<1||minutes>480)return 2;
    if(probeOptions.mapTest&&(!flag("--parking-play")||gate||south||startup||play||driver||
       minutes!=1||(!flag("--hidden")&&!flag("--probe-window"))))return 2;
    if(probeOptions.forceLate&&(!gate||!fixed||minutes!=1||firstGate||flag("--fixed-60")||
        !flag("--probe-window")||play||flag("--parking-play")))return 2;
    if(firstGate)minutes=1;
    const char* test=driver?"driver-play":startup?"startup-play":gate?"gate-play":south?"south-play":parking?"parking-play":"corner-play";
    if((play||parking)&&!logbook.open(test))return 1;
    app.world.build();
    SouthWalk shops;
    if(south&&!shops.prepare(app.world)){
        std::cerr<<"South door or walkway unavailable\n";
        logbook.finish(true);return 1;
    }
    app.gpu.init(wnd,app.world,[](Renderer& r){logbook.device(r);});

    app.gpu.resize(1920,1080);
    app.gpu.minimal=true;
    std::cout<<"Map "<<(app.world.localBuildings?"local":"preview")<<", compact_textures "<<app.gpu.compactTextures
             <<", MSAA "<<app.gpu.samples<<"x, adapter_used_start_MiB "
             <<(app.gpu.startupUsage<0?-1:app.gpu.startupUsage/1048576)<<"\n";
    if(play||parking){
        bool success=startup?startupPlay():parking?
            parkingPlay(wnd,minutes,flag("--hidden"),gate,south?&shops:nullptr,firstSouth||firstGate,driver,flag("--sound"),fixed?0:rapid?2:20,probeOptions):cornerPlay(wnd);
        app.sound.close();logbook.finish(!success);
        if(IsWindow(wnd))DestroyWindow(wnd);
        CoUninitialize();
        return success?0:1;
    }
    // Parking bays, side streets, bikes, crossing, bus, truck and shopfronts.
    constexpr V positions[]={{-20,-16},{-8,-38},{-34,16},{5,18},{62,-42},{-31,-16},{-29,-19},{-15,-58},{8,11}};
    constexpr float heading[]={322,180,328,225,21,335,52,245,76};
    constexpr V lots[]={{-252,0},{-260,-18},{-254,-42},{-281,-62},{-411,-13},{-181,-116},{-207,-120},{129,13},{145,20}};
    constexpr float lotHeading[]={188,178,176,181,162,253,264,42,34};
    vector<mobility::ShopStop> shopsRoute;
    if(shopfronts){
        shopsRoute=shopfronts->build(app.world);
        if(shopsRoute.size()!=9){std::cerr<<"Nine local-map shop approaches required\n";return 2;}
        for(auto stop:shopsRoute)if(!app.world.validSpawn(stop.eye)||!app.world.clear(stop.eye,.30f)){
            std::cerr<<"Invalid shop approach "<<stop.id<<"\n";return 2;
        }
    }
    auto& mesh=app.gpu.geometry;
    UINT before=0;
    const int count=(closeups||estates)?300:600;
    std::cout<<"1920x1080 hidden window, moving with minimap, "
             <<(fromFirst?"from first input, ":"10 warmup frames per stop, ")
             <<count<<" frames measured per stop, "
             <<(shopfronts?shopfronts->label:estates?"estates":closeups?"closeups":"standard")<<"\n";
    std::cout<<"Stop  weather  light  distance_m  fps  p95_ms  p99_ms  max_ms  over_25ms\n";
    // This mode owns no scanout probe. Its marker brackets the DXGI call
    // without inserting a GPU query or a file write in the timed loop.
    static FrameClock::time_point presenting;
    if(traceGaps){
        if(app.gpu.frameTag){std::cerr<<"Present marker already in use\n";return 2;}
        app.gpu.frameTag=[](Renderer&){presenting=FrameClock::now();};
    }
    double total=0;
    vector<double> all;
    for(int k=0;k<9;k++){
        auto& p=app.player;
        p.reset(k);
        if(shopfronts){
            const auto& stop=shopsRoute[k];
            auto ray=stop.target-stop.eye;
            p.p=stop.eye;
            p.yaw=atan2f(ray.x,ray.z);
            p.pitch=shopfronts->pitch*rad;
            std::cout<<"Approach "<<stop.id<<std::endl;
        }
        if(closeups||estates){
            p.p=estates?lots[k]:positions[k];
            p.yaw=(estates?lotHeading[k]:heading[k])*rad;
            p.pitch=-9.f*rad;
        }
        p.weather=(k+1)%3;p.seasonLight=(2+k/3)%3;
        auto draw=[&](FrameMarks* marks=nullptr){
            app.clock+=1.f/60;
            app.gpu.render(app.world,p,float(app.clock),false,false,true,true,nullptr,0,true,marks);
        };
        // First input uses the same one-time load as the game. Include every
        // subsequent change of camera, time and weather in the measured run.
        if(fromFirst){
            if(!k){
                app.prepareView();
                if(exercise){
                    // Queue the same work as a fully displaced mesh. Never
                    // evict anything or override a real recovery in progress.
                    auto state=mesh.inspect(app.gpu.device.Get());
                    if(!mesh.transfer.locations.empty()||state.video!=mesh.pages.size()*2){
                        std::cerr<<"Need a fully resident mesh for simulated displacement\n";
                        return 2;
                    }
                    before=mesh.replaced;
                    mesh.transfer.locations.assign(state.video,DXGI_RESIDENCY_RESIDENT_IN_SHARED_MEMORY);
                    std::cout<<"Simulated displacement only, queued buffers "<<state.video<<std::endl;
                }
            }
        }else for(int i=0;i<10;i++)draw();
        vector<double> gaps;gaps.reserve(count);
        // Keep timings in memory until this stop is complete. Printing
        // inside the loop can itself stall the frame after a long wait.
        struct Phases {
            double update,draw,wait;
            PaceSample timing;
            FrameClock::time_point updated,entry,submitted;
            FrameMarks marks;
        };
        vector<Phases> phases(traceGaps?count:0);
        Pacer cap;
        auto start=Clock::now(),prev=start;
        float dist=0;
        for(int i=0;i<count;i++){
            auto pos=p.p;
            p.yaw+=6.2831853f/count;
            p.move(app.world,1.f/60.f,1,0,i>=180&&i<420);
            if(shopfronts&&!app.world.validSpawn(p.p)){
                std::cerr<<"Invalid walk at "<<shopsRoute[k].id<<" frame "<<i<<"\n";return 1;
            }
            dist+=(p.p-pos).len();
            auto updated=traceGaps?Clock::now():prev;
            draw(traceGaps?&phases[i].marks:nullptr);
            auto submitted=traceGaps?Clock::now():prev;
            auto timing=cap.wait();
            auto now=Clock::now();
            gaps.push_back(std::chrono::duration<double,std::milli>(now-prev).count());
            if(traceGaps){
                auto ms=[](auto d){return std::chrono::duration<double,std::milli>(d).count();};
                auto& f=phases[i];
                f.update=ms(updated-prev);f.draw=ms(submitted-updated);f.wait=ms(now-submitted);
                f.timing=timing;f.updated=updated;f.entry=presenting;f.submitted=submitted;
            }
            prev=now;
        }
        double time=std::chrono::duration<double>(prev-start).count();
        total+=time;
        if(traceGaps){
            auto worst=std::max_element(gaps.begin(),gaps.end())-gaps.begin();
            for(int i=0;i<count;i++){
                auto& f=phases[i];
                auto ms=[](auto d){return std::chrono::duration<double,std::milli>(d).count();};
                static constexpr const char* labels[]={"start","shadows","environment","mirror",
                    "facades","props","ground","plants","actors","sky","scene","post","hud","finish"};
                static_assert(sizeof(labels)/sizeof(*labels)==FrameMarks::Count+1);
                auto last=f.updated;
                int peak=0;
                double longest=0;
                for(int j=0;j<=FrameMarks::Count;++j){
                    auto end=j==FrameMarks::Count?f.entry:f.marks.cpu[j];
                    if(end==FrameClock::time_point{})continue;
                    if(end<last){std::cerr<<"Out of order frame marker\n";return 1;}
                    if(ms(end-last)>longest){longest=ms(end-last);peak=j;}
                    last=end;
                }
                auto returned=f.marks.afterPresent;
                if(returned<f.entry||returned>f.submitted){std::cerr<<"Invalid Present timing\n";return 1;}
                // Report after sampling. A single maximum per stop hides
                // repeated small overruns below the 20 ms hitch threshold.
                bool over17=gaps[i]>17.;
                if(i!=worst&&!over17)continue;
                std::cout<<"Phases stop="<<k+1<<" frame="<<i+1<<" ms="<<gaps[i]
                         <<" update="<<f.update<<" render="<<f.draw<<" wait="<<f.wait
                         <<" late="<<f.timing.late<<" timer="<<f.timing.result
                         <<" submit="<<ms(f.entry-f.updated)<<" present="<<ms(returned-f.entry)
                         <<" tail="<<ms(f.submitted-returned)
                         <<" longest_cpu="<<labels[peak]<<" cpu_ms="<<longest
                         <<" over17="<<int(over17)<<" requested_ms="<<f.timing.requested
                         <<" elapsed_ms="<<f.timing.elapsed<<" spin_ms="<<f.timing.spin
                         <<" timeout_ms="<<f.timing.timeout<<"\n";
            }
        }
        if(fromFirst){
            auto first=min(size_t(120),gaps.size());
            std::cout<<"Input stop="<<k+1<<" first_ms="<<gaps.front()
                     <<" first120_max="<<*std::max_element(gaps.begin(),gaps.begin()+first)
                     <<" first120_over25="<<std::count_if(gaps.begin(),gaps.begin()+first,[](double x){return x>25;})
                     <<std::endl;
        }
        if(memory)geometryMemory(app.gpu,k+1);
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
    bool ok=!exercise||(mesh.transfer.locations.empty()&&mesh.replaced-before==mesh.pages.size()*2);
    if(!ok)std::cerr<<"Simulated repair incomplete. Check video residency and available budget.\n";
    DestroyWindow(wnd);CoUninitialize();
    return ok?0:1;
}
