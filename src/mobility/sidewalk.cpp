#include "../world.hpp"
namespace village {
void World::sidewalks(){
    const V E{1,0},N{0,1};
    auto tiles=[&](V start,V direction,int count,int width,bool path){
        V u=direction.unit(),v=u.left();
        for(int j=0;j<count;j+=4){
            V a=start+u*(j*.30f),b=start+u*(min(j+4,count)*.30f);
            V c=v*(.15f*width);
            if(path&&(!clear((a+b)*.5f,.32f)||pixel((a+b)*.5f).asphalt))continue;
            select(a,1);
            auto at=[&](V p){return P{p,ground(p)+.012f};};
            quad(at(a-c),at(b-c),at(b+c),at(a+c),{path?0xe4aa2eu:0xeeb431u,path?Guide:Tactile},(b-a).len(),width*.3f);
        }
    };
    auto crossing=[&](V p,V u,int n){
        tiles(p,u,2,n,false);
        tiles(p+u*.6f,u,6,1,true);
    };
    for(float s:{-1.f,1.f}){
        for(V p:vector<V>{{-24.8f,7.14f},{3,6.9f},{58.1f,6.17f},{-157,8},{-187,8}})
            crossing(p+N*((p.x<-179?8.19f:9.03f)*s),N*s,p.x>50?14:17);
        crossing({-10+s*8.57f,20},E*s,15);
        crossing({-9+s*4.72f,-4.34f},E*s,8);
        for(float z:{-10.9f,22.1f})crossing({77+s*12.89f,z},E*s,15);
        for(float z:{-5.f,21.f})crossing({-171+s*10.74f,z},E*s,15);
        tiles({7,6.83f+s*12.16f},{1,-.0128f},161,1,true);
        tiles({-151,7.85f+s*12.34f},{1,-.006f},407,1,true);
        tiles({-10+s*11.37f,23},N,103,1,true);
        tiles({-10+s*11.37f,54},{.145f,1},203,1,true);
        tiles({77+s*15.66f,-15},-N,212,1,true);
    }
    auto drain=[&](V p,V u){
        float y=ground(p);V v=u.left();
        Paint iron(0x63605a,Steel);
        select(p,2);
        box(p,u,.83f,.386f,y-.015f,.046f,iron);
        box(p,u,.77f,.349f,y+.031f,.003f,{0x171619});
        for(int j=0;j<=16;j++)box(p+u*((j-8)*.047f),u,.022f,.354f,y+.033f,.009f,iron);
        for(float z:{-.12f,0.f,.12f})box(p+v*z,u,.76f,.015f,y+.034f,.006f,iron);
        roadMask(p-u*.31f,p+u*.31f,.14f,2,.64f);
    };
    for(float s:{-1.f,1.f}){
        for(float x:{-149.f,-132.f,-115.f,-92.f,-71.f,-50.f,-33.f,-20.f,-.3f,9.f,23.f,39.f,52.f})
            drain({x,6.85f-x*(x>0?.012f:.006f)+s*8.53f},E);
        for(float z:{25.f,38.f,50.f,60.f,77.f,92.f})
            drain({-10+max(z-54,0.f)*.145f+s*8.03f,z},N);
    }
    // Dried leaves accumulate on the windward side of kerbs, with bare gaps.
    for(auto& f:data)if(f.type=='C'){
        for(size_t j=1;j<f.pts.size();j++){
            V a=f.pts[j-1],b=f.pts[j],u=(b-a).unit(),v=u.left();
            if(nearest({},a,b).len()>230)continue;
            for(float t=rand(.4f,2);t<(b-a).len();t+=rand(.8f,5.4f)){
                V p=a+u*t;
                if(p.len()>230)continue;
                select(p,2);
                int n=int(rand(2,12));
                for(int k=0;k<n;k++){
                    V m=p+u*rand(-.68f,.68f)+v*rand(-.78f,.78f);
                    if(!clear(m,.08f))continue;
                    float y=ground(m)+rand(.014f,.026f);
                    V major=dir(rand(0,6.28f))*rand(.029f,.077f),minor=major.left()*rand(.21f,.5f);
                    Paint c(choose({0x846239,0xaf883f,0x885838,0xbba760,0x66612e,0x655236,0x6f7336}));
                    for(float side:{-1.f,1.f}){
                        P a{m-major,y+.003f},b{m+major,y},tip{m+minor*side,y+rand(.004f,.024f)};
                        quad(a,tip-P{major*.47f,0},tip+P{major*.32f,0},b,c);
                    }
                }
            }
        }
    }
}

void World::speedLimits(){
    const V E{1,0},N{0,1};
    // Oval speed stencils, stretched along each lane for recognition at eye level.
    auto limit=[&](V p,V u){
        V v=-u.left();
        auto stroke=[&](V a,V b){marking(p+v*a.x+u*a.z,p+v*b.x+u*b.z,.133f);};
        auto arc=[&](V o,V radius,float a,float b,int count){
            V prev;
            for(int j=0;j<=count;j++){
                float t=a+(b-a)*j/count;V pt=o+V{radius.x*cosf(t),radius.z*sinf(t)};
                if(j)stroke(prev,pt);prev=pt;
            }
        };
        arc({.39f,0},{.264f,.965f},0,2*pi,26);
        for(float s:{-1.f,1.f})arc({-.38f,s*.48f},{.285f,.476f},s*(-.51f*pi),s*.89f*pi,16);
        arc({},{1.102f,1.93f},0,2*pi,40);
    };
    limit({-46,10.66f},-E);limit({-66,4.08f},E);
    limit({-12.18f,44},-N);limit({31,8.75f},-E);
}
}
