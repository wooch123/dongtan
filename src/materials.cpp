#include "draw.hpp"
#include <wincodec.h>
#include <DirectXPackedVector.h>
#include <functional>
#include <future>
#include <thread>
namespace village {
using namespace DirectX::PackedVector;
static void checkMaterial(HRESULT v,int line){
    if(FAILED(v)){char error[160];sprintf_s(error,"Material initialization failed at materials.cpp %d (HRESULT 0x%08X)",line,(unsigned)v);throw std::runtime_error(error);}
}
#define ok(v) checkMaterial((v),__LINE__)
using Bitmap=vector<uint32_t>;
static Bitmap readImage(IWICImagingFactory* wic,const std::string& name,int size,int height=0){
    bool isRoom=height>0;if(!height)height=size;
    ComPtr<IWICBitmapDecoder> decoder;
    std::ifstream in((isRoom?"assets/rooms/":"assets/surfaces/")+name+(name=="dongtan-posters"||name=="residents"||name=="corner_market"?".png":".jpg"),std::ios::binary|std::ios::ate);
    if(!in)throw std::runtime_error("Missing texture "+name);
    vector<BYTE> data(size_t(in.tellg()));in.seekg(0);in.read((char*)data.data(),data.size());
    ComPtr<IWICStream> stream;ok(wic->CreateStream(&stream));ok(stream->InitializeFromMemory(data.data(),DWORD(data.size())));
    ok(wic->CreateDecoderFromStream(stream.Get(),nullptr,WICDecodeMetadataCacheOnDemand,&decoder));
    ComPtr<IWICBitmapFrameDecode> src;ok(decoder->GetFrame(0,&src));
    ComPtr<IWICBitmapScaler> sc;ok(wic->CreateBitmapScaler(&sc));ok(sc->Initialize(src.Get(),size,height,WICBitmapInterpolationModeLinear));
    ComPtr<IWICFormatConverter> rgba;ok(wic->CreateFormatConverter(&rgba));
    ok(rgba->Initialize(sc.Get(),GUID_WICPixelFormat32bppRGBA,WICBitmapDitherTypeNone,nullptr,0,WICBitmapPaletteTypeCustom));
    Bitmap result(size*height);
    ok(rgba->CopyPixels(nullptr,size*4,size*height*4,(BYTE*)result.data()));return result;
}
// Radiance RGBE scanlines, converted once to a floating-point sky map.
static vector<XMFLOAT3PK> readSky(const char* path){
    std::ifstream in(path,std::ios::binary);
    std::string line;
    while(std::getline(in,line)&&!line.empty()){}
    std::getline(in,line);
    if(line!="-Y 2048 +X 4096")throw std::runtime_error("Missing or unexpected sky.hdr");
    constexpr int W=4096,H=2048;
    vector<XMFLOAT3PK> dst(W*H);vector<uint8_t> row(4*W);
    for(int y=0;y<H;y++){
        if(in.get()!=2||in.get()!=2||in.get()!=16||in.get()!=0)throw std::runtime_error("Invalid RGBE header");
        int x=0;
        while(x<W*4){
            int c=in.get(),n=c>128?c-128:c;
            if(n<=0||x+n>W*4)throw std::runtime_error("Invalid RGBE packet");
            if(c>128)std::fill_n(row.data()+x,n,(uint8_t)in.get());else in.read((char*)&row[x],n);x+=n;
        }
        for(int i=0;i<W;i++){
            float f=ldexpf(1.f,int(row[3*W+i])-136);
            dst[y*W+i]=XMFLOAT3PK(row[i]*f,row[i+W]*f,row[i+2*W]*f);
        }
    }
    return dst;
}
// Build twig textures from individual scanned leaves. The first channel group contains
// premultiplied albedo so that transparent texels do not darken distant leaf edges.
static Bitmap foliage(IWICImagingFactory* wic,int type){
    constexpr int n=1024;
    Bitmap dst(n*n);
    std::mt19937 r(8797+type);
    auto rand=[&](float l,float h){return l+(h-l)*(r()>>8)*(1.f/16777216);};
    auto pack=[](float a,float b,float c){return 0xff000000u|(uint32_t)clamp(a,0.f,255.f)|((uint32_t)clamp(b,0.f,255.f)<<8)|((uint32_t)clamp(c,0.f,255.f)<<16);};
    auto segment=[&](V p,V q,float rad,uint32_t col){
        for(int y=max(0,int(min(p.z,q.z)-rad));y<=min(n-1,int(max(p.z,q.z)+rad));y++)
            for(int x=max(0,int(min(p.x,q.x)-rad));x<=min(n-1,int(max(p.x,q.x)+rad));x++){
                V a={float(x),float(y)};if((a-nearest(a,p,q)).len()<rad)dst[y*n+x]=col;
            }
    };
    if(type==3){
        for(int j=0;j<268;j++){
            float x=rand(123,901),dx=clamp(rand(-256,256),61-x,959-x),height=rand(184,782)*(1-.77f*fabsf(x-512)/512);
            float span=rand(2.4f,8.7f),k=rand(.67f,1.2f),gold=rand(0,1);
            V a={x,1024};
            for(int i=1;i<=8;i++){
                float t=i/8.f;V b={x+dx*t*t,1024-height*(1.27f*t-.27f*t*t)};
                float c=k*(.46f+.54f*t);segment(a,b,span*(1.04f-t)+.47f,pack((106+gold*78)*c,(144+gold*40)*c,(52+gold*47)*c));a=b;
            }
            if(j%9==0)segment(a,a+V{dx*.12f,-62},4.6f,pack(213*k,192*k,125*k));
        }
        return dst;
    }
    bool airy=type>=4;
    if(airy)type-=4;
    auto prefix=type==2?"jacaranda_tree":"island_tree_02";
    auto img=readImage(wic,std::string(prefix)+"_diff",n),mask=readImage(wic,std::string(prefix)+"_alpha",n);
    auto leaf=[&](V p,float angle,float length,float tint){
        float width=length*rand(.26f,.55f);
        V up=dir(angle),side=up.left(),c=p+up*(length*.5f);
        int j=int(r()%5);
        float centers[]={.079f,.247f,.421f,.59f,.755f};
        for(int y=max(0,int(c.z-length*.6f));y<min(n,int(c.z+length*.6f));y++)
            for(int x=max(0,int(c.x-length*.6f));x<min(n,int(c.x+length*.6f));x++){
                V a=V{float(x),float(y)}-c;
                float u=dot(a,side)/width,v=.5f-dot(a,up)/length;
                if(fabsf(u)>.5f||v<0||v>=1)continue;
                int xx=int(n*(centers[j]+u*.149f)),yy=int(n*v*.422f);
                if(type==2){xx=int(n*(.149f+.85f*(1-v)));yy=int(n*(.248f+u*.452f));}
                int idx=yy*n+xx;
                if((mask[idx]&255)<112)continue;
                auto s=img[idx];float a1=((s>>8)&255)*tint;
                dst[y*n+x]=pack(a1*(type==1?.69f:.82f),a1,a1*.415f);
            }
    };
    std::function<void(V,float,float,int)> twig;
    twig=[&](V start,float a,float length,int level){
        int nseg=airy?(level?4:3):(level?6:5);
        for(int i=0;i<nseg;i++){
            a+=rand(-.157f,.157f);V q=start+dir(a)*(length/nseg);
            float t=(i+.5f)/nseg;
            segment(start,q,1.f+length*.012f*(1-t*.72f),pack(84,67,41));
            if(level){
                for(int side:{1,-1})twig(q,a+side*rand(.52f,1.21f),length*rand(.35f,.51f)*(1-.48f*t),level-1);
            }else{
                for(int side:{1,-1})leaf(q,a+side*rand(.43f,1.35f),(airy?rand(71,124):rand(54,107))*(type==2?1.46f:.88f),rand(.8f,1.68f));
            }
            start=q;
        }
        if(!level)leaf(start,a,85,1.57f);
    };
    twig({511,995},-pi*.5f,706,2);
    return dst;
}
// Decode independent layers concurrently, keeping all D3D11 immediate-context
// calls on the render thread. Each worker owns its WIC apartment and factory.
template<typename Read>
static void streamLayers(ID3D11DeviceContext* ctx,ID3D11Texture2D* image,const D3D11_TEXTURE2D_DESC& desc,Read read){
    UINT workers=clamp(std::thread::hardware_concurrency()/2,2u,6u);
    workers=min(workers,desc.ArraySize);
    std::array<std::future<Bitmap>,6> slots;
    auto decode=[&](UINT j){
        ok(CoInitializeEx(nullptr,COINIT_MULTITHREADED));
        struct Scope {~Scope(){CoUninitialize();}} scope;
        ComPtr<IWICImagingFactory> wic;
        ok(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&wic)));
        return read(wic.Get(),j);
    };
    for(UINT j=0;j<workers;j++)slots[j]=std::async(std::launch::async,decode,j);
    for(UINT j=0;j<desc.ArraySize;j++){
        auto& slot=slots[j%workers];
        auto pixels=slot.get();
        if(j+workers<desc.ArraySize)slot=std::async(std::launch::async,decode,j+workers);
        ctx->UpdateSubresource(image,j*desc.MipLevels,nullptr,pixels.data(),desc.Width*4,0);
    }
}
void Renderer::loadMaterials(){
    ComPtr<IWICImagingFactory> wic;ok(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&wic)));
    for(int i=0;i<4;i++){
        const int side=i>=2||compactTextures?1024:2048,layers=i==3?6:24;
        D3D11_TEXTURE2D_DESC t{};t.Width=t.Height=side;t.ArraySize=layers;t.SampleDesc.Count=1;
        t.Format=DXGI_FORMAT_R8G8B8A8_UNORM;t.BindFlags=D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_RENDER_TARGET;
        t.MiscFlags=D3D11_RESOURCE_MISC_GENERATE_MIPS;
        ComPtr<ID3D11Texture2D> img;ok(device->CreateTexture2D(&t,nullptr,&img));img->GetDesc(&t);
        auto& srv=i==3?leaves:mats[i];
        ok(device->CreateShaderResourceView(img.Get(),nullptr,&srv));
        streamLayers(ctx.Get(),img.Get(),t,[=](IWICImagingFactory* decoder,UINT j){
            char name[32];sprintf_s(name,"%02u-%d",j,i);
            return i==3?foliage(decoder,j):readImage(decoder,name,side);
        });
        ctx->GenerateMips(srv.Get());
    }
    {
        auto pixels=readImage(wic.Get(),"dongtan-posters",1536);
        texture(posters,1536,1536,DXGI_FORMAT_R8G8B8A8_UNORM,pixels.data(),1536*4);
    }
    {
        auto pixels=readImage(wic.Get(),"residents",1280);
        texture(portraits,1280,1280,DXGI_FORMAT_R8G8B8A8_UNORM,pixels.data(),1280*4);
    }
    // Image-based shop interiors, filtered in linear colour space.
    {
        const char* names[]={"phone_shop","comfy_cafe","warm_restaurant","decor_shop","gear_store","newman_lobby","witsand_woolshop","hotel_room","billiard_hall","cinema_lobby","corner_market"};
        UINT side=compactTextures?1536:3072;
        D3D11_TEXTURE2D_DESC t{};t.Width=side;t.Height=side/2;t.ArraySize=UINT(std::size(names));t.SampleDesc.Count=1;
        t.Format=DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;t.BindFlags=D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_RENDER_TARGET;
        t.MiscFlags=D3D11_RESOURCE_MISC_GENERATE_MIPS;
        ComPtr<ID3D11Texture2D> img;ok(device->CreateTexture2D(&t,nullptr,&img));img->GetDesc(&t);
        ok(device->CreateShaderResourceView(img.Get(),nullptr,&rooms));
        streamLayers(ctx.Get(),img.Get(),t,[&](IWICImagingFactory* decoder,UINT j){
            return readImage(decoder,names[j],int(side),int(side/2));
        });
        ctx->GenerateMips(rooms.Get());
    }
    auto pixels=readSky("assets/surfaces/sky.hdr");
    texture(hdri,4096,2048,DXGI_FORMAT_R11G11B10_FLOAT,pixels.data(),4096*4);
    pixels=readSky("assets/surfaces/dusk.hdr");
    texture(evening,4096,2048,DXGI_FORMAT_R11G11B10_FLOAT,pixels.data(),4096*4);
}
void Renderer::colorBuffer(int w,int h,DXGI_FORMAT fmt,ComPtr<ID3D11RenderTargetView>& rt,ComPtr<ID3D11ShaderResourceView>& srv){
    D3D11_TEXTURE2D_DESC t{};t.Width=w;t.Height=h;t.Format=fmt;t.SampleDesc.Count=t.ArraySize=t.MipLevels=1;
    t.BindFlags=D3D11_BIND_RENDER_TARGET|D3D11_BIND_SHADER_RESOURCE;
    ComPtr<ID3D11Texture2D> img;ok(device->CreateTexture2D(&t,nullptr,&img));
    ok(device->CreateRenderTargetView(img.Get(),nullptr,rt.ReleaseAndGetAddressOf()));
    ok(device->CreateShaderResourceView(img.Get(),nullptr,srv.ReleaseAndGetAddressOf()));
}
void Renderer::makeCube(){
    D3D11_TEXTURE2D_DESC t{};t.Width=t.Height=320;t.ArraySize=6;t.SampleDesc.Count=1;
    t.Format=DXGI_FORMAT_R11G11B10_FLOAT;t.BindFlags=D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_RENDER_TARGET;
    t.MiscFlags=D3D11_RESOURCE_MISC_GENERATE_MIPS|D3D11_RESOURCE_MISC_TEXTURECUBE;
    for(int index=0;index<2;index++){
    ComPtr<ID3D11Texture2D> img;ok(device->CreateTexture2D(&t,nullptr,&img));
    D3D11_SHADER_RESOURCE_VIEW_DESC s{};s.Format=t.Format;s.ViewDimension=D3D11_SRV_DIMENSION_TEXTURECUBE;
    s.TextureCube.MipLevels=UINT(-1);ok(device->CreateShaderResourceView(img.Get(),&s,&env[index]));
    for(int i=0;i<6;i++){
        D3D11_RENDER_TARGET_VIEW_DESC r{};r.Format=t.Format;r.ViewDimension=D3D11_RTV_DIMENSION_TEXTURE2DARRAY;
        r.Texture2DArray.FirstArraySlice=i;r.Texture2DArray.ArraySize=1;
        ok(device->CreateRenderTargetView(img.Get(),&r,&faces[index][i]));
    }
    }
    depth(cubeZ,320,320,true);
}
}
