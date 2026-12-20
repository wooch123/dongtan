#pragma once
#include "../../src/mobility/crowd.hpp"

namespace village::mobility::levels {
// Separating axes of the moving car and an obstacle aligned with the ramp.
// Positive numbers are lower bounds on clearance in metres.
inline float rampGap(V centre,V dir,V obstacle,float along,float across){
    float gap=-1000;
    for(V axis:{dir,dir.left(),daeun::east,daeun::north}){
        float body=2.345f*fabsf(dot(dir,axis))+.96f*fabsf(cross(dir,axis));
        float other=along*fabsf(dot(daeun::east,axis))+across*fabsf(dot(daeun::north,axis));
        gap=max(gap,fabsf(dot(obstacle-centre,axis))-body-other);
    }
    return gap;
}
inline int garageTrial(World& w,int hz,int seconds){
    auto& g=w.crowd->garage;
    w.live=true;
    g.reset(w);
    int errors=0,samples=0;
    auto expect=[&](bool ok,const char* message){
        if(!ok&&++errors<=6)std::cout<<"Garage failure "<<message<<" visit "<<g.visit<<" reservations "<<g.bookings<<"\n";
    };
    float fixed=100,parked=100,slip=0;
    for(auto& trip:g.plans){
        for(auto route:{&trip.enter,&trip.reverse,&trip.depart}){
            Axle last=route->at(0);
            for(float s=0;;s=min(route->length(),s+.023f)){
                Axle a=route->at(s);
                slip=max(slip,fabsf(cross(a.rear-last.rear,(a.forward+last.forward)*.5f)));
                last=a;
                for(int id:{0,1,2,5}){
                    auto body=cars[id];V u=a.forward,p=a.centre(body.rear);
                    expect(atanf(fabsf(a.curvature)*(body.rear+body.front)/(1-fabsf(a.curvature)*body.track))<42*rad,"steering");
                    auto obstacle=[&](float x,float z,float l,float b){
                        fixed=min(fixed,rampGap(p,u,ramp(x,z),l*.5f,b*.5f));
                    };
                    obstacle(63,-half,126,.36f);
                    obstacle(14.53f,half,29.06f,.36f);
                    obstacle(29.06f,(half+farWall)*.5f,.16f,farWall-half);
                    obstacle(16,0,26.17f,.54f);
                    for(float side:{-1.f,1.f})for(int k=0;k<4;k++)
                        obstacle(-.29f-.85f*k,side*(half+.34f),.138f,.138f);
                    if(garageLocal(p).x>31){
                        for(int j=0;j<=30;j+=3)obstacle(37.975f+2.65f*j,8.18f,.73f,.73f);
                        obstacle(77.7f,7.89f,80,.144f);
                        spaces([&](Bay b){
                            if(!occupied(b.row,b.col))return;
                            auto other=cars[(b.col+2*b.row)%5];
                            parked=min(parked,rampGap(p,u,ramp(b.x,b.z),other.width*.5f,other.length*.5f));
                        });
                    }
                    samples++;
                }
                if(s==route->length())break;
            }
        }
    }
    expect(fixed>.15f&&parked>.19f&&slip<.0004f,"fixed sweep");
    std::cout<<"Garage sweep "<<samples<<" bodies, fixed "<<fixed<<" m, parked "<<parked
             <<" m, slip "<<slip*1000<<" mm\n";
    for(auto station:{g.in,g.out}){
        V point=station.arm.base+station.arm.across*1.35f;
        expect(station.blocks(point),"closed arm");
        station.arm.angle=1;
        for(int k=0;k<4*hz;k++)station.update(1.f/hz,point,nullptr,false);
        expect(!station.blocks(point)&&station.arm.angle==1&&!station.accepted,"occupied sensor");
        for(int k=0;k<2*hz;k++)station.update(1.f/hz,{800,800},nullptr,false);
        expect(station.arm.angle==0&&station.blocks(point),"close after person");
    }
    // Walk right up to each closed arm, then use the outer clear strip.
    for(auto gate:{&g.in,&g.out}){
        Layer low=Layer::garage;
        V travel=daeun::east*(gate->side*3);
        V at=ramp(gate->x+gate->side*1.5f,gate->side*1.55f);
        V end=step(w,low,at,travel);
        expect((end-at).len()<1.25f&&(end-at).len()>.9f,"closed pedestrian barrier");
        at=ramp(gate->x+gate->side*1.5f,gate->side*2.99f);
        expect((step(w,low,at,travel)-at-travel).len()<.003f,"outer walking strip");
    }
    using Phase=ParkingPhase;
    Phase last[Garage::capacity]{};
    V before[Garage::capacity]{};
    int arrivals=0,backs=0,quotes=0,stops=0;
    int active=0,moving=0,overlap=0,allMoving=0,entries=0,exits=0,reverse=0,stays=0;
    float road=999,parallel=999,wall=999,h=0,step=0;
    int price=0,lastQuote=0,ticks=0;
    w.lastTime=-1;
    for(int k=0;k<=(seconds+300)*hz;k++){
        if(k>seconds*hz){
            g.accepting=false;
            if(g.bookings==g.visit)break;
        }
        ticks=k;
        w.simulate(float(k)/hz,{800,800});
        expect(g.bookings>=g.issued&&g.issued>=g.settled&&g.settled>=g.visit&&
               g.bookings-g.visit<=Garage::capacity,"ticket ordering");
        int num=0,rolling=0,enter=0,depart=0,backing=0,park=0,paid=0,tickets=0,reserved=0;
        for(int i=0;i<Garage::capacity;i++){
            auto& r=g.slots[i];
            if(r.phase!=last[i]){
                if(r.phase==Phase::Reverse)++backs;
                if(r.phase==Phase::Parked)++arrivals;
                last[i]=r.phase;
            }
            if(r.owner<0)continue;
            ++reserved;
            tickets+=r.ticket;paid+=r.paid;
            expect(g.find(r.owner)==&r&&(!r.paid||r.ticket),"duplicate driver or stale payment");
            if(r.phase==Phase::Approach)expect(w.fleet[r.owner].travel>=g.eligibleAfter[r.owner],"shopper reparks immediately");
            if(!r.controlled())continue;
            auto& c=w.fleet[r.owner];
            ++num;
            rolling+=c.speed>.05f;
            enter+=r.phase==Phase::Enter;
            depart+=r.phase==Phase::Depart;
            backing+=r.phase==Phase::Reverse;
            park+=r.phase==Phase::Parked;
            if(r.s>.4f||r.phase!=Phase::Enter)step=max(step,(c.center()-before[i]).len()*hz);
            before[i]=c.center();
            if(g.out.driver==c.id&&g.out.screen==Display::Price){
                if(lastQuote!=r.number){++quotes;lastQuote=r.number;price=r.fee;}
                expect(c.speed<.09f&&price==g.fee&&price==r.fee&&price>=500&&price<=9500&&
                       price%500==0&&g.out.arm.angle==0&&!r.paid,"price interlock");
            }
            if(r.hold==Hold::Traffic&&c.speed<.1f)stops++;
            auto a=cars[c.model];V loc=garageLocal(c.center());
            if(r.below)expect(!w.touchesCar(c.center())||loc.x<10,"phantom surface car");
            for(float z:{a.front,-a.rear})for(float x:{a.track,-a.track}){
                P tyre=c.pose.p+c.pose.x*x+c.pose.z*z;
                V q=garageLocal(tyre.flat());
                float roadY=q.x<=0?w.ground(tyre.flat()):q.x<run?rampHeight(w,q.x,q.z):slab(w);
                h=max(h,fabsf(tyre.y+.004f-roadY));
            }
            for(auto& other:w.fleet){
                if(other.id==c.id||other.hidden)continue;
                bool garage=g.controls(other.id);
                if(!garage&&r.below)continue;
                float gap=bodyGap(c.center(),c.forward(),other.center(),other.forward());
                if(garage)parallel=min(parallel,gap);
                else road=min(road,gap);
            }
            for(auto gate:{&g.in,&g.out})if(fabsf(loc.x-gate->x)<2.42f&&loc.z*gate->side>.25f){
                expect(gate->driver==c.id&&gate->accepted&&gate->arm.angle>.998f,"boom intersects vehicle");
            }
            // Only the roof portion inside the header is beneath concrete.
            // Clip the two longitudinal roof rails at the leading edge. The
            // high rear of a descending car is still outside until it passes.
            if(loc.x>=cut-3.6f&&loc.x<back)for(float side:{-.96f,.96f}){
                P centre=c.pose.p+c.pose.y*a.height+c.pose.x*side;
                P a0=centre-c.pose.z*2.345f,b0=centre+c.pose.z*2.345f;
                float x=garageLocal(a0.flat()).x,y=garageLocal(b0.flat()).x;
                constexpr float edge=cut-.235f;
                if(max(x,y)<edge)continue;
                if(x<edge)a0=a0+(b0-a0)*((edge-x)/(y-x));
                if(y<edge)b0=b0+(a0-b0)*((edge-y)/(x-y));
                float ceiling=slab(w)+(max(x,y)<room?3.06f:2.68f);
                wall=min(wall,ceiling-max(a0.y,b0.y));
            }
        }
        expect(g.bookings-g.visit==reserved&&g.issued-g.visit==tickets&&g.settled-g.visit==paid,"slot accounting");
        active=max(active,num); moving=max(moving,rolling);
        // A car may wait within a phase. Count actual motion separately.
        overlap+=enter&&depart&&backing;
        allMoving+=rolling==Garage::capacity;
        entries=max(entries,enter);exits=max(exits,depart);
        reverse=max(reverse,backing);stays=max(stays,park);
    }
    expect(g.bookings==g.visit&&g.issued==g.visit&&g.settled==g.visit&&backs==g.visit&&
           quotes==g.visit&&arrivals==g.visit,"outstanding ticket");
    expect(g.visit>=seconds/60&&overlap>hz&&active==Garage::capacity&&moving>=3&&
           entries>=2&&exits>=2&&stays>=2,"concurrent operations");
    expect(step<8.6f&&road>.1f&&parallel>.1f&&h<.02f&&wall>.12f,"traffic or headroom");
    std::cout<<"Garage "<<hz<<" Hz "<<float(ticks)/hz<<" s, tickets "<<g.issued<<" reversed "<<backs
             <<" parked "<<arrivals<<" prices "<<quotes<<" paid "<<g.settled<<" rejoined "<<g.visit
             <<" traffic holds "<<stops<<" gap "<<road<<" m, headroom "<<wall<<" m, tyre "<<h*1000
             <<" mm, peak "<<step<<" m/s, errors "<<errors<<"\n"
             <<"Parallel active/moving "<<active<<"/"<<moving<<" in/reverse/stay/out "<<entries<<"/"<<reverse
             <<"/"<<stays<<"/"<<exits<<" phase overlap "<<float(overlap)/hz
             <<" s, all moving (>0.05 m/s) "<<float(allMoving)/hz<<" s, minimum "<<parallel<<" m\n";
    int yields=0;
    // Hold the first car on each leg and require that same booking to
    // finish. Other drivers may overtake at the stalls and pay first.
    for(V target:{ramp(18,-1.55f),ramp(49.9f,5.5f),ramp(18,1.55f)}){
        w.lastTime=-1;
        int held=0;
        float gap=100,separation=100;
        bool done=false;
        for(int i=0;i<240*hz;i++){
            bool active=held<hz*6;
            follow(w,float(i)/hz,active?Layer::garage:Layer::street,active?target:V{800,800});
            auto& first=g.slots[0];
            if(g.bookings&&first.number!=1){done=true;break;}
            for(auto& r:g.slots)if(r.controlled()){
                auto& car=w.fleet[r.owner];
                if(active){
                    gap=min(gap,car.fromBody(target).len());
                    if(r.number==1&&r.hold==Hold::Player&&car.speed<.04f)++held;
                }
                for(auto& j:g.slots)if(j.controlled()&&j.owner>r.owner){
                    auto& other=w.fleet[j.owner];
                    separation=min(separation,bodyGap(car.center(),car.forward(),other.center(),other.forward()));
                }
            }
        }
        expect(held>=6*hz&&done&&gap>.29f&&separation>.1f,"yield and resume");
        if(held>=6*hz&&done)++yields;
    }
    std::cout<<"Garage pedestrian holds "<<yields<<"/3, errors "<<errors<<"\n";
    return errors;
}
}
