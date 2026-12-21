#include "../world.hpp"
#include "station_street.hpp"
#include "rank_furniture.hpp"
#include "red_verge.hpp"
#include "townhall_verge.hpp"
namespace village {
namespace {
constexpr Paint graphite(0x414746,Steel),zinc(0x959b98,Steel);
void bench(World& w,V p,V u){
    V back=u.left();
    float y=w.ground(p);
    w.select(p,1);
    for(float s:{-.77f,.77f}){
        V leg=p+u*s;
        float base=w.ground(leg)-.035f;
        w.box(leg,u,.148f,.486f,base,.091f,graphite);
        w.box(leg,u,.086f,.302f,base+.063f,y+.338f-base,graphite);
        w.box(leg,u,.084f,.515f,y+.388f,.042f,graphite);
        w.pole({leg+back*.151f,y+.36f},{leg+back*.283f,y+.922f},.033f,graphite,6);
        w.pole({leg-back*.18f,y+.401f},{leg-back*.18f,y+.675f},.024f,graphite,6);
        w.box(leg+back*.015f,u,.056f,.459f,y+.658f,.044f,graphite);
    }
    for(int i=-2;i<=2;i++){
        w.box(p+back*(i*.101f),u,1.92f,.091f,y+.43f,.048f,{i%2?0xa6754fu:0x906044u,Wood});
    }
    for(int i=0;i<3;i++)
        w.box(p+back*(.161f+i*.029f),u,1.92f,.044f,y+.61f+i*.114f,.098f,{0x986442,Wood});
    w.solid(p+back*.03f,u,1.92f,.57f);
    w.select(p,2);
    for(float s:{-.77f,.77f}){
        for(int i=-2;i<=2;i++)
            w.box(p+u*s+back*(i*.101f),u,.014f,.014f,y+.477f,.003f,zinc);
        w.box(p+u*s,u,.058f,.327f,y+.697f,.013f,{0x89634b,Wood});
    }
}

// The two S points mark the map symbol. Infer the kerb tangent and which side
// faces boarding passengers from the closest road edge instead of world axes.
V shelterAxis(const World& w,V p){
    float best=1e6f;
    V axis{1,0};
    for(const auto& road:w.data)if(road.type=='R'){
        for(size_t i=1;i<road.pts.size();i++){
            V a=road.pts[i-1],b=road.pts[i],toward=nearest(p,a,b)-p;
            float distance=toward.len()-road.width*.5f;
            if(distance>=best||(b-a).len()<.01f)continue;
            best=distance;
            axis=(b-a).unit();
            if(dot(toward,axis.left())>0)axis=-axis;
        }
    }
    return axis;
}

void shelter(World& w,V stop){
    V u=shelterAxis(w,stop),back=u.left(),p=stop;
    // Reject footprints on asphalt or inside another obstacle. Never slide
    // along the kerb into the next access or across to the opposite stop.
    auto fits=[&](){
        for(int i=-4;i<=4;i++)for(float z:{-.28f,.205f,.55f}){
            V q=p+u*(i*.6f)+back*z;
            if(w.pixel(q).asphalt||!w.validSpawn(q))return false;
        }
        return true;
    };
    for(int step=0;!fits();){
        if(++step>12)return;
        p=stop+back*(step*.35f);
    }
    float y=w.ground(p);
    Paint rail(0x29474b,Steel);
    w.select(p,1);
    for(float s:{-1.f,1.f}){
        V end=p+u*(s*2.4f)+back*.16f;
        float foot=w.ground(end)-.05f;
        w.box(end,u,.226f,.654f,foot,.138f,zinc);
        w.box(end,u,.144f,.49f,foot+.11f,y+2.43f-foot,graphite);
        w.pole({end,y+2.02f},{end-back*.87f,y+2.536f},.042f,rail,6);
        w.solid(end,u,.226f,.654f);
    }
    V rear=p+back*.545f;
    // The shared window material includes a lit curtain. Leave the upper
    // three bays open and use a tinted kick panel below the safety rail.
    w.box(rear,u,4.8f,.074f,y+.32f,.859f,{0x638084,CarPaint});
    w.box(rear-u*1.785f,u,1.17f,.074f,y+1.18f,1.226f,{0x476268,Steel});
    w.block(rear-u*2.4f,rear+u*2.4f,.051f);
    for(int i=-2;i<=2;i++)w.box(rear+u*(1.19f*i),u,.054f,.105f,y+.28f,2.27f,zinc);
    for(float h:{.28f,1.16f,2.39f})w.box(rear,u,4.81f,.099f,y+h,.055f,rail);
    w.box(p,u,5.36f,1.84f,y+2.51f,.175f,rail);
    w.box(p,u,5.41f,1.89f,y+2.676f,.064f,zinc);
    V fascia=p-back*.94f;
    w.box(fascia,u,3.22f,.114f,y+2.215f,.542f,graphite);
    w.face(fascia-back*.062f,u,3.16f,y+2.244f,.485f,{uint32_t(stop.z>60&&stop.z<100?28:63),Sign});
    w.select(p,2);
    w.box(p-back*.48f,u,3.79f,.147f,y+2.486f,.036f,{0xb3c8be,Illuminated});
    w.box(rear,u,4.77f,.086f,y+1.231f,.046f,{0xdeb05b,Plain});
    V info=rear-u*1.783f-back*.071f;
    w.box(info,u,.936f,.061f,y+.705f,1.458f,graphite);
    w.face(info-back*.037f,u,.881f,y+1.86f,.255f,{62,Sign});
    w.box(info-back*.035f,u,.876f,.019f,y+.764f,1.062f,{0xd9dcd5,Plain});
    for(int i=0;i<3;i++){
        V row=info+u*((i-1)*.281f)-back*.057f;
        Paint route(i==0?0x207968u:i==1?0x30598bu:0xb0453bu,Plain);
        w.box(row,u,.227f,.013f,y+1.671f,.115f,route);
        w.box(row-u*.091f,u,.013f,.013f,y+.86f,.79f,route);
        for(int j=0;j<6;j++){
            float h=y+.884f+j*.138f;
            w.box(row-u*.091f,u,.036f,.017f,h,.036f,route);
            w.box(row+u*.027f,u,.151f,.013f,h+.008f,.019f,graphite);
        }
    }
    bench(w,p+u*.26f,u);
}

void treeBed(World& w,V p){
    const V east{1,0},north{0,1};
    float y=w.ground(p);
    w.select(p,1);
    w.box(p,east,4,3,y-.124f,.566f,{0x948e84,Granite});
    w.box(p,east,3.77f,2.77f,y+.44f,.041f,{0x544032,Stone});
    w.solid(p,east,4,3);
    for(float s:{-1.f,1.f}){
        w.box(p+north*(s*1.415f),east,4,.17f,y+.44f,.085f,{0xcac2ae,Granite});
        w.box(p+east*(s*1.915f),north,2.66f,.17f,y+.44f,.085f,{0xcac2ae,Granite});
        w.box(p+east*(s*.592f),north,1.49f,.32f,y+.48f,.022f,{0x454542,Grate});
        w.box(p+north*(s*.592f),east,.87f,.32f,y+.48f,.022f,{0x454542,Grate});
    }
    w.tree(p,7);
    for(float s:{-1.f,1.f})bench(w,p-north*(s*2.21f),east*s);
}
}

void World::streetFurniture(){
#if __has_include("../mobility/civic_gate.hpp")
    places::townhall::trees(*this);
#endif
#if __has_include("../mobility/taxi_rank.hpp")
    places::iplaza::rankFurniture(*this);
#endif
#if __has_include("../mobility/west_apron.hpp")
    places::redcorner::street(*this);
#endif
#if __has_include("../mobility/jiseong.hpp")
    places::station::roadside(*this);
#endif
    bench(*this,{-35,-4.75f},{1,0});
    bench(*this,{-31,20.31f},{-1,0});
    for(auto& f:data)if(f.type=='S')shelter(*this,f.pts[0]);
    for(int j=0;j<8;j++)treeBed(*this,{-138.f+15*j,-118.f+.097f*15*j});
}

void World::entranceObjects(){
    V east{1,0},north{0,1};
    {
        V c{108,6};float y=ground(c);select(c,1);
        box(c,east,3.3f,.71f,y,.28f,{0xd5cbc4,Granite});
        box(c,east,.58f,.54f,y+.28f,.99f,{0xdf812b,Steel});
        for(int j=0;j<7;j++)box(c+north*(.3f+.38f*j),north,.38f,.075f,y+1.13f,.099f,{j%2?0xe1472bu:0xf0eee6u,Steel});
        solid(c,east,3.3f,.71f);
        block(c+north*.355f,c+north*2.91f,.06f);
        for(float s:{-1.f,1.f})for(int i=0;i<9;i++){
            V p{99+i*2.88f,6+s*5.03f};float g=ground(p);
            pole({p,g},{p,g+1.22f},.076f,{0x70503a,Wood});
            if(i<8){
                V next=p+east*2.88f;
                for(float h:{.53f,1.1f})pole({p,g+h},{next,ground(next)+h},.058f,{0x754836,Wood});
                block(p,next,.076f);
            }
        }
    }
    for(V p:vector<V>{{106,11},{-104,-106},{-34,-6}}){
        select(p,1);float y=ground(p);
        box(p,east,2.32f,.29f,y,1.51f,{0x423e38,Stone});
        face(p-north*.151f,east,2.25f,y+.31f,1.11f,{p.x>0?29u:p.z<-60?30u:57u,Sign});
        solid(p,east,2.32f,.3f);
    }
}
}
