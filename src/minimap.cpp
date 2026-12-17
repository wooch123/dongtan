#include "draw.hpp"

namespace village {
// North-up basemap, in the same metre grid as the ground renderer. Only
// static features are baked here. The final crop and pointer run at display rate.
void Canvas::chart(const World& world){
    const float px=w/1280.f;
    auto rgb=[](int c){return RGB(c>>16,(c>>8)&255,c&255);};
    auto xy=[&](V p){return POINT{long(lroundf(w*.5f+p.x*px)),long(lroundf(h*.5f-p.z*px))};};
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        Pixel sample=world.mask[(h-1-y)*(maskN/h)*maskN+x*(maskN/w)];
        uint32_t color=sample.asphalt?0xa6b0b1:sample.path?0x495960:0x234f47;
        pixels[y*w+x]=color;
    }
    for(auto& f:world.data)if(f.type=='W'||f.type=='C'||f.type=='F'){
        vector<POINT> path;
        for(V p:f.pts)path.push_back(xy(p));
        if(f.type=='W'){
            SetDCBrushColor(dc,RGB(44,108,139));
            Polygon(dc,path.data(),int(path.size()));
        }else{
            HPEN pen=CreatePen(PS_SOLID,f.type=='C'?2:4,rgb(f.type=='C'?0xd5dcda:0x72948a));
            auto back=SelectObject(dc,pen);Polyline(dc,path.data(),int(path.size()));SelectObject(dc,back);DeleteObject(pen);
        }
    }
    for(auto& f:world.data)if(f.type=='B'){
        vector<POINT> outline;
        for(V p:f.pts)outline.push_back(xy(p));
        SetDCBrushColor(dc,rgb(f.levels>=12?0x162833:f.levels<=3?0x293d47:0x20333f));
        HPEN pen=CreatePen(PS_SOLID,2,rgb(0x718186));
        auto save=SelectObject(dc,pen);
        Polygon(dc,outline.data(),int(outline.size()));
        SelectObject(dc,save);DeleteObject(pen);
    }
    auto median=[&](V p,V q,int c,float width){
        POINT a=xy(p),b=xy(q);
        line(a.x,a.y,b.x,b.y,c,max(1,int(width*px)));
    };
    median({-31,7.15f},{-130,7.68f},0x366556,3.24f);
    median({7,6.78f},{51,6.23f},0x536366,.73f);
    median({-10,24},{-10,54},0x536366,.77f);
    median({-10,54},{0,123},0x536366,.77f);
    auto zebra=[&](V p,V u,float d){
        for(float t=-d+1;t<d;t+=2.f)
            median(p+u*t-u.left()*2.4f,p+u*t+u.left()*2.4f,0xebeeda,.94f);
    };
    for(auto p:vector<V>{{-24.8f,7.15f},{3,6.9f},{58.1f,6.17f},{-157,8},{-187,8}})zebra(p,{0,1},8.4f);
    for(auto p:vector<V>{{-10,20},{-9,-4.15f},{-171,21},{-171,-5},{77,22.1f},{77,-10.9f}})
        zebra(p,{1,0},p.x>0?12.f:p.z<0&&p.x>-20?4.f:8.f);
    auto label=[&](V p,const wchar_t* caption,int color=0xf3f3ea){
        POINT a=xy(p);int fs=int(7.75f*px),stroke=max(1,int(px*.68f));
        for(int x:{-1,0,1})for(int y:{-1,0,1})if(x||y)
            text(caption,a.x+x*stroke,a.y+y*stroke-fs/2,fs,0x16232d,true,700);
        text(caption,a.x,a.y-fs/2,fs,color,true,700);
    };
    label({-38,38},L"신라스테이");
    label({27,31},L"스타프라자");
    label({24,-23},L"파라곤");
    label({-43,-28},L"주차장",0xb3d9ef);
    label({109,45},L"반석산",0xc4f4cd);
    label({77,-66},L"노작로",0xf9dfaa);
    label({-90,7.52f},L"메타폴리스로",0xffe3ae);
    label({-10,86},L"동탄중심상가1길",0xffe3ae);
    label({-82,-115},L"동탄남광장");
    label({-170,53},L"동탄반석로",0xffe3ae);
    label({-255,9},L"메타폴리스로",0xffe3ae);
    label({-305,46},L"메타폴리스");
    for(auto& f:world.data)if(f.type=='S'){
        auto p=xy(f.pts[0]);
        int r=int(px*3);
        rect(p.x-r,p.y-r,2*r,2*r,0x269ae8,4);
        rect(p.x-r/2,p.y-r/2,r,r,0xeaf9ff);
    }
    GdiFlush();
}
}
