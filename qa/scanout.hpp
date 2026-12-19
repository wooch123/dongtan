#pragma once
#include <dxgi1_3.h>
#include <atomic>
#include <thread>
#include <fstream>

namespace village {
// QA only. No pixel buffer is saved. The observer reads the game's 48x1
// tag only, on the same output and while that strip belongs to the test.
struct OutputProbe {
    static constexpr int N=48;
    inline static int X=0,Y=0;
    static constexpr UINT magic=0xd3a6;
    struct Sample {UINT id,accumulated;LONGLONG time;};
    vector<Sample> samples;
    vector<LONGLONG> input;
    void beginInput(){
        LARGE_INTEGER q{};QueryPerformanceCounter(&q);input.push_back(q.QuadPart);
    }
    std::thread observer;
    std::atomic_bool stop{false};
    inline static UINT issued=0;
    inline static vector<LONGLONG> submit;
    struct Paint {LONGLONG tagStart; int64_t drawUs,transferUs; int rows;};
    inline static vector<Paint> painting;
    HRESULT error=S_OK;
    UINT obscured=0,invalid=0,updates=0,repeats=0;
    Renderer* owner=nullptr;
    HWND window{};
    LARGE_INTEGER shown{};
    POINT at{};
    DXGI_OUTPUT_DESC screen{};
    ComPtr<ID3D11Device> dev;
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<ID3D11Texture2D> tag;
    ComPtr<IDXGIOutputDuplication> output;
    static void encode(UINT id,UINT* pixel){
        uint64_t code=(uint64_t(magic)<<32)|id;
        for(int i=0;i<N;i++)pixel[i]=(code>>i)&1?0xffeeeeee:0xff111111;
    }
    static void stamp(Renderer& r){
        LARGE_INTEGER begin{};QueryPerformanceCounter(&begin);
        UINT pixel[N];encode(++issued,pixel);
        D3D11_BOX box={UINT(X),UINT(Y),0,UINT(X+N),UINT(Y+1),1};
        r.ctx->UpdateSubresource(r.buffer.Get(),0,&box,pixel,sizeof pixel,0);
        LARGE_INTEGER q{};QueryPerformanceCounter(&q);
        submit.push_back(q.QuadPart);
        painting.push_back({begin.QuadPart,r.work.hudPaintUs,r.work.hudTransferUs,r.work.hudRows});
    }
    static bool decode(const UINT* pixel,UINT& id){
        uint64_t code=0;
        for(int i=0;i<N;i++)if((pixel[i]&255)>128)code|=1ull<<i;
        id=UINT(code);
        return (code>>32)==magic&&id;
    }
    bool ownsTag()const{
        POINT p{X,Y};
        if(!ClientToScreen(window,&p)||p.x!=at.x||p.y!=at.y||!IsWindowVisible(window)||IsIconic(window))return false;
        if(WindowFromPoint(p)!=window)return false;
        p.x+=N-1;
        return WindowFromPoint(p)==window;
    }
    static bool check(){
        UINT pixels[N],id;
        encode(0xf0a90223,pixels);
        if(!decode(pixels,id)||id!=0xf0a90223)return false;
        pixels[N-1]^=0x00ffffff;
        if(decode(pixels,id))return false;
        encode(0,pixels);
        return !decode(pixels,id);
    }
    // Creating a second device and starting duplication just before the
    // first input can disturb composition. Allocate during loading, but
    // don't read any pixels until our window owns the entire tag.
    HRESULT prepare(Renderer& r){
        ComPtr<IDXGIOutput> monitor;
        ComPtr<IDXGIOutput1> source;
        ComPtr<IDXGIAdapter> card;
        HRESULT hr=r.swap->GetContainingOutput(&monitor);
        if(FAILED(hr)||FAILED(hr=monitor->GetDesc(&screen))||FAILED(hr=monitor.As(&source))||
           FAILED(hr=monitor->GetParent(IID_PPV_ARGS(&card))))return hr;
        if(screen.Rotation!=DXGI_MODE_ROTATION_IDENTITY)return DXGI_ERROR_UNSUPPORTED;
        if(FAILED(hr=D3D11CreateDevice(card.Get(),D3D_DRIVER_TYPE_UNKNOWN,nullptr,0,nullptr,0,D3D11_SDK_VERSION,
                  &dev,nullptr,&ctx)))return hr;
        if(FAILED(hr=source->DuplicateOutput(dev.Get(),&output)))return hr;
        D3D11_TEXTURE2D_DESC d{};d.Width=N;d.Height=d.MipLevels=d.ArraySize=d.SampleDesc.Count=1;
        d.Format=DXGI_FORMAT_B8G8R8A8_UNORM;d.CPUAccessFlags=D3D11_CPU_ACCESS_READ;d.Usage=D3D11_USAGE_STAGING;
        return dev->CreateTexture2D(&d,nullptr,&tag);
    }
    HRESULT open(Renderer& r,int minutes){
        window=r.window;
        for(int row=0;row<5;row++){
            for(int col=0;col<6;col++){
                X=r.width-82-col*(r.width-120)/5;
                Y=24+row*(r.height-52)/4;
                at={X,Y};
                if(ClientToScreen(window,&at)&&ownsTag())break;
            }
            if(ownsTag())break;
        }
        at={X,Y};
        if(X<0||Y<0||X+N>r.width||Y>=r.height||!ClientToScreen(window,&at)||!ownsTag())return DXGI_ERROR_NOT_CURRENTLY_AVAILABLE;
        if(!output){
            auto hr=prepare(r);
            if(FAILED(hr))return hr;
        }
        if(!shown.QuadPart||MonitorFromWindow(window,MONITOR_DEFAULTTONULL)!=screen.Monitor||
           !PtInRect(&screen.DesktopCoordinates,at)||at.x+N>screen.DesktopCoordinates.right)
            return DXGI_ERROR_NOT_CURRENTLY_AVAILABLE;
        samples.reserve(size_t(minutes)*3650);input.reserve(size_t(minutes)*3650);
        submit.clear();submit.reserve(size_t(minutes)*3650);
        painting.clear();painting.reserve(size_t(minutes)*3650);
        observer=std::thread([this]{observe();});
        issued=0;owner=&r;r.frameTag=stamp;
        return S_OK;
    }
    void observe(){
        const UINT x=at.x-screen.DesktopCoordinates.left,y=at.y-screen.DesktopCoordinates.top;
        D3D11_BOX box{x,y,0,x+N,y+1,1};
        while(!stop){
            DXGI_OUTDUPL_FRAME_INFO info{};
            ComPtr<IDXGIResource> frame;
            HRESULT hr=output->AcquireNextFrame(12,&info,&frame);
            if(hr==DXGI_ERROR_WAIT_TIMEOUT)continue;
            if(FAILED(hr)){error=hr;break;}
            // A queued desktop update may predate this visible window.
            if(info.LastPresentTime.QuadPart>shown.QuadPart){
                ++updates;
                ComPtr<ID3D11Texture2D> image;
                if(!ownsTag())++obscured;
                else if(SUCCEEDED(hr=frame.As(&image))){
                    ctx->CopySubresourceRegion(tag.Get(),0,0,0,0,image.Get(),0,&box);
                    D3D11_MAPPED_SUBRESOURCE mapped{};
                    if(SUCCEEDED(hr=ctx->Map(tag.Get(),0,D3D11_MAP_READ,0,&mapped))){
                        UINT id=0;
                        bool valid=decode(static_cast<const UINT*>(mapped.pData),id);
                        ctx->Unmap(tag.Get(),0);
                        if(!valid)++invalid;
                        else if(!samples.empty()&&id==samples.back().id)++repeats;
                        else samples.push_back({id,info.AccumulatedFrames,info.LastPresentTime.QuadPart});
                    }
                }
            }
            auto release=output->ReleaseFrame();
            if(FAILED(hr)||FAILED(release)){error=FAILED(hr)?hr:release;break;}
        }
    }
    void join(){stop=true;if(observer.joinable())observer.join();}
    ~OutputProbe(){if(owner)owner->frameTag=nullptr;join();}
    bool report(bool startup,const vector<UINT>& refresh){
        owner->frameTag=nullptr;
        Sleep(48);join();
        LARGE_INTEGER hz{};QueryPerformanceFrequency(&hz);
        auto path="logs/display-"+std::to_string(GetCurrentProcessId())+".csv";
        std::ofstream trace(path);
        std::cout<<"Output file "<<path<<"\n";
        if(painting.size()!=issued||input.size()!=issued||submit.size()!=issued||refresh.size()!=issued)return false;
        if(!input.empty())std::cout<<"Output show to input "<<1000.*(input.front()-shown.QuadPart)/hz.QuadPart<<" ms\n";
        auto hudPath="logs/hud-"+std::to_string(GetCurrentProcessId())+".csv";
        std::ofstream hud(hudPath);
        hud<<"id,rows,paint_us,transfer_us,tag_start_qpc,submit_qpc,input_qpc,frequency\n";
        for(size_t i=0;i<painting.size();++i){
            const auto& p=painting[i];
            hud<<i+1<<','<<p.rows<<','<<p.drawUs<<','<<p.transferUs<<','<<p.tagStart
               <<','<<submit[i]<<','<<input[i]<<','<<hz.QuadPart<<'\n';
        }
        hud.flush();
        if(!hud.good())return false;
        std::cout<<"HUD file "<<hudPath<<"\n";
        trace<<"id,qpc,frequency,accumulated,submit_qpc,input_qpc\n";
        vector<double> intervals,individual,latency,fromInput;
        UINT lost=0,coalesced=0,backwards=0;
        size_t paired=0,outliers=0,unmatched=0;
        Sample last{};
        for(auto& sample:samples){
            LONGLONG sent=sample.id&&sample.id<=submit.size()?submit[sample.id-1]:0;
            auto began=sample.id&&sample.id<=input.size()?input[sample.id-1]:0;
            trace<<sample.id<<','<<sample.time<<','<<hz.QuadPart<<','<<sample.accumulated
                 <<','<<sent<<','<<began<<'\n';
            if(began&&began<=sent&&sent<sample.time){
                latency.push_back(1000.*(sample.time-sent)/hz.QuadPart);
                fromInput.push_back(1000.*(sample.time-began)/hz.QuadPart);
            }
            if(sample.accumulated>1)++coalesced;
            if(last.id){
                if(sample.id<=last.id||sample.time<=last.time)++backwards;
                else if(sample.id==last.id+1){
                    double elapsed=1000.*(sample.time-last.time)/hz.QuadPart;
                    intervals.push_back(elapsed);
                    UINT count=sample.id&&sample.id<=refresh.size()?refresh[sample.id-1]:0;
                    if(count)++paired;
                    if(elapsed<12.5||elapsed>=20.8){
                        if(!count)++unmatched;
                        if(++outliers<=64)
                            std::cout<<"Output pair end="<<sample.id<<" ms="<<elapsed<<" refreshes="<<count<<"\n";
                    }
                    if(sample.accumulated==1&&last.accumulated==1)individual.push_back(elapsed);
                }
                else lost+=sample.id-last.id-1;
            }
            last=sample;
        }
        std::cout<<"Output tags "<<samples.size()<<" issued "<<issued<<" missing between "<<lost<<" updates "<<updates
                 <<" same "<<repeats<<" obscured "<<obscured<<" invalid "<<invalid<<" coalesced "<<coalesced
                 <<" backwards "<<backwards<<" error "<<std::hex<<error<<std::dec<<"\n";
        trace.flush();
        if(samples.size()>=2&&samples[0].id==1&&samples[1].id==2)
            std::cout<<"Output first pair "<<1000.*(samples[1].time-samples[0].time)/hz.QuadPart<<" ms\n";
        else std::cout<<"Output first pair unavailable\n";
        if(startup&&(issued!=120||samples.size()!=issued||samples.front().id!=1||lost)){
            std::cerr<<"Incomplete startup output. All 120 markers are required.\n";
            return false;
        }
        if(intervals.empty()||latency.empty())return false;
        auto delay=[](const char* label,vector<double>& times){
            std::sort(times.begin(),times.end());
            auto n=times.size();
            std::cout<<label<<" to desktop "<<n<<" median "<<times[n/2]<<" p95 "<<times[(n*95-1)/100]
                     <<" p99 "<<times[(n*99-1)/100]<<" max "<<times.back()<<"\n";
        };
        delay("Submit",latency);
        delay("Input",fromInput);
        std::sort(intervals.begin(),intervals.end());
        auto below=[&](double ms){return std::lower_bound(intervals.begin(),intervals.end(),ms)-intervals.begin();};
        auto n=intervals.size();
        std::cout<<"Output paired "<<paired<<" intervals "<<n<<" outliers "<<outliers<<" unmatched "<<unmatched<<"\n";
        std::cout<<"Output consecutive "<<n<<" median "<<intervals[n/2]<<" p99 "<<intervals[(n*99-1)/100]
                 <<" max "<<intervals.back()<<" short "<<below(12.5)<<" normal "<<below(20.8)-below(12.5)
                 <<" long "<<n-below(20.8)<<" over25 "<<intervals.end()-std::upper_bound(intervals.begin(),intervals.end(),25.)<<"\n";
        if(!individual.empty()){
            std::sort(individual.begin(),individual.end());
            std::cout<<"Output uncoalesced "<<individual.size()<<" p99 "<<individual[(individual.size()*99-1)/100]
                     <<" over25 "<<individual.end()-std::upper_bound(individual.begin(),individual.end(),25.)<<"\n";
        }
        return trace.good()&&SUCCEEDED(error)&&!backwards&&latency.size()==samples.size()&&
               intervals.size()*10>=size_t(issued)*9;
    }
};
}
