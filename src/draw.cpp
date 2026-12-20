#include "draw.hpp"
#include "mobility/crowd.hpp"
#include <wincodec.h>
#include <dxgi1_6.h>
#include <pdh.h>
#include <pdhmsg.h>
#pragma comment(lib,"pdh.lib")
#include <unordered_map>

namespace village {
static void check(HRESULT r){
    if(FAILED(r)){
        char t[80];sprintf_s(t,"Graphics operation failed (0x%08X)",(unsigned)r);
        throw std::runtime_error(t);
    }
}
static ComPtr<ID3DBlob> compileShader(const char* entry,const char* target){
    ComPtr<ID3DBlob> code,error;
    HRESULT r=D3DCompileFromFile(L"assets/scene.hlsl",nullptr,nullptr,entry,target,D3DCOMPILE_OPTIMIZATION_LEVEL3,0,&code,&error);
    if(FAILED(r)&&error)throw std::runtime_error((char*)error->GetBufferPointer());
    check(r);return code;
}
static std::string shaderSource(){
    std::ifstream in("assets/scene.hlsl",std::ios::binary);
    if(!in)throw std::runtime_error("Missing scene.hlsl");
    return {std::istreambuf_iterator<char>(in),std::istreambuf_iterator<char>()};
}
void packShaders(){
    // Store the original source alongside the bytecode. If the source is
    // edited, live development transparently falls back to D3DCompile.
    std::ofstream out("assets/pipeline.bin",std::ios::binary);
    auto source=shaderSource();out.write(source.data(),source.size());
    auto append=[&](const char* target,std::initializer_list<const char*> list){
        for(auto entry:list){
            auto code=compileShader(entry,target);
            uint32_t bytes=UINT(code->GetBufferSize());
            out.write(entry,strlen(entry)+1);
            out.write((char*)&bytes,4);out.write((char*)code->GetBufferPointer(),bytes);
        }
    };
    append("vs_5_0",{"VS","ShadowVS","ScreenVS","FallVS","InstanceVS","InstanceDepth"});
    append("ps_5_0",{"WallPS","ObjectPS","StreetPS","StreetLitePS","PlantPS","SkyPS","FallPS","HudPS","Finish","Bright","DepthMask","Occlude","OccludeSingle"});
    append("cs_5_0",{"HorizonCS"});
    out.flush();
    if(!out)throw std::runtime_error("Cannot write shader cache");
}
static ComPtr<ID3DBlob> shader(const char* entry,const char* target){
    static const auto cached=[](){
        std::map<std::string,ComPtr<ID3DBlob>> code;
        auto source=shaderSource();
        std::ifstream in("assets/pipeline.bin",std::ios::binary);
        std::string copy(source.size(),'\0');
        if(!in.read(copy.data(),copy.size())||source!=copy)return code;
        char name[64]{};
        while(in.getline(name,64,'\0')){
            uint32_t bytes=0;
            if(!in.read((char*)&bytes,4)||!bytes||bytes>4194304)break;
            ComPtr<ID3DBlob> blob;check(D3DCreateBlob(bytes,&blob));
            if(!in.read((char*)blob->GetBufferPointer(),bytes))break;
            code[name]=blob;
        }
        return code;
    }();
    auto found=cached.find(entry);
    return found!=cached.end()?found->second:compileShader(entry,target);
}
void Renderer::depth(Depth& d,int w,int h,bool readable){
    D3D11_TEXTURE2D_DESC t{};
    t.Width=w;t.Height=h;t.MipLevels=t.ArraySize=1;
    t.SampleDesc.Count=readable?1:samples;
    t.Format=DXGI_FORMAT_R32_TYPELESS;t.BindFlags=D3D11_BIND_DEPTH_STENCIL|D3D11_BIND_SHADER_RESOURCE;
    ComPtr<ID3D11Texture2D> img;check(device->CreateTexture2D(&t,nullptr,&img));
    D3D11_DEPTH_STENCIL_VIEW_DESC v{};v.Format=DXGI_FORMAT_D32_FLOAT;
    v.ViewDimension=t.SampleDesc.Count==1?D3D11_DSV_DIMENSION_TEXTURE2D:D3D11_DSV_DIMENSION_TEXTURE2DMS;
    check(device->CreateDepthStencilView(img.Get(),&v,&d.dsv));
    {
        D3D11_SHADER_RESOURCE_VIEW_DESC s{};s.Format=DXGI_FORMAT_R32_FLOAT;
        s.ViewDimension=t.SampleDesc.Count==1?D3D11_SRV_DIMENSION_TEXTURE2D:D3D11_SRV_DIMENSION_TEXTURE2DMS;s.Texture2D.MipLevels=1;
        check(device->CreateShaderResourceView(img.Get(),&s,&d.srv));
    }
}
void Renderer::texture(ComPtr<ID3D11ShaderResourceView>& out,int w,int h,DXGI_FORMAT fmt,void* bytes,int stride){
    D3D11_TEXTURE2D_DESC t{};
    t.Width=w;t.Height=h;t.ArraySize=t.SampleDesc.Count=1;t.Format=fmt;
    t.BindFlags=D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_RENDER_TARGET;t.MiscFlags=D3D11_RESOURCE_MISC_GENERATE_MIPS;
    ComPtr<ID3D11Texture2D> img;check(device->CreateTexture2D(&t,nullptr,&img));
    check(device->CreateShaderResourceView(img.Get(),nullptr,&out));
    ctx->UpdateSubresource(img.Get(),0,nullptr,bytes,stride,0);
    ctx->GenerateMips(out.Get());
}
void Renderer::quality(bool light,int resolution){
    economy=light;
    percent=light?clamp(resolution,50,100):100;
    resize(width,height);
}
bool Renderer::prepareMap(const World& world){
    if(!canvas||!prepareRoads||canvas->mapWorld==&world||wcsstr(GetCommandLineW(),L"--redraw-map"))
        return false;
    uiKey=-1; // The first HUD update must replace the entire preparation image.
    canvas->prepareMap(world);
    return canvas->mapWorld==&world;
}
void Renderer::resize(int w,int h){
    if(!swap||w<8||h<8)return;
    int factor=supersample&&int64_t(w)*h<=2100000&&w<=8192?2:1;
    int rate=factor>1?100:percent;
    int rw=max(8,w*factor*rate/100),rh=max(8,h*factor*rate/100);
    int nextSamples=economy?1:fullSamples;
    bool windowChanged=w!=width||h!=height;
    if(!windowChanged&&rw==renderWidth&&rh==renderHeight&&samples==nextSamples)return;
    samples=nextSamples;renderWidth=rw;renderHeight=rh;
    scale=factor;uiKey=-1;
    width=w;height=h;ctx->OMSetRenderTargets(0,nullptr,nullptr);
    ID3D11ShaderResourceView* blank[10]={};ctx->PSSetShaderResources(5,10,blank);
    surface.Reset();target.Reset();scene.Reset();resolved.Reset();zbuf={};mirrorZ={};
    if(windowChanged){
        buffer.Reset();display.Reset();
        check(swap->ResizeBuffers(0,w,h,DXGI_FORMAT_UNKNOWN,0));
        check(swap->GetBuffer(0,IID_PPV_ARGS(&buffer)));
        check(device->CreateRenderTargetView(buffer.Get(),nullptr,&display));
    }
    w=rw;h=rh;
    D3D11_TEXTURE2D_DESC t{};t.Width=w;t.Height=h;t.MipLevels=t.ArraySize=1;t.SampleDesc.Count=samples;
    t.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;t.BindFlags=D3D11_BIND_RENDER_TARGET|(samples==1?D3D11_BIND_SHADER_RESOURCE:0);
    check(device->CreateTexture2D(&t,nullptr,&surface));
    check(device->CreateRenderTargetView(surface.Get(),nullptr,&target));depth(zbuf,w,h,false);
    t.SampleDesc.Count=1;t.BindFlags=D3D11_BIND_SHADER_RESOURCE;
    if(samples>1)check(device->CreateTexture2D(&t,nullptr,&resolved));
    check(device->CreateShaderResourceView(samples==1?surface.Get():resolved.Get(),nullptr,&scene));
    depth(mirrorZ,w/2,h/2,true);
    colorBuffer(w/2,h/2,DXGI_FORMAT_R11G11B10_FLOAT,reflected,reflection);
    colorBuffer(w,h,DXGI_FORMAT_R8_UNORM,occlusion,ao);
    D3D11_TEXTURE2D_DESC lightTex{};
    lightTex.Width=w/2;lightTex.Height=h/2;lightTex.ArraySize=lightTex.SampleDesc.Count=1;
    lightTex.Format=DXGI_FORMAT_R11G11B10_FLOAT;
    lightTex.BindFlags=D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_RENDER_TARGET;
    lightTex.MiscFlags=D3D11_RESOURCE_MISC_GENERATE_MIPS;
    ComPtr<ID3D11Texture2D> blur;
    check(device->CreateTexture2D(&lightTex,nullptr,&blur));
    check(device->CreateRenderTargetView(blur.Get(),nullptr,brightPass.ReleaseAndGetAddressOf()));
    check(device->CreateShaderResourceView(blur.Get(),nullptr,glare.ReleaseAndGetAddressOf()));
    frame.viewport={1.f/w,1.f/h,float(w),float(h)};
    if(!windowChanged)return; // the overlay stays at display resolution
    dynamic.Reset();ui.Reset();
    int ch=clamp(height,640,1050),cw=int(ch*(double(width)/height));
    canvas=std::make_unique<Canvas>(cw,ch);
    t.Width=cw;t.Height=ch;t.SampleDesc.Count=1;t.Format=DXGI_FORMAT_B8G8R8A8_UNORM;
    const auto args=GetCommandLineW();
    fullHudUpload=wcsstr(args,L"--phase8")||wcsstr(args,L"--phase7")||
                  wcsstr(args,L"--phase6")||wcsstr(args,L"--fixed-60");
    reuseHelp=!fullHudUpload&&!wcsstr(args,L"--phase9");
    prepareRoads=reuseHelp&&!wcsstr(args,L"--phase10")&&!wcsstr(args,L"--phase11")&&!wcsstr(args,L"--phase12");
    reuseHeader=prepareRoads&&!wcsstr(args,L"--redraw-hud");
    t.BindFlags=D3D11_BIND_SHADER_RESOURCE;
    t.Usage=fullHudUpload?D3D11_USAGE_DYNAMIC:D3D11_USAGE_DEFAULT;
    t.CPUAccessFlags=fullHudUpload?D3D11_CPU_ACCESS_WRITE:0;
    check(device->CreateTexture2D(&t,nullptr,&dynamic));
    check(device->CreateShaderResourceView(dynamic.Get(),nullptr,&ui));
}
// Collapse distant models into cells while retaining the original UV/normal
// seams. Triangles whose endpoints share a cell cost no vertex work at runtime.
static void distantMesh(Batch& b,bool tree,vector<Vertex>& vertices,vector<uint32_t>& indices){
    struct Cell {P sum{};int n=0;};
    std::unordered_map<uint64_t,uint32_t> lookup;
    vector<Cell> cells;
    vector<uint32_t> ids(b.vert.size()),copies(b.vert.size(),UINT_MAX);
    const float grid=tree?.039f:.115f;
    cells.reserve(b.vert.size()/4);lookup.reserve(b.vert.size()/4);
    for(size_t j=0;j<b.vert.size();++j){
        auto& v=b.vert[j];
        if(tree&&(v.color>>24)!=Bark){ids[j]=UINT_MAX;continue;}
        auto bin=[&](float s){return uint64_t(int(floorf(s/grid))+32768)&65535;};
        // Keep independently animated wheels separate from the car body.
        uint64_t key=bin(v.p.x)|(bin(v.p.y)<<16)|(bin(v.p.z)<<32)|(uint64_t(v.color&255)<<48);
        auto [it,created]=lookup.try_emplace(key,uint32_t(cells.size()));
        if(created)cells.push_back({});
        auto& cell=cells[it->second];cell.sum=cell.sum+v.p;++cell.n;
        ids[j]=it->second;
    }
    const auto base=uint32_t(vertices.size()-b.vert.size());
    b.coarseFirst=uint32_t(indices.size());
    for(size_t j=0;j<b.idx.size();j+=3){
        auto a=ids[b.idx[j]],c=ids[b.idx[j+1]],d=ids[b.idx[j+2]];
        if(a!=UINT_MAX&&(a==c||c==d||d==a))continue;
        for(int k=0;k<3;k++){
            uint32_t v=b.idx[j+k];
            if(ids[v]==UINT_MAX){indices.push_back(base+v);continue;}
            if(copies[v]==UINT_MAX){
                copies[v]=uint32_t(vertices.size());
                auto copy=b.vert[v];auto& cell=cells[ids[v]];
                copy.p=cell.sum*(1.f/cell.n);vertices.push_back(copy);
            }
            indices.push_back(copies[v]);
        }
    }
    b.coarseCount=uint32_t(indices.size())-b.coarseFirst;
}
// DXGI reports the process budget, even if other games occupy most of the
// card. Read the selected adapter's total dedicated usage once, before uploads.
static int64_t adapterUsageAtStart(LUID id){
    wchar_t path[160];
    swprintf_s(path,LR"(\GPU Adapter Memory(luid_0x%08X_0x%08X_phys_0)\Dedicated Usage)",
               unsigned(id.HighPart),unsigned(id.LowPart));
    PDH_HQUERY query{};
    if(PdhOpenQueryW(nullptr,0,&query)!=ERROR_SUCCESS)return -1;
    PDH_HCOUNTER counter{};
    PDH_FMT_COUNTERVALUE value{};
    int64_t used=-1;
    if(PdhAddEnglishCounterW(query,path,0,&counter)==ERROR_SUCCESS&&
       PdhCollectQueryData(query)==ERROR_SUCCESS&&
       PdhGetFormattedCounterValue(counter,PDH_FMT_LARGE|PDH_FMT_NOSCALE,nullptr,&value)==ERROR_SUCCESS&&
       (value.CStatus==PDH_CSTATUS_VALID_DATA||value.CStatus==PDH_CSTATUS_NEW_DATA))
        used=value.largeValue;
    PdhCloseQuery(query);
    return used;
}
void Renderer::init(HWND wnd,World& world,void (*onDevice)(Renderer&)){
    window=wnd;
    DXGI_SWAP_CHAIN_DESC sc{};
    sc.BufferDesc.Format=DXGI_FORMAT_R8G8B8A8_UNORM;sc.SampleDesc.Count=1;
    sc.BufferCount=2;sc.OutputWindow=window;sc.Windowed=TRUE;
    sc.SwapEffect=DXGI_SWAP_EFFECT_FLIP_DISCARD;
    sc.BufferUsage=DXGI_USAGE_RENDER_TARGET_OUTPUT;
    D3D_FEATURE_LEVEL level=D3D_FEATURE_LEVEL_11_0;
    ComPtr<IDXGIFactory6> factory6;
    ComPtr<IDXGIAdapter1> preferred;
    preferredResult=CreateDXGIFactory1(IID_PPV_ARGS(&factory6));
    if(SUCCEEDED(preferredResult))
        preferredResult=factory6->EnumAdapterByGpuPreference(0,DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE,IID_PPV_ARGS(&preferred));
    if(preferred){
        // An extra back buffer lets short presentation delays overlap
        // the next draw. Keep the existing frame limiter and latency cap.
        DXGI_ADAPTER_DESC1 info{};
        if(SUCCEEDED(preferred->GetDesc1(&info))&&info.DedicatedVideoMemory>=8ull*1024*1024*1024&&
           !wcsstr(GetCommandLineW(),L"--double-buffer"))sc.BufferCount=3;
        auto create=[&](){return D3D11CreateDeviceAndSwapChain(preferred.Get(),D3D_DRIVER_TYPE_UNKNOWN,nullptr,0,
            &level,1,D3D11_SDK_VERSION,&sc,&swap,&device,nullptr,&ctx);};
        preferredResult=create();
        if(FAILED(preferredResult)&&sc.BufferCount==3){
            sc.BufferCount=2;
            preferredResult=create();
        }
    }
    preferredUsed=preferred&&SUCCEEDED(preferredResult);
    if(!preferredUsed)
        check(D3D11CreateDeviceAndSwapChain(nullptr,D3D_DRIVER_TYPE_HARDWARE,nullptr,0,&level,1,D3D11_SDK_VERSION,&sc,&swap,&device,nullptr,&ctx));
    ComPtr<IDXGIDevice> dx;check(device.As(&dx));
    ComPtr<IDXGIAdapter> card;check(dx->GetAdapter(&card));
    DXGI_ADAPTER_DESC desc{};card->GetDesc(&desc);adapter=desc.Description;
    supersample=false;
    lowMemoryStart=economy=desc.DedicatedVideoMemory<4ull*1024*1024*1024;
    // Texture sizes are independent of MSAA and the adaptive viewport.
    const bool compact=wcsstr(GetCommandLineW(),L"--compact-textures")!=nullptr;
    const bool full=wcsstr(GetCommandLineW(),L"--full-textures")!=nullptr;
    stagedLighting=!wcsstr(GetCommandLineW(),L"--sync-lighting");
    if(!lowMemoryStart&&(stagedLighting||(!compact&&!full)))startupUsage=adapterUsageAtStart(desc.AdapterLuid);
    compactTextures=lowMemoryStart||compact||(!full&&preferCompact(desc.DedicatedVideoMemory,startupUsage));
    if(economy)samples=1;
    ComPtr<IDXGIFactory> factory;check(card->GetParent(IID_PPV_ARGS(&factory)));
    factory->MakeWindowAssociation(window,DXGI_MWA_NO_ALT_ENTER);
    for(auto fmt:{DXGI_FORMAT_R16G16B16A16_FLOAT,DXGI_FORMAT_D32_FLOAT}){
        UINT q=0;device->CheckMultisampleQualityLevels(fmt,4,&q);if(!q)samples=1;
    }
    fullSamples=samples;
    if(onDevice)onDevice(*this);
    auto vertex=[&](const char* entry,ComPtr<ID3D11VertexShader>& s){
        auto code=shader(entry,"vs_5_0");
        check(device->CreateVertexShader(code->GetBufferPointer(),code->GetBufferSize(),nullptr,&s));return code;
    };
    auto pixel=[&](const char* entry,ComPtr<ID3D11PixelShader>& s){
        auto code=shader(entry,"ps_5_0");
        check(device->CreatePixelShader(code->GetBufferPointer(),code->GetBufferSize(),nullptr,&s));
    };
    auto code=vertex("VS",vs);vertex("ShadowVS",shadow);vertex("ScreenVS",screen);vertex("FallVS",fall);pixel("FallPS",fallPS);
    pixel("WallPS",material[Walls]);pixel("ObjectPS",material[Objects]);
    pixel("StreetPS",material[Streets]);pixel("StreetLitePS",streetLite);pixel("PlantPS",material[Plants]);
    pixel("SkyPS",sky);pixel("HudPS",hud);pixel("Finish",finalPS);pixel("Bright",glarePS);pixel("DepthMask",shadowPS);
    pixel("Occlude",aoPS);pixel("OccludeSingle",aoSingle);
    D3D11_INPUT_ELEMENT_DESC input[]={
        {"POSITION",0,DXGI_FORMAT_R32G32B32_FLOAT,0,0,D3D11_INPUT_PER_VERTEX_DATA,0},
        {"NORMAL",0,DXGI_FORMAT_R32G32B32_FLOAT,0,12,D3D11_INPUT_PER_VERTEX_DATA,0},
        {"TEXCOORD",0,DXGI_FORMAT_R32G32_FLOAT,0,24,D3D11_INPUT_PER_VERTEX_DATA,0},
        {"COLOR",0,DXGI_FORMAT_R8G8B8A8_UNORM,0,32,D3D11_INPUT_PER_VERTEX_DATA,0}};
    check(device->CreateInputLayout(input,4,code->GetBufferPointer(),code->GetBufferSize(),&layout));
    auto instanceCode=vertex("InstanceVS",instanceVS);
    vertex("InstanceDepth",instanceShadow);
    D3D11_INPUT_ELEMENT_DESC instanced[8]{};
    std::copy_n(input,4,instanced);
    for(UINT j=0;j<4;j++)
        instanced[4+j]={"BASIS",j,DXGI_FORMAT_R32G32B32A32_FLOAT,1,16*j,D3D11_INPUT_PER_INSTANCE_DATA,1};
    check(device->CreateInputLayout(instanced,8,instanceCode->GetBufferPointer(),instanceCode->GetBufferSize(),&instances));
    D3D11_BUFFER_DESC stream{};
    stream.ByteWidth=maxInstances*sizeof(Pose);stream.BindFlags=D3D11_BIND_VERTEX_BUFFER;
    stream.Usage=D3D11_USAGE_DYNAMIC;stream.CPUAccessFlags=D3D11_CPU_ACCESS_WRITE;
    check(device->CreateBuffer(&stream,nullptr,&transforms));
    bool split=!wcsstr(GetCommandLineW(),L"--whole-tiles");
    size_t nv=0,ni=0;
    for(auto& [id,b]:world.batches){nv+=b.vert.size();ni+=b.idx.size();}
    vector<Vertex> vertices;vector<uint32_t> indices;vertices.reserve(nv+nv/5);indices.reserve(ni+ni/6);
    for(auto& [id,b]:world.batches){
        b.first=(uint32_t)indices.size();b.count=(uint32_t)b.idx.size();
        // Partition each static tile once. The shadow pass can still draw the
        // entire contiguous index range. Instanced models have a known family.
        auto family=[&](uint32_t first){
            uint32_t kind=b.vert[first].color>>24;
            if(kind==Facade||kind==Tower||kind==Shop||kind==Panels||kind==Hotel)return Walls;
            if(kind==Ground||kind==RoadPaint||kind==Cover||kind==Tactile||kind==Guide)return Streets;
            if((kind>=Twig&&kind<=Grass)||kind==36||kind==37)return Plants;
            return Objects;
        };
        if(id>=templatesBase){
            for(auto i:b.idx)indices.push_back(i+uint32_t(vertices.size()));
        }else{
            std::array<uint32_t,GroupCount> lengths{};
            for(size_t i=0;i<b.idx.size();i+=3)lengths[family(b.idx[i])]+=3;
            b.ranges[0]=b.first;
            for(int j=0;j<GroupCount;j++)b.ranges[j+1]=b.ranges[j]+lengths[j];
            auto cursor=b.ranges;
            indices.resize(indices.size()+b.idx.size());
            for(size_t i=0;i<b.idx.size();i+=3){
                auto& slot=cursor[family(b.idx[i])];
                for(int j=0;j<3;++j)indices[slot++]=b.idx[i+j]+uint32_t(vertices.size());
            }
        }
        vertices.insert(vertices.end(),b.vert.begin(),b.vert.end());
        // Retain index order and the full shadow range. Narrow the view
        // test within large static tiles, especially along an estate wall.
        if(split&&id<templatesBase&&!b.parked){
            constexpr uint32_t step=384*3;
            for(int g=0;g<GroupCount;g++){
                uint32_t first=b.ranges[g],end=b.ranges[g+1];
                if(g!=Plants&&end-first>=2*step)for(uint32_t j=first;j<end;j+=step){
                    P lo=vertices[indices[j]].p,hi=lo;
                    auto limit=min(end,j+step);
                    for(auto k=j+1;k<limit;k++){
                        auto p=vertices[indices[k]].p;
                        lo={min(lo.x,p.x),min(lo.y,p.y),min(lo.z,p.z)};
                        hi={max(hi.x,p.x),max(hi.y,p.y),max(hi.z,p.z)};
                    }
                    b.parts.push_back({lo,hi,j,limit});
                }
                b.boundaries[g+1]=uint32_t(b.parts.size());
            }
        }
        int model=id-templatesBase;
        if(b.parked||model==1||model==3||model>=4)
            distantMesh(b,model==1||model==3,vertices,indices);
        vector<Vertex>().swap(b.vert);vector<uint32_t>().swap(b.idx);
    }
    triangles=ni/3;
    D3D11_BUFFER_DESC uniform{};
    uniform.BindFlags=D3D11_BIND_CONSTANT_BUFFER;uniform.ByteWidth=sizeof(Frame);
    check(device->CreateBuffer(&uniform,nullptr,&constants));
    D3D11_RASTERIZER_DESC rs{};rs.FillMode=D3D11_FILL_SOLID;rs.CullMode=D3D11_CULL_NONE;rs.DepthClipEnable=TRUE;rs.MultisampleEnable=TRUE;
    check(device->CreateRasterizerState(&rs,&raster));
    D3D11_DEPTH_STENCIL_DESC ds{};ds.DepthEnable=false;ds.DepthFunc=D3D11_COMPARISON_ALWAYS;
    check(device->CreateDepthStencilState(&ds,&ignoreZ));
    ds.DepthEnable=true;ds.DepthWriteMask=D3D11_DEPTH_WRITE_MASK_ZERO;ds.DepthFunc=D3D11_COMPARISON_LESS_EQUAL;
    check(device->CreateDepthStencilState(&ds,&readZ));
    D3D11_BLEND_DESC bd{};auto& blend=bd.RenderTarget[0];
    blend.BlendEnable=true;blend.SrcBlend=D3D11_BLEND_SRC_ALPHA;blend.DestBlend=D3D11_BLEND_INV_SRC_ALPHA;
    blend.BlendOp=blend.BlendOpAlpha=D3D11_BLEND_OP_ADD;blend.SrcBlendAlpha=D3D11_BLEND_ONE;
    blend.DestBlendAlpha=D3D11_BLEND_ZERO;blend.RenderTargetWriteMask=15;
    check(device->CreateBlendState(&bd,&alpha));
    bd={};bd.AlphaToCoverageEnable=TRUE;bd.RenderTarget[0].RenderTargetWriteMask=15;
    check(device->CreateBlendState(&bd,&coverage));
    for(int i=0;i<4;i++){
        D3D11_SAMPLER_DESC s{};
        s.Filter=i?D3D11_FILTER_MIN_MAG_MIP_LINEAR:D3D11_FILTER_COMPARISON_MIN_MAG_LINEAR_MIP_POINT;
        if(i==3){s.Filter=D3D11_FILTER_ANISOTROPIC;s.MaxAnisotropy=8;}
        s.AddressU=s.AddressV=s.AddressW=i>=2?D3D11_TEXTURE_ADDRESS_WRAP:D3D11_TEXTURE_ADDRESS_CLAMP;
        s.ComparisonFunc=D3D11_COMPARISON_LESS_EQUAL;s.MaxLOD=D3D11_FLOAT32_MAX;
        check(device->CreateSamplerState(&s,&samplers[i]));ctx->PSSetSamplers(i,1,samplers[i].GetAddressOf());
    }
    loadMaterials();makeCube();
    depth(mobile,economy?1024:2048,economy?1024:2048,true);
    depth(local,4096,4096,true);
    depth(sunMaps[0].depth,4096,4096,true);
    // Cache only on cards with room for two additional 64 MiB maps.
    // A failed optional allocation still leaves the original cascade.
    constexpr uint64_t MiB=1024ull*1024;
    cacheSun=stagedLighting&&!wcsstr(GetCommandLineW(),L"--no-sun-cache")&&
        desc.DedicatedVideoMemory>=8192*MiB&&
        startupUsage>=0&&uint64_t(startupUsage)+2560*MiB<desc.DedicatedVideoMemory;
    if(cacheSun)try{
        for(int i=1;i<3;i++)depth(sunMaps[i].depth,4096,4096,true);
    }catch(const std::runtime_error&){
        for(int i=1;i<3;i++)sunMaps[i].depth={};
        cacheSun=false;
    }
    // Static light lists in 8 m cells. Store position + radius and linear RGB + flux.
    constexpr int cells=160,cap=16;
    vector<Lamp> list(cells*cells*cap);
    for(int z=0;z<cells;z++)for(int x=0;x<cells;x++){
        V center={x*8.f-636,z*8.f-636};
        vector<std::pair<float,int>> hits;
        for(int i=0;i<int(world.lights.size());++i){
            auto& lamp=world.lights[i];float d=(lamp.p.flat()-center).len();
            if(d<lamp.range+5.66f)hits.push_back({(1+d*d)/lamp.energy,i});
        }
        std::sort(hits.begin(),hits.end());
        for(int i=0;i<min(cap,int(hits.size()));i++)
            list[(z*cells+x)*cap+i]=world.lights[hits[i].second];
    }
    D3D11_TEXTURE2D_DESC lampTex{};lampTex.Width=cells*cap*2;lampTex.Height=cells;
    lampTex.SampleDesc.Count=lampTex.ArraySize=lampTex.MipLevels=1;
    lampTex.BindFlags=D3D11_BIND_SHADER_RESOURCE;lampTex.Format=DXGI_FORMAT_R32G32B32A32_FLOAT;
    static_assert(sizeof(Lamp)==32);D3D11_SUBRESOURCE_DATA source{list.data(),cells*cap*sizeof(Lamp),0};
    ComPtr<ID3D11Texture2D> table;
    check(device->CreateTexture2D(&lampTex,&source,&table));
    check(device->CreateShaderResourceView(table.Get(),nullptr,&lamps));
    {
        int res=economy?2048:4096;
        Canvas nav(res,res);
        nav.chart(world);
        texture(mini,res,res,DXGI_FORMAT_B8G8R8A8_UNORM,nav.pixels,res*4);
    }
    Canvas panel(4*896,16*256);panel.signs();GdiFlush();
    texture(labels,panel.w,panel.h,DXGI_FORMAT_B8G8R8A8_UNORM,panel.pixels,panel.w*4);
    texture(terrain,maskN,maskN,DXGI_FORMAT_R8G8B8A8_UNORM,world.mask.data(),maskN*4);
    // One immutable elevation grid for contact weathering. The shader uses
    // the two ground triangles directly, so no filtering or mip chain.
    {
        D3D11_TEXTURE2D_DESC grid{};
        grid.Width=grid.Height=641;
        grid.MipLevels=grid.ArraySize=grid.SampleDesc.Count=1;
        grid.Format=DXGI_FORMAT_R32_FLOAT;
        grid.Usage=D3D11_USAGE_IMMUTABLE;
        grid.BindFlags=D3D11_BIND_SHADER_RESOURCE;
        D3D11_SUBRESOURCE_DATA data{world.terrain.data(),641*sizeof(float),0};
        ComPtr<ID3D11Texture2D> levels;
        check(device->CreateTexture2D(&grid,&data,&levels));
        check(device->CreateShaderResourceView(levels.Get(),nullptr,&groundLevels));
    }
    vector<uint8_t> random(512*512);for(auto& x:random)x=world.rng()%256;
    texture(noise,512,512,DXGI_FORMAT_R8_UNORM,random.data(),512);
    RECT rect;GetClientRect(window,&rect);resize(rect.right,rect.bottom);
    // Allocate the permanent mesh after the large temporary texture uploads.
    geometry.upload(device.Get(),ctx.Get(),vertices,indices);
}
void Renderer::bindMaterial(int group,bool mainView){
    ctx->PSSetShader(group==Streets&&economy?streetLite.Get():material[group].Get(),nullptr,0);
    ctx->OMSetBlendState(mainView&&group==Plants&&samples>1?coverage.Get():nullptr,nullptr,~0u);
}
void Renderer::draw(const World& w,V center,int pass,FrameMarks* trace){
    bool lit=pass==0||pass==3;
    bool garage=!lit||mobility::levels::garageVisible(w,center,frame.eye.y);
    vector<std::pair<float,const Batch*>> visibleTiles;
    if(lit)visibleTiles.reserve(256);
    // Test each mesh's actual 3D bounds against all six planes, including shadow and mirror views.
    XMMATRIX t=XMMatrixTranspose(frame.view);
    XMVECTOR planes[]={t.r[3]+t.r[0],t.r[3]-t.r[0],t.r[3]+t.r[1],t.r[3]-t.r[1],t.r[2],t.r[3]-t.r[2]};
    XMFLOAT4 eq[6];for(int i=0;i<6;i++)XMStoreFloat4(eq+i,planes[i]);
    auto inside=[&](const P& lo,const P& hi){
        for(auto& q:eq)if(q.x*(q.x>=0?hi.x:lo.x)+q.y*(q.y>=0?hi.y:lo.y)+
                           q.z*(q.z>=0?hi.z:lo.z)+q.w<-.24f)return false;
        return true;
    };
    if(pass!=5)for(auto& [id,b]:w.batches){
        if(!b.count||id>=templatesBase)continue;
        if(!garage&&id>=mobility::levels::garageBegin&&id<mobility::levels::garageEnd)continue;
        float d=(center-b.center).len();
        if(pass==1&&(b.detail<0||(b.detail>0&&d>193)))continue;
        if(pass==2&&b.detail>0)continue;
        if(pass==3&&(b.detail>1||d>(b.detail?109:295))&&b.detail>=0)continue;
        if(!pass&&((b.detail==1&&d>(economy?154:246))||(b.detail==2&&d>111)))continue;
        if(!inside(b.lo,b.hi))continue;
        if(lit)visibleTiles.emplace_back(d,&b);
        else if(b.parked&&b.coarseCount&&d>50)geometry.draw(ctx.Get(),b.coarseCount,b.coarseFirst);
        else geometry.draw(ctx.Get(),b.count,b.first);
    }
    if(lit){
        std::sort(visibleTiles.begin(),visibleTiles.end(),[](auto& a,auto& b){return a.first<b.first;});
        for(int group=0;group<GroupCount;group++){
            bindMaterial(group,pass==0);
            for(auto& tile:visibleTiles){
                auto& batch=*tile.second;
                if(batch.parked&&batch.coarseCount&&tile.first>(economy?36.f:72.f)){
                    if(group==Objects){
                        geometry.draw(ctx.Get(),batch.coarseCount,batch.coarseFirst);
                        if(!pass)work.staticTriangles+=batch.coarseCount/3;
                    }
                    continue;
                }
                auto first=batch.ranges[group],end=batch.ranges[group+1];
                if(!pass)work.staticTriangles+=(end-first)/3;
                // Merge consecutive visible parts into a single submission.
                for(auto i=batch.boundaries[group];i<batch.boundaries[group+1];i++){
                    auto& part=batch.parts[i];
                    if(inside(part.lo,part.hi))continue;
                    if(part.first>first)geometry.draw(ctx.Get(),part.first-first,first);
                    first=part.end;
                    if(!pass)work.culledTriangles+=(part.end-part.first)/3;
                }
                if(first<end)geometry.draw(ctx.Get(),end-first,first);
            }
            if(trace)trace->mark(ctx.Get(),FrameMarks::Pass(FrameMarks::Facades+group));
        }
    }
    companions(w,center,pass,eq);
    if(pass==0||pass==5||(pass==3&&frame.pass.x==2)){
        if(lit)bindMaterial(Objects,pass==0);
        drawWalkers();
    }
}
void Renderer::daylight(const World& w){
    // A static zenith map doubles as the precipitation occluder. Only the
    // local shadows need to move with the viewer.
    depth(overhead,4096,4096,true);
    D3D11_VIEWPORT port{0,0,4096,4096,0,1};ctx->RSSetViewports(1,&port);
    frame.view=XMMatrixLookAtLH(XMVectorSet(0,480,0,1),XMVectorSet(0,0,0,1),XMVectorSet(0,0,1,0))*XMMatrixOrthographicLH(1280,1280,0,560);
    ctx->UpdateSubresource(constants.Get(),0,nullptr,&frame,0,0);
    ctx->VSSetShader(shadow.Get(),nullptr,0);ctx->PSSetShader(shadowPS.Get(),nullptr,0);
    ctx->OMSetRenderTargets(0,nullptr,overhead.dsv.Get());ctx->ClearDepthStencilView(overhead.dsv.Get(),D3D11_CLEAR_DEPTH,1,0);
    draw(w,{},4);ctx->OMSetRenderTargets(0,nullptr,nullptr);
    D3D11_TEXTURE3D_DESC d{};
    d.Width=d.Height=384;d.Depth=24;d.MipLevels=1;d.Format=DXGI_FORMAT_R8G8B8A8_UNORM;
    d.BindFlags=D3D11_BIND_UNORDERED_ACCESS|D3D11_BIND_SHADER_RESOURCE;
    ComPtr<ID3D11Texture3D> volume;
    ComPtr<ID3D11UnorderedAccessView> output;
    check(device->CreateTexture3D(&d,nullptr,&volume));
    check(device->CreateShaderResourceView(volume.Get(),nullptr,&ambient));
    check(device->CreateUnorderedAccessView(volume.Get(),nullptr,&output));
    auto data=shader("HorizonCS","cs_5_0");
    ComPtr<ID3D11ComputeShader> compute;
    check(device->CreateComputeShader(data->GetBufferPointer(),data->GetBufferSize(),nullptr,&compute));
    ctx->CSSetShader(compute.Get(),nullptr,0);
    ctx->CSSetShaderResources(24,1,overhead.srv.GetAddressOf());
    ctx->CSSetUnorderedAccessViews(0,1,output.GetAddressOf(),nullptr);
    ctx->Dispatch(d.Width/8,d.Height/8,d.Depth);
    ID3D11UnorderedAccessView* empty=nullptr;ctx->CSSetUnorderedAccessViews(0,1,&empty,nullptr);
    ctx->CSSetShader(nullptr,nullptr,0);
}
void Renderer::render(World& w,const Player& player,float time,bool map,bool paused,bool help,bool show,const wchar_t* save,float altitude,bool present,FrameMarks* trace){
    work={};
    if(trace)trace->mark(ctx.Get(),FrameMarks::Begin);
    const auto& p=player.p;
    player.simulate(w,time);
    bool sheltered=mobility::levels::covered(player.layer,p);
    int tod=player.seasonLight;
    float fit=min(height/1080.f,width/1580.f);
    frame.navigation={fit,show&&!map&&!paused?(minimal?2.f:1.f):0.f,p.x,p.z};
    frame.probeMix.y=sheltered?0.f:float(player.weather);
    frame.probeMix.w=samples==1?1.f:0.f;
    frame.probeMix.z=!sheltered&&player.weather==1&&!economy&&altitude<10?1.f:0.f;
    bool first=lastLight<0;
    bool lightChanged=lastLight!=tod;
    work.changed=lightChanged||lastWeather!=player.weather;
    lastWeather=player.weather;lastLight=tod;
    XMVECTOR up=XMVectorSet(0,1,0,0);
    auto direction=[](int light){
        return XMVector3Normalize(light==0?XMVectorSet(.81f,1.36f,-.244f,0):
            light==1?XMVectorSet(-.425f,.298f,.88f,0):XMVectorSet(.715f,.67f,.28f,0));
    };
    XMVECTOR sun=direction(tod);
    XMStoreFloat4(&frame.sun,sun);frame.sun.w=float(tod);
    ctx->RSSetState(raster.Get());
    if(!geometry.transfer.locations.empty())geometry.advance(device.Get(),ctx.Get());
    geometry.unbind();
    ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ctx->IASetInputLayout(layout.Get());
    ctx->VSSetConstantBuffers(0,1,constants.GetAddressOf());ctx->PSSetConstantBuffers(0,1,constants.GetAddressOf());
    ctx->OMSetBlendState(nullptr,nullptr,~0u);ctx->OMSetDepthStencilState(nullptr,0);
    auto viewPort=[&](int x,int y){D3D11_VIEWPORT v{0,0,float(x),float(y),0,1};ctx->RSSetViewports(1,&v);};
    ID3D11ShaderResourceView* materials[]={mats[0].Get(),mats[1].Get(),mats[2].Get(),hdri.Get(),leaves.Get(),evening.Get(),lamps.Get(),rooms.Get(),posters.Get()};
    ctx->PSSetShaderResources(15,9,materials);
    ID3D11ShaderResourceView* blank[8]={};ctx->PSSetShaderResources(6,8,blank);
    if(!ambient)daylight(w);
    ctx->PSSetShaderResources(24,1,overhead.srv.GetAddressOf());
    ctx->VSSetShaderResources(24,1,overhead.srv.GetAddressOf());
    ctx->PSSetShaderResources(25,1,ambient.GetAddressOf());
    ctx->PSSetShaderResources(27,1,portraits.GetAddressOf());
    ctx->PSSetShaderResources(29,1,groundLevels.GetAddressOf());
    if(trace)trace->finish(FrameMarks::Setup);
    pedestrians(w,player,time,trace);
    if(trace)trace->finish(FrameMarks::Upload);
    imprints(w,player,time);
    if(trace)trace->finish(FrameMarks::Imprints);
    auto& farMap=sunMaps[cacheSun?tod:0];
    bool refresh=lightChanged||(lightAt-p).len()>19;
    if(trace)trace->shadowRefresh=refresh;
    if(refresh){
        lightAt=p;
        ID3D11ShaderResourceView* none[2]={};ctx->PSSetShaderResources(0,2,none);
        ctx->VSSetShader(shadow.Get(),nullptr,0);ctx->PSSetShader(shadowPS.Get(),nullptr,0);
        viewPort(4096,4096);
        auto bake=[&](Depth& d,V center,float span,XMMATRIX& matrix,int pass,XMVECTOR dir){
            XMVECTOR base=XMVectorSet(center.x,w.ground(center),center.z,1);
            matrix=XMMatrixLookAtLH(base+dir*1050,base,up)*XMMatrixOrthographicLH(span,span,1,2150);
            frame.view=matrix;ctx->UpdateSubresource(constants.Get(),0,nullptr,&frame,0,0);
            ctx->OMSetRenderTargets(0,nullptr,d.dsv.Get());ctx->ClearDepthStencilView(d.dsv.Get(),D3D11_CLEAR_DEPTH,1,0);
            draw(w,center,pass);
        };
        // Populate all enabled slots in the first view, before gameplay.
        // Pass 2 excludes cars, pedestrians and all animated props.
        for(int i=0;i<(cacheSun?3:1);i++){
            auto& slot=sunMaps[i];
            int light=cacheSun?i:tod;
            if(slot.light==light)continue;
            bake(slot.depth,{},1590,slot.matrix,2,direction(light));
            slot.light=light;
            ++work.farBakes;
        }
        frame.farLight=farMap.matrix;
        bake(local,p,115,frame.localLight,1,sun);
        ++work.localBakes;
        ctx->OMSetRenderTargets(0,nullptr,nullptr); // release the depth target before binding it as a shader input
    }
    if(trace)trace->finish(FrameMarks::FixedDepth);
    // Moving occluders require a separate small shadow pass so that car and
    // pedestrian movement never invalidates the static cascades.
    {
        ID3D11ShaderResourceView* empty=nullptr;ctx->PSSetShaderResources(26,1,&empty);
        XMVECTOR base=XMVectorSet(p.x,w.ground(p),p.z,1);
        frame.mobileLight=XMMatrixLookAtLH(base+sun*140,base,up)*XMMatrixOrthographicLH(76,76,1,280);
        frame.view=frame.mobileLight;
        std::fill_n(frame.lampsInMotion,16,XMFLOAT4{});
        vector<std::pair<float,int>> nearby;
        if(w.live)for(const auto& c:w.fleet){
            if(w.crowd->garage.underground(c.id)!=(player.layer==mobility::levels::Layer::garage)
               &&mobility::levels::garageLocal(p).x>8.f)continue;
            float dist=(p-c.center()).len();
            if(dist<66&&!c.hidden)nearby.emplace_back(dist,c.id);
        }
        std::sort(nearby.begin(),nearby.end());
        for(int j=0;j<min(8,int(nearby.size()));j++){
            const auto& car=w.fleet[nearby[j].second];auto q=car.pose.p;V u=car.forward();
            frame.lampsInMotion[2*j]={q.x,q.y,q.z,car.pose.flags};
            frame.lampsInMotion[2*j+1]={u.x,u.z,car.pose.z.y,car.pose.x.y};
        }
        ctx->UpdateSubresource(constants.Get(),0,nullptr,&frame,0,0);
        auto size=lowMemoryStart?1024:2048;viewPort(size,size);
        ctx->VSSetShader(shadow.Get(),nullptr,0);ctx->PSSetShader(shadowPS.Get(),nullptr,0);
        ctx->OMSetRenderTargets(0,nullptr,mobile.dsv.Get());ctx->ClearDepthStencilView(mobile.dsv.Get(),D3D11_CLEAR_DEPTH,1,0);
        if(w.live)draw(w,p,5);
        ctx->OMSetRenderTargets(0,nullptr,nullptr);ctx->PSSetShaderResources(26,1,mobile.srv.GetAddressOf());
    }
    if(trace)trace->finish(FrameMarks::MobileDepth);
    float aspect=float(width)/height,tanfov=tanf((62.f+min(2.5f,player.speed*.45f))*rad*.5f);
    V f=player.forward();float tilt=player.pitch;
    XMVECTOR eye=XMVectorSet(p.x,player.feet(w)+1.68f+player.bob*sinf(player.stride)+altitude,p.z,1);
    XMVECTOR at=XMVectorSet(f.x*cosf(tilt),sinf(tilt),f.z*cosf(tilt),0);


    ID3D11ShaderResourceView* tex[]={local.srv.Get(),farMap.depth.srv.Get(),terrain.Get(),labels.Get(),noise.Get()};
    ctx->PSSetShaderResources(0,5,tex);
    auto fullscreen=[&](ID3D11PixelShader* shader){
        ctx->OMSetDepthStencilState(ignoreZ.Get(),0);ctx->VSSetShader(screen.Get(),nullptr,0);ctx->PSSetShader(shader,nullptr,0);
        ctx->Draw(3,0);ctx->OMSetDepthStencilState(nullptr,0);
    };
    auto view=[&](XMVECTOR from,XMVECTOR forward,XMVECTOR top,float ratio,float scale,ID3D11RenderTargetView* rt,Depth& depth,int pass,float clipY){
        XMVECTOR x=XMVector3Normalize(XMVector3Cross(top,forward)),y=XMVector3Cross(forward,x);
        XMStoreFloat4(&frame.eye,from);frame.eye.w=time;XMStoreFloat4(&frame.look,forward);
        XMStoreFloat4(&frame.horiz,x*(ratio*scale));XMStoreFloat4(&frame.vert,y*scale);
        frame.view=XMMatrixLookToLH(from,forward,top)*XMMatrixPerspectiveFovLH(atanf(scale)*2,ratio,.065f,8200);
        frame.pass={float(pass),clipY,ratio*scale,scale};
        ctx->UpdateSubresource(constants.Get(),0,nullptr,&frame,0,0);
        ctx->OMSetRenderTargets(1,&rt,depth.dsv.Get());ctx->ClearDepthStencilView(depth.dsv.Get(),D3D11_CLEAR_DEPTH,1,0);
        ctx->VSSetShader(vs.Get(),nullptr,0);
        draw(w,p,pass?3:0,pass?nullptr:trace);
        if(!pass&&trace)trace->mark(ctx.Get(),FrameMarks::Actors);
        // Reject covered sky pixels against the finished opaque depth buffer.
        ctx->OMSetBlendState(nullptr,nullptr,~0u);ctx->OMSetDepthStencilState(readZ.Get(),0);
        ctx->VSSetShader(screen.Get(),nullptr,0);ctx->PSSetShader(sky.Get(),nullptr,0);ctx->Draw(3,0);
        ctx->OMSetDepthStencilState(nullptr,0);
        if(!pass&&trace)trace->mark(ctx.Get(),FrameMarks::SkyPass);
        if(!pass&&!sheltered&&player.weather){
            ctx->OMSetDepthStencilState(readZ.Get(),0);ctx->OMSetBlendState(alpha.Get(),nullptr,~0u);
            ctx->VSSetShader(fall.Get(),nullptr,0);ctx->PSSetShader(fallPS.Get(),nullptr,0);
            ctx->Draw((economy?3:6)*(player.weather==1?22800:16100),0);
            ctx->OMSetDepthStencilState(nullptr,0);
        }
        ctx->OMSetBlendState(nullptr,nullptr,~0u);ctx->OMSetRenderTargets(0,nullptr,nullptr);
    };
    if(trace)trace->mark(ctx.Get(),FrameMarks::Shadows);
    // Amortize local reflections over the walk. Cross-fade only within a continuous shot.
    float traveled=(p-probeAt).len();
    // A capture, teleport or seek has no previous view to reuse. During play,
    // keep the last complete cube bound until all six new faces agree on the
    // sky. A second change cancels the unfinished set without publishing it.
    bool jump=first||traveled>12.f||time<lastView||(!stagedLighting&&work.changed)||
        (save&&(work.changed||probeFace<6||(skyProbe&&time-lastProbe<probeFade)||
                (player.speed<.01f&&traveled>1.f)));
    lastView=time;
    work.cut=jump;
    if(jump||work.changed||(traveled>5.7f&&probeFace==6&&time-lastProbe>.61f)){
        updatingAt=p;probeFace=0;
        skyProbe=work.changed;
    }
    if(probeFace<6&&(jump||(!refresh&&!work.changed))){
        viewPort(320,320);
        const XMVECTOR axes[]={XMVectorSet(1,0,0,0),XMVectorSet(-1,0,0,0),up,-up,XMVectorSet(0,0,1,0),XMVectorSet(0,0,-1,0)};
        XMVECTOR center=XMVectorSet(updatingAt.x,w.foot(updatingAt)+1.53f,updatingAt.z,1);
        int end=jump?6:probeFace+1;
        work.faces=end-probeFace;
        if(trace)trace->cubeFaces=work.faces;
        for(;probeFace<end;probeFace++){
            int i=probeFace;view(center,axes[i],i==2?axes[5]:i==3?axes[4]:up,1,1,faces[1-probeIndex][i].Get(),cubeZ,1,-500);
        }
        if(probeFace==6){
            probeFade=skyProbe?.155f:1.f/1.75f;
            lastProbe=jump?time-1.f:time;probeAt=updatingAt;probeIndex=1-probeIndex;
            ctx->GenerateMips(env[probeIndex].Get());
        }
    }
    frame.probeMix.x=probeFace<6?1.f:clamp((time-lastProbe)/probeFade,0.f,1.f);
    ctx->PSSetShaderResources(9,1,env[probeIndex].GetAddressOf());
    ctx->PSSetShaderResources(12,1,env[1-probeIndex].GetAddressOf());
    if(trace)trace->mark(ctx.Get(),FrameMarks::Environment);
    if(frame.probeMix.z>0){
        float level=w.ground(p);
        viewPort(renderWidth/2,renderHeight/2);
        auto mirrored=XMVectorSetY(eye,2*level-XMVectorGetY(eye));
        view(mirrored,XMVectorSetY(at,-XMVectorGetY(at)),up,aspect,tanfov,reflected.Get(),mirrorZ,2,level+.005f);
        ctx->PSSetShaderResources(10,1,reflection.GetAddressOf());
    }
    if(trace)trace->mark(ctx.Get(),FrameMarks::Mirror);
    viewPort(renderWidth,renderHeight);view(eye,at,up,aspect,tanfov,target.Get(),zbuf,0,-500);
    if(trace)trace->mark(ctx.Get(),FrameMarks::Scene);
    if(samples>1)ctx->ResolveSubresource(resolved.Get(),0,surface.Get(),0,DXGI_FORMAT_R16G16B16A16_FLOAT);
    ctx->PSSetShaderResources(6,1,scene.GetAddressOf());
    ctx->PSSetShaderResources(samples==1?11:7,1,zbuf.srv.GetAddressOf());
    ctx->OMSetRenderTargets(1,occlusion.GetAddressOf(),nullptr);
    fullscreen(samples==1?aoSingle.Get():aoPS.Get());
    viewPort(renderWidth/2,renderHeight/2);
    ctx->OMSetRenderTargets(1,brightPass.GetAddressOf(),nullptr);fullscreen(glarePS.Get());
    ctx->OMSetRenderTargets(0,nullptr,nullptr);ctx->GenerateMips(glare.Get());
    ctx->PSSetShaderResources(13,1,glare.GetAddressOf());
    viewPort(width,height);
    ctx->OMSetRenderTargets(1,display.GetAddressOf(),nullptr);
    ctx->PSSetShaderResources(8,1,ao.GetAddressOf());fullscreen(finalPS.Get());
    if(trace)trace->mark(ctx.Get(),FrameMarks::Post);
    if(show||paused||map){
        int key=map+2*paused+4*help+8*silent+16*tod+64*player.weather+256*(player.speed>.15f)+512*(player.speed>2.1f);
        if(frame.navigation.y<2&&(key!=uiKey||time-uiTime>.124f||time<uiTime||save)){
            // New textures and transitions out of map/pause must clear
            // the middle too. The two low key bits identify those screens.
            const bool bands=!fullHudUpload&&uiKey>=0&&!(uiKey&3)&&!paused&&!map&&
                             canvas->h>Canvas::topRows+Canvas::bottomRows;
            // The lower strip depends only on the canvas size and help bit.
            // Resize invalidates uiKey. A hidden overlay keeps its last key.
            using Update=Canvas::HudUpdate;
            const bool keepHelp=reuseHelp&&((uiKey^key)&4)==0;
            const auto update=!bands?Update::Full:!keepHelp?Update::BothEdges:
                              reuseHeader?Update::TopIfChanged:Update::Top;
            uiKey=key;uiTime=time;
            auto begin=FrameClock::now();
            if(canvas->hud(w,player,map,paused,help,silent,update)){
                if(trace)trace->hudUpload=true;
                auto painted=FrameClock::now();
                const UINT pitch=canvas->w*4;
                if(fullHudUpload){
                    D3D11_MAPPED_SUBRESOURCE dst{};check(ctx->Map(dynamic.Get(),0,D3D11_MAP_WRITE_DISCARD,0,&dst));
                    for(int i=0;i<canvas->h;i++)memcpy((char*)dst.pData+i*dst.RowPitch,canvas->pixels+i*canvas->w,pitch);
                    ctx->Unmap(dynamic.Get(),0);
                }else if(bands){
                    auto uploadRows=[&](UINT first,UINT count){
                        D3D11_BOX box={0,first,0,UINT(canvas->w),first+count,1};
                        ctx->UpdateSubresource(dynamic.Get(),0,&box,canvas->pixels+first*canvas->w,pitch,0);
                    };
                    uploadRows(0,Canvas::topRows);
                    if(update==Update::BothEdges)uploadRows(canvas->h-Canvas::bottomRows,Canvas::bottomRows);
                }else ctx->UpdateSubresource(dynamic.Get(),0,nullptr,canvas->pixels,pitch,0);
                using namespace std::chrono;
                work.hudRows=!bands?canvas->h:Canvas::topRows+(keepHelp?0:Canvas::bottomRows);
                work.hudPaintUs=duration_cast<microseconds>(painted-begin).count();
                work.hudTransferUs=duration_cast<microseconds>(FrameClock::now()-painted).count();
            }
        }
        ctx->PSSetShaderResources(5,1,ui.GetAddressOf());
        ctx->PSSetShaderResources(14,1,mini.GetAddressOf());
        ctx->OMSetBlendState(alpha.Get(),nullptr,~0u);fullscreen(hud.Get());
    }
    ctx->OMSetRenderTargets(0,nullptr,nullptr);

    if(trace)trace->mark(ctx.Get(),FrameMarks::HUD);
    if(!geometry.checked)geometry.prepare(device.Get(),ctx.Get());
    if(save)shot(save);
    else if(present){
        if(frameTag)frameTag(*this);
        HRESULT hr=swap->Present(paused?0:syncInterval,0);
        if(trace){trace->afterPresent=FrameClock::now();trace->presented=hr;}
        check(hr);
    }
}
void Renderer::shot(const wchar_t* file){
    D3D11_TEXTURE2D_DESC desc{};buffer->GetDesc(&desc);
    desc.BindFlags=0;desc.MiscFlags=0;desc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;desc.Usage=D3D11_USAGE_STAGING;
    ComPtr<ID3D11Texture2D> cpu;check(device->CreateTexture2D(&desc,nullptr,&cpu));
    ctx->CopyResource(cpu.Get(),buffer.Get());
    D3D11_MAPPED_SUBRESOURCE src{};check(ctx->Map(cpu.Get(),0,D3D11_MAP_READ,0,&src));
    vector<uint8_t> pixels(width*height*3);
    for(int y=0;y<height;y++)for(int x=0;x<width;x++){
        auto p=(uint8_t*)src.pData+src.RowPitch*y+4*x;
        for(int j=0;j<3;j++)pixels[(y*width+x)*3+j]=p[2-j];
    }
    ctx->Unmap(cpu.Get(),0);
    ComPtr<IWICImagingFactory> f;check(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&f)));
    ComPtr<IWICStream> stream;check(f->CreateStream(&stream));check(stream->InitializeFromFilename(file,GENERIC_WRITE));
    ComPtr<IWICBitmapEncoder> enc;check(f->CreateEncoder(GUID_ContainerFormatPng,nullptr,&enc));check(enc->Initialize(stream.Get(),WICBitmapEncoderNoCache));
    ComPtr<IWICBitmapFrameEncode> img;check(enc->CreateNewFrame(&img,nullptr));check(img->Initialize(nullptr));check(img->SetSize(width,height));
    auto fmt=GUID_WICPixelFormat24bppBGR;check(img->SetPixelFormat(&fmt));check(img->WritePixels(height,3*width,(UINT)pixels.size(),pixels.data()));
    check(img->Commit());check(enc->Commit());
}
}
