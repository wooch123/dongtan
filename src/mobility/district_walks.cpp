#include "district.hpp"
#include "frontage.hpp"
#include "market.hpp"
#include "metagate.hpp"
#include "mallramp.hpp"
#include "streets.hpp"

namespace village::mobility::district {
namespace {
void crossing(World& w,const Walkway& link){
    Axis r=link.r;
    int count=int(floorf(2*link.half/.89f));
    float width=link.width*.5f;
    for(int i=0;i<count;i++){
        float d=(i-(count-1)*.5f)*.89f;
        for(float s:{1.f,-1.f})
            surface(w,r.at(s*.112f,d),r.at(s*width,d),.436f,ivory,.031f);
    }
    for(float s:{-1.f,1.f}){
        V p=r.at(0,s*(link.half+.58f)),v=r.u.left()*s;
        // Jiseong's curved return has a shorter pad set back from the bend.
        bool corner=w.localBuildings && &link==&stationNorth && s<0;
        if(!corner&&!w.pixel(p).asphalt){
            w.select(p,1);
            auto pt=[&](float x,float z){V a=p+r.u*x+v*z;return P{a,w.ground(a)+.027f};};
            for(int j=-3;j<3;j++){
                float x=j*.6f;
                w.quad(pt(x,-.3f),pt(x+.6f,-.3f),pt(x+.6f,.3f),pt(x,.3f),{0xe7b24b,Tactile},.6f,.6f);
            }
        }
        // Both station approaches have asymmetric stop bars on the local map.
        bool station=&link==&stationEast||(&link==&stationNorth&&w.localBuildings);
        if(!station&&(!link.side||link.side==s)){
            float stop=s*(width+1.18f);
            float edge=s*(link.half-.35f);
            w.marking(r.at(stop,link.side?-edge:s*.27f),r.at(stop,edge),.326f,ivory);
        }
    }
}

// On the park side of Nojak-ro the red strip is on the outer edge,
// behind a grey walkway with a continuous tactile guide.
void promenade(World& w,int id,float offset,const vector<frontage::Drive>& drives={}){
    const auto& path=w.find(id).pts;
    metagate::Entry tower(w);
    mallramp::Mouth mall(w);
    for(size_t i=1;i<path.size();++i){
        V a=path[i-1],b=path[i],u=(b-a).unit(),v=u.left();
        if(nearest({},a,b).len()>508)continue;
        float length=(b-a).len();
        int n=int(ceilf(length/1.8f));
        for(int j=0;j<n;j++){
            V p=a+u*(length*j/n),q=a+u*(length*(j+1)/n);
            V center=(p+q)*.5f;
            if(center.len()>510||w.pixel(center).asphalt||!w.pixel(center).path)continue;
            if(id==1270&&w.localBuildings){
                if(tower.replaces(center))continue;
                float z=mall.west(center);
                if(z> -67&&z<38&&fabsf(mall.into(center)-15)<7)continue;
            }
            if(std::any_of(drives.begin(),drives.end(),[&](auto& d){return d.covers(center);}))continue;
            if(!w.pixel(center+v*offset).asphalt)
                surface(w,p+v*offset,q+v*offset,1.35f,0x99594f);
            V d=-v*(offset*.48f);
            auto at=[&](V a){return P{a+d,w.ground(a+d)+.021f};};
            if(w.pixel(center+d).asphalt||!w.clear(center+d,.215f))continue;
            w.select(center,1);
            w.quad(at(p-v*.148f),at(q-v*.148f),at(q+v*.148f),at(p+v*.148f),
                   {0xe2ae41,Guide},(q-p).len(),.3f);
        }
    }
}
void trail(World& w,int id,bool forest){
    const auto& pts=w.find(id).pts;
    for(size_t i=1;i<pts.size();++i){
        V a=pts[i-1],b=pts[i],u=(b-a).unit(),v=u.left();
        float len=(a-b).len();
        if(nearest({},a,b).len()>502||len<.44f)continue;
        int n=int(ceilf(len/1.05f));
        for(int j=0;j<n;j++){
            V p=a+u*((j+.5f)*len/n);
            if(p.len()>506||w.pixel(p).asphalt)continue;
            float slope=fabsf(w.ground(p+u*.5f)-w.ground(p-u*.5f));
            // Exposed earth on the hillside, a defined grass edge on the
            // level picnic path. Cross-drains follow steeper pitches only.
            if(forest){
                w.select(p,1);
                for(int t=-1;t<=1;t++){
                    auto pt=[&](float x,float z){
                        float along=(j+.5f+x)*len/n;
                        V base=a+u*along;
                        float wave=sinf(along*pi/len);
                        float shift=wave*(.163f*sinf(along*.83f)+.158f*sinf(along*.39f));
                        float span=.97f+.11f*sinf(along*2.54f)+.075f*cosf(along*.818f);
                        V q=base+v*(shift+(.53f*t+z)*span);
                        return P{q,w.ground(q)+.022f};
                    };
                    uint32_t color=t?(j%3?0x685b43u:0x716145u):(j%5?0x837052u:0x80694du);
                    w.quad(pt(-.5f,-.265f),pt(.5f,-.265f),pt(.5f,.265f),pt(-.5f,.265f),
                           {color,RoadPaint});
                }
                if(slope>.104f&&j%3==0){
                    for(int t=-3;t<=3;t++){
                        V k=p+v*(t*.218f);
                        w.box(k,v,.219f,.113f,w.ground(k)-.034f,.112f,{0x725740,Wood});
                    }
                }
            }else for(float sign:{-1.f,1.f}){
                V c=p+v*(sign*1.07f);
                w.select(c,1);
                w.box(c,u,len/n-.009f,.112f,w.ground(c)-.055f,.134f,{0xb9b39f,Granite});
            }
        }
    }
}

// The road is narrow here. Keep the tactile routes parallel to the
// storefronts and set the guard posts back from the dropped crossing.
void plazaPassage(World& w){
    auto r=plazaWalk;
    for(float side:{-1.f,1.f}){
        auto at=[&](float x,float z){return r.at(x,side*(3.29f+z));};
        auto panel=[&](float x,float z,float width,float depth,Paint material,float h){
            auto pt=[&](float i,float j){
                V p=at(x+i*width,z+side*j*depth);return P{p,w.ground(p)+h};
            };
            w.select(at(x,z),1);
            w.quad(pt(-.5f,-.5f),pt(.5f,-.5f),pt(.5f,.5f),pt(-.5f,.5f),material,width,depth);
        };
        for(int col=-5;col<=5;col++){
            float x=col*.66f;
            for(int row=0;row<6;row++){
                auto color=(row+col*2+12)%5==0?0x8e8983u:0xbfbab4u;
                panel(x,.39f+row*.49f,.66f,.49f,{color,Granite},.015f);
            }
            panel(x,2.23f,.66f,.3f,{0xe8b138,Guide},.024f);
        }
        for(int j=0;j<4;j++){
            float z=1.04f+j*.3f;
            panel(0,z,.3f,.30f,{0xe9b244,Tactile},.025f);
        }
        for(float x:{-2.28f,2.28f}){
            V p=at(x,1.32f);
            if(!w.clear(p,.52f)||!w.validSpawn(p))continue;
            float y=w.ground(p);
            w.select(p,1);
            w.pole(P{p,y},P{p,y+.79f},.069f,{0x26292e,Metal},9);
            for(float h:{.63f,.708f})
                w.pole(P{p,y+h},P{p,y+h+.04f},.071f,{0xf6ba43},9);
            w.block(p,p,.075f);
        }
        panel(.91f,.58f,.56f,.56f,{0x9c6450,Cover},.033f);
    }
}

void service(World& w,int id){
    auto& path=w.find(id).pts;
    for(size_t i=1;i<path.size();++i){
        V a=path[i-1],b=path[i],u=(b-a).unit(),v=u.left();
        float length=(b-a).len(),half=w.find(id).width*.5f;
        if(length<6||nearest({},a,b).len()>507)continue;
        for(float side:{-1.f,1.f}){
            for(float d=1.52f;d<length-2.21f;d+=1.3f){
                V p=a+u*d+v*(side*(half-.22f));
                if(!w.pixel(p).asphalt||w.pixel(p+v*(side*.72f)).asphalt)continue;
                V q=p+u*1.28f;
                surface(w,p,q,.38f,0x88867d);
                w.marking(p,q,.022f,0x514e4a);
                if(int(d)%13==1){
                    w.select(p,2);
                    w.box(p+u*.41f,u,.68f,.346f,w.ground(p)+.012f,.027f,{0x5c5a54,Grate});
                }
            }
        }
        if(length>21){
            V p=(a+b)*.5f+v*.42f;
            w.select(p,1);
            auto q=[&](float x,float z){V c=p+u*x+v*z;return P{c,w.ground(c)+.028f};};
            w.quad(q(-.39f,-.39f),q(.39f,-.39f),q(.39f,.39f),q(-.39f,.39f),{0x655c51,Cover},2,2,-1,-1);
        }
    }
}
void artsApproach(World& w){
    auto& path=w.find(1063).pts;
    for(size_t i=1;i<path.size();++i){
        V a=path[i-1],b=path[i],u=(b-a).unit(),v=u.left();
        for(float side:{-1.f,1.f}){
            V offset=v*(side*2.028f);
            w.marking(a+offset,b+offset,.104f,ivory);
        }
        w.marking(a,b,.13f,amber);
        if(i==path.size()-1)surface(w,a+u*7,b-u*1.1f,3.9f,red);
        if(i<2)continue;
        int n=int(ceilf((b-a).len()/2.82f));
        for(int j=0;j<n;j++){
            float d=(b-a).len()/n;
            V p=a+u*((j+.5f)*d)+v*2.82f;
            if(!w.clear(p,.54f)||!w.validSpawn(p))continue;
            w.select(p,1);
            float y=w.ground(p);
            float high=3.1f+.88f*sinf(pi*(j+.5f)/n);
            w.box(p,u,d+.01f,.54f,y-.35f,high+.35f,{0x948e7b,Stone});
            w.box(p,u,d+.028f,.726f,y+high,.148f,{0xa49a83,Granite});
            w.box(p-v*.27f+u*(d*.42f),u,.363f,.442f,y-.18f,high+.22f,{0x908774,BrickGrey});
            w.box(p-v*.31f,u,d,.31f,y-.23f,1.04f,{0x68655c,Stone});
            w.block(p-u*(d*.5f),p+u*(d*.5f),.477f);
        }
    }
    Axis r=road(w,1063,64);
    arrow(w,r.at(0,-1.066f),r.u,1,true,.661f);
}
}
void walks(World& w){
    for(auto& c:links)crossing(w,landing(c,w.localBuildings));
    plazaPassage(w);
    if(w.localBuildings){
        market::Lane lane(w);
        crossing(w,lane.walk());
        market::landings(w,lane);
    }
    for(int id:{1235,1234})promenade(w,id,1.f);
    promenade(w,1163,.91f);
    auto drives=frontage::locate(w);
    promenade(w,1216,.93f,drives);
    promenade(w,1240,-.88f);
    promenade(w,1237,-.88f);
    promenade(w,1273,.84f);
    promenade(w,1270,.82f);
    promenade(w,1189,.82f);
    promenade(w,1443,-.87f);
    promenade(w,1381,.84f,drives);
    frontage::pave(w,drives);
    for(int id:{1053,1054,1076,1077,1078,1176})trail(w,id,true);
    for(int id:{1165,1166,1167,1168,1171,1172,1487,1490})trail(w,id,false);
    for(int id:{1004,1005,1006,1042,1043,1044,1045,1046,1047,1101,1102,1195,1196,1335})service(w,id);
    artsApproach(w);
}
}
