#pragma once
#include "mesh.hpp"
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include <memory>
#include <chrono>
namespace village {
using Microsoft::WRL::ComPtr;
using namespace DirectX;
struct Canvas {
    HDC dc;
    HBITMAP bmp;
    HGDIOBJ old;
    int w,h;
    uint32_t* pixels=nullptr;
    Canvas(int width,int height);
    ~Canvas();
    void rect(int x,int y,int w,int h,int color,int round=0);
    void line(int x,int y,int a,int b,int c,int width=1);
    void oval(int x,int y,int w,int h,int c);
    void text(const wchar_t* txt,int x,int y,int size,int c,bool centered=false,int weight=600);
    void signs();
    void chart(const World&);
    void prepareLabels(const World* roads=nullptr);
    // The world is immutable after build, and resize creates a new canvas.
    const World* mapWorld=nullptr;
    vector<uint32_t> mapBase;
    void drawMap(const World&,const Player*);
    void prepareMap(const World&);
    // The walking overlay ends at y=132; help starts at h-82. Include room
    // for glyphs and decorations. Keep the same row limits for GPU copies.
    static constexpr int topRows=160,bottomRows=100;
    // Compare what will be drawn, including the rounded numbers. Movement
    // within a metre or a small FPS change need not change a single pixel.
    struct Header {
        wchar_t street[64]{},course[96]{},sky[96]{};
        int pace=0;
        bool muted=false,edge=false;
        bool operator==(const Header&)const=default;
    } lastHeader;
    enum class HudUpdate { Full, BothEdges, Top, TopIfChanged };
    bool hud(const World&,const Player&,bool map,bool paused,bool help,bool silent,HudUpdate update=HudUpdate::Full);
};
struct Frame {
    XMMATRIX view,localLight,farLight,mobileLight;
    XMFLOAT4 eye,look,horiz,vert,sun,pass,viewport,probeMix,navigation;
    XMFLOAT4 lampsInMotion[16],feet[16],traceArea;
};
struct Depth {
    ComPtr<ID3D11DepthStencilView> dsv;
    ComPtr<ID3D11ShaderResourceView> srv;
};
// CPU submission boundaries for the same passes as the optional GPU samples.
using FrameClock=std::chrono::steady_clock;
struct FrameMarks {
    enum Pass { Begin, Shadows, Environment, Mirror, Facades, Props, GroundPass, PlantPass, Actors, SkyPass, Scene, Post, HUD, Count };
    FrameClock::time_point cpu[Count]{},afterPresent{};
    // Extra CPU boundaries only. Keep the original GPU query slots intact.
    enum Preparation { Setup, Tailoring, Upload, Imprints, FixedDepth, MobileDepth, PrepareCount };
    FrameClock::time_point prep[PrepareCount]{};
    void finish(Preparation i){prep[i]=FrameClock::now();}
    ID3D11Query* period=nullptr;
    ID3D11Query* stamp[Count]{};
    bool shadowRefresh=false,hudUpload=false;
    int cubeFaces=0;
    HRESULT presented=S_OK;
    void mark(ID3D11DeviceContext* ctx,Pass i){
        cpu[i]=FrameClock::now();
        if(!period)return;
        if(i==Begin)ctx->Begin(period);
        ctx->End(stamp[i]);
        if(i==HUD)ctx->End(period);
    }
};
void packShaders();
struct Renderer{
    HWND window{};
    UINT syncInterval=0;
    void (*frameTag)(Renderer&){}; // Optional QA marker on this swap chain only.
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<IDXGISwapChain> swap;
    ComPtr<ID3D11RenderTargetView> target,display,reflected,occlusion,brightPass,faces[2][6];
    ComPtr<ID3D11ShaderResourceView> mats[3],hdri,scene,reflection,ao,env[2],leaves,evening,lamps,rooms,posters,glare;
    ComPtr<ID3D11Texture2D> resolved;
    ComPtr<ID3D11BlendState> coverage;
    ComPtr<ID3D11Texture2D> surface,buffer;
    ComPtr<ID3D11RasterizerState> raster;
    ComPtr<ID3D11DepthStencilState> ignoreZ,readZ;
    ComPtr<ID3D11BlendState> alpha;
    ComPtr<ID3D11Buffer> constants;
    SceneMesh geometry;
    ComPtr<ID3D11InputLayout> layout,instances;
    ComPtr<ID3D11VertexShader> instanceVS,instanceShadow;
    ComPtr<ID3D11Buffer> transforms,walkerVB,walkerIB;
    Batch walkerMesh;
    static constexpr int traceSize=1536;
    ComPtr<ID3D11ShaderResourceView> trackMap;
    ComPtr<ID3D11Texture2D> trackTexture;
    vector<unsigned char> powder;
    struct Contact {V p,u;float weight;};
    vector<Contact> steps;
    V snowAt;
    float lastSnow=-1,fillTime=0,strideAt=0;
    bool sideStep=false;
    void imprints(const World&,const Player&,float);
    size_t walkerVertices=0,walkerIndices=0;
    void pedestrians(const World&,const Player&,float,FrameMarks*);
    void drawWalkers();
    static constexpr int maxInstances=4096;
    void companions(const World&,V,int,const XMFLOAT4*);
    ComPtr<ID3D11VertexShader> vs,shadow,screen,fall;
    ComPtr<ID3D11PixelShader> material[GroupCount],streetLite,sky,hud,finalPS,aoPS,aoSingle,shadowPS,fallPS,glarePS;
    void bindMaterial(int group,bool mainView);
    ComPtr<ID3D11SamplerState> samplers[4];
    ComPtr<ID3D11ShaderResourceView> terrain,groundLevels,labels,noise,ui,mini,portraits;
    ComPtr<ID3D11Texture2D> dynamic;
    Depth zbuf,local,cubeZ,mirrorZ,overhead,mobile;
    // The far cascade contains only immutable geometry. The three sun
    // directions are discrete. Keep the corresponding matrices together.
    struct SunMap {Depth depth;XMMATRIX matrix;int light=-1;};
    std::array<SunMap,3> sunMaps;
    bool cacheSun=false;
    struct RenderWork {
        int farBakes=0,localBakes=0,faces=0;
        unsigned staticTriangles=0,culledTriangles=0,instanceTriangles=0;
        bool cut=false,changed=false;
        int hudRows=0;
        int64_t hudPaintUs=0,hudTransferUs=0;
    } work;
    bool stagedLighting=true;
    ComPtr<ID3D11ShaderResourceView> ambient;
    void daylight(const World&);
    std::unique_ptr<Canvas> canvas;
    bool fullHudUpload=false,reuseHelp=true,prepareRoads=true,reuseHeader=true;
    int width=0,height=0,samples=4,scale=1,fullSamples=4;
    int renderWidth=0,renderHeight=0,percent=100;
    // Pixel scaling by itself does not reduce instance or vertex work.
    bool reducedGeometry()const{return economy&&percent<=70&&!supersample;}
    void quality(bool light,int resolution=100);
    bool supersample=false,silent=false,economy=false,minimal=false;
    int lastWeather=-1;
    V lightAt{4000,5000};
    int lastLight=-1;
    float probeFade=.575f;
    bool skyProbe=false;
    int probeIndex=0;
    int uiKey=-1,probeFace=6;
    V updatingAt;
    float uiTime=-1;
    float lastProbe=-1,lastView=-1;
    V probeAt{4000,5000};
    Frame frame{};
    std::wstring adapter;
    HRESULT preferredResult=E_NOINTERFACE;
    bool preferredUsed=false,lowMemoryStart=false,compactTextures=false;
    int64_t startupUsage=-1;
    static constexpr bool preferCompact(uint64_t capacity,int64_t used){
        // Conservative margin for the full texture set, MSAA and other apps.
        // Keep the previous default when the Windows counter is unavailable.
        if(used<0||!capacity)return false;
        const uint64_t occupied=uint64_t(used);
        return occupied>=capacity/2 && (occupied>=capacity||capacity-occupied<6ull*1024*1024*1024);
    }
    size_t triangles=0;
    void init(HWND,World&,void (*onDevice)(Renderer&)=nullptr);
    void loadMaterials();
    void colorBuffer(int w,int h,DXGI_FORMAT,ComPtr<ID3D11RenderTargetView>&,ComPtr<ID3D11ShaderResourceView>&);
    void makeCube();
    void resize(int,int);
    bool prepareMap(const World&);
    void depth(Depth&,int,int,bool);
    void texture(ComPtr<ID3D11ShaderResourceView>&,int,int,DXGI_FORMAT,void*,int);
    void render(World&,const Player&,float,bool,bool,bool,bool,const wchar_t* save=nullptr,float altitude=0,bool present=true,FrameMarks* trace=nullptr);
    void draw(const World&,V,int,FrameMarks* trace=nullptr);
    void shot(const wchar_t*);
};
}
