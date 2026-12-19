#include "estate.hpp"
#include "streets.hpp"
#include "daeun.hpp"

namespace village::mobility {
constexpr uint32_t amber=0xf4b52f,ivory=0xf9f6e8;

void arrow(World& w,V p,V u,int turn,bool straight,float scale){
    V r=-u.left()*scale;
    u=u*scale;
    auto fill=[&](V a,V b,V c){
        auto at=[&](V q){return P{q,w.ground(q)+.021f};};
        w.select(p,1);
        w.tri(at(a),at(b),at(c),{ivory,RoadPaint});
    };
    auto head=[&](V tip,V d,V side,float length,float width){
        V base=tip-d*length;
        for(float s:{1.f,-1.f})fill(tip,base+side*(width*s),base+d*(.17f*length));
    };
    w.marking(p-u*2.12f,p+u*(straight?.78f:.1f),.255f*scale,ivory);
    if(straight)head(p+u*1.99f,u,r,1.47f,.492f);
    if(turn){
        V side=r*float(turn),heel=p-u*.55f;
        V bend=p+side*.43f+u*(straight?.12f:.57f);
        w.marking(heel,bend,.229f*scale,ivory);
        w.marking(bend-side*.08f,bend+side*.26f,.23f*scale,ivory);
        head(bend+side*.93f,side,u,.67f,.536f);
    }
}
static void diamond(World& w,V p,V u){
    V v=u.left();
    for(float s:{-1.f,1.f})for(float t:{-1.f,1.f})
        w.marking(p+v*(s*.661f),p+u*(t*1.89f),.143f,ivory);
}

void laneDetails(World& w){
    const V e={1,0},n={0,1};
    // Leave the curb lane clear of arrows next to standing vehicles.
    arrow(w,{12,9},-e,-1);
    arrow(w,{48,3.97f},e,-1,false);
    arrow(w,{48,.02f},e,1,false);
    arrow(w,{-35,3.84f},e,-1);
    arrow(w,{-144,11.35f},-e,-1);
    arrow(w,{-198,5.96f},e,-1);
    arrow(w,{-12.15f,30},-n,-1);
    arrow(w,{-7.13f,-13},n,1,true,.85f);
    for(float s:{-1.f,1.f}){
        V u=n*s;
        V center=s>0?V{-170,-15}:V{-170,31};
        for(int j=0;j<3;j++){
            V p=center-u.left()*(1.54f+3.04f*j);
            if(j<2)arrow(w,p,u,j?0:-1,true,.86f);
        }
    }
    for(float x:{69.96f,73.34f})arrow(w,{x,31},-n,x<71?1:0,true,.85f);
    for(float x:{81.31f,84.95f,88.36f})arrow(w,{x,-21},n,x<83?-1:0,true,.85f);
    for(float z:{.34f,4.51f})diamond(w,{19,z},e);
    diamond(w,{39,4.19f},e);
    diamond(w,{-54,4.06f},e);
    diamond(w,{-12.14f,36.6f},-n);
    diamond(w,{-6.65f,-23},n);
    diamond(w,{-137,11.3f},-e);
    // Painted noses at the two ends of the planted median.
    for(float s:{-1.f,1.f}){
        V base=s>0?V{-30,7.1f}:V{-131,7.7f};
        V u=e*s;
        float run=s>0?1.87f:7.2f;
        for(float side:{1.f,-1.f}){
            V v=n*side;
            w.marking(base+v*1.67f,base+u*run+v*.17f,.14f,amber);
            for(float d=.04f;d<run-.28f;d+=.76f){
                float width=(1-d/run)*1.57f;
                w.marking(base+u*d+v*width,base+u*(d+.32f*width),.113f,amber);
            }
        }
    }
    // Flush centreline studs with two small amber prisms, shared by both directions.
    auto studs=[&](V a,V b){
        V u=(b-a).unit();
        for(float d=2;d<(b-a).len();d+=5.8f){
            V p=a+u*d;
            w.select(p,2);
            float y=w.ground(p);
            w.box(p,u,.107f,.126f,y+.004f,.031f,{0x59544b,Steel});
            for(float s:{1.f,-1.f})w.box(p+u*(s*.052f),u,.016f,.097f,y+.013f,.021f,{0xffca4e,CarPaint});
        }
    };
    studs({7.83f,6.79f},{54,6.2f});
    studs({-10,24},{-10,54});
    studs({-10,54},{0,123});
    studs({-190,8.1f},{-333,8.97f});
}

// Longitudinal Korean slow stencil. Use the same worn-paint shader as the lane edges.
static void slow(World& w,V p,V u){
    V r=-u.left();
    auto bar=[&](V c,float ax,float az,float bx,float bz){
        w.marking(c+r*ax+u*az,c+r*bx+u*bz,.119f,ivory);
    };
    for(float d:{2.03f,0.f}){
        V c=p+u*d;
        bar(c,-.44f,.8f,-.19f,.8f);
        bar(c,-.7f,.548f,.052f,.548f);
        bar(c,-.302f,.55f,-.68f,-.18f);
        bar(c,-.34f,.44f,.062f,-.15f);
        bar(c,.11f,.24f,.499f,.24f);
        bar(c,.485f,.87f,.485f,-.38f);
        bar(c,-.41f,-.301f,-.41f,-.786f);
        bar(c,-.46f,-.751f,.56f,-.751f);
    }
    V c=p-u*2.03f;
    bar(c,-.39f,.8f,-.084f,.8f);
    bar(c,-.716f,.539f,.223f,.539f);
    bar(c,.541f,.848f,.541f,-.871f);
    for(int i=0;i<16;i++){
        auto rim=[&](int j){return c+r*(-.244f+.362f*cosf(j*pi/8))+u*(-.205f+.522f*sinf(j*pi/8));};
        w.marking(rim(i),rim(i+1),.132f,ivory);
    }
}

void alleys(World& w){
    V east={1,0},north={0,1};
    slow(w,{-10.75f,-38},V{.019f,-1}.unit());
    slow(w,{-6.14f,-42},V{-.019f,1}.unit());
    slow(w,{-24,-61.65f},V{1,.038f}.unit());
    slow(w,{11.9f,-56.07f},V{-1,-.07f}.unit());
    // Paint only continuous curb-side asphalt. The outer probe stops a stripe
    // across a side street, loading entrance or an intersecting carriageway.
    for(auto& f:w.data)if(f.type=='R'&&f.width<=7.5f){
        if(daeun::internalRoad(f.id)||f.id==1063||f.id==1343||f.id==1345||
           f.id==1194||f.id==1308||f.id==1359||f.id==1361)continue;
        if(f.id==1496||std::find(std::begin(entries),std::end(entries),f.id)!=std::end(entries))continue;
        for(size_t j=1;j<f.pts.size();j++){
            V a=f.pts[j-1],b=f.pts[j],u=(b-a).unit();
            if(f.id==1081&&(j<=4||j+1==f.pts.size()))continue;
            // The surveyed streets already carry their own edge lines,
            // with breaks reserved for hotel drives and the booth.
            if(w.localBuildings&&((f.id==1022&&j>=3)||(f.id==1082&&j<=2)||f.id==1190||f.id==1294))continue;
            if(nearest({},a,b).len()>365)continue;
            float length=(b-a).len();
            for(float s:{-1.f,1.f}){
                V v=u.left()*s;
                for(float d=2.65f;d<length-4;d+=3.85f){
                    V p=a+v*(f.width*.5f-.37f)+u*d;
                    float run=min(2.44f,length-d-2.6f);
                    bool open=false;
                    for(float t:{0.f,.5f,1.f}){
                        V x=p+u*(run*t);
                        if(!w.pixel(x).asphalt||w.pixel(x+v*.88f).asphalt)open=true;
                    }
                    if(open||daeun::crossing(p)||daeun::crossing(p+u*run))continue;
                    w.marking(p,p+u*run,.103f,0xe1a63b);
                    w.roadMask(p-v*.19f,p+u*run-v*.19f,-.21f,2,.69f);
                }
            }
        }
    }
    // Staggered stop bars at the mouths of the two commercial side lanes.
    auto giveWay=[&](V p,V u){
        V v=u.left();
        w.marking(p-v*1.36f,p+v*1.36f,.25f);
        V apex=p-u*3.116f,base=p-u*1.23f;
        for(float s:{-1.f,1.f})w.marking(apex,base+v*(s*.87f),.132f);
        w.marking(base-v*.91f,base+v*.91f,.132f);
    };
    giveWay({-13.92f,-61.3f},V{1,.038f}.unit());
    giveWay({-2.12f,-57.55f},V{-1,-.08f}.unit());
    giveWay({-5.32f,-65.82f},north);
    giveWay({-10.04f,-53.67f},-north);
    // Replacement covers and asphalt cut seams near service connections.
    for(V p:vector<V>{{-8.83f,-29},{-7.91f,-58.8f},{-3.11f,-81},{-51,-61.7f},{19,-58.32f},
                       {-77,-60.93f},{-119,-64.7f},{26.2f,-83.4f},{30.43f,-122.5f},{-98,-171.3f}}){
        if(!w.pixel(p).asphalt)continue;
        w.select(p,2);
        auto at=[&](V q){return P{q,w.ground(q)+.014f};};
        V u=east*.372f,v=north*.372f;
        w.quad(at(p-u-v),at(p+u-v),at(p+u+v),at(p-u+v),{0x645955,Cover},2,2,-1,-1);
        for(float s:{-1.f,1.f}){
            V a=p+u*(s*1.45f),b=p+v*(s*1.45f);
            w.marking(a-v*1.45f,a+v*1.45f,.033f,0x514c48);
            w.marking(b-u*1.45f,b+u*1.45f,.033f,0x514c48);
        }
    }
}
}
