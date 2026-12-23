#pragma once
#include "autos.hpp"

namespace village::mobility {
// Position strokes in millimetres on one outward face. The opposite face
// needs its own reading direction, including the narrow end panels.
struct CabLettering {
    World& w;
    V center,right;
    float base;
    Paint ink;
    P at(V p)const{return {center+right*(p.x*.001f),base+p.z*.001f};}
    void line(V a,V b,float width)const{
        V edge=(b-a).unit().left()*(width*.5f);
        w.quad(at(a-edge),at(b-edge),at(b+edge),at(a+edge),ink);
    }
    void ring(V c,float r,float width)const{
        for(int i=0;i<10;++i){
            V p=dir(i*pi/5),q=dir((i+1)*pi/5);
            w.quad(at(c+p*(r-width)),at(c+p*r),at(c+q*r),at(c+q*(r-width)),ink);
        }
    }
    void taxi(float x,float y,float scale)const{
        auto bar=[&](V a,V b){line(V{x,y}+a*scale,V{x,y}+b*scale,6*scale);};
        bar({-63,35},{-35,35});bar({-49,35},{-49,0});
        bar({-28,0},{-16,36});bar({-16,36},{-4,0});bar({-24,13},{-8,13});
        bar({7,36},{30,0});bar({7,0},{30,36});bar({49,37},{49,0});
    }
    void city()const{
        // 화성
        line({-88,91},{-70,91},7);line({-99,80},{-59,80},7);
        ring({-79,62},13,7);line({-79,50},{-79,38},7);
        line({-102,36},{-48,39},8);line({-49,28},{-49,94},8);
        line({-49,61},{-35,61},8);
        line({41,58},{61,78},8);line({61,78},{61,94},8);line({61,79},{79,60},8);
        line({77,79},{91,79},8);line({91,55},{91,94},8);
        ring({70,40},15,7);
    }
    void personal()const{
        // 개인
        line({-25,139},{-4,139},6);line({-6,139},{-6,109},6);
        line({6,97},{6,145},6);line({6,121},{20,121},6);line({20,97},{20,145},6);
        ring({-9,74},14,6);line({17,52},{17,89},6);
        line({-16,37},{-16,55},6);line({-19,38},{23,38},6);
    }
};

template<class Mesh>
void cabRoof(World& w,const Mesh& mesh,V p,V u,float ground,Auto car,CabLivery livery){
    V v=u.left(),roof=p-u*.12f;
    // Sample the roof at the mount before applying the shared chassis tilt.
    // The centre of a tall estate can be lower than its two roof rails.
    constexpr int nx=5,nz=3;
    float height[nx][nz]{},peak=0;
    auto sample=[](int i,int j){return V{(i-2)*.084f,(j-1)*.060f};};
    auto local=[&](size_t i){
        P a=mesh.vertices[mesh.idx[i]].pos;
        return P{a.x*car.width,a.y*car.height,a.z*car.length+.12f};
    };
    for(size_t k=0;k+2<mesh.idx.size();k+=3){
        P a=local(k),b=local(k+1),c=local(k+2);
        if(max({a.y,b.y,c.y})<1.2f||min({a.x,b.x,c.x})>.17f||max({a.x,b.x,c.x})<-.17f||
           min({a.z,b.z,c.z})>.061f||max({a.z,b.z,c.z})<-.061f)continue;
        V e=(b-a).flat(),f=(c-a).flat();
        float area=cross(e,f);
        if(fabsf(area)<1e-9f)continue;
        for(int i=0;i<nx;++i)for(int j=0;j<nz;++j){
            V d=sample(i,j)-a.flat();
            float r=cross(d,f)/area,s=cross(e,d)/area;
            if(r<-.0001f||s<-.0001f||r+s>1.0001f)continue;
            float h=a.y+(b.y-a.y)*r+(c.y-a.y)*s;
            height[i][j]=max(height[i][j],h);
            peak=max(peak,h);
        }
    }
    if(peak<1.2f)peak=car.height;
    float base=ground+peak;
    auto foot=[&](int i,int j){
        V d=sample(i,j);
        float h=height[i][j];
        return P{roof+v*d.x+u*d.z,ground+(h<1.2f?peak-.018f:h)-.002f};
    };
    auto seal=[&](P a,P b){
        w.quad(a,b,{b.flat(),base+.010f},{a.flat(),base+.010f},{0x282c32,Steel});
    };
    for(int i=0;i<nx-1;++i){
        seal(foot(i+1,0),foot(i,0));seal(foot(i,2),foot(i+1,2));
    }
    for(int j=0;j<nz-1;++j){
        seal(foot(0,j),foot(0,j+1));seal(foot(4,j+1),foot(4,j));
    }
    w.box(roof,u,.121f,.337f,base+.010f,.005f,{0x383c41,Steel});
    w.box(roof,u,.088f,.301f,base+.015f,.019f,{0x171d28,Steel});
    bool green=livery==CabLivery::Green,yellow=livery==CabLivery::Yellow;
    Paint shell{green?0x368779u:yellow?0xf0b333u:0xe0e7edu,CarPaint};
    constexpr Paint milk{0xeff4f0,CarPaint},ink{0x172a49,CarPaint};
    // Bevel the four edges of the moulded case, leaving a narrower black
    // pedestal underneath. The green car has a two-tone face and no city row.
    constexpr V edge[]={{-.192f,.034f},{.192f,.034f},{.201f,.043f},{.201f,.178f},
                        {.192f,.187f},{-.192f,.187f},{-.201f,.178f},{-.201f,.043f}};
    auto at=[&](V d,float z){return P{roof+v*d.x+u*z,base+d.z};};
    for(int i=0;i<8;++i){
        V a=edge[i],b=edge[(i+1)%8];
        w.quad(at(a,-.065f),at(b,-.065f),at(b,.065f),at(a,.065f),shell);
    }
    for(float s:{-1.f,1.f}){
        V axis=v*s;
        for(int i=1;i<7;++i)
            w.tri(at(edge[0],s*.065f),at(edge[s>0?i:i+1],s*.065f),
                  at(edge[s>0?i+1:i],s*.065f),shell);
        CabLettering letters{w,roof+u*(s*.069f),axis,base,ink};
        if(green){
            auto q=[&](float x,float y){return P{roof+u*(s*.067f)+axis*x,base+y};};
            w.quad(q(.085f,.035f),q(.191f,.035f),q(.191f,.186f),q(.030f,.186f),milk);
            w.face(roof+u*(s*.067f)-axis*.078f,axis,.193f,base+.061f,.098f,milk);
            letters.taxi(-70,83,1.43f);
        }else{
            w.face(roof+u*(s*.067f),axis,.386f,base+.038f,.145f,milk);
            if(yellow){
                letters.taxi(6,124,1.08f);
                CabLettering city=letters;city.base+=.019f;city.city();
                CabLettering{w,roof+axis*.203f,u*(-s),base+.018f,ink}.personal();
            }else letters.taxi(8,72,2.f);
        }
    }
}
}
