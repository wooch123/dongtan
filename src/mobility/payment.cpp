#include "garage.hpp"

namespace village::mobility::levels {
namespace {
const V u=-daeun::east,v=-daeun::north;
constexpr float pivot=.269f, axisHeight=1.063f;
constexpr int red=13,amber=14,green=15;
}
void PayGate::setup(const World& w,float at,float sign){
    *this={};
    side=sign;x=at;
    arm.base=ramp(x,pivot*side);
    arm.across=v*side;
    arm.y=rampHeight(w,x,0)+axisHeight;
}
void PayGate::update(float dt,V person,const Driver* c,bool issued){
    // An entry camera reads the plate. On exit the charge is frozen at
    // detection, displayed, then acknowledged before the motor starts.
    bool inbound=side<0;
    float d=c?side*(garageLocal(c->center()).x-x):1000;
    if(!accepted){
        if(c&&issued&&fabsf(d-Garage::stop)<.075f&&c->speed<.08f){
            elapsed+=dt;
            screen=!inbound&&elapsed>.82f?Display::Price:Display::Scan;
            if(elapsed>(inbound?.96f:3.65f)){
                screen=Display::Paid;
                accepted=true;
            }
        }else{elapsed=0;screen=Display::Idle;}
    }
    if(accepted&&!passed&&d< -3.16f)passed=true;
    bool request=accepted&&!passed;
    arm.move(dt,request,person);
    if(accepted)screen=passed?Display::Idle:arm.angle>=.999f?Display::Pass:Display::Paid;
}
Pose PayGate::pose(bool live)const{
    auto m=arm.pose(live);
    m.x=m.x*(reach/Boom::length);
    return m;
}
bool PayGate::blocks(V p)const{
    if(arm.angle>=.99f)return false;
    float a=arm.rotation();
    float length=cosf(a)*min(reach,.84f/max(.001f,sinf(a)));
    return (p-nearest(p,arm.base,arm.base+arm.across*length)).len()<.358f;
}
void equipment(World& w){
    constexpr Paint ink{0x233339,Metal},white{0xeeeeda,CarPaint},gold{0xf5ad30,CarPaint};
    for(float x:{Garage::mouthOut,Garage::mouthIn}){
        float y=rampHeight(w,x,0);
        float side=x==Garage::mouthOut?1.f:-1.f;
        auto box=[&](float z,float a,float l,float depth,float height,Paint paint){
            w.box(ramp(x,z),u,l,depth,y+a,height,paint);
        };
        box(0,.10f,.76f,.409f,1.87f,white);
        box(0,.18f,.77f,.414f,.32f,ink);
        box(0,1.84f,.83f,.43f,.13f,gold);
        box(0,1.96f,.84f,.438f,.059f,ink);
        box(side*.22f,.82f,.39f,.09f,.42f,ink);
        box(-side*.216f,.96f,.29f,.062f,.21f,ink);
        box(-side*.254f,1.041f,.214f,.018f,.031f,gold);
        for(float s:{1.f,-1.f})box(s*.21f,1.32f,.674f,.034f,.424f,ink);
        if(side>0){
            // Repeater above the camera, offset clear of the arm pivot.
            w.box(ramp(x-.33f,0),u,.09f,.1f,y+2,.46f,ink);
            w.box(ramp(x-.46f,0),u,.17f,1.09f,y+2.194f,.58f,ink);
            w.box(ramp(x-.46f,0),u,.213f,1.11f,y+2.774f,.042f,gold);
        }
        // Camera facing the approaching driver and two protective feet.
        V lens=ramp(x-side*.406f,0);
        w.box(lens,v,.33f,.12f,y+1.43f,.246f,ink);
        w.pole({lens,y+1.558f},{lens-u*(side*.098f),y+1.558f},.091f,white,10);
        w.pole({lens,y+1.558f},{lens-u*(side*.103f),y+1.558f},.066f,{0x20394f,Glass},10);
        for(float a:{-.62f,.62f}){
            V b=ramp(x+a,0);
            float h=rampHeight(w,x+a,0);
            w.pole({b,h+.12f},{b,h+.77f},.075f,ink,8);
            for(float t:{.36f,.56f})w.pole({b,h+t},{b,h+t+.085f},.077f,gold,8);
        }
    }
    auto saved=w.active;
    for(int id:{red,amber,green}){
        w.active=&w.batches[templatesBase+id];w.active->detail=10;
        unsigned color=id==red?0xff3c24u:id==amber?0xffb928u:0x47ffb3u;
        w.box({},{1,0},1,1,-.5f,1,{color,Illuminated});
    }
    w.active=saved;
}
void Garage::render(const World& w,V eye,vector<Pose>* queue)const{
    if((eye-ramp(4,0)).len()>85)return;
    for(const PayGate* g:{&in,&out}){
        queue[Portal::model].push_back(g->pose(w.live));
        Pose marker;
        marker.x=P(u,0);marker.y={0,1,0};marker.z=cross(marker.x,marker.y);
        bool open=!w.live||g->arm.angle>=.999f;
        marker.p=P(ramp(g->x,g->side*.24f),g->arm.y+.48f);
        queue[open?Portal::go:Portal::stop].push_back(marker);
        if((eye-marker.p.flat()).len()>31)continue;
        Display screen=w.live?g->screen:Display::Pass;
        int light=open||screen==Display::Paid?green:screen==Display::Idle?red:amber;
        // The driver stops next to the upstream machine. Its far face
        // carries the other lane's arm, with independent controls.
        const auto& reader=g==&in?out:in;
        auto led=[&](float dx,float dy,float width,float height){
            Pose p;
            p.x=P(u*width,0);p.y={0,height,0};p.z=P(v*.014f,0);
            p.p=P(ramp(reader.x-dx*g->side,g->side*.238f),reader.arm.y+.471f+dy);
            queue[light].push_back(p);
            if(g==&out)for(float side:{-1.f,1.f}){
                p.x=P(v*(width*1.65f),0);p.y={0,height*1.65f,0};p.z=P(-u*.017f,0);
                p.p=P(ramp(g->x-.46f+side*.097f,side*dx*1.65f),g->arm.y+1.41f+1.65f*dy);
                queue[light].push_back(p);
            }
        };
        // Four seven-segment digits face the exit lane at driver height.
        if(screen==Display::Price){
            static constexpr int bits[]={63,6,91,79,102,109,125,7,127,111};
            for(int k=0,n=fee;k<4&&n;k++,n/=10){
                int mask=bits[n%10];float x=(1.5f-k)*.144f;
                for(int bit=0;bit<7;bit++)if(mask&(1<<bit)){
                    float dx=bit==1||bit==2?.052f:bit==4||bit==5?-.052f:0;
                    float dy=bit==0?.119f:bit==3?-.119f:bit==6?0:bit==1||bit==5?.059f:-.059f;
                    led(x+dx,dy,dx?.019f:.099f,dx?.105f:.018f);
                }
            }
        }else if(screen==Display::Scan){
            for(int k=0;k<6;k++)led((k-2.5f)*.081f,0,.05f,k<=int(g->elapsed*7)%6?.136f:.035f);
        }else if(light==green){
            Pose tick=marker;
            tick.p=P(ramp(reader.x,g->side*.243f),reader.arm.y+.47f);
            if(g==&out){
                Pose sign=tick;
                sign.p=P(ramp(g->x-.56f,0),g->arm.y+1.41f);
                sign.x=P(v*1.59f,0);sign.y={0,1.59f,0};sign.z=P(-u,0);
                queue[Portal::go].push_back(sign);
            }
            queue[Portal::go].push_back(tick);
        }else led(0,0,.27f,.038f);
        Pose lamp;
        lamp.x=P(u*.018f,0);lamp.y={0,.058f,0};lamp.z=P(v*.3f,0);
        lamp.p=P(ramp(g->x-g->side*.396f,0),g->arm.y+.765f);
        queue[light].push_back(lamp);
    }
}
}
