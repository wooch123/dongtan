#include "draw.hpp"
namespace village {
static COLORREF rgb(int c){return RGB((c>>16)&255,(c>>8)&255,c&255);}
Canvas::Canvas(int width,int height):w(width),h(height){
    dc=CreateCompatibleDC(nullptr);
    BITMAPINFO b{};b.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);b.bmiHeader.biWidth=w;b.bmiHeader.biHeight=-h;
    b.bmiHeader.biPlanes=1;b.bmiHeader.biBitCount=32;b.bmiHeader.biCompression=BI_RGB;
    bmp=CreateDIBSection(dc,&b,DIB_RGB_COLORS,(void**)&pixels,nullptr,0);
    if(!bmp)throw std::runtime_error("Cannot allocate HUD");
    old=SelectObject(dc,bmp);
    SelectObject(dc,GetStockObject(NULL_PEN));SelectObject(dc,GetStockObject(DC_BRUSH));SetBkMode(dc,TRANSPARENT);
}
Canvas::~Canvas(){ SelectObject(dc,old);DeleteObject(bmp);DeleteDC(dc); }
void Canvas::rect(int x,int y,int width,int height,int c,int round){
    SetDCBrushColor(dc,rgb(c));
    if(round)RoundRect(dc,x,y,x+width+1,y+height+1,round,round);else Rectangle(dc,x,y,x+width+1,y+height+1);
}
void Canvas::oval(int x,int y,int width,int height,int c){
    SetDCBrushColor(dc,rgb(c));Ellipse(dc,x-width,y-height,x+width+1,y+height+1);
}
void Canvas::line(int x,int y,int a,int b,int c,int width){
    HPEN pen=CreatePen(PS_SOLID,width,rgb(c));auto save=SelectObject(dc,pen);
    MoveToEx(dc,x,y,nullptr);LineTo(dc,a,b);SelectObject(dc,save);DeleteObject(pen);
}
void Canvas::text(const wchar_t* txt,int x,int y,int size,int c,bool centered,int weight){
    HFONT f=CreateFontW(-size,0,0,0,weight,0,0,0,HANGEUL_CHARSET,OUT_TT_ONLY_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH,L"Noto Sans KR");
    auto save=SelectObject(dc,f);
    SetTextColor(dc,rgb(c));SetTextAlign(dc,centered?TA_CENTER:TA_LEFT);
    TextOutW(dc,x,y,txt,lstrlenW(txt));SelectObject(dc,save);DeleteObject(f);
}
// Populate the first-use glyphs for weather, lighting, pace and heading
// while the initial view is loading. The first full HUD clears this DIB.
void Canvas::prepareLabels(const World* roads){
    text(L"맑음 비 눈 낮 해 질 녘 초저녁 0123456789 FPS",8,8,16,0xffffff);
    text(L"걷기 달리기 북동남서 0123456789° · 중심에서 m",8,32,14,0xffffff);
    if(roads){
        // Use the same face and size as the street label. Include place
        // overrides as well as roads from whichever map is being loaded.
        std::wstring letters=L"메타폴리스로에코스쿨삼거리동탄남광장반석산";
        for(auto& f:roads->data)if(f.type=='R'&&f.name!="-"){
            wchar_t name[64]{};
            if(!MultiByteToWideChar(CP_UTF8,0,f.name.c_str(),-1,name,64))continue;
            for(auto c:name)if(c&&!(c>=0xd800&&c<=0xdfff)&&letters.find(c)==std::wstring::npos)
                letters+=c;
        }
        for(size_t i=0;i<letters.size();i+=16)
            text(letters.substr(i,16).c_str(),8,8,21,0xffffff);
    }
    lastHeader={};
    GdiFlush();
}
static Canvas::Header walkingHeader(const World& world,const Player& pl,bool paused,bool silent){
    Canvas::Header out;
    int angle=(int(roundf(pl.yaw/rad))%360+360)%360;
    const wchar_t* dirs[]={L"북",L"북동",L"동",L"남동",L"남",L"남서",L"서",L"북서"};
    float closest=10000;const char* label="동탄";
    for(auto& f:world.data)if(f.type=='R'&&f.name!="-"){
        float d=world.lineDistance(pl.p,f);
        if(d<closest){closest=d;label=f.name.c_str();}
    }
    float radius=pl.p.len();
    MultiByteToWideChar(CP_UTF8,0,label,-1,out.street,64);
    if(radius<24)wcscpy_s(out.street,L"메타폴리스로");
    else if((pl.p-V{77,6}).len()<24)wcscpy_s(out.street,L"에코스쿨삼거리");
    else if((pl.p-V{-82,-119}).len()<55)wcscpy_s(out.street,L"동탄남광장");
    else if(closest>48)wcscpy_s(out.street,pl.p.x>105?L"반석산":L"동탄");
    swprintf_s(out.course,L"%s %03d°   ·   중심에서 %.0f m",dirs[(angle+22)/45%8],angle,radius);
    const wchar_t* skies[]={L"맑음",L"비",L"눈"}, *times[]={L"낮",L"해 질 녘",L"초저녁"};
    if(pl.fps>0)swprintf_s(out.sky,L"%s   ·   %s      %.0f FPS",times[pl.seasonLight],skies[pl.weather],pl.fps);
    else swprintf_s(out.sky,L"%s   ·   %s       G  날씨",times[pl.seasonLight],skies[pl.weather]);
    out.pace=paused||pl.speed<=.15f?0:pl.speed>2.1f?2:1;
    out.muted=silent;
    out.edge=radius>493;
    return out;
}
// The map underneath the player is constant for the lifetime of a HUD
// canvas. Keep raw DIB pixels so alpha and the attribution still layer
// over the marker exactly as in a full repaint near the southern edge.
void Canvas::drawMap(const World& world,const Player* player){
    const int dark=0x142427,cream=0xf6f4e8,teal=0x93e6c3;
    int size=min(h-104,w-116),x=w/2,y=h/2+10;
    auto xy=[&](V p){return POINT{LONG(x+roundf(p.x*size/1000)),LONG(y-roundf(p.z*size/1000))};};
    if(player&&mapWorld==&world){
        std::copy(mapBase.begin(),mapBase.end(),pixels);
    }else{
        std::fill_n(pixels,w*h,0u);
        wchar_t txt[184]{};
        rect(x-size/2-34,y-size/2-55,size+68,size+91,dark,34);
        text(L"동탄    /    반경 500 m",x-size/2,y-size/2-44,22,cream);
        text(L"북 ↑",x+size/2-57,y-size/2-42,20,teal);
        oval(x,y,size/2,size/2,0x344c43);
        HRGN clip=CreateEllipticRgn(x-size/2,y-size/2,x+size/2,y+size/2);
        SelectClipRgn(dc,clip);
        for(auto& f:world.data)if(f.type=='W'||f.type=='B'){
            vector<POINT> p;for(V v:f.pts)p.push_back(xy(v));
            SetDCBrushColor(dc,rgb(f.type=='W'?0x5fb5cd:0x9a9c86));Polygon(dc,p.data(),int(p.size()));
        }
        for(auto& f:world.data)if(f.type=='R'||f.type=='F'){
            auto a=xy(f.pts[0]);
            for(V v:f.pts){auto b=xy(v);line(a.x,a.y,b.x,b.y,f.width>9?0xf2c67b:0xe2dbbe,max(1,int(f.width*size/1000)));a=b;}
        }
        SelectClipRgn(dc,nullptr);DeleteObject(clip);
        for(int i=0;i<9;i++){
            auto p=xy(spots[i].p);
            const int legend[9][2]={{135,20},{-213,52},{152,95},{160,-61},{-245,-55},{-92,-148},{-179,160},{-291,-110},{160,-122}};
            int x0=x+int(legend[i][0]*size/660.f),y0=y+int(legend[i][1]*size/660.f);
            x0=clamp(x0,x-size/2,x+size/2-128);
            line(p.x,p.y,x0+(legend[i][0]<0?116:0),y0,0xffda99,2);oval(p.x,p.y,4,4,0xffcf80);
            rect(x0-5,y0-14,126,28,dark,7);
            swprintf_s(txt,L"%d   %s",i+1,spots[i].name);text(txt,x0,y0-11,15,i==0?0xffcf80:cream);
        }
        if(!player){
            GdiFlush();
            std::copy_n(pixels,mapBase.size(),mapBase.begin());
            mapWorld=&world;
        }
    }
    if(player){
        auto m=xy(player->p),tip=xy(player->p+player->forward()*36),l=xy(player->p+player->forward().left()*10),r=xy(player->p-player->forward().left()*10);
        oval(m.x,m.y,10,10,dark);oval(m.x,m.y,7,7,0xff774e);
        POINT arrow[]={l,r,tip};SetDCBrushColor(dc,rgb(0xff774e));Polygon(dc,arrow,3);
    }
    text(L"1 – 9   지점 이동      M   지도 닫기      © OpenStreetMap contributors",x,y+size/2+5,14,cream,true);
}
void Canvas::prepareMap(const World& world){
    mapWorld=nullptr;
    try{mapBase.resize(size_t(w)*h);}
    catch(const std::bad_alloc&){return;} // Keep full repainting available.
    drawMap(world,nullptr);
    GdiFlush();
    lastHeader={};
}
bool Canvas::hud(const World& world,const Player& pl,bool map,bool paused,bool help,bool silent,HudUpdate update){
    if(map||paused||h<=topRows+bottomRows)update=HudUpdate::Full;
    if(map)lastHeader={};
    else{
        auto head=walkingHeader(world,pl,paused,silent);
        if(update==HudUpdate::TopIfChanged&&head==lastHeader)return false;
        lastHeader=head;
    }
    auto visibleRows=[&](auto visit){
        if(update!=HudUpdate::Full){
            visit(pixels,w*topRows);
            if(update==HudUpdate::BothEdges)visit(pixels+w*(h-bottomRows),w*bottomRows);
        }else visit(pixels,w*h);
    };
    const int dark=0x142427,cream=0xf6f4e8,teal=0x93e6c3;
    if(map)drawMap(world,&pl);
    else{
        visibleRows([](uint32_t* p,int n){std::fill_n(p,n,0u);});
        rect(24,24,244,71,dark,19);rect(39,39,3,41,teal);
        text(lastHeader.street,54,34,21,cream);
        if(lastHeader.pace){
            bool sprint=lastHeader.pace==2;
            rect(190,36,63,24,sprint?0xebbb79:0x8dcab3,10);
            text(sprint?L"달리기":L"걷기",221,38,14,0x182d2b,true);
        }
        text(lastHeader.course,54,65,14,teal);
        rect(w-220,24,196,44,dark,16);
        text(lastHeader.sky,w-122,34,16,pl.weather?0xb3dbfa:0xffd796,true);
        if(lastHeader.muted){rect(24,101,86,31,dark,12);text(L"음소거",67,105,15,cream,true);}
        if(help&&!paused&&(update==HudUpdate::Full||update==HudUpdate::BothEdges)){
            int start=w-796;
            if(start>int(min(w/1580.f,h/1080.f)*390)){
                rect(start,h-65,772,40,dark,16);
                text(L"WASD  이동    Shift  달리기    G  날씨    T  시간    M  지도    R  복귀    N  소리    H  안내    Esc  일시정지",start+386,h-56,15,cream,true);
            }else if(w>750){
                rect(w-491,h-82,467,58,dark,16);
                text(L"WASD  이동    Shift  달리기    M  지도    R  복귀    Esc  일시정지",w-257,h-76,14,cream,true);
                text(L"G  날씨      T  시간      N  소리      H  안내      F11  전체 화면",w-257,h-51,14,teal,true);
            }
        }
        if(lastHeader.edge){
            rect(w/2-104,38,208,40,dark,17);text(L"탐색 경계  ·  반경 500 m",w/2,46,17,0xffcd92,true);
        }
    }
    if(paused){
        int x=w/2,y=h/2;
        rect(x-210,y-114,420,228,dark,28);text(L"경기도 화성시   /   동탄",x,y-87,16,teal,true);
        text(L"메타폴리스로 산책",x,y-56,33,cream,true);
        text(L"클릭 또는 Enter 로 계속하기",x,y+5,19,cream,true);
        text(L"G  날씨    T  시간대    F11  전체 화면    Q  종료",x,y+45,16,teal,true);
        text(L"F9  성능 기록에 표시      F10  로그 폴더 열기",x,y+76,15,cream,true);
    }
    GdiFlush();
    visibleRows([&](uint32_t* p,int n){
        for(int i=0;i<n;i++)if(p[i])p[i]|=(p[i]==dark?0xe0000000:0xff000000);
    });
    return true;
}
}
