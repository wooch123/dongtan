#include "../src/main.cpp"
#include "../src/mobility/crowd.hpp"
#include "../src/buildings.hpp"

using village::buildings::role;
using village::buildings::Role;
static_assert(role(45,2001)==Role::Apartment);
static_assert(role(4,2001)==Role::Mixed);
static_assert(role(8,11101)==Role::Places && role(9,10202)==Role::Places);
static_assert(role(22,10202)==Role::Places && role(40,10202)==Role::Places);
#include <iostream>
#include <queue>
#include <cstring>
using namespace village;
constexpr uint64_t GiB=1ull<<30;
static_assert(Renderer::preferCompact(16*GiB,11*GiB));
static_assert(Renderer::preferCompact(8*GiB,9*GiB));
static_assert(!Renderer::preferCompact(16*GiB,10*GiB));
static_assert(!Renderer::preferCompact(8*GiB,3*GiB));
static_assert(!Renderer::preferCompact(16*GiB,-1));
bool materialCoordinates(){
    auto w=std::make_unique<World>();
    w->select({0,0});
    auto& v=w->active->vert;
    for(int kind:{Grate,Tread})
        w->quad({0,0,0},{1,0,0},{1,0,-.5f},{0,0,-.5f},{0xaaaaaa,kind});
    // Walk marks belong on the entry plate, not on tree pits or louvers.
    bool ok=v[0].uv.x==0&&v[1].uv.x==1&&v[4].uv.x==-.5f&&v[5].uv.x==.5f;
    for(int j=0;j<4;j++)
        ok&=(v[j].p-v[j+4].p).len()==0&&v[j].uv.z==v[j+4].uv.z;
    w->quad({0,0,0},{.1f,0,0},{.1f,2,0},{0,2,0},{0x876543,Wood});
    w->quad({0,0,0},{2,0,0},{2,.1f,0},{0,.1f,0},{0x876543,Wood});
    ok&=v[8].uv.x==v[9].uv.x&&v[11].uv.x-v[8].uv.x==2;
    ok&=v[12].uv.z==v[13].uv.z&&v[13].uv.x-v[12].uv.x==2;
    std::cout<<"Tread, grate and timber UVs "<<ok<<"\n";
    return ok;
}
bool navigation(World& world){

    constexpr int N=2001;
    vector<int> depth(N*N,-1);
    auto coord=[&](int n){return V{float(n%N-1000)*.5f,float(n/N-1000)*.5f};};
    std::queue<int> q;
    int s=1000*N+1000;q.push(s);depth[s]=0;
    int farthest=0, reach=0;
    while(!q.empty()){
        int k=q.front();q.pop();reach++;
        V a=coord(k);
        for(int step:{-1,1,N,-N}){
            int j=k+step;
            if(j<0||j>=N*N||depth[j]!=-1)continue;
            V p=coord(j);
            if(p.len()>500||(a-p).len()>.51f){depth[j]=-2;continue;}
            if(!world.clear(p,.32f)){depth[j]=-2;continue;}
            if(!world.clear((a+p)*.5f,.32f))continue;
            depth[j]=depth[k]+1;q.push(j);
            if(coord(farthest).len()>500||p.len()>coord(farthest).len())farthest=j;
        }
    }
    std::cout<<"Reachable sample points at 0.5 m spacing "<<reach<<"\nMaximum distance "<<coord(farthest).len()<<" m\n";
    bool pass=true;
    for(auto& spot:spots){
        int id=(int(std::round(spot.p.z*2))+1000)*N+int(std::round(spot.p.x*2))+1000;
        bool ok=depth[id]>=0;
        pass&=ok;std::cout<<spot.p.x<<","<<spot.p.z<<"  connected "<<ok<<"   walk via grid "<<depth[id]*.5f<<" m\n";
    }
    return pass&&coord(farthest).len()>499.5f;
}
bool barrierWalk(World& w){
    const auto& portal=*w.crowd->gate.portal;
    bool ok=w.validSpawn({-249.6f,-3.24f});
    int total=0,failures=0;
    for(auto* arm:{&portal.in,&portal.out})for(float sign:{-1.f,1.f})for(int hz:{24,30,60,75,120}){
        V axis=arm->across.left()*sign,mid=arm->base+arm->across*1.7f;
        Player p;
        p.p=mid-axis*1.12f;
        p.yaw=atan2f(axis.x,axis.z);
        w.lastTime=-1;
        w.simulate(0,p.p);
        // Run into a lowered boom from either direction. When traffic
        // is disabled the model stands upright and the lane must open.
        for(int k=0;k<hz;k++)p.move(w,1.f/hz,1,0,true);
        float stopped=dot(mid-p.p,axis);
        bool blocked=stopped>.358f&&stopped<.362f&&!w.validSpawn(mid);
        w.live=false;
        for(int k=0;k<hz/4;k++)p.move(w,1.f/hz,1,0,true);
        w.live=true;
        w.lastTime=-1;
        w.simulate(0,mid);
        if(!blocked||dot(p.p-mid,axis)<.66f||arm->angle<1||!w.validSpawn(mid))failures++;
        total++;
    }
    w.lastTime=-1;
    std::cout<<"Barrier runs "<<total<<", failed "<<failures<<", gate start "<<ok<<"\n";
    return ok&&failures==0;
}
bool traffic(World& w){
    bool ok=true;
    std::cout<<"Groves "<<w.grove.size()<<" cars "<<w.fleet.size()<<"\n";
    for(int i=0;i<w.lanes.size();i++){
        auto& lane=w.lanes[i];float count=0;
        bool prev=false;
        for(float d=0;d<lane.arc.back();d+=.48f){
            V a=lane.point(d);
            if(a.len()>489)continue;
            V dir=(lane.point(d+1.f)-lane.point(d-1.f)).unit();
            bool bad=false;
            for(float x:{-.81f,.81f})if(!w.clear(a+dir.left()*x,.15f)||w.pixel(a+dir.left()*x).asphalt<120)bad=true;
            if(bad){
                count++;
                if(!prev)std::cout<<"route "<<i<<" conflict "<<a.x<<","<<a.z<<" road "<<int(w.pixel(a).asphalt)<<"\n";
            }
            prev=bad;
        }
        ok&=count==0;
        std::cout<<i<<" affected metres "<<count*.48f<<"\n";
    }
    int overlaps=0,stuck=0;V obs={0,0};
    for(int k=0;k<30*360;k++){
        w.simulate(k/30.f,obs);
        for(auto& a:w.fleet)for(auto& b:w.fleet)if(a.id>b.id){
            if((a.center()-b.center()).len()>5.f)continue;
            V ax=a.forward(),bx=b.forward();
            bool hit=true;
            for(auto u:{ax,bx,ax.left(),bx.left()}){
                auto span=[&](V v){return fabsf(dot(v,u))*2.31f+fabsf(cross(v,u))*.92f;};
                if(fabsf(dot(a.center()-b.center(),u))>span(ax)+span(bx))hit=false;
            }
            if(hit){
                if(overlaps++<4)std::cout<<k/30.f<<" hit "<<a.id<<" "<<b.id<<" at "<<a.center().x<<" "<<a.center().z<<"\n";
            }
        }
    }
    for(auto& c:w.fleet)if(c.travel<1000){stuck++;std::cout<<"Stalled "<<c.id<<" "<<c.travel<<"\n";}
    std::cout<<"overlaps "<<overlaps<<"  stalled "<<stuck<<"\n";
    for(V player:vector<V>{{0,4.57f},{-10,9.7f},{-13,32},{-169,-24},{71,-4}}){
        int hits=0;float gap=1e5f;
        for(int j=0;j<3600;j++){
            w.simulate(j/30.f,player);
            if(w.touchesCar(player))hits++;
            for(auto& c:w.fleet)gap=min(gap,(player-c.center()).len());
        }
        ok&=hits==0;
        std::cout<<"Yield "<<player.x<<","<<player.z<<" hits "<<hits<<" gap "<<gap<<"\n";
    }
    w.lastTime=-1;w.nearCars.clear();
    return ok&&!overlaps&&!stuck;
}

static vector<uint8_t> readFrame(Renderer& gpu,ID3D11Texture2D* image=nullptr){
    if(!image)image=gpu.buffer.Get();
    D3D11_TEXTURE2D_DESC desc{};image->GetDesc(&desc);
    desc.Usage=D3D11_USAGE_STAGING;desc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;
    desc.BindFlags=desc.MiscFlags=0;
    ComPtr<ID3D11Texture2D> buffer;
    if(FAILED(gpu.device->CreateTexture2D(&desc,nullptr,&buffer)))throw std::runtime_error("Test texture");
    gpu.ctx->CopyResource(buffer.Get(),image);
    D3D11_MAPPED_SUBRESOURCE src{};
    if(FAILED(gpu.ctx->Map(buffer.Get(),0,D3D11_MAP_READ,0,&src)))throw std::runtime_error("Test readback");
    vector<uint8_t> output(desc.Width*desc.Height*4);
    for(UINT row=0;row<desc.Height;row++)
        memcpy(&output[4*row*desc.Width],(uint8_t*)src.pData+src.RowPitch*row,desc.Width*4);
    gpu.ctx->Unmap(buffer.Get(),0);
    return output;
}
// Change the light while the weather cube is half written. The old cube
// must stay active until six faces from the final sky have been produced.
static bool lighting(){
    auto& gpu=app.gpu;
    if(!gpu.stagedLighting)return true;
    auto p=app.player;
    p.reset(0);p.weather=p.seasonLight=0;
    bool live=app.world.live;
    app.world.live=false;
    gpu.resize(960,540);
    gpu.lastLight=-1;
    auto draw=[&](float t){gpu.render(app.world,p,t,false,false,false,false,nullptr,0,false);};
    draw(18);
    bool ok=gpu.work.cut&&gpu.work.faces==6;
    int initial=gpu.probeIndex;
    p.weather=1;draw(18.01f);
    ok&=gpu.probeFace==0&&!gpu.work.faces;
    for(int i=1;i<=3;i++){
        draw(18.01f+i/60.f);
        ok&=gpu.probeFace==i&&gpu.probeIndex==initial&&gpu.frame.probeMix.x==1;
    }
    p.seasonLight=2;p.weather=0;
    draw(18.09f);
    ok&=gpu.work.localBakes==1&&gpu.work.farBakes==int(!gpu.cacheSun)&&
        gpu.probeIndex==initial&&gpu.probeFace==0&&!gpu.work.faces;
    for(int i=1;i<=6;i++){
        draw(18.09f+i/60.f);
        ok&=gpu.work.faces==1&&gpu.probeFace==i&&
            gpu.probeIndex==(i==6?1-initial:initial)&&gpu.frame.probeMix.x==(i==6?0.f:1.f);
    }
    draw(18.27f);
    ok&=gpu.frame.probeMix.x>0&&gpu.frame.probeMix.x<1;
    draw(18.38f);
    ok&=gpu.frame.probeMix.x==1;
    auto staged=readFrame(gpu);
    gpu.lastLight=-1;draw(18.38f);
    auto sync=readFrame(gpu);
    // Leaves can move slightly during the fade. Reject a stale daylight image.
    size_t different=0;
    for(size_t i=0;i<sync.size();i++)different+=abs(int(sync[i])-int(staged[i]))>4;
    ok&=different<sync.size()/1000;
    draw(18.35f);
    ok&=gpu.work.cut&&gpu.work.faces==6;
    app.world.live=live;app.world.lastTime=-1;
    std::cout<<"Lighting restart, fade and seek "<<ok<<", cache "<<gpu.cacheSun
             <<", changed channels "<<different<<"/"<<sync.size()<<"\n";
    return ok;
}
// Compare every byte of both the CPU canvas and the GPU texture with
// a fresh full repaint. Translucent leftovers in the middle count too.
static bool hudUpdates(int w,int h){
    auto& gpu=app.gpu;auto& p=app.player;
    p={};p.reset(0);gpu.resize(w,h);
    const bool silent=gpu.silent,live=app.world.live;
    app.world.live=false;
    Canvas full(gpu.canvas->w,gpu.canvas->h);
    if(gpu.reuseHelp&&!wcsstr(GetCommandLineW(),L"--phase10"))
        gpu.canvas->prepareLabels(gpu.prepareRoads?&app.world:nullptr);
    int count=0,errors=0,skipped=0;
    const bool useMap=gpu.prepareRoads&&!wcsstr(GetCommandLineW(),L"--redraw-map");
    gpu.prepareMap(app.world);
    if((gpu.canvas->mapWorld==&app.world)!=useMap||gpu.prepareMap(app.world))++errors;
    if(useMap&&gpu.canvas->mapBase.size()!=size_t(full.w)*full.h)++errors;
    float t=20;
    auto draw=[&](bool bands,bool map=false,bool paused=false,bool help=false,bool retained=false,bool same=false){
        gpu.render(app.world,p,t+=.25f,map,paused,help,true,nullptr,0,false);
        ++count;
        full.hud(app.world,p,map,paused,help,gpu.silent);
        auto texture=readFrame(gpu,gpu.dynamic.Get());
        int rows=bands&&!gpu.fullHudUpload?Canvas::topRows+Canvas::bottomRows:full.h;
        if(retained&&gpu.reuseHelp)rows=Canvas::topRows;
        if(same&&gpu.reuseHeader){
            rows=0;
            if(gpu.work.hudPaintUs||gpu.work.hudTransferUs)++errors;
            if(!gpu.work.hudRows)++skipped;
        }
        if(gpu.work.hudRows!=rows||texture.size()!=size_t(full.w)*full.h*4||
           memcmp(texture.data(),full.pixels,texture.size())||
           memcmp(gpu.canvas->pixels,full.pixels,texture.size())){
            std::cout<<"HUD mismatch at step "<<count<<" rows "<<gpu.work.hudRows<<"/"<<rows<<"\n";
            ++errors;
        }
    };
    draw(false);
    gpu.silent=true;p.fps=59.94f;p.speed=1.7f;p.yaw=1.5f;
    draw(true,false,false,true);
    p.fps=58;p.yaw=2.3f;
    draw(true,false,false,true,true);
    gpu.silent=false;p.speed=4;p.p={495,0};p.weather=1;p.seasonLight=1;
    draw(true,false,false,true,true);
    draw(true);
    draw(true,false,false,false,true,true);
    p.p={0,0};p.weather=2;p.seasonLight=2;p.speed=0;
    draw(true,false,false,true);
    draw(false,true);
    // The marker can overlap the legend, map border and attribution.
    // A fresh canvas never uses the prepared background.
    p.p=spots[3].p;p.yaw=1.8f;draw(false,true);
    p.p={0,-499};p.yaw=pi;draw(false,true);
    p.p={492,0};p.yaw=pi/2;draw(false,true,true);
    p.p={0,0};p.yaw=2.3f;draw(false,true);
    gpu.minimal=true;
    gpu.render(app.world,p,t+=.25f,false,false,false,true,nullptr,0,false);
    if(gpu.work.hudRows)++errors;
    gpu.minimal=false;
    draw(false);
    draw(true,false,false,false,true,true);
    draw(false,false,true);
    gpu.render(app.world,p,t+=.25f,false,false,false,false,nullptr,0,false);
    if(gpu.work.hudRows)++errors;
    draw(false,false,false,true);
    draw(true,false,false,true,true,true);
    gpu.render(app.world,p,t+=.25f,false,false,false,false,nullptr,0,false);
    if(gpu.work.hudRows)++errors;
    draw(true);
    draw(true,false,false,false,true,true);
    // Compare all weather and light labels with a fresh full repaint.
    for(int sky=0;sky<9;++sky){
        p.weather=sky%3;p.seasonLight=sky/3;
        p.yaw=sky*.8f;p.fps=sky%2?59.94f:0.f;
        draw(true,false,false,false,true);
    }
    // Subpixel movement and fractional rates still print the same labels.
    p.yaw=0;p.speed=1.7f;p.fps=59.94f;
    draw(true,false,false,false,true);
    p.p={.12f,0};p.yaw=.1f*rad;p.speed=2.1f;p.fps=60.13f;
    draw(true,false,false,false,true,true);
    p.p={.75f,0};draw(true,false,false,false,true);
    p.yaw=.8f*rad;draw(true,false,false,false,true);
    p.fps=58;draw(true,false,false,false,true);
    p.speed=2.11f;draw(true,false,false,false,true);
    gpu.silent=true;draw(true,false,false,false,true);
    // Equal rounded distances on opposite sides of the boundary sign.
    p.p={492.9f,0};draw(true,false,false,false,true);
    p.p={493.1f,0};draw(true,false,false,false,true);
    draw(true,false,false,false,true,true);
    if(skipped!=(gpu.reuseHeader?6:0))++errors;
    gpu.silent=silent;app.world.live=live;app.world.lastTime=-1;
    std::cout<<"HUD pixels "<<w<<"x"<<h<<" compared "<<count<<" errors "<<errors<<"\n";
    return !errors;
}
static bool miniMap(int w,int h){
    auto& gpu=app.gpu;
    gpu.resize(w,h);app.player.reset(0);app.player.weather=0;app.player.seasonLight=0;
    gpu.minimal=true;
    auto capture=[&](bool show){
        gpu.render(app.world,app.player,8.33f,false,false,false,show,nullptr,0,false);
        return readFrame(gpu);
    };
    auto original=capture(false),overlay=capture(true);
    gpu.minimal=false;
    float scale=min(h/1080.f,w/1580.f);
    double sums[5]={},counts[5]={};
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        float px=(x+.5f)/scale-8,py=(h-y-.5f)/scale-9;
        float a=min(px,354-px),b=min(py,216-py);
        int band=a<0||b<0?0:a<12&&b<12?1:min(a,b)<5?2:min(a,b)<26?3:4;
        for(int j=0;j<3;j++){
            size_t k=((size_t)y*w+x)*4+j;
            sums[band]+=abs(int(original[k])-int(overlay[k]));counts[band]++;
        }
    }
    std::cout<<"Minimap "<<w<<"x"<<h<<" mean RGB delta (outside, corners, outer 5, transition, centre) ";
    for(int j=0;j<5;j++){sums[j]/=max(1.,counts[j]);std::cout<<sums[j]<<" ";}
    std::cout<<std::endl;
    return sums[0]<.001&&sums[1]<3&&sums[2]<3&&sums[3]<sums[4]&&sums[4]>9;
}
static bool snow(){
    auto& gpu=app.gpu;auto& p=app.player;
    p.reset(0);p.p={10,19.5f};p.yaw=90*rad;p.weather=2;
    gpu.resize(1920,1080);app.world.live=false;app.world.nearCars.clear();gpu.steps.clear();
    for(int i=0;i<404;i++){
        p.move(app.world,1.f/60,1,0,false);gpu.imprints(app.world,p,i/60.f);
    }
    auto count=std::count_if(gpu.powder.begin(),gpu.powder.end(),[](auto x){return x>60;});
    p.yaw=270*rad;p.pitch=-.52f;
    gpu.render(app.world,p,6.74f,false,false,false,false,L"previews/qa/footsteps.png");
    for(int j=0;j<80;j++)gpu.imprints(app.world,p,6.74f+.5f*j);
    auto left=std::count_if(gpu.powder.begin(),gpu.powder.end(),[](auto x){return x>0;});
    std::cout<<"Snow after walking "<<(p.p.x-10)<<" m, pressed texels "<<count<<", after refill "<<left<<"\n";
    app.world.live=true;app.world.lastTime=-1;gpu.lastSnow=-1;
    return count>130&&left==0;
}
static bool audio(){
    Sound device;Player p;p.reset(0);
    int peak=0;double stereo=0;
    for(int i=0;i<720;i++){
        p.weather=i/240;
        app.world.simulate(i/60.f,p.p);
        int16_t samples[1600];device.mix(app.world,p,true,samples,800);
        for(int k=0;k<1600;k+=2){
            peak=max(peak,max(abs(samples[k]),abs(samples[k+1])));
            stereo+=abs(int(samples[k])-samples[k+1]);
        }
    }
    std::cout<<"Stereo peak "<<peak<<" / 32767, mean channel difference "<<stereo/(800*720)<<"\n";
    return stereo>0&&peak>100&&peak<30000;
}
static void gallery(){
    if(app.gpu.economy)return;
    // Native 4K stills. The interactive mode retains the user's display size.
    app.gpu.resize(3840,2160);
    struct View{V p;float yaw,pitch,t;int hour,weather;const wchar_t* file;};
    const View shots[]={
        {{0,0},348,4.93f,4.21f,2,1,L"previews/qa/rain-4k.png"},
        {{-4,2},12,6,6.5f,0,0,L"previews/qa/day-4k.png"},
        {{-14,16},108,4,4.2f,0,2,L"previews/qa/snow-4k.png"},
        {{-9,7},267,6,18.f,1,0,L"previews/qa/dusk-4k.png"},
        {{1,17},72,3,8.f,2,1,L"previews/qa/store-4k.png"}
    };
    app.gpu.minimal=true;
    for(auto& shot:shots){
        app.player={};app.player.p=shot.p;app.player.yaw=shot.yaw*rad;app.player.pitch=shot.pitch*rad;
        app.player.seasonLight=shot.hour;app.player.weather=shot.weather;app.world.lastTime=-1;
        app.gpu.render(app.world,app.player,shot.t,false,false,false,true,shot.file);
    }
    app.gpu.minimal=false;
}
static bool adaptive(){
    auto& gpu=app.gpu;
    Adaptive test;
    gpu.supersample=false;gpu.quality(false);gpu.resize(1728,972);
    bool ok=gpu.samples==gpu.fullSamples&&gpu.renderWidth==1728;
    auto samples=[&](float fps,int repeats,double gpuMs=0){
        for(int j=0;j<repeats;++j)test.sample(gpu,fps,gpuMs);
    };
    samples(57,5,9.);
    samples(57,3,19.);
    ok&=!gpu.economy;
    samples(57,1,19.);
    ok&=gpu.economy&&gpu.percent==100;
    test.reset();gpu.quality(false);
    samples(31,2,31.);
    ok&=gpu.economy&&gpu.percent==70&&gpu.reducedGeometry();
    test.reset();gpu.quality(false);
    samples(12,1);samples(60,1);
    ok&=!gpu.economy;
    samples(16,2);
    ok&=gpu.economy&&gpu.samples==1&&gpu.renderWidth==1728;
    samples(18,2);
    ok&=gpu.renderWidth==1036&&gpu.renderHeight==583&&gpu.width==1728&&gpu.height==972;
    ok&=gpu.reducedGeometry();
    app.player.reset(0);app.player.weather=1;
    gpu.render(app.world,app.player,14,false,false,true,true,L"previews/qa/scaled.png");
    auto reduced=gpu.work.instanceTriangles;
    samples(42,3);
    ok&=gpu.percent==50&&gpu.renderWidth==864;
    samples(60,40,13.);
    ok&=gpu.percent==50;
    samples(60,50,7.);
    ok&=gpu.percent==100&&gpu.renderHeight==972&&!gpu.reducedGeometry();
    gpu.render(app.world,app.player,14,false,false,false,false,nullptr,0,false);
    std::cout<<"Adaptive instance triangles "<<gpu.work.instanceTriangles<<" -> "<<reduced<<"\n";
    ok&=reduced<=gpu.work.instanceTriangles;
    app.action(VK_F7);
    ok&=!gpu.economy&&gpu.samples==gpu.fullSamples;
    app.action(VK_F8);ok&=gpu.renderWidth==3456;
    samples(25,2);ok&=!gpu.supersample&&!gpu.economy&&gpu.renderWidth==1728;
    gpu.quality(gpu.lowMemoryStart);
    gpu.resize(880,512);
    std::cout<<"Adaptive MSAA, 3D scale, recovery and F7/F8 "<<ok<<"\n";
    return ok;
}
static bool logging(){
    namespace fs=std::filesystem;
    const auto original=fs::current_path();
    fs::current_path(original/"previews"/"qa");
    bool opened=logbook.open("qa");
    fs::current_path(original);
    if(!opened)return false;
    logbook.device(app.gpu);
    app.player={};app.player.reset(0);
    app.action('1');
    auto frame=[](){
        app.tick(1.f/60);
        logbook.end(app.player);
    };
    frame();
    // Intentional main-thread delay, in the QA program only.
    Sleep(65);frame();
    app.action(VK_F9);
    app.action('M');frame();frame();
    app.action(VK_ESCAPE);app.action(VK_ESCAPE);
    frame();frame();
    app.action(VK_RETURN);
    app.action('G');app.action('H');
    for(int i=0;i<16;++i)frame();
    logbook.finish();
    const auto suffix="-"+std::to_string(GetCurrentProcessId())+".log";
    for(auto& file:fs::directory_iterator("previews/qa/logs")){
        if(!file.path().filename().string().ends_with(suffix))continue;
        std::ifstream in(file.path(),std::ios::binary);
        std::string data{std::istreambuf_iterator<char>(in),std::istreambuf_iterator<char>()};
        for(auto token:{"DEVICE selected=", "FRAME id=1-2", "SPIKE worst_id=", "MARK F9 #1 last_id=2",
                        "CONTEXT trigger=", "NEAR id=2", "PACE count_timeout=", "setup_ms=",
                        "next_id=3 map", "next_id=3 pause", "weather=rain", "hud=mini",
                        "CPU avg_ms", "GPU n=", "END status=ok frames=18 markers=1"}){
            if(data.find(token)==std::string::npos){std::cout<<"Log missing "<<token<<"\n";return false;}
        }
        return true;
    }
    return false;
}
// Inject locations into a private copy of the page references, never force
// a real driver eviction. Copy, query, replacement and readback use the GPU.
static bool geometryRecovery(){
    auto& gpu=app.gpu;
    auto device=gpu.device.Get();
    auto ctx=gpu.ctx.Get();
    auto& scene=gpu.geometry;
    std::cout<<"Scene index round trip "<<scene.audit<<" "<<scene.report(scene.inspect(device))<<"\n";
    if(!scene.audit||scene.pages.empty()||scene.sourceBytes<=scene.vertexBytes+scene.indexBytes)return false;
    SceneMesh test;
    test.pages={scene.pages.front(),scene.pages.back()};
    auto same=[&](ID3D11Buffer* a,ID3D11Buffer* b){
        D3D11_BUFFER_DESC desc{},other{};
        a->GetDesc(&desc);b->GetDesc(&other);
        if(desc.ByteWidth!=other.ByteWidth||desc.BindFlags!=other.BindFlags)return false;
        desc.Usage=D3D11_USAGE_STAGING;desc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;desc.BindFlags=0;
        ComPtr<ID3D11Buffer> stage;
        if(FAILED(device->CreateBuffer(&desc,nullptr,&stage)))return false;
        vector<unsigned char> expected(desc.ByteWidth);
        bool equal=true;
        for(auto* source:{a,b}){
            ctx->CopyResource(stage.Get(),source);
            D3D11_MAPPED_SUBRESOURCE map{};
            if(FAILED(ctx->Map(stage.Get(),0,D3D11_MAP_READ,0,&map)))return false;
            if(source==a)memcpy(expected.data(),map.pData,desc.ByteWidth);
            else equal=memcmp(expected.data(),map.pData,desc.ByteWidth)==0;
            ctx->Unmap(stage.Get(),0);
        }
        return equal;
    };
    test.transfer.locations.resize(4);
    test.advance(device,ctx);
    if(test.retried||!test.transfer.locations.empty())return false;
    test.transfer.locations={DXGI_RESIDENCY_RESIDENT_IN_SHARED_MEMORY,DXGI_RESIDENCY_FULLY_RESIDENT,
                             DXGI_RESIDENCY_FULLY_RESIDENT,DXGI_RESIDENCY_EVICTED_TO_DISK};
    auto deadline=Clock::now()+std::chrono::seconds(3);
    while(!test.transfer.locations.empty()&&Clock::now()<deadline){
        test.advance(device,ctx);
        ctx->Flush();Sleep(1);
    }
    const auto& v=test.pages.front();
    const auto& i=test.pages.back();
    bool ok=test.transfer.locations.empty()&&
        v.indices.Get()==scene.pages.front().indices.Get()&&i.vertices.Get()==scene.pages.back().vertices.Get()&&
        same(scene.pages.front().vertices.Get(),v.vertices.Get())&&same(scene.pages.back().indices.Get(),i.indices.Get());
    unsigned swaps=(scene.pages.front().vertices.Get()!=v.vertices.Get())+
                   (scene.pages.back().indices.Get()!=i.indices.Get());
    ok&=swaps==test.replaced&&test.retried<=2;
    std::cout<<"Simulated shared/evicted, attempts "<<test.retried<<" replaced "<<test.replaced
             <<" byte comparison "<<ok<<"\n";
    return ok;
}

int main(int argc,char** argv){
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
    WNDCLASS wc{};wc.lpfnWndProc=DefWindowProcW;wc.hInstance=GetModuleHandleW(nullptr);wc.lpszClassName=L"DongtanRenderCheck";RegisterClass(&wc);
    auto wnd=CreateWindow(wc.lpszClassName,L"Dongtan checks",WS_OVERLAPPEDWINDOW,20,20,1230,768,nullptr,nullptr,wc.hInstance,nullptr);
    if(!wnd)return 1;
    app.window=wnd;
    app.gpu.geometry.audit=true;
    app.world.build();app.gpu.init(wnd,app.world);
    app.action('1');
    std::filesystem::create_directories("previews/qa");
    int buildings=0,apartments=0,mixed=0;
    for(const auto& f:app.world.data)if(f.type=='B'){
        ++buildings;
        apartments+=role(f)==Role::Apartment;
        mixed+=role(f)==Role::Mixed;
    }
    std::cout<<"Building routing: apartments "<<apartments<<", mixed "<<mixed
             <<", other "<<buildings-apartments-mixed<<"\n";
    std::cout<<"Map "<<(app.world.localBuildings?"local":"preview")<<" buildings "<<buildings
             <<" compact textures "<<app.gpu.compactTextures<<"\n";
    bool good=navigation(app.world);
    good&=materialCoordinates();
    good&=buildings>0&&!app.world.lanes.empty()&&!app.world.fleet.empty();
    for(auto& spot:spots)good&=app.world.validSpawn(spot.p);
    good&=barrierWalk(app.world);
    good&=traffic(app.world);
    good&=audio();
    good&=snow();
    good&=lighting();
    good&=geometryRecovery();
    good&=miniMap(880,512);good&=miniMap(1280,720);good&=miniMap(1920,1080);
    good&=hudUpdates(800,600);good&=hudUpdates(1280,720);good&=hudUpdates(1728,972);
    good&=hudUpdates(1920,1080);good&=hudUpdates(2560,1080);
    if(argc>1&&std::string(argv[1])=="--gallery")gallery();
    app.gpu.resize(1230,768);
    app.player={};app.player.reset(0);app.world.lastTime=-1;
    for(int j=0;j<9;j++){
        app.action('1'+j);
        for(int hour=0;hour<3;hour++){
            for(int sky=0;sky<3;sky++){
                good &= app.player.weather==sky&&app.player.seasonLight==hour;
                app.clock+=.05f;
                app.gpu.render(app.world,app.player,float(app.clock),false,false,true,true,nullptr,0,false);
                app.action('G');
            }
            app.action('T');
        }
    }
    std::cout<<"9 x 3 x 3 combinations with keyboard actions "<<good<<"\n";
    app.action('H');good&=app.gpu.minimal&&app.show;
    app.action('H');good&=!app.gpu.minimal&&!app.show;
    app.action('H');good&=app.show&&!app.gpu.minimal;
    app.action('L');good&=!app.world.live;app.action('L');good&=app.world.live;
    std::cout<<"3 HUD modes and traffic on/off "<<good<<"\n";
    app.action('R');app.action('G');app.action('T');app.action('T');
    app.gpu.resize(1280,720);
    app.action(VK_F7);
    app.gpu.render(app.world,app.player,12,false,false,false,false,L"previews/qa/low.png");
    std::cout<<"economy "<<app.gpu.economy<<"\n";
    app.action(VK_F7);app.action(VK_F8);
    app.gpu.render(app.world,app.player,12.1f,false,false,false,false,L"previews/qa/ultra.png");
    std::cout<<"supersample scale "<<app.gpu.scale<<"\n";
    good&=app.gpu.scale==2;
    app.gpu.resize(2060,1080);
    good&=app.gpu.scale==1;
    app.gpu.render(app.world,app.player,12.2f,false,false,true,true,nullptr,0,false);
    app.action(VK_F8);app.action('M');good&=app.map;
    app.gpu.resize(880,512);
    app.gpu.render(app.world,app.player,12.3f,app.map,false,true,true,L"previews/qa/map.png");
    app.action(VK_ESCAPE);good&=!app.map;
    app.action(VK_ESCAPE);good&=app.paused;
    app.gpu.render(app.world,app.player,12.3f,false,app.paused,true,true,L"previews/qa/pause.png");
    good&=adaptive();
    bool logged=logging();
    std::cout<<"Performance log, spike, F9 and pause/map exclusion "<<logged<<"\n";
    good&=logged;
    app.pause(true);
    app.action('Q');good&=app.quit;
    std::cout<<"resize, mode switches, pause and exit "<<good<<"\n";
    DestroyWindow(wnd);CoUninitialize();
    std::cout<<(good?"PASS":"FAIL")<<std::endl;
    return !good;
}
