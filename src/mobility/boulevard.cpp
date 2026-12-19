#include "boulevard.hpp"

namespace village::mobility::boulevard {
namespace {
// The numerals are read in the direction of eastbound traffic.
// Use road paint for the strokes, with the same wear as the lane lines.
void evening(World& w,const Row& row,float s){
    auto stroke=[&](V a,V b,float width=.083f){
        auto p=[&](V v){return row.kerb.at(s-v.z,v.x-1.81f);};
        w.marking(p(a),p(b),width,district::amber);
    };
    auto digit=[&](float x,float y,int value){
        auto p=[&](float a,float b){return V{x+a,y+b};};
        auto line=[&](float a,float b,float c,float d){stroke(p(a,b),p(c,d));};
        auto loop=[&](float z,float half){
            auto rim=[&](int i){return p(.181f*cosf(i*pi/8),z+half*sinf(i*pi/8));};
            for(int i=0;i<16;i++)stroke(rim(i),rim(i+1));
        };
        switch(value){
        case 0: loop(0,.71f);break;
        case 1: line(-.142f,.439f,.031f,.71f);line(.028f,.71f,.028f,-.71f);line(-.174f,-.697f,.172f,-.697f);break;
        case 2:
            line(-.177f,.31f,-.16f,.55f);line(-.16f,.55f,-.08f,.7f);line(-.08f,.7f,.1f,.7f);
            line(.1f,.7f,.18f,.54f);line(.18f,.54f,.18f,.27f);
            line(.18f,.27f,-.174f,-.66f);line(-.174f,-.675f,.19f,-.675f);break;
        case 8: loop(.352f,.34f);loop(-.352f,.34f);break;
        }
    };
    for(float y:{.99f,-.99f}){
        int t=y>0?18:22;
        digit(-.89f,y,t/10);digit(-.353f,y,t%10);digit(.353f,y,0);digit(.89f,y,0);
        for(float z:{-.19f,.19f})stroke({0,y+z-.061f},{0,y+z+.061f},.107f);
    }
    // Boxed 야간 legend immediately ahead of the two times.
    auto bar=[&](float x,float z,float a,float b){stroke({x,z+3.15f},{a,b+3.15f});};
    for(float k:{-1.f,1.f}){
        bar(k*1.11f,-1.03f,k*1.11f,1.03f);
        bar(-1.11f,k*1.03f,1.11f,k*1.03f);
    }
    auto oval=[](int i){return V{-.70f+.203f*cosf(i*pi/10),.63f*sinf(i*pi/10)};};
    for(int i=0;i<20;i++){
        V p=oval(i),q=oval(i+1);bar(p.x,p.z,q.x,q.z);
    }
    bar(-.34f,-.79f,-.34f,.80f);
    for(float z:{-.32f,.34f})bar(-.34f,z,-.13f,z);
    bar(.04f,.72f,.47f,.72f);bar(.44f,.72f,.44f,.27f);bar(.44f,.27f,.15f,-.14f);
    bar(.73f,-.22f,.73f,.81f);bar(.73f,.32f,.93f,.32f);
    bar(.23f,-.31f,.23f,-.75f);bar(.23f,-.73f,.88f,-.73f);
    auto wave=[](int i){return V{(i-8)*.044f,-.073f*sinf(i*pi*.125f)};};
    for(int i=0;i<16;i++)stroke(wave(i),wave(i+1));
}
}

Row::Row(const World& w){
    if(!w.localBuildings)return;
    const auto& line=w.find(1597).pts;
    auto point=[&](int id,float t){
        auto& pts=w.find(id).pts;
        return pts[1]+(pts[2]-pts[1])*t;
    };
    V mid=point(11,.5f);
    for(size_t i=1;i<line.size();++i){
        V a=line[i-1],b=line[i];
        if((mid-nearest(mid,a,b)).len()>9||a.x-b.x<96)continue;
        kerb=district::line(a,b);
        start=along(point(5,0));
        end=min((b-a).len()-3.f,along(point(19,1))+24.f);
        dnc=along(point(11,.89f));
        cheon=along(point(19,.11f));
        red=along(point(5,.56f));
        breakAt=dnc-4.32f;
        resume=cheon+4.32f;
        finish=along(point(19,.96f));
        return;
    }
}
void pave(World& w){
    Row row(w);
    if(row.end<=row.start)return;
    // No continuous coloured strip on the sidewalk. Beyond the granite
    // edge the longitudinal warning line runs inside the tree pits.
    auto strip=[&](float a,float b,float left,float right,Paint mat,float h){
        auto p=[&](float x,float z){
            V v=row.kerb.at(x,z);
            return P{v,w.ground(v)+h};
        };
        for(float x=a;x<b;x+=.60f){
            float y=min(b,x+.60f);
            w.select(row.kerb.at(x),1);
            w.quad(p(x,left),p(y,left),p(y,right),p(x,right),mat,y-x,right-left,x,left);
        }
    };
    strip(row.start,row.end,.128f,.46f,{0x989692,Granite},.014f);
    strip(row.start,row.end,.46f,2.46f,{0x8f8d88,BrickGrey},.013f);
    strip(row.start,row.end,2.46f,4.08f,{0xa7a4a0,BrickGrey},.012f);
    strip(row.start,row.end,2.46f,2.62f,{0x6e6b69,Granite},.022f);
    strip(row.start,row.end,row.guide-.15f,row.guide+.15f,{0xe4ae39,Guide},.024f);
    // The red road surfacing stops short of both vehicle accesses.
    for(auto span:{std::pair{row.red,row.breakAt},std::pair{row.resume,row.finish}}){
        strip(span.first,span.second,-3.48f,-.37f,{0x893d3a,RoadPaint},.011f);
    }
    w.marking(row.kerb.at(row.breakAt,-.42f),row.kerb.at(row.resume,-.42f),.119f,district::amber,2.32f);
    evening(w,row,row.breakAt-11.73f);
}
}
