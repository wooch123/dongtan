#include "streets.hpp"
#include "district.hpp"
#include "boulevard.hpp"
#include "northshops.hpp"
#include "jiseong.hpp"
#include "nojak.hpp"
#include "metagate.hpp"
#include "mallramp.hpp"
#include "mallnorth.hpp"
#include "mirae.hpp"
#include "whitearch.hpp"
#include "hanbit.hpp"
#include "estate.hpp"
namespace village {
void World::sidewalks(){
    mobility::district::walks(*this);
    mobility::boulevard::Row shops(*this);
    mobility::boulevard::pave(*this);
    mobility::northshops::paint(*this);
    mobility::hanbit::pave(*this);
    mobility::jiseong::paint(*this);
    mobility::nojak::surface(*this);
    mobility::metagate::paint(*this);
    mobility::mallramp::paint(*this);
    mobility::mallnorth::paint(*this);
    mobility::mirae::pave(*this);
    mobility::whitearch::pave(*this);
    const V E{1,0},N{0,1};
    auto tiles=[&](V start,V direction,int count,int width,bool path,bool check=true){
        V u=direction.unit(),v=u.left();
        for(int j=0;j<count;j+=4){
            V a=start+u*(j*.30f),b=start+u*(min(j+4,count)*.30f);
            V c=v*(.15f*width);
            if(path&&check&&(!clear((a+b)*.5f,.32f)||pixel((a+b)*.5f).asphalt))continue;
            select(a,1);
            auto at=[&](V p){return P{p,ground(p)+(path?.012f:.018f)};};
            quad(at(a-c),at(b-c),at(b+c),at(a+c),{path?0xe4aa2eu:0xeeb431u,path?Guide:Tactile},(b-a).len(),width*.3f);
        }
    };
    namespace lot=mobility::daeun;
    for(float x:{-11.14f,-8.08f,8.74f,12.97f})
        tiles(lot::at(x,lot::walk-1.5f),lot::north,10,1,false);
    tiles(lot::at(-9.27f,-37.6f),lot::north,74,1,true);
    tiles(lot::at(-9.27f,lot::walk+1.74f),lot::north,23,1,true);
    tiles(lot::at(-9.27f,lot::gate+5.27f),lot::north,107,1,true);
    for(const auto& c:mobility::crossings){
        int width=int((c.width-.62f)/.30f);
        for(float s:{-1.f,1.f}){
            V direction=c.u.left()*s;
            V start=c.at(s>0?c.hi:c.lo)+direction*.34f;
            tiles(start,direction,2,width,false);
            tiles(start+direction*.6f,direction,7,1,true);
            if(c.islandHi){
                V refuge=c.at(s>0?c.islandLo:c.islandHi)+direction*.28f;
                tiles(refuge,direction,2,width,false);
            }
        }
        if(c.islandHi)tiles(c.at(c.islandLo+.88f),c.u.left(),int((c.islandHi-c.islandLo-1.76f)/.30f),1,true,false);
    }
    for(int id:mobility::entries){
        auto e=mobility::entrance(*this,id);
        for(float sign:{-1.f,1.f}){
            tiles(e.at(10.46f,sign*4.19f),e.axis.left()*sign,2,6,false);
            tiles(e.at(11.36f,sign*5.13f),e.axis,int((e.length-13)/.3f),1,true);
        }
    }
    // Join the warning strips to the continuous longitudinal guides. A small
    // square of dots replaces the ridges where the direction changes.
    vector<V> nodes;
    auto connection=[&](V a,V b){
        V u=(b-a).unit();
        int count=int(roundf((b-a).len()/.3f));
        if(count>0)tiles(a,u,count,1,true);
        for(V p:{a,b}){
            if(std::none_of(nodes.begin(),nodes.end(),[&](V q){return (q-p).len()<.29f;})){
                tiles(p-E*.3f,E,2,2,false);
                nodes.push_back(p);
            }
        }
    };
    connection({-24.8f,-4.67f},{-23.46f,-4.67f});
    connection({-23.46f,-4.67f},{-23.46f,-6.43f});
    connection({3.7f,19.02f},{1.37f,19.02f});
    connection({1.37f,19.02f},{1.37f,23});
    connection({3.7f,-5.33f},{7,-5.33f});
    connection({-24.8f,19.42f},{-21.37f,19.42f});
    connection({-21.37f,19.42f},{-21.37f,23});
    for(float s:{-1.f,1.f}){
        V start={s>0?3.7f:7.f,6.88f+s*12.16f};
        tiles(start,{1,-.0128f},int(roundf((58.1f-start.x)/.3f)),1,true);
        connection({58.1f,s>0?18.35f:-5.98f},{s>0?61.4f:61.34f,s>0?18.35f:-5.98f});
        if(s>0)connection({61.4f,18.35f},{61.4f,22.1f});
        else connection({61.34f,-5.98f},{61.34f,-10.9f});
        if(s<0&&shops.end>shops.start){
            // Tie the old approach into the new line without painting
            // a second guide through the two driveways.
            V a{-157,-4.44f},b{-24.7f,-5.234f};
            V p=shops.kerb.at(shops.end,shops.guide),q=shops.kerb.at(shops.start,shops.guide);
            tiles(a,p-a,int(roundf((p-a).len()/.3f)),1,true);
            tiles(q,b-q,int(roundf((b-q).len()/.3f)),1,true);
        }else tiles({-157,7.9f+s*12.34f},{1,-.006f},441,1,true);
        tiles({-10+s*11.37f,23},N,103,1,true);
        tiles({-10+s*11.37f,54},{.145f,1},203,1,true);
        tiles({77+s*15.66f,-15},-N,212,1,true);
    }
    // Follow the southbound curb from the longitudinal guide to each door.
    namespace bay=mobility::busBay;
    for(float offset:bay::doors){
        float z=bay::doorZ(offset);
        V start{bay::guideX,z};
        tiles(start-E*.30f,E,2,2,false);
        tiles(start+E*.30f,E,9,1,true);
        tiles(start+E*3.f,E,2,5,false);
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
    for(float z:{-14.f,-25.f,-39.f,-52.f,-71.f,-84.f,-96.f,-116.f,-132.f}){
        V axis=z>-55?V{-.019f,1}.unit():V{-.099f,1}.unit();
        V p={z>-55?-9-(z+5)*.01852f:-8-(z+59)*.101f,z};
        for(float s:{-1.f,1.f}){
            V q=p+axis.left()*(s*4.08f);
            if(pixel(q).asphalt&&pixel(q+axis.left()*(s*.91f)).path)drain(q,axis);
        }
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
