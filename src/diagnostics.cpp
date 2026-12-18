#include "diagnostics.hpp"
#include <dxgi1_4.h>
#include <psapi.h>
#include <shellapi.h>
#include <intrin.h>
#include <filesystem>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <deque>
#include <sstream>
#include <iomanip>
#include <cstring>

namespace village {
namespace {
namespace fs=std::filesystem;
using Time=FrameClock::time_point;
using std::string;
constexpr uint64_t MiB=1024*1024;
double ms(Time start,Time end){return std::chrono::duration<double,std::milli>(end-start).count();}
std::ostringstream line(){
    std::ostringstream out;
    out<<std::fixed<<std::setprecision(2);
    return out;
}
string utf8(const wchar_t* s){
    char bytes[1024]{};
    WideCharToMultiByte(CP_UTF8,0,s,-1,bytes,sizeof bytes,nullptr,nullptr);
    return bytes;
}
string model(){
    int info[4]={};
    __cpuid(info,0x80000000);
    if(unsigned(info[0])<0x80000004)return "unknown";
    char brand[49]{};
    for(int i=0;i<3;i++){__cpuid(info,0x80000002+i);memcpy(brand+i*16,info,16);}
    return brand;
}
string display(HWND window){
    MONITORINFOEXW mon{};mon.cbSize=sizeof(mon);
    DEVMODEW dm{};dm.dmSize=sizeof(dm);
    if(!GetMonitorInfoW(MonitorFromWindow(window,MONITOR_DEFAULTTONEAREST),&mon)||
       !EnumDisplaySettingsW(mon.szDevice,ENUM_CURRENT_SETTINGS,&dm))return "display=unknown";
    auto out=line();
    out<<"display="<<dm.dmPelsWidth<<"x"<<dm.dmPelsHeight<<"@"<<dm.dmDisplayFrequency<<"Hz dpi="<<GetDpiForWindow(window);
    return out.str();
}
void location(std::ostream& text,const Player& p){
    text<<" x="<<p.p.x<<" z="<<p.p.z<<" yaw="<<std::remainder(p.yaw/rad,360.f)
        <<" pitch="<<p.pitch/rad<<" speed="<<p.speed;
}

// Slow or network-backed install directories must not stall the render loop.
struct Writer {
    fs::path path;
    std::ofstream stream;
    std::thread worker;
    std::mutex guard;
    std::condition_variable cv;
    std::deque<string> pending;
    bool stop=false;
    unsigned skipped=0;
    bool open(){
        SYSTEMTIME t{};GetLocalTime(&t);
        wchar_t name[96]{};
        swprintf_s(name,L"DongtanPlus-%04u%02u%02u-%02u%02u%02u-%03u-%lu.log",
            t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,t.wSecond,t.wMilliseconds,GetCurrentProcessId());
        auto attempt=[&](const fs::path& dir){
            std::error_code ec;
            fs::create_directories(dir,ec);
            if(ec)return false;
            stream.clear();path=dir/name;
            stream.open(path,std::ios::binary);
            return stream.good();
        };
        if(!attempt(fs::current_path()/L"logs")){
            wchar_t base[32768];
            auto n=GetEnvironmentVariableW(L"LOCALAPPDATA",base,DWORD(std::size(base)));
            if(!n||n>=std::size(base)||!attempt(fs::path(base)/L"DongtanPlus"/L"logs"))return false;
        }
        worker=std::thread([this]{
            stream<<"\xef\xbb\xbf";
            size_t written=0;
            for(;;){
                std::unique_lock lock(guard);
                cv.wait(lock,[&]{return stop||!pending.empty();});
                if(pending.empty())break;
                auto record=std::move(pending.front());pending.pop_front();lock.unlock();
                if(written<16*MiB){
                    stream<<record<<"\r\n";
                    written+=record.size()+2;
                    if(written>=16*MiB)stream<<"LIMIT 16 MiB. Restart for a new session.\r\n";
                    stream.flush();
                }
            }
        });
        return true;
    }
    void submit(string s){
        {
            std::lock_guard lock(guard);
            if(pending.size()>=64){++skipped;return;}
            if(skipped){s+=" dropped_records="+std::to_string(skipped);skipped=0;}
            pending.emplace_back(std::move(s));
        }
        cv.notify_one();
    }
    ~Writer(){
        if(!worker.joinable())return;
        {std::lock_guard lock(guard);stop=true;}
        cv.notify_one();
        worker.join();
    }
};

struct Mode {
    int width,height,rw,rh,msaa,weather,light,hud;
    bool economy,ss,full,traffic,audio,paused,map;
    HMONITOR monitor;
    bool operator==(const Mode&)const=default;
    string describe()const{
        static const char* weatherNames[]={"clear","rain","snow"};
        static const char* lightNames[]={"day","dusk","night"};
        static const char* hudNames[]={"off","full","mini"};
        auto out=line();
        out<<(paused?"pause":map?"map":"play")<<" output="<<width<<"x"<<height<<" render="<<rw<<"x"<<rh
           <<" msaa="<<msaa<<" ss_requested="<<ss<<" economy="<<economy<<" fullscreen="<<full
           <<" weather="<<weatherNames[weather]<<" time="<<lightNames[light]<<" mirror="<<(weather==1&&!economy)
           <<" hud="<<hudNames[hud]<<" traffic="<<traffic<<" audio="<<audio;
        return out.str();
    }
};
constexpr int passCount=FrameMarks::Count-1;
using PassTimes=std::array<double,passCount>;
void add(PassTimes& dst,const PassTimes& value){
    for(size_t i=0;i<dst.size();++i)dst[i]+=value[i];
}
void passes(std::ostream& out,const PassTimes& times,size_t count){
    for(size_t i=0;i<times.size();++i){if(i)out<<'/';out<<times[i]/count;}
}
struct Sample {
    double frame=0,events=0,sim=0,audio=0,submit=0,present=0,wait=0;
    PassTimes parts{};
    std::array<double,FrameMarks::PrepareCount> prep{};
    PaceSample pace;
    int faces=0;
    bool shadows=false,upload=false;
    uint64_t id=0;
};
struct Window {
    vector<double> frames,gpu;
    Sample sum,peak;
    PassTimes totalGPU{};
    int over25=0,over50=0,occluded=0,invalid=0,timeout=0,failed=0;
    double maxLate=0,spin=0;
    uint64_t peakGpuId=0;
    double maxGPU=0;
    void push(const Sample& f){
        frames.push_back(f.frame);
        if(f.frame>peak.frame)peak=f;
        sum.frame+=f.frame;sum.events+=f.events;sum.sim+=f.sim;sum.audio+=f.audio;
        sum.submit+=f.submit;sum.present+=f.present;sum.wait+=f.wait;
        add(sum.parts,f.parts);
        timeout+=f.pace.result==WAIT_TIMEOUT;
        failed+=f.pace.result<=-3;
        maxLate=max(maxLate,f.pace.late);
        spin+=f.pace.spin;
        over25+=f.frame>25;over50+=f.frame>50;
    }
};
double percentile(vector<double>& sorted,int p){
    return sorted[(sorted.size()*p+99)/100-1];
}

// These slots are reused only after GetData succeeds. Never Flush or wait for
// queries. A late result belongs to its original window, not the new settings.
struct Query {
    ComPtr<ID3D11Query> period,stamp[FrameMarks::Count];
    uint64_t frame=0,window=0;
    bool skyChange=false;
    PassTimes latest{};
    HRESULT init(ID3D11Device* d){
        D3D11_QUERY_DESC desc{D3D11_QUERY_TIMESTAMP_DISJOINT,0};
        HRESULT hr=d->CreateQuery(&desc,&period);
        if(FAILED(hr))return hr;
        desc.Query=D3D11_QUERY_TIMESTAMP;
        for(auto& q:stamp)if(FAILED(hr=d->CreateQuery(&desc,&q)))return hr;
        return S_OK;
    }
    void attach(FrameMarks& m,uint64_t id,uint64_t serial){
        frame=id;window=serial;
        m.period=period.Get();
        for(size_t i=0;i<std::size(stamp);++i)m.stamp[i]=stamp[i].Get();
    }
    HRESULT read(ID3D11DeviceContext* ctx,Window& stats){
        constexpr auto flags=D3D11_ASYNC_GETDATA_DONOTFLUSH;
        D3D11_QUERY_DATA_TIMESTAMP_DISJOINT range{};
        HRESULT hr=ctx->GetData(period.Get(),&range,sizeof(range),flags);
        if(hr!=S_OK)return hr;
        // The caller routes late samples to their own record.
        if(range.Disjoint||!range.Frequency){stats.invalid++;return S_OK;}
        UINT64 t[FrameMarks::Count]{};
        for(size_t i=0;i<std::size(stamp);++i){
            hr=ctx->GetData(stamp[i].Get(),&t[i],sizeof(UINT64),flags);
            if(hr!=S_OK)return hr;
            if(i&&t[i]<t[i-1]){stats.invalid++;return S_OK;}
        }
        PassTimes part{};
        for(int i=0;i<passCount;++i)part[i]=1000.*(t[i+1]-t[i])/range.Frequency;
        double duration=1000.*(t[passCount]-t[0])/range.Frequency;
        if(duration>stats.maxGPU){stats.maxGPU=duration;stats.peakGpuId=frame;}
        if(skyChange)latest=part;
        stats.gpu.push_back(duration);
        add(stats.totalGPU,part);
        return S_OK;
    }
};
}

struct PerformanceLog::Impl {
    Writer file;
    Renderer* renderer=nullptr;
    Time start=FrameClock::now(),prev{},lastMemory{};
    TickSample current{};
    Query queries[6];
    ComPtr<IDXGIAdapter3> adapter;
    bool timing=false,active=false,known=false;
    Mode mode{};
    Window bucket;
    // Retain three samples either side of the first slow frame in a
    // cluster. No heap allocation or file access on the normal hot path.
    std::array<Sample,7> context{};
    uint64_t trigger=0;
    static void detail(std::ostream& out,const Sample& f){
        auto& p=f.pace;
        out<<" due="<<p.requested<<" slept="<<p.elapsed<<" timeout_ms="<<p.timeout
           <<" wait_rc="<<p.result<<" spin="<<p.spin<<" late="<<p.late<<" setup_ms=";
        for(size_t i=0;i<f.prep.size();i++){if(i)out<<'/';out<<f.prep[i];}
    }
    void flushContext(){
        if(!trigger)return;
        auto out=line();out<<"CONTEXT trigger="<<trigger;
        for(uint64_t i=trigger>3?trigger-3:1;i<=id&&i<=trigger+3;i++){
            auto& f=context[i%context.size()];
            if(f.id!=i)continue;
            out<<"\r\n  NEAR id="<<i<<" ms="<<f.frame<<" events="<<f.events<<" sim="<<f.sim
               <<" audio="<<f.audio<<" submit="<<f.submit<<" present="<<f.present;
            detail(out,f);
        }
        record(out.str());trigger=0;
    }
    struct Run {
        string label;
        vector<double> frames,gpu;
        double duration=0,submit=0,present=0;
    };
    vector<Run> runs;
    uint64_t serial=1,id=0;
    double elapsed=0,maxMs=0,recent=0;
    int markers=0;
    uint64_t over25=0,over50=0;
    void record(const string& s){
        auto out=line();
        out<<'+'<<ms(start,FrameClock::now())/1000<<"s "<<s;
        file.submit(out.str());
    }
    void memory(){
        lastMemory=FrameClock::now();
        auto out=line();
        out<<"MEM MiB";
        MEMORYSTATUSEX ram{sizeof(ram)};
        if(GlobalMemoryStatusEx(&ram))out<<" ram_free="<<ram.ullAvailPhys/MiB<<" ram_total="<<ram.ullTotalPhys/MiB<<" ram_load_pct="<<ram.dwMemoryLoad;
        PROCESS_MEMORY_COUNTERS_EX proc{};
        if(K32GetProcessMemoryInfo(GetCurrentProcess(),(PROCESS_MEMORY_COUNTERS*)&proc,sizeof(proc)))
            out<<" working_set="<<proc.WorkingSetSize/MiB<<" private="<<proc.PrivateUsage/MiB;
        SYSTEM_POWER_STATUS power{};
        if(GetSystemPowerStatus(&power))
            out<<" power="<<(power.ACLineStatus==0?"battery":power.ACLineStatus==1?"AC":"unknown")<<" saver="<<int(power.SystemStatusFlag);
        for(int i=0;i<2;++i){
            DXGI_QUERY_VIDEO_MEMORY_INFO v{};
            out<<(i?" nonlocal_used_budget=":" local_used_budget=");
            if(adapter&&SUCCEEDED(adapter->QueryVideoMemoryInfo(0,DXGI_MEMORY_SEGMENT_GROUP(i),&v))){
                out<<v.CurrentUsage/MiB<<'/'<<v.Budget/MiB;
                if(v.Budget&&v.CurrentUsage>v.Budget)out<<" OVER_BUDGET";
            }else out<<"NA";
        }
        record(out.str());
        if(renderer&&renderer->geometry.checked){
            const auto& mesh=renderer->geometry;
            if(mesh.checks||mesh.retried){
                auto item=line();item<<"MESH "<<mesh.report(mesh.settled);record(item.str());
            }
        }
    }
    void initGPU(Renderer& r){
        renderer=&r;
        auto out=line();
        out<<"DEVICE selected=\""<<utf8(r.adapter.c_str())<<"\" selection="<<(r.preferredUsed?"high_performance":"default_fallback")
           <<" preferred_hr=0x"<<std::hex<<unsigned(r.preferredResult)<<" feature_level=0x"<<unsigned(r.device->GetFeatureLevel())
           <<std::dec<<" compact_textures="<<r.compactTextures<<" low_vram_start="<<r.lowMemoryStart<<" msaa="<<r.samples;
        DXGI_SWAP_CHAIN_DESC sc{};
        if(SUCCEEDED(r.swap->GetDesc(&sc)))out<<" buffers="<<sc.BufferCount;
        if(r.startupUsage>=0)out<<" adapter_used_start_MiB="<<r.startupUsage/MiB;
        else out<<" adapter_used_start_MiB=NA";
        ComPtr<IDXGIDevice> dx;ComPtr<IDXGIAdapter> card;
        if(SUCCEEDED(r.device.As(&dx))&&SUCCEEDED(dx->GetAdapter(&card))){
            card.As(&adapter);
            LARGE_INTEGER driver{};
            if(SUCCEEDED(card->CheckInterfaceSupport(__uuidof(IDXGIDevice),&driver)))
                out<<" driver="<<HIWORD(driver.HighPart)<<'.'<<LOWORD(driver.HighPart)<<'.'<<HIWORD(driver.LowPart)<<'.'<<LOWORD(driver.LowPart);
            else out<<" driver=NA";
            DXGI_ADAPTER_DESC desc{};
            if(SUCCEEDED(card->GetDesc(&desc)))
                out<<" dedicated_MiB="<<desc.DedicatedVideoMemory/MiB<<" shared_MiB="<<desc.SharedSystemMemory/MiB;
        }
        record(out.str());
        memory();
        for(auto& q:queries){
            HRESULT hr=q.init(r.device.Get());
            if(FAILED(hr)){disable(hr);return;}
        }
        timing=true;
        record("GPU asynchronous timestamps enabled, sampled every 5 frames");
    }
    void disable(HRESULT hr){
        timing=false;
        auto out=line();out<<"GPU timing unavailable hr=0x"<<std::hex<<unsigned(hr)<<" (CPU logging continues)";
        record(out.str());
    }
    void collect(bool final){
        if(!timing)return;
        for(auto& q:queries){
            if(!q.frame||(!final&&id<q.frame+3))continue;
            Window late;
            auto& result=q.window==serial?bucket:late;
            size_t before=result.gpu.size();
            auto hr=q.read(renderer->ctx.Get(),result);
            if(q.skyChange&&result.gpu.size()>before){
                auto out=line();
                out<<"GPU_SKY id="<<q.frame<<" ms="<<result.gpu.back()<<" passes=";
                passes(out,q.latest,1);
                record(out.str());
            }
            if(!late.gpu.empty()){
                auto out=line();
                out<<"GPU_LATE id="<<q.frame<<" ms="<<late.maxGPU<<" passes=";
                passes(out,late.totalGPU,1);
                record(out.str());
            }
            if(FAILED(hr)){disable(hr);break;}
            if(hr==S_OK)q.frame=0;
        }
    }
    void report(){
        auto& b=bucket;
        const size_t n=b.frames.size();
        if(!n)return;
        collect(true);
        std::sort(b.frames.begin(),b.frames.end());
        std::sort(b.gpu.begin(),b.gpu.end());
        recent=b.gpu.size()<3?0:percentile(b.gpu,95);
        auto& a=b.sum;
        auto& peak=b.peak;
        if(!runs.empty()){
            auto& run=runs.back();
            run.frames.insert(run.frames.end(),b.frames.begin(),b.frames.end());
            run.gpu.insert(run.gpu.end(),b.gpu.begin(),b.gpu.end());
            run.duration+=a.frame;run.submit+=a.submit;run.present+=a.present;
        }
        auto out=line();
        out<<"FRAME id="<<id-n+1<<'-'<<id<<" n="<<n<<" fps="<<1000.*n/a.frame
           <<" p50="<<percentile(b.frames,50)<<" p95="<<percentile(b.frames,95)
           <<" p99="<<percentile(b.frames,99)<<" max="<<peak.frame<<" over25="<<b.over25<<" over50="<<b.over50
           <<" occluded="<<b.occluded;
        out<<"\r\n  CPU avg_ms events="<<a.events/n<<" sim="<<a.sim/n<<" audio="<<a.audio/n
           <<" submit="<<a.submit/n<<" present="<<a.present/n<<" cap_wait="<<a.wait/n<<" passes=";
        passes(out,a.parts,n);
        out<<"\r\n  GPU n="<<b.gpu.size()<<" invalid="<<b.invalid;
        int pending=0;
        for(auto& q:queries)pending+=q.frame&&q.window==serial;
        out<<" pending="<<pending;
        if(!b.gpu.empty()){
            double sum=0;for(double v:b.gpu)sum+=v;
            out<<" avg_ms="<<sum/b.gpu.size()<<" p95="<<percentile(b.gpu,95)
               <<" max="<<b.maxGPU<<" max_id="<<b.peakGpuId<<" passes=";
            passes(out,b.totalGPU,b.gpu.size());
        }else out<<" avg_ms=NA";
        out<<"\r\n  PACE count_timeout="<<b.timeout<<" errors="<<b.failed<<" max_late="<<b.maxLate
           <<" avg_spin="<<b.spin/n<<" worst_id="<<peak.id;
        detail(out,peak);
        if(peak.frame>25){
            out<<"\r\n  SPIKE worst_id="<<peak.id<<" ms="<<peak.frame<<" events="<<peak.events
               <<" sim="<<peak.sim<<" audio="<<peak.audio<<" submit="<<peak.submit
               <<" present="<<peak.present<<" cap_wait="<<peak.wait<<" shadow_refresh="<<peak.shadows
               <<" cube_faces="<<peak.faces<<" hud_upload="<<peak.upload<<" cpu_passes=";
            passes(out,peak.parts,1);
        }
        if(a.frame>n*18.52&&(n>=3||a.frame>500)){
            out<<"\r\n  SLOW check=";
            if(b.occluded)out<<"occluded ";
            if(!b.gpu.empty()&&percentile(b.gpu,50)>16.67)out<<"GPU ";
            if(a.sim+a.audio+a.submit>n*16.67)out<<"CPU_or_driver ";
            if(a.present>n*5)out<<"Present ";
            if(a.events>n*4)out<<"message_loop ";
            if(a.wait>n*16.67)out<<"timer ";
            out<<"see_breakdown (indicators only)";
        }
        record(out.str());
        if(ms(lastMemory,FrameClock::now())>=3000||a.frame>n*18.52)memory();
        bucket={};++serial;
    }
    void results(){
        for(auto& r:runs){
            size_t n=r.frames.size();
            if(!n)continue;
            std::sort(r.frames.begin(),r.frames.end());
            std::sort(r.gpu.begin(),r.gpu.end());
            auto out=line();out<<"RESULT "<<r.label<<" n="<<n<<" fps="<<1000*n/r.duration
                <<" frame_p95="<<percentile(r.frames,95)<<" frame_max="<<r.frames.back()
                <<" submit_avg="<<r.submit/n<<" present_avg="<<r.present/n
                <<" gpu_samples="<<r.gpu.size()<<" gpu_p95=";
            if(r.gpu.empty())out<<"NA";else out<<percentile(r.gpu,95);
            record(out.str());
        }
    }
    TickSample* begin(PlayMode play,const Player& p){
        auto& r=*renderer;
        Mode next{r.width,r.height,r.renderWidth,r.renderHeight,r.samples,p.weather,p.seasonLight,
            play.show?(r.minimal?2:1):0,r.economy,r.supersample,play.fullscreen,play.traffic,
            play.sound,play.paused,play.map,MonitorFromWindow(r.window,MONITOR_DEFAULTTONEAREST)};
        bool skyChange=known&&(mode.weather!=next.weather||mode.light!=next.light);
        if(!known||!(mode==next)){
            report();
            mode=next;known=true;
            auto out=line();
            out<<"STATE next_id="<<id+1<<" "<<mode.describe()<<' '<<display(r.window);
            location(out,p);
            record(out.str());
        }
        if(mode.paused||mode.map){active=false;return nullptr;}
        current={};
        if(!active){prev=FrameClock::now();active=true;}
        ++id;
        collect(false);
        if(timing&&bucket.frames.size()%5==0)
            for(auto& q:queries)if(!q.frame){q.skyChange=skyChange;q.attach(current.render,id,serial);break;}
        current.update=FrameClock::now();
        return &current;
    }
    void end(const Player& p,PaceSample pace){
        const auto now=FrameClock::now();
        auto& g=current.render;
        Sample f;
        f.id=id;f.frame=ms(prev,now);f.events=ms(prev,current.update);prev=now;
        f.sim=ms(current.update,current.audio);
        f.audio=ms(current.audio,g.cpu[0]);
        f.submit=ms(g.cpu[0],g.cpu[FrameMarks::HUD]);
        f.present=ms(g.cpu[FrameMarks::HUD],g.afterPresent);
        f.wait=ms(g.afterPresent,now);
        for(int j=0;j<passCount;++j)f.parts[j]=ms(g.cpu[j],g.cpu[j+1]);
        f.pace=pace;
        auto t=g.cpu[0];
        for(size_t j=0;j<f.prep.size();j++){
            auto stamp=g.prep[j];
            if(stamp<t)continue;
            f.prep[j]=ms(t,stamp);t=stamp;
        }
        context[id%context.size()]=f;
        if(!trigger&&f.frame>20)trigger=id;
        if(trigger&&id>=trigger+3)flushContext();
        f.shadows=g.shadowRefresh;f.faces=g.cubeFaces;f.upload=g.hudUpload;
        if(g.presented==DXGI_STATUS_OCCLUDED)++bucket.occluded;
        bucket.push(f);
        elapsed+=f.frame;maxMs=max(maxMs,f.frame);
        over25+=f.frame>25;over50+=f.frame>50;
        if(bucket.sum.frame>=1000||bucket.frames.size()>=240){
            auto out=line();out<<"VIEW id="<<id;location(out,p);record(out.str());
            report();
        }
    }
};

PerformanceLog::PerformanceLog()=default;
PerformanceLog::~PerformanceLog()=default;
bool PerformanceLog::open(const char* mode) noexcept{
    try{
        auto state=std::make_unique<Impl>();
        if(!state->file.open())return false;
        auto out=line();
        out<<"DongtanPlus diagnostics v2 | "<<mode<<" | build "<<__DATE__<<" "<<__TIME__
           <<"\r\n  프레임 시간 단위는 ms입니다. 목표는 16.67ms이며 일시정지와 지도 화면은 통계에서 제외합니다."
           <<"\r\n  passes = shadows+setup / environment / rain_mirror / walls / objects / streets / foliage / instances+people / sky / particles / post / HUD"
           <<"\r\n  setup_ms = bindings / pedestrian mesh / upload / tracks / static shadows / dynamic shadows"
           <<"\r\n  PACE worst frame: wait_rc 0 signalled, 258 timeout, -1 skipped, -2 sleep, -3 timer error, -4 wait error"
           <<"\r\n  CPU submit includes driver stalls. GPU timestamps may overlap CPU work. Do not add CPU and GPU."
           <<"\r\n  F9 = MARK, SPIKE = worst frame over 25ms per window. All coordinates are in-game metres."
           <<"\r\n  CPU=\""<<model()<<"\" logical="<<GetActiveProcessorCount(ALL_PROCESSOR_GROUPS)
           <<" remote_session="<<!!GetSystemMetrics(SM_REMOTESESSION);
        state->record(out.str());
        state->memory();
        ComPtr<IDXGIFactory1> factory;
        if(SUCCEEDED(CreateDXGIFactory1(IID_PPV_ARGS(&factory)))){
            for(UINT i=0;i<32;i++){
                ComPtr<IDXGIAdapter1> gpu;
                if(FAILED(factory->EnumAdapters1(i,&gpu)))break;
                DXGI_ADAPTER_DESC1 d{};if(FAILED(gpu->GetDesc1(&d)))continue;
                auto info=line();
                info<<"ADAPTER index="<<i<<" name=\""<<utf8(d.Description)<<"\" dedicated_MiB="<<d.DedicatedVideoMemory/MiB
                    <<" software="<<!!(d.Flags&DXGI_ADAPTER_FLAG_SOFTWARE)<<" vendor=0x"<<std::hex<<d.VendorId<<" device=0x"<<d.DeviceId;
                state->record(info.str());
            }
        }
        log=std::move(state);
        return true;
    }catch(...){return false;}
}
double PerformanceLog::recentGpuMs()const{return log?log->recent:0;}
void PerformanceLog::device(Renderer& r){if(log)log->initGPU(r);}
void PerformanceLog::event(const char* message){if(log)log->record(message);}
void PerformanceLog::bookmark(const Player& p){
    if(!log)return;
    log->report();
    auto out=line();out<<"MARK F9 #"<<++log->markers<<" last_id="<<log->id;
    location(out,p);log->record(out.str());log->memory();
}
void PerformanceLog::beginCase(const char* name){
    if(!log)return;
    log->report();log->known=log->active=false;
    log->runs.push_back({name});
    log->record(name);
}
void PerformanceLog::minimized(){
    if(log&&log->known){
        log->report();log->known=log->active=false;
        log->record("STATE minimized");
    }
}
void PerformanceLog::showFolder(HWND owner){
    if(log)ShellExecuteW(owner,L"open",log->file.path.parent_path().c_str(),nullptr,nullptr,SW_SHOWNORMAL);
    else MessageBoxW(owner,L"성능 로그가 비활성화되었거나 저장할 폴더를 열 수 없습니다.",L"Dongtan Plus",MB_OK);
}
TickSample* PerformanceLog::begin(PlayMode mode,const Player& p){
    return log&&log->renderer?log->begin(mode,p):nullptr;
}
void PerformanceLog::end(const Player& p,PaceSample pace){if(log&&log->active)log->end(p,pace);}
void PerformanceLog::finish(bool failed,HWND reveal){
    if(!log)return;
    log->flushContext();
    if(!failed){log->report();log->results();}
    auto out=line();
    out<<"END status="<<(failed?"error":"ok")<<" frames="<<log->id<<" markers="<<log->markers;
    if(log->elapsed>0)
        out<<" active_s="<<log->elapsed/1000<<" fps="<<1000.*log->id/log->elapsed
           <<" max_ms="<<log->maxMs<<" over25="<<log->over25<<" over50="<<log->over50;
    log->record(out.str());
    const auto folder=log->file.path.parent_path();
    log.reset(); // join the writer before opening a completed report
    if(reveal)ShellExecuteW(reveal,L"open",folder.c_str(),nullptr,nullptr,SW_SHOWNORMAL);
}
}
