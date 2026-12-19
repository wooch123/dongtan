#include "estate.hpp"
#include "streets.hpp"
#include "autos.hpp"
#include "frontage.hpp"
#include "market.hpp"

namespace village::mobility::district {
// Two lines of white road lettering, 읽는 순서 일방 / 통행.
void oneWay(World& w,Axis a){
    auto glyph=[&](char letter,float along,float left){
        auto p=[&](float x,float y){return a.at(along+1.74f*y,left-x);};
        auto line=[&](float x,float y,float u,float v){w.marking(p(x,y),p(u,v),.082f,ivory);};
        auto circle=[&](float x,float y,float r){
            for(int j=0;j<14;j++){
                V s=dir(2*pi*j/14),t=dir(2*pi*(j+1)/14);
                line(x+r*s.x,y+r*.75f*s.z,x+r*t.x,y+r*.75f*t.z);
            }
        };
        if(letter=='I'){
            circle(-.13f,.268f,.197f);
            line(.284f,.495f,.284f,.081f);
            line(-.26f,.006f,.29f,.006f);line(.26f,.006f,.26f,-.20f);
            line(.29f,-.20f,-.27f,-.20f);line(-.24f,-.20f,-.24f,-.424f);
            line(-.27f,-.424f,.32f,-.424f);
        }else if(letter=='B'){
            for(float x:{-.34f,-.03f})line(x,.45f,x,.083f);
            for(float z:{.286f,.093f})line(-.34f,z,-.03f,z);
            line(.21f,.496f,.21f,.026f);line(.21f,.258f,.397f,.258f);
            circle(0,-.254f,.228f);
        }else if(letter=='T'){
            for(float z:{.488f,.352f,.214f})line(-.29f,z,.29f,z);
            line(-.26f,.49f,-.26f,.203f);line(0,.21f,0,.052f);
            line(-.393f,.043f,.393f,.043f);circle(0,-.253f,.235f);
        }else{
            line(-.28f,.50f,-.117f,.50f);line(-.403f,.395f,.016f,.395f);
            circle(-.193f,.19f,.133f);
            line(.132f,.485f,.132f,.032f);line(.132f,.259f,.338f,.259f);
            line(.338f,.504f,.338f,.014f);circle(0,-.263f,.217f);
        }
    };
    glyph('I',1.04f,.57f);glyph('B',1.04f,-.57f);
    glyph('T',-1.04f,.57f);glyph('H',-1.04f,-.57f);
}
// Preserve driveway gaps and sight lines near the two ends of the plaza.
// Work from the existing road polylines so the storefront layer can change.
void plazaBays(World& w){
    const auto& path=w.find(1081).pts;
    auto drives=frontage::locate(w);
    market::Lane lane(w);
    int n=0;
    auto group=[&](Axis road,int side,float start,int count){
        V normal=road.u.left()*float(side);
        bool previous=false;
        for(int i=0;i<count;i++){
            float d=start+i*6.3f;
            int seq=++n;
            V p=road.at(d)+normal*2.315f;
            bool begin=!previous;
            previous=false;
            if(lane.blocks(p,3.15f))continue;
            if(std::any_of(drives.begin(),drives.end(),[&](auto& e){return e.blocksBay(p,3.15f);}))continue;
            bool free=true;
            for(float x:{-2.66f,0.f,2.66f})for(float z:{-.78f,.78f}){
                V pos=p+road.u*x+normal*z;
                if(!w.validSpawn(pos)||!w.pixel(pos).asphalt||!w.clear(pos,.29f))free=false;
            }
            if(!free)continue;
            previous=true;
            V a=p-normal*.924f-road.u*3.146f,b=a+road.u*6.292f;
            w.marking(a,b,.112f,ivory);
            if(begin)w.marking(a,a+normal*1.758f,.097f,ivory);
            w.marking(b,b+normal*1.758f,.097f,ivory);
            if(seq%4==1||seq%9==7)continue;
            int model=seq%5==0?4:seq%3==0?0:3;
            V u=(road.u+normal*(.006f*(seq%5-2))).unit();
            V pos=p+road.u*(.055f*((seq*7)%9-4));
            if(seq%3==0){
                auto car=cars[model];
                w.vehicle(pos,u,model,car.length,car.width,car.height,0x373f48);
            }else parkCar(w,pos,u,model);
        }
    };
    Axis south=line(path[0],path[1]);
    group(south,1,21,3);group(south,-1,28,4);
    group(south,1,59,3);group(south,-1,65,3);
    group(line(path[1],path[2]),1,10,2);
    group(line(path[2],path[3]),-1,8,2);
    auto row=[&](int side,float start,int count){
        auto edge=lane.at(start);
        if(lane.active)edge.p=edge.at(0,side*(lane.half-3.3f));
        group(edge,side,0,count);
    };
    row(1,27,3);row(-1,33,2);
    row(1,lane.active?70.f:68.f,3);row(-1,60,3);
    row(1,102,3);row(-1,109,3);
    if(lane.active){
        // The last pair sits on the taper just before the stop line.
        for(float s:{-1.f,1.f}){
            auto edge=lane.at(136.58f);
            edge.p=edge.at(0,s*.11f);
            group(edge,int(s),0,1);
        }
    }
    // The short row behind Mirae starts beyond the return, leaving
    // the side street and the next building's driveway open.
    if(lane.active){
        row(-1,14.49f,3);
        // Continue the north row behind number 34. Terminate before
        // the green covered driveway at the east end of Wonyoung.
        row(-1,79.2f,2);
    }
    for(float d:{20.f,52.f,79.f})arrow(w,south.at(d),south.u,0,true,.81f);
    for(float d:{33.f,75.f,105.f,136.f}){
        bool end=lane.active&&d==136.f;
        auto r=lane.at(end?140.7f:d);
        arrow(w,r.p,r.u,end?1:0,!end,.81f);
    }
    oneWay(w,{south.at(63),south.u});
    oneWay(w,lane.at(45));
    arrow(w,line(path[2],path[3]).at(14),line(path[2],path[3]).u,0,true,.8f);
}
}
