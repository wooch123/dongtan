#pragma once
#include "../../src/mobility/northshops.hpp"
#include "../../src/mobility/civic_gate.hpp"
#include "../../src/mobility/crowd.hpp"
#include "../../src/mobility/tower_walk.hpp"
#include "../../src/mobility/rank_cycle.hpp"
#include "../../src/mobility/rank_basket_cycle.hpp"
#include "../../src/mobility/bank_apron.hpp"
#include <iostream>

namespace village::mobility::northshops {
// Sweeping a 4.90 x 2.06 m rectangle straight in or out produces one
// longer rectangle. Test its full edges and corners against each barrier
// capsule. The largest separating projection is a lower bound on space.
inline float sweptGap(const World& w,V first,V last,V along){
    V mid=(first+last)*.5f,across=along.left();
    float half=2.45f+(last-first).len()*.5f,spare=100;
    for(const auto& b:w.barriers){
        auto separation=[&](V axis){
            float a=dot(b.a-mid,axis),z=dot(b.b-mid,axis);
            float span=half*fabsf(dot(axis,along))+1.03f*fabsf(dot(axis,across));
            return max(min(a,z),-max(a,z))-span-b.r;
        };
        float gap=max(separation(along),separation(across));
        if(gap>=spare)continue;
        if((b.b-b.a).len()>.0001f)gap=max(gap,separation((b.b-b.a).unit().left()));
        spare=min(spare,gap);
    }
    return spare;
}
inline bool inspectWestApron(const World& w,const TaxiRank& rank){
    int errors=0;
    auto fail=[&](const char* why,V p){
        if(errors++<7)std::cout<<"West apron "<<why<<" t "<<rank.along(p)<<" depth "<<-rank.inset(p)-19.4f<<"\n";
    };
    WestApron west(rank);
    int crossing=0,driving=0,posts=0,cuts=0,gutters=0,caps=0,bars=0,stencil=0;
    float rise=0,bank=0,room=10,roof=10,turn=10;
    auto passage=[&](V a,V b){
        if(!w.clear(b,.42f)||!w.validSpawn(b)||(w.step(a,b-a)-b).len()>.003f)fail("west walk",b);
        rise=max(rise,fabsf(w.ground(a)-w.ground(b))/.05f);
        ++crossing;
    };
    for(float sign:{-1.f,1.f}){
        for(float x:{1.79f,WestApron::guide,2.28f}){
            for(int j=0;j<800;++j){
                float t=-1+sign*(j-400)*.05f;
                V p=west.at(t,x);
                passage(p,west.at(t+sign*.05f,x));
                auto m=w.pixel(p);
                if((t<0&&(m.asphalt>127||m.path<128))||(t>3.4f&&m.asphalt<128))fail("west mask",p);
                bank=max(bank,fabsf(w.ground(west.at(t,x+.5f))-w.ground(west.at(t,x-.5f))));
            }
        }
        for(int j=0;j<360;++j){
            float x=11+sign*(j-180)*.05f;
            V p=west.at(3.92f,x);
            passage(p,west.at(3.92f,x+sign*.05f));
            if(x>6&&w.pixel(p).path<128)fail("west shoulder",p);
        }
    }
    int cells=0,edging=0,pavers=0,vergeSteps=0,bevels=0;
    unsigned rooted=0;
    // Check the actual top faces and their distance above the walk mesh.
    for(auto& [key,b]:w.batches)if(b.detail==1&&(b.center-west.at(-8,8)).len()<86){
        for(auto& v:b.vert){
            if((v.color>>24)!=Granite)continue;
            V p=v.p.flat();
            float t=west.along(p),x=west.depth(p);
            if(t< -21.801f||t>2.901f||x<5.179f||x>18.701f)continue;
            float h=v.p.y-w.ground(p);
            if(v.color==Paint(0x62594c,Granite).code()){
                if(h<.021f||h>.092f)fail("shop bevel",p);
                ++bevels;
            }
            if(v.color==Paint(0x908476,Granite).code()&&fabsf(h-.032f)<.0002f)++edging;
            if(v.color==Paint(0x817167,Granite).code()&&fabsf(h-.018f)<.0002f)++pavers;
            if(fabsf(h-.019f)>.0002f||v.color<Paint(0x41362a,Granite).code()||
               v.color>Paint(0x54493d,Granite).code())continue;
            ++cells;
            int index=0;
            for(float centre:{-16.836f,-9.055f,-6.607f,-5.46f,-4.19f}){
                if(t<=centre&&centre<t+.26f&&x<=6.025f&&x+.26f>6.025f)rooted|=1u<<index;
                ++index;
            }
        }
    }
    for(float sign:{-1.f,1.f})for(float x:{4.78f,7.04f,7.22f}){
        for(int i=0;i<360;++i){
            float t=-10.f+sign*(i-180)*.05f;
            V a=west.at(t,x),b=west.at(t+.05f*sign,x);
            if(!w.clear(b,.36f)||!w.validSpawn(b)||(w.step(a,b-a)-b).len()>.003f||
               fabsf(w.ground(a)-w.ground(b))>.003f)fail("shop verge",b);
            ++vergeSteps;
        }
    }
    std::cout<<"Shop verge steps "<<vergeSteps<<" pits "<<cells/4<<" roots "<<rooted
             <<" edge "<<edging/4<<" pavers "<<pavers/2<<" bevels "<<bevels/4<<"\n";
    if(cells!=129*4||rooted!=31||edging!=27*4||pavers!=1771*4||bevels!=40||vergeSteps!=2160)
        fail("shop paving",west.at(-5.46f,6.025f));
    // The crossing guide passes between the granite pair. Check both
    // directions at either edge of a narrow pushchair path. At the drive
    // the east side of the new case must clear the whole walking line.
    V bike=west.scooter(),nose=west.nose();
    int stones=0,checks=0,hits=0,cases=0;
    float footRoom=10,tyreEnd=10,paintEnd=0,wheelGap=10,boxGap=10;
    for(float t:WestApron::stonePosts){
        V p=west.at(t,WestApron::stoneInset);
        for(auto& b:w.barriers)if((b.a-p).len()<.002f&&(b.b-p).len()<.002f&&fabsf(b.r-.156f)<.001f)++stones;
        if(w.validSpawn(p)||w.clear(p,.29f))fail("stone post",p);
    }
    for(auto& [key,b]:w.batches)if(b.parked&&(b.center-bike).len()<.02f){
        for(auto& v:b.vert){
            V p=v.p.flat();
            if(v.color==Paint(0x9c9793,Cloth).code())++cases;
            tyreEnd=min(tyreEnd,west.depth(p));
        }
    }
    for(auto& [key,b]:w.batches)if(b.detail==1&&(b.center-bike).len()<86){
        for(auto& v:b.vert){
            if(v.color!=Paint(0xeee9db,RoadPaint).code()&&v.color!=Paint(0xd9d4c5,RoadPaint).code())continue;
            float t=west.along(v.p.flat()),d=west.depth(v.p.flat());
            if(t>2.44f&&t<3.68f&&d<4.f)paintEnd=max(paintEnd,d);
        }
    }
    float paintGap=tyreEnd-paintEnd;
    for(int sign:{-1,1}){
        for(float t:{.75f,.924f,1.098f,3.92f}){
            for(int i=0;i<160;++i){
            float d=5.47f+sign*(i-80)*.025f;
                V a=west.at(t,d),b=west.at(t,d+.025f*sign);
                if(!w.clear(b,.42f)||!w.validSpawn(b)||(w.step(a,b-a)-b).len()>.003f)fail("post gap",b);
                if(t>3)for(auto& bar:w.barriers)
                    footRoom=min(footRoom,(b-nearest(b,bar.a,bar.b)).len()-bar.r-.42f);
                ++checks;
            }
        }
        for(float z:{0.f,-.73f}){
            V normal=nose.left()*float(sign),centre=bike+nose*z,p=centre+normal*.737f;
            if(!w.validSpawn(p))fail("scooter start",p);
            for(int k=0;k<32;++k){
                p=w.step(p,normal*(-.018f));
                if(!w.validSpawn(p))fail("scooter stop",p);
            }
            float gap=dot(p-centre,normal);
            (z<0?boxGap:wheelGap)=gap;
            if(fabsf(gap-(z<0?.61f:.5816f))>.002f)fail("scooter clearance",p);
            ++hits;
        }
    }
    std::cout<<"West corner posts "<<stones<<" pad "<<cases<<" steps "<<checks<<" contact "<<hits
             <<" wheel "<<wheelGap<<" box "<<boxGap<<" paint "<<paintGap<<" spare "<<footRoom<<"\n";
    if(stones!=2||cases!=24||checks!=1280||hits!=4||footRoom<.02f||paintGap<.14f||
       paintGap>.38f||w.validSpawn(bike))fail("corner hardware",bike);
    // Two straight lanes. Sample the whole footprint against the playable
    // edge as well as testing the continuous swept area against barriers.
    for(float t:{5.91f,8.42f}){
        V direction=west.edge.u.left();
        room=min(room,sweptGap(w,west.at(t,1.25f),west.at(t,18.f),direction));
        for(int j=0;j<=335;++j){
            float x=1.25f+j*.05f;
            for(float side:{-1.03f,1.03f})for(float bumper:{-2.45f,2.45f}){
                V p=west.at(t+side,x+bumper);
                if(!w.validSpawn(p)||w.pixel(p).asphalt<128)fail("west car",p);
                if(x+bumper>west.front+.2f)roof=min(roof,w.ground(west.at(6.46f,west.front))+2.368f-w.ground(p));
                ++driving;
            }
        }
    }
    for(auto& b:w.barriers){
        float t=west.along(b.a),x=west.depth(b.a);
        if(t< -4.3f||t>16.5f||x<.6f||x>4.6f||(b.b-b.a).len()>.01f)continue;
        if(fabsf(b.r-.083f)>.001f&&fabsf(b.r-.111f)>.001f)continue;
        if(w.validSpawn(b.a)||w.clear(b.a,.29f))fail("west post",b.a);
        ++posts;
    }
    for(auto& [key,b]:w.batches)if(b.detail==1&&(b.center-west.at(6,5)).len()<86){
        for(const auto& v:b.vert){
            V p=v.p.flat();
            float t=west.along(p),x=west.depth(p);
            if(x>3.3f&&x<5.1f&&t> -4.6f&&t< -3.1f&&v.color==Paint(0xe5d4c3,RoadPaint).code())++stencil;
            if(t>3.2f&&t<21&&fabsf(x+.38f)<.105f&&v.color==Paint(district::amber,RoadPaint).code())
                fail("line across garage",p);
            if(t< -1.5f||t>21.5f||x<-.12f||x>6)continue;
            if(v.color==Paint(0x77736a,Steel).code()&&x>5.2f&&x<5.45f)++gutters;
            if(v.color==Paint(0x66564a,Cover).code())++caps;
            if(v.color==Paint(0xeee9db,RoadPaint).code()||v.color==Paint(0xd9d4c5,RoadPaint).code())++bars;
            if((v.color>>24)==Granite&&t>1.5f&&t<2.8f&&x>1.31f&&x<2.6f){
                float d=hypotf(t+1,x-4);
                if(fabsf(d-4)<.09f){
                    turn=min(turn,fabsf(v.p.y-w.ground(p)));
                    if(v.p.y-w.ground(p)>.038f)fail("west high curb",p);
                    ++cuts;
                }
            }
        }
    }
    // Turning back toward the avenue used to catch the player in the
    // narrow gap between the retaining wall and the rear shop corner.
    for(int route:{0,1}){
        Player player;
        player.reset(7+route);
        player.p=route?west.at(6,20):west.at(7,17);
        V ray=west.at(6,route?10.f:2.f)-player.p;
        player.yaw=atan2f(ray.x,ray.z);
        for(int i=0;i<600;++i){
            player.yaw+=2*pi/600;
            player.move(w,1.f/60.f,1,0,i>=180&&i<420);
            if(!w.validSpawn(player.p))fail("west return",player.p);
        }
    }
    if(w.validSpawn(west.at(2,21))||w.clear(west.at(6,west.back),.29f)||
       w.clear(west.at(2.62f,5.84f),.29f))fail("west wall",west.at(6,west.back));
    std::cout<<"West apron steps "<<crossing<<" corners "<<driving<<" grade "<<rise<<" cross "<<bank
             <<" room "<<room<<" roof "<<roof<<" posts "<<posts<<" curb "<<cuts<<"/"<<turn
             <<" slots "<<gutters/4<<" lid "<<caps/4<<" bars "<<bars/20<<"\n";
    if(crossing!=5520||driving!=2688||rise>.046f||bank>.03f||room<.3f||roof<2.26f||
       posts!=12||cuts<6||gutters!=384||caps!=4||bars!=460||stencil!=160)fail("west apron",west.at(4,4));
    return !errors;
}
inline bool inspectPlazaIsland(const World& w,const Lane& lane,const Cut& west){
    auto east=std::find_if(lane.cuts.begin(),lane.cuts.end(),[](const Cut& c){return c.id==108;});
    if(east==lane.cuts.end())return false;
    float left=west.s+west.half,right=east->s-east->half;
    float a=west.s-west.half,b=east->s+east->half;
    int steps=0,errors=0,joints=0,raised=0,rear=0,ties=0,paint=0;
    float peak=0,clearance=99,seam=0;
    int panel=0,plinth=0,metal=0,crack=0,passage=0;
    float driveSpace=99,high=0;
    V base=lane.kerb(right-.417f,1,east->depth-.704f);
    if(w.clear(base,.28f)||w.validSpawn(base))++errors;
    // Walk from the cross pavement up the open centre of the passage.
    for(int sign:{-1,1})for(float x:{1.55f,1.83f,2.11f}){
        V last;
        for(int i=0;i<=120;++i){
            V p=lane.kerb(left+x,1,1.35f+(sign>0?i:120-i)*.035f);
            if(!w.validSpawn(p)||!w.clear(p,.38f))++errors;
            if(i){
                if((w.step(last,p-last)-p).len()>.003f)++errors;
                ++passage;
            }
            last=p;
        }
    }
    // Walk across both drive mouths, including the low side of the
    // bevel. The kerb itself is outside the pedestrian through line.
    for(int sign:{-1,1})for(float z:{1.14f,1.85f,2.65f}){
        V prev;
        for(int i=0;i<=360;i++){
            float s=a+(b-a)*(float(sign>0?i:360-i)/360);
            V p=lane.kerb(s,1,z);
            if(!w.validSpawn(p)||w.pixel(p).asphalt>127||w.pixel(p).path<128)++errors;
            if(i){
                if((w.step(prev,p-prev)-p).len()>.003f)++errors;
                peak=max(peak,fabsf(w.ground(p)-w.ground(prev))/(p-prev).len());
                ++steps;
            }
            prev=p;
        }
    }
    for(auto& [key,batch]:w.batches){
        if(batch.detail!=1||(batch.center-lane.kerb(left,1)).len()>68)continue;
        for(const auto& v:batch.vert){
            V p=v.p.flat();
            float s=lane.along(p);
            if(s<a-.95f||s>b+.6f)continue;
            float z=dot(p-lane.kerb(s,1),lane.base.u.left());
            if(z<-.8f||z>5.6f)continue;
            if(s>right-.82f&&z>4.54f&&s<right+.05f){
                if(v.color==Paint(0x252630).code()||v.color==Paint(0xc79537,Granite).code()){
                    driveSpace=min(driveSpace,right-s);
                    high=max(high,v.p.y-w.ground(base));
                    if(v.color==Paint(0x252630).code())++panel;else ++plinth;
                }
            }
            if(v.color==Paint(0x46413e).code()&&s>left&&s<right+.45f&&z>.15f&&z<2.f){
                if(v.p.y-w.ground(p)<.031f||v.p.y-w.ground(p)>.158f)++errors;
                ++crack;
            }
            if(v.color==Paint(0x554c45,Cover).code()&&s>left&&s<right+.45f&&z>1&&z<3.f){
                if(fabsf(v.p.y-w.ground(p)-.038f)>.001f)++errors;
                ++metal;
            }
            if(v.color==Paint(0x504c48,Metal).code()&&z<0&&fabsf(v.p.y-w.ground(p)-.042f)<.002f)++ties;
            if(v.color==Paint(0x514e49,Plain).code()&&fabsf(z+.442f)<.002f)++joints;
            if(v.color==Paint(district::amber,RoadPaint).code()&&z<0){
                clearance=min(clearance,-.442f-z);
                ++paint;
            }
            if(s<left||s>right||v.color!=Paint(0x494a50,Granite).code())continue;
            float h=v.p.y-w.ground(p);
            if(z<.1f&&h>.04f){
                seam=max(seam,fabsf(h+.005f-(lip(lane,lane.kerb(s,1))-.007f)));
                ++raised;
            }
            if(z>5.35f)++rear;
            if(z>1.051f&&fabsf(h-.023f)>.002f)++errors;
        }
    }
    if(passage!=720||driveSpace<.15f||panel!=24||plinth!=24||high<1.59f||high>1.63f||
       metal!=8||crack<48)++errors;
    std::cout<<"Plaza vacancy board "<<panel<<" footing "<<plinth<<" high "<<high
             <<" drive spare "<<driveSpace<<" passage "<<passage<<" caps "<<metal
             <<" fractures "<<crack<<" errors "<<errors<<"\n";
    if(steps!=2160||peak>.055f||ties!=24||joints<24||raised<8||rear<20||
       paint<20||clearance<.02f||seam>.003f)++errors;
    std::cout<<"Plaza divider "<<steps<<" grade "<<peak<<" joint edges "<<joints<<" curb "<<raised
             <<" seam "<<seam<<" rear "<<rear<<" ties "<<ties<<" paint "<<paint<<" gap "<<clearance
             <<" errors "<<errors<<"\n";
    return !errors;
}

inline bool inspectPlazaControls(const World& w,const Lane& lane,const Cut& c){
    const bool west=c.id==116;
    const auto& pts=w.find(c.id).pts;
    int i=west?4:3;
    V u=(pts[i]-pts[i-1]).unit(),in=u.left();
    V mouth=lane.kerb(c.s,1,c.depth),face=mouth-in*.245f;
    int errors=0,steps=0,beacon=0,edge=0,bar=0,nearLight=0,farLight=0;
    float room=99;
    // Sweep both ways behind the warning blocks and across the mouth.
    // Also walk up to the warning post and step away from it.
    for(float z:{.86f,1.41f})for(int sign:{-1,1}){
        V prev;
        for(int j=0;j<=160;++j){
            // Bend around the bins on the divider side of I Plaza and
            // the vacancy display at Leaders. Cross each centre straight.
            float x=(j-80)*.04f*sign;
            float turn=west?clamp((x-1.49f)/1.36f,0.f,1.f):clamp((-x-1.25f)/.87f,0.f,1.f);
            V p=face+u*x-in*(z+turn*(west?1.f:.37f));
            if(sign>0)for(const auto& b:w.barriers)
                room=min(room,(p-nearest(p,b.a,b.b)).len()-b.r);
            if(!w.validSpawn(p)||(j&&(w.step(prev,p-prev)-p).len()>.003f))++errors;
            if(j)++steps;
            prev=p;
        }
    }
    if(west){
        V post=face-u*2.846f-in*.159f,p=post-in*.75f;
        if(w.validSpawn(post)||!w.validSpawn(p))++errors;
        for(int j=0;j<32;++j)p=w.step(p,in*.024f);
        float stopped=dot(post-p,in);
        if(stopped<.428f||stopped>.47f||!w.clear(p,.288f))++errors;
        for(int j=0;j<20;++j)p=w.step(p,-in*.024f);
        if(dot(post-p,in)<.90f||!w.validSpawn(p))++errors;
    }
    for(auto& [key,batch]:w.batches){
        if(batch.detail!=1||(batch.center-mouth).len()>68)continue;
        for(const auto& v:batch.vert){
            V q=v.p.flat()-face;
            float d=dot(q,in),x=dot(q,u);
            if(fabsf(x)>3.1f||d<-.5f||d>3.6f)continue;
            if(west){
                if(v.color==Paint(0xaf2131,CarPaint).code()&&x< -2.73f&&d<-.04f)++beacon;
                if(v.color==Paint(0xb98d30,Granite).code()&&x< -2.f&&d>.21f)++edge;
            }else{
                if(v.color==Paint(0xfa3936,Bulb).code()&&d>2.8f&&d<3.f&&fabsf(x)<1.5f)++bar;
                if(v.color==Paint(0xd5f0f2,Illuminated).code()&&x>1.68f){
                    if(1.92f-(x-.0462f*d)>.057f)++errors;
                    if(d>1.16f&&d<1.49f)++nearLight;
                    if(d>2.56f&&d<2.89f)++farLight;
                }
            }
        }
    }
    if(west?(!beacon||edge!=96):(bar!=4||nearLight!=24||farLight!=24))++errors;
    if(room<.36f)++errors;
    std::cout<<"Plaza controls "<<c.id<<" steps "<<steps<<" room "<<room<<" beacon "<<beacon<<" kerb "<<edge
             <<" arm "<<bar<<" lights "<<nearLight<<"/"<<farLight<<" errors "<<errors<<"\n";
    return !errors;
}

inline bool inspectLohasPaving(const World& w,const Lane& lane,const Cut& drive){
    const auto& wall=w.find(85).pts;
    V u=(wall[1]-wall[0]).unit(),out=-u.left();
    auto at=[&](float x,float d){return wall[1]+u*x+out*d;};
    int errors=0,walk=0,left=0,right=0;
    float spare=10;
    for(auto& [key,b]:w.batches){
        if(b.detail!=1||(b.center-wall[1]).len()>67)continue;
        for(auto& v:b.vert)if((v.color>>24)==Tactile){
            auto p=v.p.flat();
            float x=dot(p-wall[1],u),d=dot(p-wall[1],out);
            if(x< -2.3f||x>0||d<1.5f||d>3.5f)continue;
            if(x< -1.58f)++left;
            else if(x> -1.f&&d>1.87f)++right;
            else ++errors;
            spare=min(spare,fabsf(lane.along(p)-drive.s)-drive.half);
            if(fabsf(v.p.y-w.ground(p)-.036f)>.001f)++errors;
        }
    }
    for(float d:{1.76f,2.24f,3.29f})for(int sign:{1,-1}){
        V prev;
        for(int j=0;j<=96;j++){
            V p=at(-2.51f+.03f*(sign>0?j:96-j),d);
            if(!w.validSpawn(p)||(j&&(w.step(prev,p-prev)-p).len()>.003f))++errors;
            prev=p;
            ++walk;
        }
    }
    for(int j=0;j<12;j++){
        V p=at(.296f,.33f+.086f*j);
        if(w.clear(p,.025f)||!w.validSpawn(p+u*.54f))++errors;
    }
    V toe=at(.296f,2.14f);
    for(int i=0;i<30;i++)toe=w.step(toe,-out*.026f);
    float stop=dot(toe-wall[1],out);
    if(stop<1.61f||stop>1.65f||!w.validSpawn(toe))++errors;
    if(left!=48||right!=40||spare<.08f)++errors;
    std::cout<<"Lohas paving "<<left/4<<" + "<<right/4<<" spare "<<spare<<" walk "<<walk
             <<" stop "<<stop<<" errors "<<errors<<"\n";
    return !errors;
}

inline bool inspectSouthParking(const World& w,const Lane& lane,const Cut& drive){
    auto at=[&](float s,float d){return lane.kerb(s,-1,d);};
    float start=drive.s+southApron;
    int errors=0,mask=0,meters=0,posts=0,ribs=0,walk=0,invalid=0;
    float grade=0,spare=20;
    for(float d:{1.5f,2.06f,2.58f})for(int sign:{-1,1}){
        V prev;
        for(int i=0;i<=650;i++){
            float t=(sign>0?i:650-i)/650.f;
            V p=at(southRow-1+(southEnd-southRow+2)*t,d);
            if(!w.validSpawn(p)||w.pixel(p).path<128||w.pixel(p).asphalt>=128)++errors;
            if(i){
                if((w.step(prev,p-prev)-p).len()>.003f)++errors;
                grade=max(grade,fabsf(w.ground(p)-w.ground(prev))/(p-prev).len());
                ++walk;
            }
            prev=p;
            if(d==1.5f&&sign>0)for(auto& b:w.barriers)
                spare=min(spare,(p-nearest(p,b.a,b.b)).len()-b.r-.29f);
        }
    }
    for(float s:{southPay,southPayEnd}){
        if(!w.clear(at(s,.65f),.08f)&&!w.clear(at(s,1.01f),.08f))++meters;
        for(int side:{-1,1}){
            Player p;
            p.p=at(s+2*side,2.72f);
            V ray=at(s,.65f)-p.p;
            p.yaw=atan2f(ray.x,ray.z);
            for(int i=0;i<600;i++){
                p.yaw+=2*pi/600;
                p.move(w,1.f/60.f,1,0,i>=180&&i<420);
                if(!w.validSpawn(p.p))++invalid;
            }
        }
    }
    for(int i=0;i<3;i++)if(!w.clear(at(southRow-.57f-1.24f*i,-1.45f),.05f))++posts;
    vector<std::pair<float,float>> runs;
    for(auto& [key,b]:w.batches){
        if(b.parked){
            for(int i=0;i<4;i++)if((b.center-at(southRow+(2*i+1)*southHalf,-1.134f)).len()<.24f)
                mask|=1<<i;
            continue;
        }
        if(b.detail!=1||(b.center-at(southPay,0)).len()>67)continue;
        for(size_t j=0;j<b.vert.size();j++){
            auto& v=b.vert[j];
            if(v.color==Paint(0x5d605f,Steel).code()&&(v.p.flat()-at(southPay+.46f,-.23f)).len()<.36f)++ribs;
            if((v.color>>24)!=Guide||j+3>=b.vert.size())continue;
            float a=lane.along(v.p.flat()),z=lane.along(b.vert[j+1].p.flat());
            if((v.p.flat()-at(a,2.06f)).len()<.22f&&a>=start-.01f&&a<southGuideJoint-.01f&&z>a+.01f)
                runs.emplace_back(a,z);
            j+=3;
        }
    }
    std::sort(runs.begin(),runs.end());
    float joint=0,end=start;
    for(auto [a,b]:runs){joint=max(joint,fabsf(a-end));end=b;}
    if(mask!=15||meters!=2||posts!=3||ribs!=40||joint>.003f||fabsf(end-southGuideJoint)>.003f||
       grade>.055f||spare<.06f||invalid)++errors;
    std::cout<<"South parking mask "<<mask<<" meters "<<meters<<" posts "<<posts<<" ribs "<<ribs
             <<" walk "<<walk<<" grade "<<grade<<" spare "<<spare<<" invalid turns "<<invalid
             <<" guide "<<start<<" to "<<end<<" joint "<<joint<<" errors "<<errors<<"\n";
    return !errors;
}

inline bool inspectDeliveryStop(const World& w,const Lane& lane,const Cut& c){
    const V p=lane.kerb(deliveryStop,1,deliveryInset),u=lane.frame(deliveryStop).u;
    int bodies=0,capsules=0,panels=0,screen=0,treads=0,walk=0,invalid=0;
    float curb=10,drive=10,posts=10;
    for(auto& [key,b]:w.batches){
        if(!b.parked||(b.center-p).len()>=.1f||b.vert.empty())continue;
        ++bodies;
        for(const auto& a:b.vert){
            V q=a.p.flat();
            if((q-p).len()>1.36f)++invalid;
            bool panel=a.color==Paint(0x222328,Plain).code()&&a.p.y-w.ground(q)>.85f;
            if(panel)++panels;
            if(a.color==Paint(0x384756,CarPaint).code()&&a.p.y-w.ground(q)>1.06f)++screen;
            if(a.color==Paint(0x56575d).code()&&a.p.y-w.ground(q)<.39f)++treads;
            float s=lane.along(q);
            curb=min(curb,lane.across(lane.kerb(s,1))-lane.across(q));
            drive=min(drive,c.s-c.half-s);
            for(float t:{59.55f,60.81f,62.04f})
                posts=min(posts,(q-lane.kerb(t,1,-1.45f)).len()-.13f);
        }
    }
    for(const auto& b:w.barriers)if(((b.a+b.b)*.5f-p).len()<.01f&&
        fabsf(b.r-.2916f)<.001f&&dot(b.b-b.a,u)>1.53f)++capsules;
    // Walk past the cargo box in both directions, then try to enter
    // the occupied footprint from the sidewalk and the shoulder.
    auto path=[&](float x){
        float aroundMeter=clamp((-x-.4f)/.83f,0.f,1.f);
        return lane.kerb(deliveryStop+x,1,.55f+.98f*aroundMeter);
    };
    for(int sign:{-1,1}){
        V a=path(-sign*2.1f);
        for(int j=1;j<=140;j++){
            V q=path(sign*(.03f*j-2.1f));
            if(!w.validSpawn(q)||(w.step(a,q-a)-q).len()>.003f)++invalid;
            a=q;
            ++walk;
        }
        for(int j=-1;j<=1;j++){
            // On the road side approach through the gap between the
            // first two orange posts, not from inside either post.
            V middle=(lane.kerb(59.55f,1,-1.45f)+lane.kerb(60.81f,1,-1.45f))*.5f;
            float x=sign<0?dot(middle-p,u)+.21f*j:.72f*j;
            V dir=u.left()*float(sign);
            V q=p+u*x+dir*.73f;
            if(!w.validSpawn(q))++invalid;
            for(int i=0;i<30;i++){
                q=w.step(q,dir*(-.025f));
                if(!w.validSpawn(q))++invalid;
            }
            float gap=dot(q-p,dir);
            // Contact with either the rounded tyre hull or the near
            // edge of the 66 by 64 cm box expanded by pedestrian radius.
            float dx=max(0.f,fabsf(x+.73f)-.33f);
            float expected=max(.2916f+.29f,.32f+sqrtf(max(0.f,.29f*.29f-dx*dx)));
            if(fabsf(gap-expected)>.002f)++invalid;
        }
    }
    if(bodies!=1||capsules!=1||panels<48||screen<24||treads<120||
       curb<.06f||drive<1.8f||posts<.12f||w.validSpawn(p))++invalid;
    std::cout<<"Delivery stop bodies "<<bodies<<" hulls "<<capsules<<" panels "<<panels<<" curb "<<curb
             <<" drive "<<drive<<" posts "<<posts<<" screen "<<screen<<" treads "<<treads
             <<" walk "<<walk<<" errors "<<invalid<<"\n";
    return !invalid;
}

inline bool inspectCityApron(const World& w,const Lane& lane,const Cut& c){
    auto at=[&](float s,float d){return lane.kerb(s,1,d);};
    const float east=c.s+c.half,first=cityMeter(c);
    const float frame=c.s+c.basinStart();
    const float stop=c.depth-.23f;
    // Sweep the full 4.90 m body only to the lowered arm, leaving
    // half a metre ahead of the bumper. The existing arm test stays.
    float room=sweptGap(w,at(c.s,-2.45f),at(c.s,stop-2.95f),lane.base.u.left());
    int steps=0,errors=0,meters=0,parked=0,slots=0,ties=0,dashes=0;
    float grade=0,spare=10,dashGap=10,bayGap=10;
    for(float inset:{1.5f,2.06f,2.58f})for(int sign:{1,-1}){
        V prev;
        for(int i=0;i<=500;i++){
            float t=(sign>0?i:500-i)/500.f;
            float s=c.s-3+(first+4*bayHalf+1-c.s+3)*t;
            V p=at(s,inset);
            if(!w.validSpawn(p)||w.pixel(p).path<128||w.pixel(p).asphalt>127)++errors;
            if(i){
                if((w.step(prev,p-prev)-p).len()>.003f)++errors;
                grade=max(grade,fabsf(w.ground(p)-w.ground(prev))/(p-prev).len());
                ++steps;
            }
            if(sign>0&&i%5==0)for(auto& b:w.barriers)
                spare=min(spare,(nearest(p,b.a,b.b)-p).len()-b.r-.29f);
            prev=p;
        }
    }
    int rails=0,turns=0,invalid=0;
    for(int k:{0,2,4}){
        float s=first+k*bayHalf;
        V u=lane.frame(s).u,post=at(s,.65f);
        if(!w.clear(post,.10f)&&!w.clear(post-u.left()*.314f,.04f))++meters;
        if(!k)continue;
        V rail=post+u.left()*.356f;
        if(!w.clear(rail,.042f)&&!w.clear(rail-u*.64f,.05f)&&!w.clear(rail+u*.64f,.05f))++rails;
        for(float side:{-1.f,1.f})for(float inset:{1.66f,2.39f}){
            Player p;
            p.p=at(s+1.54f*side,inset);
            V ray=rail-p.p;
            p.yaw=atan2f(ray.x,ray.z);
            for(int frame=0;frame<600;++frame){
                p.yaw+=side*6.2831853f/600.f;
                p.move(w,1.f/60.f,1,0,frame>=180&&frame<420);
                if(!w.validSpawn(p.p))++invalid;
                ++turns;
            }
        }
    }
    if(invalid||rails!=2)++errors;
    // Keep the front shrubs outside the shop and either behind or
    // above the exit light. These leaves never create player barriers.
    const auto& facade=w.find(108).pts;
    V eastWall=(facade[3]-facade[2]).unit();
    V lamp=at(c.s-1.852f,5.319f),bed=at(c.s-1.923f,6.78f);
    const float lantern=w.ground(bed)+2.486f;
    int leaves=0;
    float clearance=10.f,beacon=10.f;
    std::vector<std::pair<float,float>> guide;
    for(auto& [key,b]:w.batches){
        if(b.parked)for(int i=0;i<2;i++)
            if((b.center-at(first+(1+2*i)*bayHalf,-1.134f)).len()<.5f)parked|=1<<i;
        if(b.detail!=1||(b.center-at(c.s,0)).len()>67)continue;
        for(const auto& v:b.vert){
            if(v.color!=Paint(0x91a47c,Sprig).code()&&v.color!=Paint(0xadb57d,Sprig).code()&&
               v.color!=Paint(0xc5ce8d,Sprig).code())continue;
            V p=v.p.flat();
            if((p-bed).len()>3)continue;
            ++leaves;
            clearance=min(clearance,dot(p-facade[3],eastWall));
            beacon=min(beacon,max(v.p.y-lantern,dot(p-lamp,lane.base.u.left())-.082f));
        }
        for(size_t i=0;i+3<b.vert.size();i++){
            const auto& a=b.vert[i];
            V p=a.p.flat(),q=b.vert[i+1].p.flat();
            float s=lane.along(p);
            if(s<c.s-3||s>cityGuideJoint+.01f)continue;
            if(a.color==Paint(0x595754,Metal).code()){
                for(int j=0;j<7;j++){
                    float x=frame+j*.071f;
                    if((p-at(x,-.397f)).len()<.003f&&(q-at(x+.037f,-.397f)).len()<.003f)
                        slots|=1<<j;
                }
            }
            if(a.color==Paint(0x686460,Metal).code()&&fabsf(s-frame+.012f)<.002f&&
               fabsf(lane.along(q)-frame-.478f)<.002f)++ties;
            if(a.color==Paint(district::amber,RoadPaint).code()&&a.uv.x==0&&a.uv.z==0&&
               b.vert[i+1].uv.x>0&&s<first&&(at(s,-.56f)-p).len()<.32f){
                for(auto v:{p,q,b.vert[i+2].p.flat(),b.vert[i+3].p.flat()}){
                    float offset=lane.across(at(lane.along(v),0))-lane.across(v);
                    dashGap=min(dashGap,offset-.452f);
                    bayGap=min(bayGap,first-.0555f-lane.along(v));
                }
                ++dashes;
            }
            if((a.color>>24)==Guide&&a.uv.z==b.vert[i+1].uv.z&&a.uv.x<b.vert[i+1].uv.x&&
               a.uv.z<b.vert[i+3].uv.z&&s>east&&(p-at(s,1.91f)).len()<.003f)
                guide.emplace_back(s,lane.along(q));
        }
    }
    std::sort(guide.begin(),guide.end());
    float end=east+plazaLead,gap=0;
    for(auto [s,t]:guide){gap=max(gap,fabsf(s-end));end=t;}
    if(end<cityGuideJoint+.49f||gap>.003f||room<.15f||meters!=3||parked!=3||slots!=127||
       ties!=3||dashes!=3||dashGap<.035f||bayGap<.08f||grade>.055f||spare<.04f)++errors;
    if(leaves<4000||clearance<.025f||beacon<.012f)++errors;
    std::cout<<"City foliage "<<leaves<<" corner "<<clearance<<" beacon "<<beacon<<"\n";
    std::cout<<"City apron steps "<<steps<<" grade "<<grade<<" spare "<<spare<<" sweep "<<room
             <<" meters "<<meters<<" rails "<<rails<<" turns "<<turns<<" invalid "<<invalid
             <<" bay mask "<<parked<<" slots "<<slots<<" ties "<<ties
             <<" dashes "<<dashes<<" gap "<<dashGap<<" bay gap "<<bayGap<<" guide "<<guide.size()<<" joint "<<gap
             <<" end "<<end<<" errors "<<errors<<"\n";
    return !errors;
}

inline bool inspectLeaders(const World& w,const Lane& lane,const Cut& c){
    auto city=std::find_if(lane.cuts.begin(),lane.cuts.end(),[](const Cut& q){return q.id==103;});
    if(city==lane.cuts.end())return false;
    float left=c.s+c.half,right=city->s-city->half;
    auto at=[&](float s,float d){return lane.kerb(s,1,d);};
    int errors=0,walk=0,vehicles=0,posts=0,meters=0;
    float spare=10,peak=0,cover=10;
    for(float d:{1.5f,plazaInset,2.94f})for(int sign:{1,-1}){
        V prev;
        for(int i=0;i<=400;i++){
            float s=left+(right-left)*(sign==1?i:400-i)/400.f;
            V p=at(s,d);
            if(!w.validSpawn(p)||w.pixel(p).path<128||w.pixel(p).asphalt>127)++errors;
            if(i){
                if((w.step(prev,p-prev)-p).len()>.003f)++errors;
                peak=max(peak,fabsf(w.ground(p)-w.ground(prev))/(p-prev).len());
                ++walk;
            }
            if(sign==1&&i%4==0)for(auto& b:w.barriers)
                spare=min(spare,(nearest(p,b.a,b.b)-p).len()-b.r-.29f);
            prev=p;
        }
    }
    for(float s:{leadersBay-bayHalf,leadersBay+bayHalf}){
        if(!w.clear(at(s,.65f),.10f)&&!w.clear(at(s,1.01f),.09f))++meters;
    }
    for(float s:{50.04f,59.55f,60.81f,62.04f})if(!w.clear(at(s,-1.45f),.09f))++posts;
    // A diagonal running turn can make contact with both the parked
    // SUV and a rail end, even though the three straight walks pass.
    int turns=0,invalid=0;
    const float west=leadersBay-bayHalf,east=leadersBay+bayHalf;
    auto turn=[&](V from,V target){
        Player p;
        p.p=from;
        V ray=target-from;
        p.yaw=atan2f(ray.x,ray.z);
        for(int frame=0;frame<600;frame++){
            p.yaw+=6.2831853f/600;
            p.move(w,1.f/60.f,1,0,frame>=180&&frame<420);
            if(!w.validSpawn(p.p))++invalid;
            ++turns;
        }
    };
    turn(at(west,1.84f),at(east,1.84f));
    turn(at(east-2,2.72f),at(east,.65f));
    turn(at(east,1.84f),at(west,1.84f));
    turn(at(west+2,2.72f),at(west,.65f));
    if(invalid)++errors;
    // Project the ends of every actual guide tile onto the street axis.
    // Sort the intervals since neighbouring tiles may be in different batches.
    std::vector<std::pair<float,float>> runs;
    V lid=at(right-.49f,1.11f);
    for(const auto& [key,b]:w.batches){
        if(b.parked&&(b.center-at(leadersBay,-1.134f)).len()<1.f)++vehicles;
        if(b.detail!=1||(b.center-lid).len()>67)continue;
        for(size_t i=0;i+3<b.vert.size();i++){
            const auto& a=b.vert[i];
            if(a.color==Paint(0xc8a95c,Tactile).code())
                cover=min(cover,(a.p.flat()-lid).len()-.253f);
            if(a.color!=Paint(0xbca05a,Guide).code()||a.uv.z!=b.vert[i+1].uv.z||
               a.uv.x>=b.vert[i+1].uv.x||a.uv.z>=b.vert[i+3].uv.z)continue;
            float s=lane.along(a.p.flat()),t=lane.along(b.vert[i+1].p.flat());
            if(s>left&&t<right&&(at(s,plazaInset-.15f)-a.p.flat()).len()<.003f)
                runs.emplace_back(s,t);
        }
    }
    std::sort(runs.begin(),runs.end());
    float end=left+plazaLead,gap=0;
    for(auto [s,t]:runs){gap=max(gap,fabsf(s-end));end=t;}
    gap=max(gap,fabsf(end-(right-plazaLead)));
    if(gap>.003f||cover<.04f||cover>.15f||peak>.055f||spare<.04f||vehicles!=1||meters!=2||posts!=4)++errors;
    std::cout<<"Leaders walk "<<walk<<" grade "<<peak<<" spare "<<spare<<" guide "<<runs.size()
             <<" joint "<<gap<<" lid "<<cover<<" meters "<<meters<<" posts "<<posts
             <<" parked "<<vehicles<<" turning "<<turns<<" invalid "<<invalid<<" errors "<<errors<<"\n";
    return !errors;
}

inline bool inspectPlazaGuide(const World& w,const Lane& lane,const Cut& c){
    int steps=0,errors=0,edges=0;
    float peak=0,spare=99;
    const float start=Lane::tangent,end=c.s-c.half-plazaLead;
    auto guide=[&](float s){
        float t=clamp((s-start)/(plazaJoin(c)-start),0.f,1.f);
        return lane.kerb(s,1,2.35f+(plazaInset-2.35f)*t);
    };
    for(int sign:{-1,1})for(float d:{-.42f,0.f,.42f}){
        V prev;
        for(int j=0;j<=400;j++){
            float s=start+(end-start)*((sign>0?j:400-j)/400.f);
            V p=guide(s)+lane.base.u.left()*d;
            if(!w.validSpawn(p)||w.pixel(p).asphalt>127||w.pixel(p).path<128)++errors;
            if(j){
                if((w.step(prev,p-prev)-p).len()>.003f)++errors;
                peak=max(peak,fabsf(w.ground(p)-w.ground(prev))/(p-prev).len());
                ++steps;
            }
            if(sign>0&&j%4==0)for(auto& b:w.barriers)
                spare=min(spare,(nearest(p,b.a,b.b)-p).len()-b.r-.29f);
            prev=p;
        }
    }
    // Locate the ends of the two independently built strips, including
    // their width. A painted centreline alone can hide an open wedge.
    float west=start,east=end;
    V w0,w1,e0,e1;
    for(const auto& [key,b]:w.batches){
        if(b.detail!=1||(b.center-guide(26)).len()>68)continue;
        for(size_t i=0;i+3<b.vert.size();++i){
            const auto& a=b.vert[i];
            if(a.color==Paint(0x686463,Granite).code()&&a.uv.x>18&&a.uv.x<35)++edges;
            if((a.color>>24)!=Guide||a.uv.z!=b.vert[i+1].uv.z||a.uv.x>=b.vert[i+1].uv.x||
               a.uv.z>=b.vert[i+3].uv.z||a.color!=b.vert[i+3].color)continue;
            V p=a.p.flat(),q=b.vert[i+1].p.flat(),r=b.vert[i+2].p.flat(),t=b.vert[i+3].p.flat();
            float s=lane.along((p+t)*.5f),f=lane.along((q+r)*.5f);
            if((p-guide(s)).len()>.17f||s<start-.01f||f>end+.01f)continue;
            if(a.color==Paint(0xe4b43c,Guide).code()&&f>west){west=f;w0=q;w1=r;}
            if(a.color==Paint(0xbca05a,Guide).code()&&s<east){east=s;e0=p;e1=t;}
        }
    }
    if(west<=start||east>=end)return false;
    float gap=max((w0-e0).len(),(w1-e1).len());
    if(gap>.003f||fabsf(east-west)>.003f||peak>.055f||spare<.025f||edges<96)++errors;
    std::cout<<"Plaza guide "<<steps<<" edge gap "<<gap<<" grade "<<peak<<" spare "<<spare
             <<" stone "<<edges<<" errors "<<errors<<"\n";
    return errors==0;
}

inline bool inspectTowerWalk(const World& w,const Lane& lane,const Cut& cut){
    TowerWalk walk(w,lane,cut);
    int errors=0,steps=0,stones=0;
    float grade=0,crossfall=0,spare=99;
    float end=cut.s-cut.half-.72f;
    auto center=[&](float s){
        return s<walk.end()?walk.guide(s):walk.at(s,apronInset);
    };
    // Sweep the guide and both shoulders. The two street fixtures
    // beside the western end must stay outside the full walking radius.
    int count=int(ceilf((end-towerJoin)/.04f));
    for(float d:{-.52f,0.f,.52f})for(int sign:{-1,1}){
        V prev;
        for(int i=0;i<=count;i++){
            float s=towerJoin+(end-towerJoin)*(sign>0?i:count-i)/count;
            V p=center(s)+lane.base.u.left()*d;
            if(!w.validSpawn(p)||w.pixel(p).asphalt>127||w.pixel(p).path<128)++errors;
            if(i){
                if((w.step(prev,p-prev)-p).len()>.003f)++errors;
                grade=max(grade,fabsf(w.ground(p)-w.ground(prev))/(p-prev).len());
                ++steps;
            }
            if(!d&&sign>0){
                V v=lane.base.u.left()*.5f;
                crossfall=max(crossfall,fabsf(w.ground(p+v)-w.ground(p-v)));
            }
            if(sign>0&&i%4==0)for(const auto& b:w.barriers)
                spare=min(spare,(nearest(p,b.a,b.b)-p).len()-b.r-.29f);
            prev=p;
        }
    }
    // Cross from the guide to the two glazed entrances and back.
    float approach=0;
    for(float s:{22.0f,27.3f})for(int sign:{-1,1}){
        V a=center(s),b=walk.at(s,walk.depth(s)-.72f);
        if(sign<0)std::swap(a,b);
        V prev=a;
        for(int i=1;i<=140;i++){
            V p=a+(b-a)*(i/140.f);
            if(!w.validSpawn(p)||(w.step(prev,p-prev)-p).len()>.003f)++errors;
            approach=max(approach,fabsf(w.ground(prev)-w.ground(p))/(p-prev).len());
            prev=p;
        }
    }
    // Check the built mesh, including both old sections. The guide
    // must cover every sample irrespective of batch splitting.
    vector<std::pair<float,float>> spans;
    for(const auto& [key,b]:w.batches){
        if(b.detail!=1||(b.center-walk.guide(26)).len()>70)continue;
        for(size_t i=0;i+3<b.vert.size();i++){
            const auto& a=b.vert[i];
            if(a.color==Paint(0x746e69,Granite).code()&&
               a.uv.x>16&&a.uv.x<35&&a.uv.z>4)++stones;
            if((a.color>>24)!=Guide||(a.p.flat()-walk.guide(28)).len()>13)continue;
            const auto &q=b.vert[i+1],&r=b.vert[i+2],&f=b.vert[i+3];
            if(q.color!=a.color||r.color!=a.color||f.color!=a.color||
               a.uv.z!=q.uv.z||q.uv.x<=a.uv.x||f.uv.z<=a.uv.z)continue;
            V first=(a.p.flat()+f.p.flat())*.5f,last=(q.p.flat()+r.p.flat())*.5f;
            float l=lane.along(first),h=lane.along(last);
            if(h<towerJoin-.1f||l>end+.001f||l>h)continue;
            if((first-center(l)).len()>.009f||(last-center(h)).len()>.009f)continue;
            if(fabsf((a.p.flat()-f.p.flat()).len()-.30f)>.004f||
               fabsf((q.p.flat()-r.p.flat()).len()-.30f)>.004f)++errors;
            for(auto p:{a.p,q.p,r.p,f.p}){
                float dz=p.y-w.ground(p.flat());
                if(dz<.030f||dz>.040f)++errors;
            }
            spans.emplace_back(l,h);
        }
    }
    std::sort(spans.begin(),spans.end());
    float limit=towerJoin-.1f,gap=0;
    for(auto [a,b]:spans){
        gap=max(gap,a-limit);
        limit=max(limit,b);
    }
    gap=max(gap,end-limit);
    if(gap>.003f||fabsf(limit-end)>.005f||grade>.065f||crossfall>.03f||approach>.05f||
       spare<.13f||stones<96||steps<2600)++errors;
    std::cout<<"Tower walk "<<steps<<" grade "<<grade<<" cross "<<crossfall<<" spare "<<spare
             <<" door steps 560 grade "<<approach
             <<" guide "<<spans.size()<<" gap "<<gap<<" stones "<<stones<<" errors "<<errors<<"\n";
    return errors==0;
}

inline bool inspectCivicGate(const World& w,const TaxiRank& rank){
    CivicGate c(rank);
    int errors=0,steps=0,corners=0,carsHere=0,slots=0,guide=0,warning=0,blue=0,kerb=0;
    float rise=0,carry=0,board=99,high=-99;
    auto fail=[&](const char* what,V p){
        if(errors++<7)std::cout<<"Civic "<<what<<" at "<<c.along(p)<<","<<c.depth(p)<<"\n";
    };
    // Follow both edges of the planting, including the narrow strip
    // between the two rows of delineators and the curved kerb.
    int bedSteps=0,foliage=0,bankFaces=0,joints=0;
    float bedGap=10;
    auto checkStrip=[&](V a,V b,int n){
        for(int s:{-1,1})for(int j=0;j<n;++j){
            V delta=(b-a)*(float(s)/n);
            V p=(s>0?a:b)+delta*float(j),q=p+delta;
            if(!w.validSpawn(q)||!w.clear(q,.42f)||(w.step(p,delta)-q).len()>.003f)
                fail("planted kerb",q);
            for(auto& bar:w.barriers)
                bedGap=min(bedGap,(q-nearest(q,bar.a,bar.b)).len()-bar.r-.42f);
            ++bedSteps;
        }
    };
    checkStrip(c.at(9.42f,4.1f),c.at(9.42f,14.1f),400);
    checkStrip(c.at(9.42f,5.06f),c.at(13.82f,5.06f),176);
    for(auto& [key,b]:w.batches)if(b.detail==1&&(b.center-c.at(12,7)).len()<86){
        for(auto& v:b.vert){
            V p=v.p.flat();
            float t=c.along(p),d=c.depth(p);
            if(t>9.76f&&t<15.06f&&d>5.24f&&d<6.68f&&v.color==Paint(0xb2a694,Granite).code())
                ++joints;
            if(t<9.9f||t>14.21f||d<5.32f||d>13.8f)continue;
            if((v.color>>24)==Sprig&&d<7.21f&&t<13.97f){
                if((p-c.at(12.34f,6.83f)).len()<.25f)fail("foliage at trunk",p);
                ++foliage;
            }
            if(v.color==Paint(0x433224,Granite).code()){
                if(v.p.y-w.ground(p)>.09f)fail("soil height",p);
                ++bankFaces;
            }
        }
    }
    if(w.validSpawn(c.at(12.4f,6.4f))||w.clear(c.at(10.31f,7.2f),.29f)||
       bedSteps!=1152||bedGap<.025f||bankFaces!=376||foliage<320||joints!=21)fail("planting",c.at(11,6));
    std::cout<<"Civic bed steps "<<bedSteps<<" spare "<<bedGap<<" sides "<<bankFaces/4
             <<" leaf vertices "<<foliage<<" joints "<<joints/3<<"\n";
    // Continue in both directions from the planted island to the
    // bevelled landing, stopping at the actual circular walk limit.
    for(float x:{1.62f,1.98f,2.31f})for(float sign:{-1.f,1.f}){
        for(int j=0;j<240;++j){
            float t=16.25f+sign*(j-120)*.05f;
            V a=c.at(t,x),b=c.at(t+sign*.05f,x);
            if(!w.validSpawn(b)||!w.clear(b,.42f)||(w.step(a,b-a)-b).len()>.003f)fail("walk",b);
            rise=max(rise,fabsf(w.ground(a)-w.ground(b))/.05f);
            carry=max(carry,fabsf(w.ground(c.at(t,x+.5f))-w.ground(c.at(t,x-.5f))));
            ++steps;
        }
    }
    for(float t:{16.3f,17.94f,19.49f}){
        V a=c.at(t,3);
        for(int j=0;j<80;++j){
            V b=w.step(a,c.edge.u.left()*.05f);
            if(!w.validSpawn(b)||c.depth(b)>c.armX-.35f)fail("arm",b);
            a=b;
        }
        if(c.depth(a)<c.armX-.4f)fail("early stop",a);
        for(int j=0;j<60;++j)a=w.step(a,-c.edge.u.left()*.05f);
        if(c.depth(a)>2.7f||!w.validSpawn(a))fail("return",a);
    }
    // Check the whole 4.90 x 2.06 m envelope up to the lowered arm.
    float room=sweptGap(w,c.at(c.mid,-1),c.at(c.mid,3.05f),c.edge.u.left());
    for(int i=0;i<=81;++i)for(float s:{-1.f,1.f})for(float end:{-1.f,1.f}){
        V p=c.at(c.mid+s*1.03f,-1+i*.05f+end*2.45f);
        if(!w.validSpawn(p)||w.pixel(p).asphalt<128)fail("gate approach",p);
        if(c.depth(p)>4.92f)high=max(high,w.ground(p)+.031f);
        ++corners;
    }
    for(auto& [id,b]:w.batches)if(b.parked&&(b.center-c.at(26,8)).len()<6.6f){
        float t=c.along(b.center);
        if(min(fabsf(t-c.bay(0)),fabsf(t-c.bay(2)))>.1f)fail("vehicle",b.center);
        ++carsHere;
    }
    // The bays and the remainder of the tactile guide are visible
    // beyond the 500 m boundary. Inspect their geometry, not spawns.
    for(float t:{c.bay(1),c.accessibleStart+.6f,c.accessibleStart+2.49f}){
        for(int j=0;j<=76;++j){
            V a=c.at(t,c.step+.1f+j*.05f);
            if(!w.clear(a,.45f)||w.pixel(a).asphalt<128)fail("bay",a);
        }
    }
    // The shelter and stair are outside the movement limit. Sample their
    // actual contact lines on the source walls, without spawning there.
    const auto& centre=w.find(148);
    if(centre.pts.size()!=18)return false;
    auto wallPoint=[&](int i,float along,float out){
        V a=centre.pts[i],b=centre.pts[i+1],u=(b-a).unit();
        return (a+b)*.5f+u*along-u.left()*out;
    };
    // Project the low wall's sloping handrail onto the ground. Verify
    // the post and plate clear it even where the rear line is skewed.
    float halfRail=(centre.pts[11]-centre.pts[10]).len()*.5f;
    V railA=wallPoint(10,-halfRail+.094f,.363f),railB=wallPoint(10,halfRail-.136f,1.075f);
    V bayPost=c.at(c.accessibleStart+1.752f,c.step+5.12f);
    float railSpace=(nearest(bayPost,railA,railB)-bayPost).len()-.062f-.03f;
    int boundary=0,icon=0,face=0,print=0;
    for(int i=0;i<=96;++i){
        V p=c.at(c.accessibleStart+.6f,c.step+.05f+i*.05f);
        if(!w.clear(p,.49f))fail("transfer aisle",p);
    }
    float firstLow=10,firstHigh=-10,benchLow=10,benchHigh=-10;
    for(int j=0;j<=32;++j){
        V p=wallPoint(12,-2.276f+.129f*j,2.856f);
        float rise=w.ground(wallPoint(12,0,0))+.904f/6+.001f-w.ground(p)-.016f;
        firstLow=min(firstLow,rise);firstHigh=max(firstHigh,rise);
        V q=wallPoint(14,-1.978f+2.73f*j/32,3.57f);
        benchLow=min(benchLow,w.ground(q));benchHigh=max(benchHigh,w.ground(q));
        if(p.len()<=radius||q.len()<=radius)fail("civic perimeter",p);
    }
    if(firstLow<.122f||firstHigh>.205f||firstHigh-firstLow>.045f||benchHigh-benchLow>.03f)
        fail("forecourt grade",wallPoint(12,0,2.856f));
    int courier=0,straps=0,course=0,dots=0;
    float tyre[2]={10,10},spare=10;
    for(auto& [key,b]:w.batches)if(b.parked&&(b.center-c.at(39.29f,6.35f)).len()<.1f){
        ++courier;
        for(auto& v:b.vert){
            V p=v.p.flat();
            float t=c.along(p),d=c.depth(p);
            if(v.color==Paint(0xd7ccc1,Cloth).code())++straps;
            int axle=t<39.29f?0:1;
            if(v.color==Paint(0x222429).code())
                tyre[axle]=min(tyre[axle],v.p.y-w.ground(p)-.016f);
            spare=min(spare,min(d-5.46f,min(t-37.94f,7.54f-d)));
        }
    }
    for(int i=0;i<=60;++i){
        V p=c.at(37.29f+.04f*i,5.31f);
        if(!w.clear(p,.42f))fail("civic scooter aisle",p);
    }
    int lidEdge=0,grips=0,diamonds=0,bikePaint=0;
    int drainBars=0,drainFrame=0,returnEdge=0,joins=0;
    float firstGuide=99,firstDotEnd=99,lastDotEnd=0,kerbGap=1;
    V post=c.at(24.11f,.38f);
    int lamps=0,caps=0,soil=0,hem=0;
    float hemLow=99,hemHigh=0,guideSpace=99;
    float lastFabric=0,lastPlant=0;
    unsigned pavedEdges[3]={};
    for(auto& lamp:w.lights)if((lamp.p.flat()-c.at(24.11f,-2.50f)).len()<.12f&&
            fabsf(lamp.p.y-w.ground(post)-8.28f)<.02f&&lamp.energy>0)++lamps;
    int disc=0,plates=0,legend=0;
    int inletFrame=0,inletBars=0;
    float cycleGap=99,spurGap=99;
    float lowSign=99;
    float peak=0,margin=10,bikeGap=10;
    for(auto& [id,b]:w.batches)if(b.detail==1&&(b.center-c.at(22,5)).len()<88){
        for(auto& v:b.vert){
            V p=v.p.flat();
            float t=c.along(p),x=c.depth(p);
            if(t>40.f&&t<40.6f&&x>4.55f&&x<5.21f){
                if(v.color==Paint(0x716961,Steel).code()){
                    if(fabsf(v.p.y-w.ground(p)-.027f)>.001f)fail("shelter grate height",p);
                    ++inletBars;
                }
                if(v.color==Paint(0x544e49,Granite).code()){
                    cycleGap=min(cycleGap,x-c.cycleEdge);
                    spurGap=min(spurGap,t-39.84f);
                    if(x>=c.step||fabsf(v.p.y-w.ground(p)-.018f)>.001f)fail("shelter frame",p);
                    ++inletFrame;
                }
            }
            if(t>25.29f&&t<37.91f&&x>.08f&&x<1.35f){
                float h=v.p.y-w.ground(p);
                unsigned material=v.color>>24;
                if(material==Cloth)lastFabric=max(lastFabric,t);
                if(material==Bark||material==Sprig)lastPlant=max(lastPlant,t);
                if(v.color==Paint(0x938cac,Metal).code()){
                    if(p.len()<=radius+.42f||x>.34f||h<.91f||t>31.71f)fail("verge post",p);
                    ++caps;
                }
                if(v.color==Paint(0xc5bdaf,Cloth).code()){
                    ++hem;
                    hemLow=min(hemLow,h);hemHigh=max(hemHigh,h);
                }
                unsigned tint=v.color-Paint(0x94704a,Granite).code();
                if(tint<=0x070707u&&tint%0x010101u==0){
                    if(h<.014f||h>.09f)fail("soil height",p);
                    ++soil;
                }
                if(v.color==Paint(0x9c9181,Granite).code()||v.color==Paint(0x968878,Granite).code())
                    guideSpace=min(guideSpace,c.guide-.15f-x);
                if(material==BrickGrey&&fabsf(h-.016f)<.001f){
                    if(t>25.301f&&t<31.899f&&x>.121f&&x<1.019f)fail("paving under soil",p);
                    // Three rows of ordinary pavers continue past the last
                    // banner to the crossing, without a hidden gap at the join.
                    int edge=int(roundf((t-31.90f)/.30f));
                    if(edge>=0&&edge<=20&&fabsf(t-31.90f-edge*.30f)<.001f)
                        for(int row=0;row<3;++row)
                            if(fabsf(x-.42f-row*.30f)<.001f)pavedEdges[row]|=1u<<edge;
                }
            }
            if(fabsf(t-24.11f)<.6f&&fabsf(x-.38f)<.6f){
                float h=v.p.y-w.ground(post);
                if(v.color==Paint(0xb32633).code())++disc;
                if(v.color==Paint(0x293c94).code())++plates;
                if(v.color==Paint(0xf2eee0).code()){
                    lowSign=min(lowSign,h);
                    if((h>2.19f&&h<2.30f)||(h>3.34f&&h<3.44f))++legend;
                }
            }
            if(t<14.8f||t>44.6f||x<.1f||x>10.4f)continue;
            if(v.color==Paint(0xe7b653,Guide).code()||v.color==Paint(0xe7b653,Tactile).code()){
                if(x<c.cycleEdge-.001f||fabsf(v.p.y-w.ground(p)-.032f)>.001f)
                    fail("civic spur",p);
                if((v.color>>24)==Guide)++course;else ++dots;
            }
            if(fabsf(t-c.mid)<1.f&&fabsf(x-5.02f)<.09f&&
               (v.color==Paint(0xf4c342,Metal).code()||v.color==Paint(0xe2ab3c,Metal).code()))
                board=min(board,v.p.y);
            if(v.color==Paint(0x827e78,Metal).code()&&x>4.9f&&x<5.2f)++slots;
            if(v.color==Paint(0xe5b442,Guide).code()){
                // The bars follow U along the walk. V spans the width.
                float along=t-22.90f-v.uv.x;
                if(fabsf(along-.30f*roundf(along/.30f))>.001f||
                   fabsf(x+v.uv.z-(c.guide+.15f))>.001f)fail("guide direction",p);
                firstGuide=min(firstGuide,t);
                ++guide;
            }
            if(v.color==Paint(0xe4b24c,Tactile).code()){
                // Adjacent, staggered tiles share depth coordinates. Check
                // the end of each actual slab under the guide's 30 cm width.
                float lo=x-v.uv.x;
                if(lo<c.guide+.15f&&lo+.30f>c.guide-.15f&&v.uv.z>.59f){
                    firstDotEnd=min(firstDotEnd,t);
                    lastDotEnd=max(lastDotEnd,t);
                    ++joins;
                }
                if(x>3.25f)fail("warning on cycle strip",p);
                ++warning;
            }
            if(t>20.8f&&t<21.6f&&x>4.2f&&x<5.2f){
                if(v.color==Paint(0x938b81,Metal).code()||v.color==Paint(0x91735e,Metal).code()){
                    if(fabsf(v.p.y-w.ground(p)-.031f)>.001f)fail("drain bar height",p);
                    ++drainBars;
                }
                if(v.color==Paint(0x69615a,Granite).code()){
                    V edge=nearest(p,c.at(21.46f,4.90f),c.at(21.88f,2.97f));
                    kerbGap=min(kerbGap,(p-edge).len()-.099f);
                    V turn=nearest(p,c.at(20.99f,5.31f),c.at(21.46f,4.90f));
                    kerbGap=min(kerbGap,(p-turn).len()-.099f);
                    if(x>c.step-.05f||w.pixel(p).asphalt<128)fail("drain in paving",p);
                    ++drainFrame;
                }
            }
            if(t>21.4f&&t<22.5f&&x>.93f&&x<4.91f&&
               (v.color==Paint(0x85827d,Granite).code()||v.color==Paint(0x706c68,Granite).code()))
                ++returnEdge;
            if(v.color==Paint(0x5883a2,RoadPaint).code())++blue;
            if(t>30.4f&&t<32.1f&&x>4.5f){
                if(v.color==Paint(0xe0dccb,RoadPaint).code()||v.color==Paint(0xe9e1d6,RoadPaint).code()){
                    bool border=v.color==Paint(0xe0dccb,RoadPaint).code();
                    if(x<c.cycleEdge+.21f||x>c.step+.21f||fabsf(t-c.accessibleStart-2.49f)>.28f||
                       fabsf(v.p.y-w.ground(p)-(border?.025f:.034f))>.001f)fail("threshold marking",p);
                    if(border)++boundary;else ++icon;
                }
                if(x>10.f&&v.color==Paint(0x434793).code()){
                    railSpace=min(railSpace,(nearest(p,railA,railB)-p).len()-.03f);
                    if(t<c.accessibleStart+1.36f||v.p.y-w.ground(bayPost)<1.42f)fail("bay sign",p);
                    ++face;
                }
                if(x>10.f&&v.color==Paint(0xfff6e6).code())++print;
            }
            if(t>25.6f&&t<27.6f&&x>3.1f&&x<5.3f){
                if(v.color==Paint(0xe5d4c3,RoadPaint).code()){
                    ++bikePaint;
                    bikeGap=min(bikeGap,min(c.cycleEdge-x,x-3.26f));
                }
                if(v.color==Paint(0x69605c,Granite).code()){
                    margin=min(margin,min(x-c.cycleEdge,c.step-.044f-x));
                    ++lidEdge;
                }
                if(v.color==Paint(0x30282a,Steel).code())++grips;
                if(v.color==Paint(0x986349,Metal).code()||v.color==Paint(0xb98566,Metal).code()||
                   v.color==Paint(0xa7795b,Metal).code()){
                    float h=v.p.y-w.ground(p);
                    if(h<.039f||h>.043f)fail("tread height",p);
                    peak=max(peak,h);
                    ++diamonds;
                }
            }
            if(t>21.73f&&t<22.38f&&x>1.37f&&x<2.65f&&
               fabsf(t+.215f*x-22.52f)<.12f&&(v.color>>24)==Granite){
                if(v.p.y-w.ground(p)>.038f)fail("high kerb",p);
                ++kerb;
            }
        }
    }
    // The centre of the post lies close to the map limit. Approach its
    // base from the three playable directions, then walk back out.
    float postStop=99;
    for(V approach:{c.edge.u,c.edge.u.left(),(c.edge.u+c.edge.u.left()).unit()}){
        V p=post-approach*1.42f;
        for(int j=0;j<50;++j){
            p=w.step(p,approach*.025f);
            if(!w.validSpawn(p))fail("crossing post contact",p);
        }
        float distance=(post-p).len();
        postStop=min(postStop,distance);
        if(distance<.442f||distance>.445f)fail("crossing post gap",p);
        for(int j=0;j<38;++j)p=w.step(p,-approach*.025f);
        if(!w.validSpawn(p)||(post-p).len()<1.39f)fail("crossing post return",p);
    }
    if(plates!=103||disc!=104||legend<180||lowSign<2.16f||lowSign>2.18f||
       !w.clear(c.at(23.42f,.51f),.42f))fail("road signs",post);
    std::cout<<"Civic sign plates "<<plates<<" red "<<disc<<" legend "<<legend
             <<" base stop "<<postStop<<" bottom "<<lowSign<<"\n";
    for(unsigned edges:pavedEdges)if(edges!=0x1fffffu)fail("case paving",c.at(34.56f,.42f));
    if(lastFabric>31.61f||lastPlant>31.90f||lastPlant<31.4f)fail("case sightline",c.at(31.9f,.62f));
    std::cout<<"Civic banner end "<<lastFabric<<" stems "<<lastPlant<<" paving edges "
             <<pavedEdges[0]<<"/"<<pavedEdges[1]<<"/"<<pavedEdges[2]<<"\n";
    if(lamps!=1||caps!=72||soil!=176||hem!=128||hemLow<.075f||hemHigh-hemLow<.10f||
       guideSpace<.80f||guideSpace>.82f)fail("street verge",c.at(26.5f,.24f));
    std::cout<<"Civic verge lamps "<<lamps<<" caps "<<caps<<" soil "<<soil
             <<" hem "<<hem<<" height "<<hemLow<<" to "<<hemHigh<<" guide gap "<<guideSpace<<"\n";
    if(inletBars!=36||inletFrame!=4||cycleGap<.085f||spurGap<.215f)
        fail("shelter drain",c.at(40.30f,4.89f));
    std::cout<<"Civic shelter grate "<<inletBars/4<<" bars, cycle gap "<<cycleGap<<" guide gap "<<spurGap<<"\n";
    if(courier!=1||straps!=96||course!=36||dots!=48||spare<.19f||
       fabsf(tyre[0])>.012f||fabsf(tyre[1])>.012f)fail("civic bike contact",c.at(39.29f,6.35f));
    std::cout<<"Civic stair "<<firstLow<<" to "<<firstHigh<<" bench "<<benchHigh-benchLow
             <<" guide "<<course<<" dots "<<dots<<" scooter "<<courier<<" case "<<straps
             <<" spare "<<spare<<" tyres "<<tyre[0]<<"/"<<tyre[1]<<"\n";
    float seam=max(fabsf(firstGuide-firstDotEnd),fabsf(firstGuide-lastDotEnd));
    if(drainBars!=40||drainFrame!=4||kerbGap<.035f||returnEdge!=120||
       guide!=288||joins!=4||seam>.001f)fail("return and drain",c.at(21.2f,4.6f));
    int turns=0;
    for(float x:{.83f,1.38f,1.98f})for(float sign:{1.f,-1.f})for(int j=0;j<120;++j){
        float t=19.90f+(sign>0?j:120-j)*.025f;
        V a=c.at(t,x),delta=c.edge.u*(sign*.025f),q=a+delta;
        if(!w.validSpawn(q)||!w.clear(q,.42f)||(w.step(a,delta)-q).len()>.003f||
           fabsf(w.ground(q)-w.ground(a))>.001f)fail("dropped return",q);
        ++turns;
    }
    std::cout<<"Civic landing bars "<<drainBars/4<<" frame "<<drainFrame<<" drain gap "<<kerbGap
             <<" edging "<<returnEdge/4<<" guide join "<<seam<<" steps "<<turns<<"\n";
    if(lidEdge!=24||grips!=8||diamonds!=404||margin<.032f||bikePaint!=160||bikeGap<.025f)
        fail("cycle shoulder",c.at(c.coverT,c.coverX));
    std::cout<<"Civic service cover tread "<<diamonds/4<<" slots "<<grips/4
             <<" high "<<peak<<" gap "<<margin<<" bicycle "<<bikePaint/4<<" spare "<<bikeGap<<"\n";
    if(railSpace<.12f||w.clear(bayPost,.1f)||boundary!=4||icon!=136||face!=24||print<400)
        fail("accessible signs",bayPost);
    std::cout<<"Civic blue post gap "<<railSpace<<" plate "<<face<<" lettering "<<print
             <<" threshold "<<boundary<<" wheelchair "<<icon<<"\n";
    float headroom=board-high;
    if(steps!=1440||rise>.04f||carry>.03f||corners!=328||room<.30f||headroom<2.2f||headroom>2.5f||
       carsHere!=2||slots!=400||guide<184||warning!=36||blue!=24||!kerb)fail("coverage",c.at(18,5));
    std::cout<<"Civic gate steps "<<steps<<" grade "<<rise<<" cross "<<carry<<" corners "<<corners
             <<" spare "<<room<<" board "<<headroom<<" cars "<<carsHere<<" slots "<<slots/4
             <<" guide "<<guide<<" warning "<<warning<<" blue "<<blue<<" kerb "<<kerb<<" errors "<<errors<<"\n";
    return !errors;
}
inline bool inspectPlazaBack(const World& w,const TaxiRank& lane){
    int errors=0,paved=0,inBounds=0,walks=0,triangles=0,clay=0,slate=0;
    float low=99,high=-99,grade=0;
    // Sample the actual triangles and both sides of the former seam.
    for(auto& [key,b]:w.batches)if(b.detail==1&&(b.center-lane.at(44.f,12.f)).len()<74)
        for(size_t i=0;i+2<b.idx.size();i+=3){
            const auto& v=b.vert[b.idx[i]];
            if((v.color>>24)!=BrickGrey)continue;
            P a=v.p,c=b.vert[b.idx[i+1]].p,d=b.vert[b.idx[i+2]].p;
            P mid=(a+c+d)*(1.f/3);
            float t=lane.along(mid.flat()),x=lane.inset(mid.flat());
            if(t<32.53f||t>58.97f||x<5.65f||x>21.83f||(t>49.2f&&x>17.63f))continue;
            if(fabsf(a.y-w.ground(a.flat())-.018f)>.001f)continue;
            for(P q:{mid,(a+c)*.5f,(c+d)*.5f,(d+a)*.5f}){
                float lift=q.y-w.ground(q.flat());
                low=min(low,lift);high=max(high,lift);
            }
            if(t>35.41f&&t<49.19f&&x>13.44f&&x<17.5f)++clay;
            if(t>49.21f&&x<17.5f)++slate;
            ++triangles;
        }
    for(int i=0;i<=48;++i)for(int j=0;j<=18;++j){
        V p=lane.at(33.1f+.5f*i,8.05f+.50f*j);
        auto px=w.pixel(p);
        if(px.asphalt>127||px.path<128)++errors;
        if(p.len()<radius-.33f){
            if(!w.validSpawn(p))++errors;
            ++inBounds;
        }
        ++paved;
    }
    for(int hz:{30,60,120})for(int i=0;i<6;++i){
        V start=lane.at(34.28f+i*1.12f,8.42f),p=start;
        if(!w.validSpawn(p)){++errors;continue;}
        for(float direction:{1.f,-1.f})for(int j=0;j<3*hz;++j){
            V delta=-lane.line.u.left()*(direction*3.6f/hz);
            V next=w.step(p,delta);
            if(!w.validSpawn(next)||w.pixel(next).path<128||(next-p-delta).len()>.002f)++errors;
            grade=max(grade,fabsf(w.foot(next)-w.foot(p))/delta.len());
            p=next;
        }
        if((p-start).len()>.025f)++errors;
        ++walks;
    }
    std::cout<<"Plaza back triangles "<<triangles<<" clay "<<clay<<" slate "<<slate<<" lift "<<low
             <<"/"<<high<<" path "<<paved<<" playable "<<inBounds<<" walks "<<walks
             <<" grade "<<grade<<" errors "<<errors<<"\n";
    return !errors&&triangles>=2200&&clay>=310&&slate>=650&&low>.002f&&high<.033f&&
           inBounds>300&&walks==18&&grade<.09f;
}
inline bool inspectPlazaScooter(const World& w,const TaxiRank& lane){
    V center=lane.at(45.16f,8.04f),u=(lane.line.u-lane.line.u.left()*.32f).unit();
    float low[]={99,99},foot=99,outside=99,booth=99,caseHeight=0;
    int lid=0,feet=0,lights=0,fringe=0,grass=0,errors=0;
    for(const auto& [key,b]:w.batches)if(b.detail==1&&(b.center-center).len()<74){
        for(const auto& v:b.vert){
            V p=v.p.flat(),d=p-center;
            float h=v.p.y-w.ground(p);
            if(v.color==Paint(0x416733,Sprig).code()||v.color==Paint(0x759048,Sprig).code()){
                float x=lane.inset(p),t=lane.along(p);
                if(x<3.80f||x>4.49f||min(fabsf(t-36.78f),fabsf(t-47.82f))>1.31f)++errors;
                ++fringe;
            }
            if(v.color==Paint(0x556a35,Sprig).code()||v.color==Paint(0x789341,Sprig).code()){
                if((p-lane.at(37.42f,.45f)).len()>.33f||lane.inset(p)<.16f||h>.24f)++errors;
                ++grass;
            }
            if(d.len()>1.24f)continue;
            if(v.color==Paint(0x232125,Metal).code()){foot=min(foot,h);++feet;}
            if(v.color==Paint(0xa8a39a,Steel).code()){caseHeight=max(caseHeight,h);++lid;}
            if(v.color==Paint(0xa1373d,CarPaint).code())++lights;
            if(h<.06f&&fabsf(dot(d,u.left()))<.085f&&fabsf(dot(d,u))>.46f&&
               (v.color>>24)!=BrickGrey&&(v.color>>24)!=Ground){
                int axle=dot(d,u)>0;
                low[axle]=min(low[axle],h);
            }
            if(h<.05f)continue;
            outside=min(outside,p.len()-radius);
            booth=min(booth,lane.inset(p)-6.61f);
        }
    }
    for(float z:{-.73f,0.f,.746f}){
        V p=center+u*z;
        if(!w.clear(p,.29f)||w.pixel(p).asphalt>127||w.pixel(p).path<128)++errors;
    }
    std::cout<<"Plaza scooter wheels "<<low[0]<<"/"<<low[1]<<" stand "<<feet<<"/"<<foot
             <<" lid "<<lid<<"/"<<caseHeight<<" lamps "<<lights<<" outside "<<outside
             <<" booth "<<booth<<" plants "<<fringe<<"/"<<grass<<" errors "<<errors<<"\n";
    return !errors&&min(low[0],low[1])>.005f&&max(low[0],low[1])<.024f&&feet==48&&
           foot>.011f&&foot<.026f&&outside>.5f&&booth>.42f&&lid==24&&caseHeight>1.34f&&
           lights==48&&fringe==1104&&grass==168;
}
inline bool inspectPlazaThroat(const World& w,const TaxiRank& lane){
    int beds=0,paving=0,errors=0;
    for(auto& [key,b]:w.batches)if(b.detail==1&&(b.center-lane.at(42,6)).len()<61)
        for(auto& v:b.vert){
            V p=v.p.flat();
            float t=lane.along(p),x=lane.inset(p);
            if(t<35.37f||t>49.24f||x<3.82f||x>13.46f)continue;
            if(v.color==Paint(0xbfaa99,Granite).code()){
                if(x<3.90f||(t>38.10f&&t<46.49f))++errors;
                if(t<42){
                    if(p.len()>radius||w.clear(p,.15f))++errors;
                }else if(p.len()<=radius||!w.clear(p,.15f))++errors;
                ++beds;
            }
            if(v.color==Paint(0xa79285,BrickGrey).code()){
                if(fabsf(v.p.y-w.ground(p)-.018f)>.001f)++errors;
                ++paving;
            }
        }
    if(w.validSpawn(lane.at(36.78f,4.76f)))++errors;
    for(int j=0;j<=24;++j){
        float t=35.58f+.10f*j;
        V p=lane.at(t,2.50f);
        if(!w.validSpawn(p))++errors;
        for(int k=0;k<32;++k){
            p=w.step(p,-lane.line.u.left()*.052f);
            if(!w.validSpawn(p)||lane.inset(p)>3.66f)++errors;
        }
        if(lane.inset(p)<3.49f)++errors;
    }
    // Near the circular map limit a corner can pin the player between
    // the stone lip and the edge. Test entry and retreat from each side.
    const V u=lane.line.u,v=-u.left(),center=lane.at(36.78f,4.76f);
    auto gap=[&](V p){
        float a=max(0.f,fabsf(dot(p-center,u))-1.28f);
        float b=max(0.f,fabsf(dot(p-center,v))-.825f);
        return sqrtf(a*a+b*b);
    };
    const V booth=lane.at(39.36f,5.74f);
    auto toBooth=[&](V p){
        float a=max(0.f,fabsf(dot(p-booth,u))-1.05f);
        float b=max(0.f,fabsf(dot(p-booth,v))-1.49f);
        return sqrtf(a*a+b*b);
    };
    int trials=0,enclosed=0;
    float closest=100,retreat=100;
    auto approach=[&](V edge,V n){
        V start=edge+n*.86f;
        if(start.len()>radius)start=edge+n*.46f;
        // The former approaches on the shared side are now inside
        // the booth or less than one player radius from its skin.
        if(toBooth(start)<.29f){
            if(w.validSpawn(start))++errors;
            ++enclosed;
            return;
        }
        if(!w.validSpawn(start)){++errors;return;}
        for(int hz:{30,60,120}){
            V p=start;
            auto step=[&](V dir){
                p=w.step(p,dir*(3.6f/hz));
                closest=min(closest,gap(p));
                if(!w.validSpawn(p))++errors;
            };
            for(int i=0;i<hz/2;++i)step(-n);
            if(gap(p)>.32f)++errors;
            V contact=p;
            for(int i=0;i<hz/4;++i)step(n);
            retreat=min(retreat,(p-contact).len());
            ++trials;
        }
    };
    for(float side:{-1.f,1.f}){
        for(int i=-6;i<=6;++i){
            approach(center+u*(1.28f*side)+v*(.127f*i),u*side);
            approach(center+v*(.825f*side)+u*(.20f*i),v*side);
        }
        for(float s:{-1.f,1.f})for(int i=1;i<6;++i){
            float a=i*3.14159265f/12;
            approach(center+u*(side*1.28f)+v*(s*.825f),u*(side*cosf(a))+v*(s*sinf(a)));
        }
    }
    // Check all four exposed faces, both ends of the joint with the
    // planter and the diagonal escape past the edge of the map.
    int touches=0,walks=0;
    float clearance=100,escape=100;
    if(w.validSpawn(booth))++errors;
    for(int i=0;i<=13;++i)
        if(w.validSpawn(lane.at(38.185f,4.26f+.1f*i)))++errors;
    int plinth=0;
    for(const auto& [key,b]:w.batches)if(b.detail==1&&(b.center-booth).len()<61)
        for(const auto& vtx:b.vert)if(vtx.color==Paint(0x55524c,Steel).code()){
            V p=vtx.p.flat();
            if((p-booth).len()>2.f)continue;
            if(fabsf(fabsf(dot(p-booth,u))-1.05f)>.001f||
               fabsf(fabsf(dot(p-booth,v))-1.49f)>.001f)++errors;
            float dh=vtx.p.y-w.ground(p);
            if(dh>-.001f&&dh<.035f)++errors;
            ++plinth;
        }
    for(int hz:{30,60,120}){
        auto move=[&](V& p,V dir){
            p=w.step(p,dir*(3.6f/hz));
            if(!w.validSpawn(p))++errors;
            clearance=min(clearance,min(gap(p),toBooth(p)));
        };
        auto touch=[&](V p,V dir,V back){
            if(!w.validSpawn(p)){++errors;return;}
            for(int i=0;i<hz/2;++i)move(p,dir);
            if(toBooth(p)>.301f)++errors;
            V contact=p;
            for(int i=0;i<hz/3;++i)move(p,back);
            escape=min(escape,(p-contact).len());
            ++touches;
        };
        for(int i=0;i<=5;++i)touch(lane.at(38.38f+.04f*i,3.57f),v,-v);
        for(int i=0;i<=20;++i)touch(lane.at(38.31f+.105f*i,8.1f),-v,v);
        for(int i=0;i<=10;++i)touch(lane.at(37.54f,6.02f+.12f*i),u,-u);
        touch(lane.at(40.74f,7.2f),-u,v);
        for(float side:{-1.f,1.f})for(int i=0;i<5;++i){
            V p=lane.at(38.4f-2.36f*side,7.62f+.18f*i);
            if(!w.validSpawn(p))++errors;
            V start=p;
            for(int j=0;j<hz*4/3;++j)move(p,u*side);
            if(dot(p-start,u)*side<4.77f)++errors;
            ++walks;
        }
    }
    std::cout<<"Plaza beds "<<beds<<" paving "<<paving<<" contacts "<<trials
             <<" closest "<<closest<<" retreat "<<retreat<<" enclosed "<<enclosed
             <<" booth "<<touches<<" clearance "<<clearance<<" escape "<<escape
             <<" walks "<<walks<<" plinth "<<plinth<<" errors "<<errors<<"\n";
    return beds==48&&paving==192&&trials==162&&enclosed==18&&closest>.2899f&&retreat>.4f&&
           touches==117&&walks==30&&plinth==24&&clearance>.2899f&&escape>.4f&&!errors&&
           inspectPlazaBack(w,lane)&&inspectPlazaScooter(w,lane);
}
inline bool inspectRankReturn(const World& w,const TaxiRank& lane){
    const auto& path=w.find(1407).pts;
    if(path.size()<3)return false;
    auto bus=district::line(path[1],path[2]);
    V ends[]={lane.at(49.2f,2.35f),lane.at(49.2f,2.65f),bus.at(4.5f,-13.4f),bus.at(4.5f,-13.7f)};
    int dots=0,posts=0,guide=0,joins=0,errors=0;
    float pole=99,walk=99,lip=0,outside=99;
    vector<V> cap,edge;
    bool linked[4]{};
    for(auto& [key,b]:w.batches)if(b.detail==1&&(b.center-lane.at(51,1)).len()<65){
        for(const auto& v:b.vert){
            V p=v.p.flat();
            float t=lane.along(p),d=lane.inset(p),h=v.p.y-w.ground(p);
            if(t<46.3f||t>62.f||d<-.1f||d>4.64f)continue;
            if((v.color>>24)==Granite&&fabsf(d-.083f)<.002f&&t<49.35f&&h>.016f)
                cap.push_back({t,v.p.y});
            if((v.color==Paint(0x999492,BrickGrey).code()||v.color==Paint(0x898884,BrickGrey).code())
               &&d<.10f&&t>46.59f&&t<49.22f)edge.push_back({t,v.p.y});
            if(v.color==Paint(0xcaa44c,Guide).code()){
                for(int j=0;j<4;++j)
                    if((ends[j]-p).len()<.001f&&fabsf(h-(j<2?.033f:.014f))<.001f)linked[j]=true;
                if(w.pixel(p).asphalt>127||w.pixel(p).path<128)++errors;
                ++guide;
            }
            if(v.color==Paint(0x50443e,Steel).code()){
                if(t>46.96f||d<.31f||d>.95f)++errors;
                ++dots;
            }
            bool post=v.color==Paint(0x29262a,Steel).code();
            bool rail=v.color==Paint(0x302c30,Steel).code();
            if(!post&&!rail)continue;
            if(post)++posts;
            outside=min(outside,p.len()-radius);
            if(w.pixel(p).asphalt>127||d<.12f)++errors;
            walk=min(walk,(p-nearest(p,ends[0],ends[2])).len());
        }
        // Check actual slanted rail edges. Clear the full pole bases
        // even with utilities omitted from a standalone mobility build.
        for(size_t i=0;i+2<b.idx.size();i+=3){
            const auto& v=b.vert[b.idx[i]];
            if(v.color!=Paint(0x302c30,Steel).code()&&v.color!=Paint(0x29262a,Steel).code())continue;
            for(int j=0;j<3;++j){
                V a=b.vert[b.idx[i+j]].p.flat(),c=b.vert[b.idx[i+(j+1)%3]].p.flat();
                for(V q:{lane.at(47.21f,.66f),lane.at(49.56f,.53f)}){
                    float r=lane.along(q)<48?.20f:.24f;
                    V foot=(c-a).len()<.0001f?a:nearest(q,a,c);
                    pole=min(pole,(q-foot).len()-r);
                }
            }
        }
    }
    auto byT=[](V a,V b){return a.x<b.x;};
    std::sort(cap.begin(),cap.end(),byT);
    for(V q:edge){
        auto it=std::lower_bound(cap.begin(),cap.end(),q,byT);
        if(it==cap.begin()||it==cap.end()){++errors;continue;}
        V a=*(it-1),b=*it;
        if(b.x-a.x<.01f||b.x-a.x>.56f){++errors;continue;}
        lip=max(lip,fabsf(q.z-a.z-(b.z-a.z)*(q.x-a.x)/(b.x-a.x)));
        ++joins;
    }
    for(bool hit:linked)if(!hit)++errors;
    std::cout<<"Rank return cap "<<cap.size()<<" joins "<<joins<<" lip "<<lip<<" posts "<<posts
             <<" plate "<<dots<<" guide "<<guide<<" walk "<<walk<<" poles "<<pole
             <<" outside "<<outside<<" errors "<<errors<<"\n";
    return !errors&&joins==18&&lip<.012f&&posts==196&&dots==216&&guide==60&&
           pole>.04f&&walk>2&&outside>7;
}
inline bool inspectRankLanding(const World& w,const TaxiRank& lane){
    int posts=0,pads=0,covers[2]={},slits=0,lip=0,errors=0;
    int branch=0,junction=0,mat=0,drain=0,marks=0;
    float gap=99,peak=0,coverGap=99;
    for(auto& [key,b]:w.batches)if(b.detail==1&&(b.center-lane.at(42,1)).len()<58){
        for(auto& v:b.vert){
            V p=v.p.flat();
            float t=lane.along(p),x=lane.inset(p);
            if(t<35.39f||t>49.21f||x<-.45f||x>4.76f)continue;
            float h=v.p.y-w.ground(p);
            if(v.color==Paint(0xd8b256,Tactile).code()){
                if(x<3.839f||x>4.741f||t<42.299f||t>43.501f||fabsf(h-.034f)>.001f)++errors;
                ++mat;
            }
            if(v.color==Paint(0x484746,Grate).code()){
                if(t<43.63f||x>4.26f||fabsf(h-.029f)>.001f)++errors;
                ++drain;
            }
            if(x>2.70f)continue;
            if(v.color==Paint(0xcda954,Guide).code()){
                // U runs across the kerb here, not along the queue.
                float d=2.05f-v.uv.x*(1.28f/1.20f);
                if(fabsf(x-d)>.001f||t<42.599f||t>43.201f||fabsf(h-.033f)>.001f)++errors;
                ++branch;
            }
            if(v.color==Paint(0xd3ac52,Tactile).code()){
                if(t<42.299f||t>43.501f||x<2.049f||x>2.651f||fabsf(h-.033f)>.001f)++errors;
                ++junction;
            }
            if(v.color==Paint(0xe8b341,CarPaint).code())++marks;
            if(v.color==Paint(0xb3a49a,CarPaint).code()){
                if(x<.87f||x>1.f||h<.71f||h>.82f||p.len()<=radius)++errors;
                for(float z:{0.f,.6f}){
                    V q=nearest(p,lane.at(42.6f+z,.77f),lane.at(42.6f+z,2.05f));
                    gap=min(gap,(p-q).len());
                }
                ++posts;
            }
            if(v.color==Paint(0xd9b155,Tactile).code()){
                if(fabsf(h-.032f)>.001f||x<.169f||x>.771f)++errors;
                ++pads;
            }
            if(v.color==Paint(0x634f49,Cover).code()){
                int j=t>39.5f;
                if(fabsf(h-.031f)>.001f||fabsf(t-(j?40.63f:38.44f))>.345f||
                   fabsf(x-(j?1.61f:1.87f))>.345f)++errors;
                ++covers[j];
            }
            if(v.color==Paint(0x433833,Cover).code()){
                coverGap=min(coverGap,min(2.35f-x,min(x-.77f,42.6f-t)));
            }
            if(v.color==Paint(0x282929,Steel).code())++slits;
            if(t>37.88f&&t<46.25f&&fabsf(x)<.12f&&(v.color>>24)==Granite){
                peak=max(peak,h);
                if(h>.011f)++lip;
            }
        }
    }
    std::cout<<"Rank landing posts "<<posts<<" tactile "<<pads<<" covers "<<covers[0]+covers[1]
             <<" slots "<<slits<<" lip "<<lip<<"/"<<peak<<" guide "<<gap<<" cover gap "<<coverGap
             <<" branch "<<branch<<" junction "<<junction<<" mat "<<mat
             <<" drain "<<drain<<" marks "<<marks<<" errors "<<errors<<"\n";
    return !errors&&posts==160&&pads==96&&covers[0]==4&&covers[1]==4&&slits==48&&lip>=32&&peak<.024f&&
           gap>.4f&&coverGap>.10f&&coverGap<.11f&&branch==8&&junction==16&&mat==16&&drain==4&&marks==40&&
           inspectRankReturn(w,lane);
}
inline bool inspectBoarding(const World& w,district::Axis line){
    int pads=0,branch=0,guide=0,slots=0,paint=0,stones=0,errors=0;
    float gap=100,bracket=100,seat=100,outside=100;
    vector<V> kerb,paving;
    for(const auto& [key,b]:w.batches)if(b.detail==1&&(b.center-line.at(20,-11)).len()<74)
        for(const auto& v:b.vert){
            V p=v.p.flat(),off=p-line.p;
            float z=dot(off,line.u),d=-dot(off,line.u.left());
            if(z<4.48f||z>33.32f||d<6.61f||d>14.65f)continue;
            float h=v.p.y-w.ground(p);
            if((v.color>>24)==Granite&&fabsf(d-9.80f)<.004f&&h>.11f)
                kerb.push_back({z,v.p.y});
            if(v.color==Paint(0x8e8e8b,BrickGrey).code()||v.color==Paint(0x858481,BrickGrey).code()){
                if(fabsf(d-9.794f)<.002f&&z>14.69f&&z<24.91f)paving.push_back({z,v.p.y});
                if(h<-.001f||h>.123f)++errors;
            }else if(v.color==Paint(0xcfaa55,Guide).code()){
                if(z<22.499f||z>22.801f||d<10.099f||d>13.101f||h<.04f)++errors;
                ++branch;
            }else if(v.color==Paint(0xcca758,Tactile).code()||v.color==Paint(0xcaa652,Tactile).code()){
                if(z<22.199f||z>23.101f||d<9.799f||d>13.701f)++errors;
                ++pads;
            }else if(v.color==Paint(0xc19e4f,Guide).code()){
                if(d<13.399f||d>13.701f||h<.012f)++errors;
                ++guide;
            }else if(v.color==Paint(0x302f2b,Steel).code()){
                if(d<9.27f||d>9.57f||fabsf(h-.025f)>.001f)++errors;
                ++slots;
            }else if(v.color==Paint(0xd1ccba,RoadPaint).code()){
                if(d<6.658f||d>9.102f||fabsf(h-.023f)>.001f)++errors;
                ++paint;
            }else if(v.color==Paint(0xb4afa5,BrickGrey).code())++stones;
            else if(z>15.8f&&z<23.5f&&d>11.36f&&d<12.91f){
                // When the shelter is present, measure from its actual
                // feet to the guide and from the seat to the new tiles.
                if(v.color==Paint(0x20282b,Steel).code()&&h<0)
                    bracket=min(bracket,min(13.4f-d,max(22.5f-z,z-22.8f)));
                if(v.color==Paint(0x866349,Wood).code())
                    seat=min(seat,h-(.121f-.026f*(d-9.8f)));
                continue;
            }else continue;
            outside=min(outside,p.len()-radius);
        }
    auto order=[](V a,V b){return a.x<b.x;};
    std::sort(kerb.begin(),kerb.end(),order);
    std::sort(paving.begin(),paving.end(),order);
    float worst=0,last=0;
    int seams=0;
    for(auto q:paving){
        if(fabsf(q.x-last)<.001f)continue;
        last=q.x;
        auto end=std::lower_bound(kerb.begin(),kerb.end(),q,order);
        if(end==kerb.begin()||end==kerb.end()){++errors;continue;}
        auto a=*(end-1),b=*end;
        if(b.x-a.x<.001f||b.x-a.x>2.1f){++errors;continue;}
        worst=max(worst,fabsf(q.z-a.z-(b.z-a.z)*(q.x-a.x)/(b.x-a.x)));
        ++seams;
    }
    for(const auto& tree:w.grove){
        V off=tree.pose.p.flat()-line.p;
        float z=dot(off,line.u),d=-dot(off,line.u.left());
        if(z>4.5f&&z<33.3f&&d>9&&d<16)
            gap=min(gap,fabsf(d-13.55f)-.15f-tree.pose.y.y*.024f);
    }
    int passage=0;
    for(int i=0;i<15;++i)for(int j=0;j<25;++j){
        V p=line.at(11.3f+.5f*i,-14.1f-.5f*j);
        auto px=w.pixel(p);
        if(px.path<128||px.asphalt>127)++errors;
        ++passage;
    }
    std::cout<<"Bus apron joins "<<seams<<" step "<<worst<<" guide "<<guide<<" branch "<<branch
             <<" pads "<<pads<<" slots "<<slots<<" paint "<<paint<<" stones "<<stones
             <<" foot "<<bracket<<" seat "<<seat<<" tree "<<gap<<" outside "<<outside<<" passage "<<passage
             <<" errors "<<errors<<"\n";
    return !errors&&seams==35&&worst<.008f&&guide==372&&branch==40&&pads==16&&slots==40&&
           paint==4&&stones>=32&&gap>1.8f&&bracket>.35f&&seat>.32f&&outside>7;
}
inline bool inspectHydrantVerge(const World& w,const district::Axis& line){
    int posts=0,loops=0,chips=0,soil=0,barrel=0,errors=0;
    float gap=99,clear=99,outer=99,paintMin=99,paintMax=0;
    for(const auto& [key,b]:w.batches)if(b.detail==1&&(b.center-line.at(39,-11)).len()<76)
        for(const auto& v:b.vert){
            V p=v.p.flat(),off=p-line.p;
            float z=dot(off,line.u),d=-dot(off,line.u.left());
            if(z<23||z>55||d<8||d>14)continue;
            bool post=v.color==Paint(0x28272e,Steel).code();
            bool frame=v.color==Paint(0x302e32,Steel).code();
            bool bed=v.color==Paint(0x514435,Granite).code()||v.color==Paint(0x584837,Granite).code();
            bool body=v.color==Paint(0xb64338,Steel).code();
            bool back=v.color==Paint(0x887f74,Granite).code();
            if(v.color==Paint(0xd09b88,Granite).code()){
                ++chips;
                paintMin=min(paintMin,z);paintMax=max(paintMax,z);
                if(d<9.594f||d>9.61f||fabsf(z-46.16f)>6.1f)++errors;
            }
            if(!post&&!frame&&!bed&&!body&&!back)continue;
            if(z<25.8f||z>52.86f||d<9.79f||w.pixel(p).asphalt>127)++errors;
            if(post||frame){
                if(d<9.98f||d>10.1f)++errors;
                gap=min(gap,fabsf(z-46.16f));
                if(post)++posts;else ++loops;
            }
            if(body){
                if(fabsf(z-46.16f)>.18f||fabsf(d-10.18f)>.1f)++errors;
                ++barrel;
            }
            if(bed)++soil;
            outer=min(outer,p.len()-radius);
            clear=min(clear,13.40f-d);
        }
    int path=0;
    for(int i=0;i<55;++i)for(int j=0;j<7;++j){
        auto px=w.pixel(line.at(25.81f+.5f*i,-11.57f-.29f*j));
        if(px.path<128||px.asphalt>127)++errors;
        ++path;
    }
    std::cout<<"Hydrant posts "<<posts<<" frame "<<loops<<" paint "<<chips<<" range "<<paintMin
             <<"/"<<paintMax<<" soil "<<soil<<" valve "<<barrel<<" gap "<<gap*2
             <<" clear "<<clear<<" walk "<<path<<" outside "<<outer<<" errors "<<errors<<"\n";
    return !errors&&posts==13*28&&loops>3000&&chips>=208&&soil==180&&barrel==72&&
           paintMin<42.5f&&paintMax>49.7f&&gap>.44f&&gap<.5f&&clear>1.90f&&clear<1.91f&&outer>20;
}
inline bool inspectBusVerge(const World& w,const TaxiRank& rank){
    const auto& path=w.find(1407).pts;
    if(path.size()<3)return false;
    auto line=district::line(path[1],path[2]);
    int front=0,slopeTrees=0,blue=0,spandrel=0,bed=0,errors=0;
    float clearance=99;
    for(auto& tree:w.grove){
        V p=tree.pose.p.flat();
        float t=rank.along(p),x=rank.inset(p);
        if(t<53||t>101||fabsf(tree.pose.p.y-w.ground(p)+.044f)>.002f)continue;
        float radius0=tree.pose.y.y*.024f;
        if(fabsf(dot(p-line.p,line.u.left())+10.81f)<.1f){
            ++front;
            float z=dot(p-line.p,line.u);
            if(z>12.07f&&z<27.48f)++errors;
            if(w.pixel(p).asphalt>127||p.len()<510.f)++errors;
            clearance=min(clearance,10.81f-9.69f-radius0);
        }else if(t>75&&fabsf(x+26.21f)<.27f){
            ++slopeTrees;
            if(p.len()<510.f||w.pixel(p).asphalt>127)++errors;
        }
    }
    for(auto& [key,b]:w.batches)for(auto& v:b.vert){
        if(v.color==Paint(0x564c40,Granite).code()){
            if(w.pixel(v.p.flat()).asphalt>127)++errors;
            ++bed;
        }
        if(v.color==Paint(0x587387,Cladding).code())++blue;
        if(v.color==Paint(0xf0f0ea,Panels).code())++spandrel;
    }
    std::cout<<"Rank tree beds "<<bed<<" front "<<front<<" shade "<<slopeTrees<<" clearance "<<clearance
             <<" ribs "<<spandrel<<" blue "<<blue<<" errors "<<errors<<"\n";
    return !errors&&bed==96&&front==6&&slopeTrees==5&&clearance>.84f&&blue==192&&spandrel==6456&&
           inspectBoarding(w,line)&&inspectHydrantVerge(w,line);
}
inline bool inspectCivicCycles(const World& w,const TaxiRank& rank){
    CivicGate side(rank);
    int rail=0,tyres=0,baskets=0,scooters=0,errors=0;
    float spare=99,lowest=99,highest=-99;
    int contacts[12]{},sockets[12]{};
    int spokes=0;
    for(auto& [key,b]:w.batches)if(b.detail==1&&(b.center-side.at(54,1)).len()<60)
        for(auto& v:b.vert){
            V p=v.p.flat();
            float t=side.along(p),x=side.depth(p);
            if(t<48.7f||t>59.58f||x<-.1f||x>2.55f)continue;
            if(v.color==Paint(0x779080,Steel).code()&&fabsf(x-.28f)<.021f&&
               fabsf(v.p.y-w.ground(p)-.716f)<.022f){
                for(int i=0;i<12;++i){
                    float top=53.336f+.79f*(i/2)+.301f+(i%2?.105f:-.105f);
                    if(fabsf(t-top)<.022f)++sockets[i];
                }
            }
            if(v.color==Paint(0x879395,Steel).code())++spokes;
            bool wheel=v.color==Paint(0x252733,Plain).code();
            bool rack=v.color==Paint(0x397957,Steel).code();
            bool blue=v.color==Paint(0x235590,CarPaint).code();
            bool purple=v.color==Paint(0x75539b,CarPaint).code();
            if(!wheel&&!rack&&!blue&&!purple)continue;
            float h=v.p.y-w.ground(p)-.016f;
            if(x<.14f||x>side.guide-.15f||p.len()<510||h<-.011f||h>1.2f)++errors;
            spare=min(spare,side.guide-.15f-x);
            rail+=rack;tyres+=wheel;baskets+=blue;scooters+=purple;
            if(wheel&&h<.006f){
                lowest=min(lowest,h);highest=max(highest,h);
                int index=0;
                for(int i:{-2,-1,0,2,4,5}){
                    float s=i<0?52.01f+.81f*(i+2):53.336f+.79f*i;
                    V u=(side.edge.u*(i<0?.41f:.263f)-side.edge.u.left()).unit();
                    for(float offset:{0.f,.90f}){
                        V hub=side.at(s,1.42f)+u*offset;
                        if((p-hub).len()<.025f)++contacts[index];
                        ++index;
                    }
                }
            }
        }
    for(int n:contacts)if(n<4)++errors;
    for(int n:sockets)if(n<5)++errors;
    if(spokes!=12*8*3*4)++errors;
    std::cout<<"Civic cycles rail "<<rail<<" tyres "<<tyres<<" blue "<<baskets<<" scooters "<<scooters
             <<" guide "<<spare<<" contact "<<lowest<<"/"<<highest<<" errors "<<errors<<"\n";
    return !errors&&rail==196&&tyres==3456&&baskets>120&&scooters==136&&spare>.12f;
}
inline bool inspectCrossingWalk(const World& w,const TaxiRank& rank){
    CivicGate side(rank);
    int trees=0,edges=0,cycle=0,rings=0,dots=0,stripes=0,lip=0,errors=0;
    float peak=0,clearance=99;
    for(auto& plant:w.grove){
        V p=plant.pose.p.flat();
        float t=side.along(p),d=side.depth(p);
        if(t<44.50f||t>73.90f||d<5.4f||d>13)continue;
        if(p.len()<=506||fabsf(plant.pose.p.y-w.ground(p)+.054f)>.002f)++errors;
        clearance=min(clearance,d-side.step-.024f*plant.pose.y.y);
        ++trees;
    }
    for(auto& [id,b]:w.batches)if(b.detail==1&&(b.center-side.at(59,3)).len()<65){
        for(auto& v:b.vert){
            V p=v.p.flat();
            float t=side.along(p),x=side.depth(p);
            if(t<37.85f||t>73.91f||x< -9.43f||x>5.25f)continue;
            float h=v.p.y-w.ground(p);
            if(t<=46.28f&&x<-.5f&&v.color==Paint(0xe6e2d6,RoadPaint).code()){
                if(fabsf(h-.025f)>.001f)++errors;
                ++stripes;
            }
            if(t<=46.28f&&fabsf(x)<.132f&&(v.color>>24)==Granite){
                if(h>.023f)++errors;
                if(h>.011f)++lip;
            }
            if(v.color==Paint(0xd9b249,Tactile).code()){
                if(t>46.28f||x<.239f||x>.841f||fabsf(h-.035f)>.001f)++errors;
                ++dots;
            }
            if(v.color==Paint(0xb4ada3,CarPaint).code()){
                if(x<.92f||x>1.10f||p.len()<506||h<.67f||h>.80f)++errors;
                ++rings;
            }
            if(t<44.49f||x<.1f)continue;
            if(v.color==Paint(0xd9b04a,Guide).code()){
                if(fabsf(fabsf(x-side.guide)-.15f)>.001f||fabsf(v.p.y-w.ground(p)-.031f)>.001f)++errors;
                ++edges;
            }
            if(v.color==Paint(0xb15e55,Granite).code()||v.color==Paint(0xa05d52,Granite).code()){
                if(x<3.259f||x>side.cycleEdge+.001f||fabsf(v.p.y-w.ground(p)-.018f)>.001f)++errors;
                if(t>44.51f)++cycle;
            }
        }
    }
    for(float d:{.46f,side.guide,3.91f,4.91f})for(int j=0;j<294;++j){
        V p=side.at(44.50f+.10f*j,d);
        peak=max(peak,fabsf(w.ground(p)-w.ground(p+side.edge.u*.10f))*10);
    }
    if(edges!=392||cycle!=390||rings!=192||dots!=112||stripes!=308||lip<32||trees!=11||clearance<.30f||peak>.085f)++errors;
    std::cout<<"Crossing walk trees "<<trees<<" spare "<<clearance<<" guide "<<edges
             <<" cycle "<<cycle<<" rings "<<rings<<" dots "<<dots<<" stripes "<<stripes<<" lip "<<lip<<" peak "<<peak<<" errors "<<errors<<"\n";
    return !errors;
}

inline bool inspectBankApron(const World& w,const TaxiRank& rank){
    BankApron pad(w);
    if(!pad.half){std::cout<<"Bank approach missing threshold\n";return false;}
    int errors=0,steps=0,faces=0,stripes=0,dots=0,joins=0,matched=0;
    float area=0,grade=0,join=0,matGap=99;
    for(const auto& [key,b]:w.batches){
        if(b.detail!=1||(b.center-pad.origin).len()>48)continue;
        for(const auto& a:b.vert)if((a.color>>24)==Grate&&fabsf(a.p.y-pad.mat)<.001f){
            V off=a.p.flat()-pad.origin;
            float overhang=pad.half-fabsf(dot(off,pad.u));
            if(overhang>.004f&&overhang<.006f&&fabsf(dot(off,pad.v)-.915f)<.001f)
                matched|=dot(off,pad.u)>0?1:2;
        }
        for(size_t i=0;i+2<b.idx.size();i+=3){
            auto& a=b.vert[b.idx[i]];
            bool dark=a.color==Paint(0x4a566b,Granite).code();
            bool dotTile=a.color==Paint(0xd9ae47,Tactile).code();
            if(!dark&&!dotTile&&a.color!=Paint(0xbac1c5,Granite).code())continue;
            P p=a.p,q=b.vert[b.idx[i+1]].p,r=b.vert[b.idx[i+2]].p;
            V mid=((p+q+r)*(1.f/3)).flat()-pad.origin;
            if(mid.len()>2)continue;
            float x=dot(mid,pad.u),d=dot(mid,pad.v);
            if(dotTile!=(x>-.78f&&x<-.18f&&d>.346f&&d<.646f))++errors;
            if(dotTile)++dots;
            if(dark)++stripes;
            ++faces;
            P n=cross(q-p,r-p);
            area+=fabsf(n.y)*.5f;
            grade=max(grade,n.flat().len()/max(.000001f,fabsf(n.y)));
            for(P pt:{p,q,r}){
                float out=dot(pt.flat()-pad.origin,pad.v);
                float gap=pt.y-w.ground(pt.flat())-.015f;
                if(out<.94f)matGap=min(matGap,pt.y-pad.mat);
                if(out>pad.toe-.001f){join=max(join,fabsf(gap));++joins;}
                if(gap<-.001f||gap>.067f)++errors;
            }
        }
    }
    for(float x:{-.52f,0.f,.52f})for(float sign:{-1.f,1.f}){
        float start=sign>0?.63f:2.93f;
        V prev=pad.at(x,start);
        for(int i=1;i<=46;++i){
            V p=pad.at(x,start+sign*i*.05f);
            if(!w.clear(p,.29f)||!w.validSpawn(p)||(w.step(prev,p-prev)-p).len()>.003f)++errors;
            prev=p;++steps;
        }
    }
    std::cout<<"Bank approach faces "<<faces<<" stripes "<<stripes<<" tactile "<<dots<<" area "
             <<area<<" grade "<<grade<<" toe "<<join<<" mat gap "<<matGap<<" steps "<<steps
             <<" sill mask "<<matched<<" errors "<<errors<<"\n";
    return !errors&&matched==3&&faces==24&&stripes==8&&dots==4&&joins==3&&join<.002f&&matGap>.009f&&
           grade<.084f&&fabsf(area-2*pad.half*(pad.toe-pad.sill))<.001f&&
           rank.along(pad.origin)>18&&rank.along(pad.origin)<22;
}
inline bool inspectRankGuide(const World& w,const TaxiRank& rank){
    struct Block {P a,b,c,d;};
    std::array<Block,118> line{};
    std::array<int,118> found{};
    int errors=0,lights=0,darks=0,apron=0,steps=0,boarding=0;
    float gap=0,slip=0,peak=0;
    Lane lane(w);
    V bend=lane.base.at(12,11.8f);
    float guide=rank.inset(bend);
    for(const auto& [key,b]:w.batches){
        if(b.detail!=1||(b.center-rank.at(17,2.5f)).len()>68)continue;
        for(size_t i=0;i+3<b.vert.size();++i){
            const auto& a=b.vert[i];
            unsigned material=a.color>>24;
            if(material!=Guide&&material!=Tile)continue;
            const auto& q=b.vert[i+1];
            if(a.uv.x>=q.uv.x||a.uv.z!=q.uv.z||q.color!=a.color)continue;
            const auto& r=b.vert[i+2];
            const auto& d=b.vert[i+3];
            P mid=(a.p+q.p+r.p+d.p)*.25f;
            float t=rank.along(mid.flat()),x=rank.inset(mid.flat());
            if(t<0||t>35.4f||x<.26f||x>6)continue;
            if(material==Tile){
                if(x<1.32f&&fabsf(mid.y-w.ground(mid.flat())-.015f)<.002f){
                    ++boarding;
                    if((t>.6f&&t<9.6f)||(t>14.4f&&t<20.4f)||(t>21.6f&&t<25.2f))++errors;
                }
                if(a.color==Paint(0xd3d2ca,Tile).code())++lights;
                if(a.color==Paint(0x848789,Tile).code())++darks;
                if(a.color==Paint(0xb19f92,Tile).code()||a.color==Paint(0xc1ab96,Tile).code())++apron;
                if(fabsf(x-guide)<.15f&&fabsf(mid.y-w.ground(mid.flat())-.015f)<.002f)++errors;
                continue;
            }
            if(a.color!=Paint(0xe4b43c,Guide).code()||fabsf(x-guide)>.02f)continue;
            int j=int(t/.30f);
            if(j>=118){++errors;continue;}
            ++found[j];
            line[j]={a.p,q.p,r.p,d.p};
            if(a.uv.x!=0||a.uv.z!=0||q.uv.x!=.30f||d.uv.z!=.30f)++errors;
            for(P p:{a.p,q.p,r.p,d.p}){
                peak=max(peak,p.y-w.ground(p.flat())-.015f);
                slip=max(slip,fabsf(fabsf(rank.inset(p.flat())-guide)-.15f));
            }
        }
    }
    auto end=[&](float s){
        V p=bend+lane.base.u*(.15f*s);
        return P{p,w.ground(p)+.033f};
    };
    P left=end(-1),right=end(1);
    for(int j=0;j<118;++j){
        if(found[j]!=1){++errors;continue;}
        const auto& block=line[j];
        gap=max({gap,(block.a-left).len(),(block.d-right).len()});
        left=block.b;right=block.c;
    }
    for(float side:{-.15f,0.f,.15f})for(int j=0;j<700;++j){
        V p=rank.at(.05f*j,guide+side),q=rank.at(.05f*(j+1),guide+side);
        if(!w.clear(q,.42f)||!w.validSpawn(q)||(w.step(p,q-p)-q).len()>.003f)++errors;
        ++steps;
    }
    std::cout<<"Rank guide steps "<<steps<<" gap "<<gap<<" slip "<<slip<<" peak "<<peak
             <<" pale "<<lights<<" dark "<<darks<<" apron "<<apron<<" boarding "<<boarding
             <<" errors "<<errors<<"\n";
    return !errors&&steps==2100&&gap<.001f&&slip<.001f&&peak<.019f&&
           lights>=28&&darks>=37&&apron>75&&boarding==348;
}
inline bool inspectRankBasketCycle(const World& w,const TaxiRank& rank){
    RankBasketCycle bike(w,rank);
    auto shape=std::make_unique<World>();
    shape->terrain=w.terrain;
    bike.draw(*shape);
    int guards=0,hits=0,contacts=0,errors=0,steps=0,markers=0,tris=0,wire=0;
    float walk=99,tree=99,tyreGap=0,low=99,high=-99;
    float mudguard=99;
    for(const auto& b:shape->barriers){
        for(const auto& actual:w.barriers)
            if((b.a-actual.a).len()+(b.b-actual.b).len()<.001f&&fabsf(b.r-actual.r)<.001f)++guards;
        walk=min(walk,1.86f-max(rank.inset(b.a),rank.inset(b.b))-b.r-.42f);
    }
    for(auto& [key,b]:shape->batches){
        auto actual=w.batches.find(key);
        if(actual==w.batches.end())return false;
        tris+=int(b.idx.size()/3);
        // Long edges of the step-through frame can cut through the front
        // guard even when the vertices at either end are clear.
        P hub=bike.at(0,0,bike.r);
        for(size_t j=0;j+2<b.idx.size();j+=3){
            const auto& v=b.vert[b.idx[j]];
            if(v.color!=Paint(0x627484,CarPaint).code())continue;
            for(size_t k=0;k<3;++k){
                P a=b.vert[b.idx[j+k]].p,d=b.vert[b.idx[j+(k+1)%3]].p-a;
                P p=hub-a;
                float t=clamp((p.x*d.x+p.y*d.y+p.z*d.z)/max(1.e-8f,d.len()*d.len()),0.f,1.f);
                mudguard=min(mudguard,(p-d*t).len()-bike.r-.033f);
            }
        }
        int n=0;
        for(const auto& v:b.vert){
            V p=v.p.flat();
            float h=v.p.y-w.ground(p);
            low=min(low,h);high=max(high,h);
            tree=min(tree,(p-rank.at(16.37f,.735f)).len()-.166f);
            walk=min(walk,1.86f-rank.inset(p)-.42f);
            if(v.color==Paint(0xd4dce4,Steel).code())++wire;
            if(n++%53)continue;
            const auto& verts=actual->second.vert;
            if(std::any_of(verts.begin(),verts.end(),[&](const auto& t){
                return v.color==t.color&&(t.p-v.p).len()<.001f;
            }))++markers;
            else ++errors;
        }
    }
    for(float x:{0.f,bike.base}){
        auto p=bike.at(x,.018f,0);
        float d=rank.inset(p.flat());
        if(d>1.22f&&d<1.32f&&!w.clear(p.flat(),.01f))++contacts;
        tyreGap=max(tyreGap,fabsf(p.y-w.ground(p.flat())-.019f));
    }
    for(float d:{1.86f,2.2f,2.5f})for(int j=0;j<64;++j){
        V p=rank.at(14.f+.05f*j,d),q=p+bike.u*.05f;
        if(!w.validSpawn(p)||!w.clear(p,.42f)||(w.step(p,q-p)-q).len()>.003f||
           (w.step(q,p-q)-p).len()>.003f)++errors;
        steps+=2;
    }
    for(int i=0;i<=30;++i){
        float x=-bike.r+(bike.base+2*bike.r)*i/30;
        V p=bike.at(x,-.84f,0).flat();
        bool stop=false;
        for(int j=0;j<23;++j){
            p=w.step(p,bike.u.left()*.04f);
            if(!w.validSpawn(p)||!shape->clear(p,.276f)){++errors;break;}
            if(!shape->clear(p,.296f))stop=true;
        }
        if(stop)++hits;
    }
    std::cout<<"Rank basket cycle guards "<<guards<<" hits "<<hits<<" steps "<<steps<<" tyres "
             <<contacts<<" gap "<<tyreGap<<" height "<<low<<"/"<<high<<" tree "<<tree
             <<" walk "<<walk<<" guard gap "<<mudguard<<" wire "<<wire<<" markers "<<markers<<" tris "<<tris
             <<" errors "<<errors<<"\n";
    return !errors&&guards==4&&hits==31&&contacts==2&&tyreGap<.001f&&low>.012f&&high<1.23f&&
           tree>.09f&&walk>.005f&&mudguard>.005f&&wire>180&&markers>40&&tris<3200;
}
inline bool inspectLampBed(const World& w,const TaxiRank& rank){
    int errors=0,facets=0,stains=0,steps=0;
    float area=0,worn=0,slip=0;
    for(const auto& [key,b]:w.batches){
        if(b.detail<1||(b.center-rank.at(22.5f,.75f)).len()>64)continue;
        for(size_t i=0;i+2<b.idx.size();i+=3){
            const auto& a=b.vert[b.idx[i]];
            if((a.color>>24)!=Granite)continue;
            const auto& q=b.vert[b.idx[i+1]];
            const auto& r=b.vert[b.idx[i+2]];
            V mid=(a.p+q.p+r.p).flat()*(1.f/3);
            float t=rank.along(mid),d=rank.inset(mid);
            if(t<21.6f||t>23.4f)continue;
            if(b.detail==2&&a.color==Paint(0x636568,Granite).code()&&d>1.32f&&d<1.86f){
                ++stains;
                for(auto v:{&a,&q,&r}){
                    float h=v->p.y-w.ground(v->p.flat());
                    if(h<.016f||h>.018f||rank.inset(v->p.flat())>1.86f)++errors;
                }
            }
            if(b.detail!=1||d<.26f||d>1.22f)continue;
            float size=-.5f*cross((q.p-a.p).flat(),(r.p-a.p).flat());
            if(size<=0)++errors;
            area+=size;
            ++facets;
            if(((a.color>>16)&255)>140){
                worn+=size;
                if(t<22.13f||t>22.89f)++errors;
            }
            for(auto v:{&a,&q,&r}){
                V p=v->p.flat();
                slip=max(slip,(rank.at(21.6f+v->uv.x,.26f+v->uv.z)-p).len());
                if(fabsf(v->p.y-w.ground(p)-.015f)>.0002f)++errors;
            }
        }
    }
    for(float d:{1.86f,2.06f,2.26f})for(int j=0;j<60;++j){
        V a=rank.at(21.f+.05f*j,d),b=rank.at(21.05f+.05f*j,d);
        if(!w.clear(a,.42f)||!w.validSpawn(a)||(w.step(a,b-a)-b).len()>.003f||
           (w.step(b,a-b)-a).len()>.003f)++errors;
        steps+=2;
    }
    std::cout<<"Lamp bed faces "<<facets<<" area "<<area<<" worn "<<worn<<" slip "<<slip
             <<" marks "<<stains<<" steps "<<steps<<" errors "<<errors<<"\n";
    return !errors&&facets<=450&&fabsf(area-1.728f)<.001f&&worn>.19f&&worn<.48f&&
           slip<.001f&&stains==32&&steps==360;
}
inline bool inspectRailPaving(const World& w,const TaxiRank& rank){
    struct Surface {P a,b,c;bool earth;};
    vector<Surface> tiles;
    int errors=0,contacts=0,checked=0;
    float area=0,dirt=0,low=99,high=-99,tyreGap=0;
    for(const auto& [key,b]:w.batches){
        if(b.detail!=1||(b.center-rank.at(24,1)).len()>64)continue;
        for(size_t i=0;i+2<b.idx.size();i+=3){
            auto& a=b.vert[b.idx[i]];
            if((a.color>>24)!=Granite&&(a.color>>24)!=BrickGrey)continue;
            P p=a.p,q=b.vert[b.idx[i+1]].p,r=b.vert[b.idx[i+2]].p;
            P m=(p+q+r)*(1.f/3);
            float t=rank.along(m.flat()),d=rank.inset(m.flat());
            if(t<23.4f||t>25.2f||d<.26f||d>1.32f)continue;
            bool soil=a.color==Paint(0x726052,Granite).code()||a.color==Paint(0x615348,Granite).code();
            float size=.5f*fabsf(cross((q-p).flat(),(r-p).flat()));
            area+=size;
            if(soil)dirt+=size;
            tiles.push_back({p,q,r,soil});
            for(P v:{p,q,r,m}){
                float h=v.y-w.ground(v.flat());
                low=min(low,h);high=max(high,h);
            }
        }
    }
    // Sample the integrated mesh, not just the paving generator. The
    // two wheels must rest on stone, the trunk and planting on earth.
    auto check=[&](V pos,bool soil,float* height=nullptr){
        ++checked;
        for(const auto& [a,b,c,earth]:tiles){
            V ab=(b-a).flat(),ac=(c-a).flat(),d=pos-a.flat();
            float det=cross(ab,ac);
            if(fabsf(det)<1.e-9f)continue;
            float l=cross(d,ac)/det,r=cross(ab,d)/det;
            if(l<-.0001f||r<-.0001f||l+r>1.0001f)continue;
            if(soil!=earth)++errors;
            if(height)*height=a.y+(b.y-a.y)*l+(c.y-a.y)*r;
            return;
        }
        ++errors;
    };
    for(int i=0;i<90;++i)for(int j=0;j<53;++j){
        float t=23.408f+.02f*i,d=.267f+.02f*j;
        bool soil=(t<23.74f&&d<1.14f)||(t>24.46f&&t<25&&d>.43f&&d<.97f);
        check(rank.at(t,d),soil);
    }
    check(rank.at(24.68f,.735f),true);
    RankCycle bike(w,rank);
    for(float x:{0.f,bike.base}){
        P contact=bike.at(x,0,0);
        float h=0;
        check(contact.flat(),false,&h);
        tyreGap=max(tyreGap,fabsf(h-contact.y));
        if(fabsf(h-contact.y)<.001f)++contacts;
    }
    std::cout<<"Rail paving tris "<<tiles.size()<<" area "<<area<<" earth "<<dirt<<" lift "
             <<low<<"/"<<high<<" checks "<<checked<<" contacts "<<contacts<<" gap "<<tyreGap
             <<" errors "<<errors<<"\n";
    return !errors&&contacts==2&&fabsf(area-1.908f)<.001f&&fabsf(dirt-.5908f)<.001f&&
           low>.011f&&high<.020f&&tiles.size()<500;
}

inline bool inspectRankCycle(const World& w,const TaxiRank& rank){
    RankCycle bike(w,rank);
    auto shape=std::make_unique<World>();
    shape->terrain=w.terrain;
    bike.draw(*shape);
    int guards=0,hits=0,markers=0,tris=0,contacts=0,errors=0;
    int plaid=0,frame=0,pack=0;
    float bagGap=99,bagBottom=99,opening=0;
    float rail=99,tree=99,walk=99;
    for(const auto& b:shape->barriers){
        for(const auto& c:w.barriers)if((b.a-c.a).len()+(b.b-c.b).len()<.001f&&
            fabsf(b.r-c.r)<.001f)++guards;
    }
    for(const auto& [key,part]:shape->batches){
        auto actual=w.batches.find(key);
        if(actual==w.batches.end())return false;
        tris+=int(part.idx.size()/3);
        int i=0;
        for(const auto& v:part.vert){
            V p=v.p.flat();
            rail=min(rail,rank.inset(p)-.361f-.045f);
            tree=min(tree,(p-rank.at(24.68f,.735f)).len()-.168f);
            walk=min(walk,1.86f-rank.inset(p)-.42f);
            if(v.color==Paint(0xe9edf2,CarPaint).code())++frame;
            if(v.color==Paint(0x212634).code())++pack;
            bool stripe=v.color==Paint(0x655968).code()||v.color==Paint(0x25263a).code();
            if(stripe)++plaid;
            if(stripe||v.color==Paint(0x303447).code()||v.color==Paint(0x4d4c60).code()){
                float cover=-99;
                for(const auto& barrier:shape->barriers)
                    cover=max(cover,barrier.r-(p-nearest(p,barrier.a,barrier.b)).len());
                bagGap=min(bagGap,cover);
                float x=dot(p-bike.front,bike.u),h=v.p.y-bike.at(x,0,0).y;
                if(h>.80f)opening=max(opening,fabsf(dot(p-bike.front,bike.u.left())));
                bagBottom=min(bagBottom,h-(2*bike.r+.033f));
            }
            if(i++%47==0){
                auto& verts=actual->second.vert;
                if(std::any_of(verts.begin(),verts.end(),[&](const auto& t){
                    return v.color==t.color&&(v.p-t.p).len()<.001f;
                }))++markers;
                else ++errors;
            }
        }
    }
    for(float x:{0.f,bike.base}){
        auto tyre=bike.at(x,0,0);
        if(!w.clear(tyre.flat(),.01f)&&fabsf(tyre.y-w.ground(tyre.flat())-.017f)<.002f)++contacts;
    }
    for(int i=0;i<25;++i){
        float x=-bike.r+(bike.base+2*bike.r)*i/24;
        V p=bike.at(x,-.82f,0).flat();
        bool hit=false;
        for(int j=0;j<26;++j){
            p=w.step(p,bike.u.left()*.04f);
            if(!w.validSpawn(p)||rank.inset(p)<1.21f){++errors;break;}
            if(!shape->clear(p,.294f))hit=true;
        }
        if(hit)++hits;
    }
    std::cout<<"Rank cycle tyres "<<contacts<<" hits "<<hits<<" guards "<<guards
             <<" tags "<<markers<<" tris "<<tris<<" tree "<<tree<<" rail "<<rail
             <<" walk "<<walk<<" bag "<<bagGap<<"/"<<bagBottom<<"/"<<opening
             <<" plaid "<<plaid<<" frame "<<frame<<" pack "<<pack<<" errors "<<errors<<"\n";
    return guards==3&&hits==25&&contacts==2&&markers>30&&tris<1500&&!errors&&
           bagGap>=0&&bagBottom>.09f&&opening>.14f&&plaid>=220&&frame>=100&&pack>=48&&
           tree>.04f&&rail>.2f&&walk>.11f;
}
// Lateral section of the graded body in station, height, depth axes.
struct CabSkin {
    struct Face {P p,a,b;float det,x0,x1,y0,y1;};
    vector<Face> faces;
    void add(P p,P q,P r){
        P a=q-p,d=r-p;
        float det=a.x*d.y-d.x*a.y;
        if(fabsf(det)>1.e-10f)faces.push_back({p,a,d,det,min({p.x,q.x,r.x}),
            max({p.x,q.x,r.x}),min({p.y,q.y,r.y}),max({p.y,q.y,r.y})});
    }
    float depth(P p)const{
        float outer=0;
        for(const auto& f:faces){
            if(p.x<f.x0||p.x>f.x1||p.y<f.y0||p.y>f.y1)continue;
            P d=p-f.p;
            float l=(d.x*f.b.y-d.y*f.b.x)/f.det,r=(d.y*f.a.x-d.x*f.a.y)/f.det;
            if(l>=0&&r>=0&&l+r<=1)outer=max(outer,f.p.z+f.a.z*l+f.b.z*r);
        }
        return outer;
    }
};
inline bool inspectCabRoof(const World& w,const TaxiRank& rank){
    int cars=0,pads=0,errors=0,city=0;
    float low=99,high=-99,lip=99,peak=0;
    for(const auto& [key,b]:w.batches){
        if(!b.parked||rank.along(b.center)<=0||rank.along(b.center)>=rank.end||
           fabsf(rank.inset(b.center)+1.46f)>.15f)continue;
        ++cars;
        int slot=int(rank.along(b.center)/rank.spacing);
        bool yellow=slot!=0&&slot!=4;
        V u=rank.line.u;
        // The rank is below the datum. Measure upwards from ground so
        // the outermost surface has positive depth in CabSkin.
        float ground=w.ground(b.center);
        auto local=[&](P p){
            V d=p.flat()-b.center;
            return P{dot(d,u.left()),dot(d,u)+.12f,p.y-ground};
        };
        CabSkin skin;
        for(size_t i=0;i<b.idx.size();i+=3){
            const auto& a=b.vert[b.idx[i]];
            unsigned m=a.color>>24;
            if(m<48||m>53)continue;
            P p=local(a.p),q=local(b.vert[b.idx[i+1]].p),r=local(b.vert[b.idx[i+2]].p);
            if(min({p.x,q.x,r.x})>.24f||max({p.x,q.x,r.x})<-.24f||
               min({p.y,q.y,r.y})>.10f||max({p.y,q.y,r.y})<-.10f)continue;
            skin.add(p,q,r);
        }
        int contacts=0,front[2]{},end[2]{};
        for(const auto& a:b.vert){
            bool foot=a.color==Paint(0x282c32,Steel).code();
            bool ink=a.color==Paint(0x172a49,CarPaint).code();
            bool panel=a.color==Paint(0xeff4f0,CarPaint).code();
            if(!foot&&!ink&&!panel)continue;
            P p=local(a.p);
            float gap=p.z-skin.depth(p);
            if(!std::isfinite(gap)||fabsf(p.x)>.208f||fabsf(p.y)>.076f||gap>.218f)++errors;
            if(foot){
                if(gap>.005f)continue;
                ++contacts;
                low=min(low,gap);high=max(high,gap);
                if(gap<-.004f||gap>0)++errors;
            }else{
                lip=min(lip,gap);peak=max(peak,gap);
                if(gap<.025f)++errors;
                if(!ink)continue;
                if(fabsf(p.x)>.197f){
                    if(fabsf(p.y)>.055f)++errors;
                    ++end[p.x>0];
                }else if(fabsf(p.y)>.06f){
                    // Front and rear lettering must stay inside their
                    // respective white panels, including the green inset.
                    float x=p.y>0?p.x:-p.x;
                    if(slot==4?(x<-.17f||x>.012f):fabsf(x)>.18f)++errors;
                    ++front[p.y>0];
                }
                else ++errors;
            }
        }
        pads+=contacts;
        if(contacts!=24||front[0]!=front[1]||front[0]<(yellow?150:32)||
           end[0]!=end[1]||(yellow?end[0]<68:end[0]!=0))++errors;
        if(end[0])++city;
    }
    std::cout<<"Cab roof "<<cars<<" seats "<<pads<<" gap "<<low<<"/"<<high
             <<" panels "<<lip<<"/"<<peak<<" city "<<city<<" errors "<<errors<<"\n";
    return cars==6&&city==4&&pads==144&&!errors;
}
inline bool inspectCompactCabFront(const World& w,const TaxiRank& rank){
    int cars=0,errors=0,samples=0,projectors[2]{},vanes=0;
    float low=99,high=0,reach=0,glow[2]{},vents[2]{};
    for(const auto& [key,b]:w.batches){
        if(!b.parked||b.vert.empty()||fabsf(rank.along(b.center)-19.68f)>.1f||
           fabsf(rank.inset(b.center)+1.512f)>.1f||(b.vert.front().color>>24)!=51)continue;
        ++cars;
        V front=rank.line.u;
        float ground=w.ground(b.center);
        auto local=[&](P p){
            V d=p.flat()-b.center;
            return P{dot(d,front.left()),p.y-ground,dot(d,front)};
        };
        CabSkin skin;
        for(size_t i=0;i<b.idx.size();i+=3){
            const auto& a=b.vert[b.idx[i]];
            if((a.color>>24)!=51)continue;
            P p=local(a.p);
            if(p.z>1.46f)skin.add(p,local(b.vert[b.idx[i+1]].p),local(b.vert[b.idx[i+2]].p));
        }
        for(size_t i=0;i<b.idx.size();i+=3){
            const auto& a=b.vert[b.idx[i]];
            auto tint=[&](unsigned c,int m){return a.color==Paint(c,m).code();};
            bool guide=tint(0xe7f0ec,CarPaint),dark=tint(0x151b24,CarPaint);
            bool glass=tint(0x91afc6,Steel),slat=tint(0x424b53,Steel)||tint(0x333943,Steel);
            if(!guide&&!dark&&!glass&&!slat&&!tint(0xa5afb9,Steel)&&!tint(0x20314a,CarPaint)&&
               !tint(0x3c4d64,Steel)&&!tint(0x323b46,Steel))continue;
            P p=local(a.p),q=local(b.vert[b.idx[i+1]].p),r=local(b.vert[b.idx[i+2]].p);
            P mid=(p+q+r)*(1.f/3);
            int side=mid.x>0;
            float area=-.5f*cross(q-p,r-p).z;
            if(area<=0||!std::isfinite(area))++errors;
            if(guide)glow[side]+=area;
            if(dark&&mid.y<.51f)vents[side]+=area;
            if(glass)++projectors[side];
            if(slat&&fabsf(mid.x)<.38f)++vanes;
            for(P pt:{p,q,r,mid}){
                float d=pt.z-skin.depth(pt);
                low=min(low,d);high=max(high,d);reach=max(reach,pt.z);
                if(!std::isfinite(d)||d<.0003f||d>.011f||fabsf(pt.x)>.724f||
                   pt.y<.13f||pt.y>.86f||pt.z<1.6f){
                    if(errors<4)std::cout<<"Compact front at "<<pt.x<<"/"<<pt.y<<"/"<<pt.z<<" gap "<<d<<"\n";
                    ++errors;
                }
                ++samples;
            }
        }
    }
    for(int i=0;i<2;++i)
        if(projectors[i]<5||glow[i]<.005f||vents[i]<.034f)++errors;
    std::cout<<"Compact cab fascia "<<cars<<" samples "<<samples<<" skin "<<low<<"/"<<high
             <<" reach "<<reach<<" glass "<<projectors[0]<<"/"<<projectors[1]<<" vanes "<<vanes
             <<" guides "<<glow[0]<<"/"<<glow[1]<<" intakes "<<vents[0]<<"/"<<vents[1]<<" errors "<<errors<<"\n";
    return cars==1&&samples>1500&&vanes>100&&reach<2.2f&&!errors;
}
inline bool inspectCabPanels(const World& w,const TaxiRank& rank){
    int samples=0,doors=0,caps=0,errors=0;
    float low=99,high=0,grip=0;
    for(const auto& [key,b]:w.batches){
        if(!b.parked||b.vert.empty()||rank.along(b.center)<0||rank.along(b.center)>rank.end||
           fabsf(rank.inset(b.center)+1.46f)>.15f||(b.vert[0].color>>24)!=48)continue;
        for(float side:{-1.f,1.f}){
            V u=rank.line.u,out=u.left()*side;
            float height=w.ground(b.center);
            auto local=[&](P p){
                V d=p.flat()-b.center;
                return P{dot(d,u),p.y-height,dot(d,out)};
            };
            CabSkin shell;
            for(size_t i=0;i<b.idx.size();i+=3){
                if((b.vert[b.idx[i]].color>>24)!=48)continue;
                P p=local(b.vert[b.idx[i]].p);
                if(p.z>.45f)shell.add(p,local(b.vert[b.idx[i+1]].p),local(b.vert[b.idx[i+2]].p));
            }
            int pulls[2]{},hatch=0,lines=0;
            for(size_t i=0;i<b.idx.size();i+=3){
                const auto& v=b.vert[b.idx[i]];
                bool lid=v.color==Paint(0x4b4f58,CarPaint).code();
                bool line=v.color==Paint(0x454952,CarPaint).code();
                bool pull=v.color==Paint(0xbcc5ce,Steel).code();
                bool cup=v.color==Paint(0x636970,CarPaint).code();
                if(!lid&&!line&&!pull&&!cup)continue;
                P a=local(v.p);
                if(a.z<0)continue;
                if(lid){
                    ++hatch;
                    if(side<0||fabsf(a.x+1.582f)>.1f||a.y<.65f||a.y>.93f)++errors;
                }
                if(line)++lines;
                if(pull)++pulls[a.x>-.5f];
                P q=local(b.vert[b.idx[i+1]].p),r=local(b.vert[b.idx[i+2]].p);
                for(P p:{a,q,r,(a+q+r)*(1.f/3)}){
                    float d=p.z-shell.depth(p);
                    ++samples;
                    low=min(low,d);
                    if(pull)grip=max(grip,d);else high=max(high,d);
                    if(!std::isfinite(d)||d<.0002f||d>(pull?.039f:.009f)){
                        if(errors<4)std::cout<<"Cab panel "<<p.x<<" "<<p.y<<" "<<p.z<<" depth "<<d<<"\n";
                        ++errors;
                    }
                }
            }
            if(pulls[0]!=32||pulls[1]!=32||lines<300||hatch!=(side>0?76:0))++errors;
            doors+=2;caps+=hatch>0;
        }
    }
    std::cout<<"Cab doors "<<doors<<" flaps "<<caps<<" samples "<<samples<<" skin "<<low<<"/"<<high
             <<" grip "<<grip<<" errors "<<errors<<"\n";
    return !errors&&doors==12&&caps==3&&grip>.03f;
}
inline bool inspectCabGlass(const World& w,const TaxiRank& rank){
    int sides=0,screens=0,samples=0,errors=0;
    float nearest=99,farthest=0;
    for(const auto& [key,b]:w.batches){
        if(!b.parked||b.vert.empty()||rank.along(b.center)<0||rank.along(b.center)>rank.end||
           fabsf(rank.inset(b.center)+1.46f)>.15f||(b.vert[0].color>>24)!=48)continue;
        float height=w.ground(b.center);
        for(float side:{-1.f,1.f,0.f}){
            bool rear=side==0;
            V u=rank.line.u,out=rear?-u:u.left()*side,axis=rear?u.left():u;
            auto local=[&](P p){
                V d=p.flat()-b.center;
                return P{dot(d,axis),p.y-height,dot(d,out)};
            };
            CabSkin shell;
            for(size_t i=0;i<b.idx.size();i+=3){
                const auto& v=b.vert[b.idx[i]];
                if((v.color>>24)!=48)continue;
                P a=local(v.p);
                if(a.y>.72f&&a.z>(rear?.85f:.36f))
                    shell.add(a,local(b.vert[b.idx[i+1]].p),local(b.vert[b.idx[i+2]].p));
            }
            int lip=0,posts=0,wires=0,bars=0;
            for(size_t i=0;i<b.idx.size();i+=3){
                const auto& v=b.vert[b.idx[i]];
                auto tint=[&](uint32_t c){return v.color==Paint(c,CarPaint).code();};
                bool wire=tint(0x977869),bar=tint(0x544844);
                bool silver=v.color==Paint(0xd1d7dc,Steel).code();
                bool post=tint(0x202832)||tint(0x171e28)||tint(0x242c35);
                if(rear?!(wire||bar):!(silver||post||tint(0x1d252d)||v.color==Paint(0x89969e,Steel).code()))continue;
                P a=local(v.p),q=local(b.vert[b.idx[i+1]].p),r=local(b.vert[b.idx[i+2]].p);
                if(a.z<0)continue;
                lip+=silver;posts+=post;wires+=wire;bars+=bar;
                if(dot(v.n.flat(),out)<=0||(a-q).len()>.105f||(q-r).len()>.105f)++errors;
                for(P p:{a,q,r,(a+q+r)*(1.f/3)}){
                    float gap=p.z-shell.depth(p);
                    nearest=min(nearest,gap);farthest=max(farthest,gap);
                    if(!std::isfinite(gap)||gap<.0002f||gap>(rear?.015f:.011f)||
                       p.y<.875f||p.y>1.46f){
                        if(errors<6)std::cout<<"Glass depth "<<side<<" at "<<p.x<<" "<<p.y<<" "<<p.z<<" = "<<gap<<"\n";
                        ++errors;
                    }
                    ++samples;
                }
            }
            if(rear){if(wires!=13*36*2||bars!=2*32*2)++errors;++screens;}
            else {if(lip<340||posts!=3*24*2)++errors;++sides;}
        }
    }
    std::cout<<"Cab glazing sides "<<sides<<" screens "<<screens<<" samples "<<samples
             <<" skin "<<nearest<<"/"<<farthest<<" errors "<<errors<<"\n";
    return sides==6&&screens==3&&!errors;
}
inline bool inspectCabTreads(const World& w,const TaxiRank& rank){
    int wheels=0,samples=0,errors=0;
    float lowest=99,highest=-99,shortest=99,narrowest=99;
    V u=rank.line.u;
    for(const auto& [key,b]:w.batches){
        if(!b.parked||b.vert.empty()||rank.along(b.center)<0||rank.along(b.center)>rank.end||
           fabsf(rank.inset(b.center)+1.46f)>.15f)continue;
        int model=int(b.vert[0].color>>24)-48;
        if(model<0||model>=6)return false;
        auto car=cars[model];
        for(float axle:{-car.rear,car.front})for(float side:{-1.f,1.f}){
            V center=b.center+u*(axle*car.length/4.69f),out=u.left()*side;
            float low=99,front=-99,back=99,inner=99,outer=-99;
            auto probe=[&](P p){
                float h=p.y-w.ground(p.flat());
                if(!std::isfinite(h))++errors;
                low=min(low,h);++samples;
                if(h>.0005f)return;
                float x=dot(p.flat()-center,out),z=dot(p.flat()-center,u);
                front=max(front,z);back=min(back,z);
                inner=min(inner,x);outer=max(outer,x);
            };
            // Use the submitted triangles, including interior samples where
            // a tread may span two different terrain faces.
            for(size_t i=0;i<b.idx.size();i+=3){
                const auto& a=b.vert[b.idx[i]];
                if(int(a.color>>24)!=48+model)continue;
                V d=a.p.flat()-center;
                if(dot(d,out)<.45f||fabsf(dot(d,u))>.4f)continue;
                P q=b.vert[b.idx[i+1]].p,r=b.vert[b.idx[i+2]].p;
                if(min(a.p.y,min(q.y,r.y))>w.ground(center+out*car.track)+.05f)continue;
                probe(a.p);probe(q);probe(r);
                probe((a.p+q+r)*(1.f/3));probe((a.p+q)*.5f);probe((q+r)*.5f);probe((r+a.p)*.5f);
            }
            if(fabsf(low)>.0006f||front-back<.04f||outer-inner<.04f||
               front>.13f||back<-.13f||inner<.5f||outer>1.f)++errors;
            lowest=min(lowest,low);highest=max(highest,low);
            shortest=min(shortest,front-back);narrowest=min(narrowest,outer-inner);
            ++wheels;
        }
    }
    std::cout<<"Cab treads "<<wheels<<" samples "<<samples<<" ground "<<lowest<<"/"<<highest
             <<" min length "<<shortest<<" width "<<narrowest<<" errors "<<errors<<"\n";
    return wheels==24&&!errors;
}
inline bool inspectCabWheels(const World& w,const TaxiRank& rank){
    constexpr auto car=cars[0];
    int wheels=0,samples=0,errors=0,studs=0;
    float clearance=99,reach=0,contactMin=99,contactMax=-99,skin=99;
    for(const auto& [key,b]:w.batches){
        if(!b.parked||b.vert.empty()||rank.along(b.center)<0||rank.along(b.center)>rank.end||
           fabsf(rank.inset(b.center)+1.46f)>.15f||(b.vert[0].color>>24)!=48)continue;
        V u=rank.line.u;
        for(float axle:{-car.rear,car.front})for(float side:{-1.f,1.f}){
            V center=b.center+u*(axle*car.length/4.69f),out=u.left()*side;
            float height=w.ground(center+out*.84f);
            auto local=[&](P p){
                V d=p.flat()-center;
                return P{dot(d,u),p.y-height,dot(d,out)};
            };
            CabSkin tyres;
            float foot=99;
            for(size_t i=0;i<b.idx.size();i+=3){
                if((b.vert[b.idx[i]].color>>24)!=48)continue;
                P p=local(b.vert[b.idx[i]].p);
                if(p.z<.5f||fabsf(p.x)>.4f||p.y>.73f)continue;
                foot=min(foot,b.vert[b.idx[i]].p.y-w.ground(b.vert[b.idx[i]].p.flat()));
                P q=local(b.vert[b.idx[i+1]].p),r=local(b.vert[b.idx[i+2]].p);
                tyres.add(p,q,r);
            }
            int bolts=0,arms=0,bead=0;
            for(const auto& v:b.vert){
                bool metal=v.color==Paint(0xbfc4c7,Steel).code()||v.color==Paint(0xe0e2de,Steel).code();
                bool edge=v.color==Paint(0x292b30,CarPaint).code();
                bool nut=v.color==Paint(0x202229,CarPaint).code();
                if(!metal&&!edge&&!nut)continue;
                P p=local(v.p);
                if(p.z<0||fabsf(p.x)>.5f)continue;
                float rad=hypotf(p.x,p.y-.334f);
                if(nut&&rad<.08f)++bolts;
                if(metal&&rad>.1f&&rad<.2f)++arms;
                if(edge)++bead;
                clearance=min(clearance,v.p.y-w.ground(v.p.flat()));reach=max(reach,p.z);
                if(!std::isfinite(rad+p.z)||rad>.31f||p.z<.83f)++errors;
                // Compare the lip and sidewall with the submitted tyre
                // skin at the same station and height, after road tilt.
                if(rad<.21f)continue;
                float outer=tyres.depth(p);
                if(outer<.7f||p.z-outer>.045f)++errors;
                skin=min(skin,p.z-outer);
                ++samples;
            }
            if(bolts!=120||arms<60||bead!=120||fabsf(foot)>.018f)++errors;
            contactMin=min(contactMin,foot);contactMax=max(contactMax,foot);
            studs+=bolts/24;
            ++wheels;
        }
    }
    std::cout<<"Cab wheels "<<wheels<<" studs "<<studs<<" tread "<<contactMin<<"/"<<contactMax
             <<" trim "<<clearance<<" reach "<<reach<<" samples "<<samples<<" skin "<<skin
             <<" errors "<<errors<<"\n";
    return wheels==12&&studs==60&&clearance>.025f&&reach<.87f&&samples>6000&&skin>.0005f&&!errors;
}
inline bool inspectCabLamps(const World& w,const TaxiRank& rank){
    int cars=0,lamps=0,points=0,errors=0;
    float low=99,high=-99,centerLow=99,centerHigh=-99;
    for(const auto& [key,b]:w.batches){
        if(!b.parked||b.vert.empty()||rank.along(b.center)<0||rank.along(b.center)>rank.end||
           fabsf(rank.inset(b.center)+1.46f)>.15f||(b.vert[0].color>>24)!=48)continue;
        ++cars;
        V u=rank.line.u,origin=b.center-u*1.59f;
        struct Face {P a,b,c;float lo,hi;};
        vector<Face> body;
        // Test the submitted, graded body independently of the cached
        // trim. Intersect a horizontal segment at each sample height.
        for(size_t i=0;i+2<b.idx.size();i+=3){
            if((b.vert[b.idx[i]].color>>24)!=48)continue;
            P a=b.vert[b.idx[i]].p,d=b.vert[b.idx[i+1]].p,c=b.vert[b.idx[i+2]].p;
            if(min({dot(u,a.flat()-origin),dot(u,d.flat()-origin),dot(u,c.flat()-origin)})<0)
                body.push_back({a,d,c,min({a.y,d.y,c.y}),max({a.y,d.y,c.y})});
        }
        auto gap=[&](P p){
            V ray=(p.flat()-origin).unit();
            float depth=0;
            for(const auto& f:body){
                if(f.lo>p.y||f.hi<p.y)continue;
                P n=cross(f.b-f.a,f.c-f.a);
                float den=dot(n.flat(),ray);
                if(fabsf(den)<1.e-9f)continue;
                float t=dot(n.flat(),f.a.flat()-origin)/den+n.y*(f.a.y-p.y)/den;
                if(t<=depth)continue;
                P q{origin+ray*t,p.y};
                auto inside=[&](P a,P b){
                    P r=cross(b-a,q-a);
                    return dot(r.flat(),n.flat())+r.y*n.y>=-1.e-12f;
                };
                if(inside(f.a,f.b)&&inside(f.b,f.c)&&inside(f.c,f.a))depth=t;
            }
            ++points;
            return (p.flat()-origin).len()-depth;
        };
        int sides[2]{},joins=0,fittings=0;
        for(size_t i=0;i+2<b.idx.size();i+=3){
            const auto& v=b.vert[b.idx[i]];
            bool join=v.color==Paint(0x59575b,CarPaint).code();
            bool fitting=v.color==Paint(0x2e343a,CarPaint).code();
            for(unsigned col:{0xd7dbdcu,0x969da3u,0x47545fu})fitting|=v.color==Paint(col,Steel).code();
            bool lens=false;
            for(unsigned col:{0x311f29u,0x791323u,0xbb1b2bu,0x521323u,0x9e1924u,0x961122u,0xd54747u})
                lens|=v.color==Paint(col,CarPaint).code();
            lens|=v.color==Paint(0x9d9a94,Steel).code()||v.color==Paint(0xcdcbc4,Steel).code();
            if(!join&&!lens&&!fitting)continue;
            if(join)++joins;
            else if(fitting)++fittings;
            else ++sides[dot(v.p.flat()-origin,u.left())>0];
            P p;
            for(int j=0;j<3;++j){
                P a=b.vert[b.idx[i+j]].p;
                float d=gap(a);
                if(!std::isfinite(d))++errors;
                low=min(low,d);high=max(high,d);
                p=p+a*(1.f/3);
            }
            float mid=gap(p);
            centerLow=min(centerLow,mid);centerHigh=max(centerHigh,mid);
            if(cars==1&&mid<.0005f){
                V d=p.flat()-origin;
                std::cout<<"Cab inset "<<atan2f(dot(d,u.left()),-dot(d,u))/rad<<" at "
                         <<p.y-w.ground(p.flat())<<" depth "<<mid<<"\n";
            }
            if(dot(v.n.flat(),p.flat()-origin)<=0)++errors;
        }
        if(joins!=120||fittings!=112||sides[0]!=520||sides[0]!=sides[1])++errors;
        lamps+=sides[0]+sides[1];
    }
    std::cout<<"Cab lamps "<<cars<<" lens tris "<<lamps<<" samples "<<points<<" lift "<<low<<"/"<<high
             <<" centers "<<centerLow<<"/"<<centerHigh<<" errors "<<errors<<"\n";
    return !errors&&cars==3&&low>.002f&&high<.014f&&centerLow>.0005f&&centerHigh<.017f;
}
inline bool inspectRankKerb(const World& w,const TaxiRank& rank){
    int tops=0,faces=0,channels=0,errors=0;
    struct Drain {int frame=0,bars=0,bolts=0;float edge=0,line=-99;};
    Drain drains[2];
    float low=99,high=-99;
    for(const auto& [key,b]:w.batches){
        if(b.parked||(b.center-rank.at(16)).len()>63)continue;
        for(const auto& v:b.vert){
            bool joint=v.color==Paint(0x524f48,Granite).code();
            bool seam=v.color==Paint(0x484640,Granite).code();
            bool frame=v.color==Paint(0x514b40,Steel).code();
            bool bar=v.color==Paint(0x60605c,Steel).code();
            bool bolt=v.color==Paint(0x393834,Steel).code();
            if(!joint&&!seam&&!frame&&!bar&&!bolt&&(v.color>>24)!=RoadPaint)continue;
            float t=rank.along(v.p.flat()),d=rank.inset(v.p.flat()),y=v.p.y-w.ground(v.p.flat());
            if(joint){
                if(t<-.01f||t>35.6f||fabsf(d)>.097f||!std::isfinite(y))++errors;
                if(v.n.y>.97f){
                    ++tops;low=min(low,y);high=max(high,y);
                    if(y<.112f||y>.124f)++errors;
                }
                if(dot(v.n.flat(),rank.line.u.left())>.99f)++faces;
            }
            if(seam){
                ++channels;
                if(y<.014f||y>.015f||d<-.311f||d>-.099f||v.n.y<.97f)++errors;
                if(fabsf(t-20.89f)<.43f)++errors;
            }
            int index=t<10?0:1;
            if(fabsf(t-(index?20.89f:-.81f))>.62f)continue;
            auto& g=drains[index];
            if(frame||bar||bolt){
                g.frame+=frame;g.bars+=bar;g.bolts+=bolt;g.edge=min(g.edge,d);
                if(y<.016f||y>.030f||d>-.109f||d<-.302f||v.n.y<.97f)++errors;
            }else if((v.color>>24)==RoadPaint&&fabsf(d-rank.curbLine)<.06f)
                g.line=max(g.line,d);
        }
    }
    float spare=99;
    for(const auto& g:drains){
        spare=min(spare,g.edge-g.line);
        if(g.frame!=4||g.bars!=52||g.bolts!=16||g.line<-.36f||g.edge-g.line<.013f)++errors;
    }
    // Check the surfaces actually used by the loose cardboard beside the
    // boarding lane. A missing joint triangle would drop it to the road.
    int contacts=0;
    for(int i=0;i<=300;++i)for(float d:{-.2f,-.067f,0.f,.067f,.18f}){
        V p=rank.at(11.88f+.01f*i,d);
        float h=w.crowd->loose.support(w,p);
        bool top=fabsf(d)<.08f;
        if(!std::isfinite(h)||(top?(h<.112f||h>.13f):(h<.010f||h>.021f))){
            if(errors<3)std::cout<<"Rank loose support "<<rank.along(p)<<" "<<d<<" "<<h<<"\n";
            ++errors;
        }
        ++contacts;
    }
    std::cout<<"Rank kerb joints "<<tops/4<<" wall "<<faces/4<<" seams "<<channels/28
             <<" lift "<<low<<"/"<<high<<" paint spare "<<spare<<" supports "<<contacts<<" errors "<<errors<<"\n";
    return tops>=240&&faces==tops*3&&channels>=392&&!errors;
}
inline bool inspectRankMarkings(const World& w,const TaxiRank& rank){
    vector<std::pair<float,float>> bounds;
    int triangles=0,strokes=0,steps=0,errors=0;
    float gap=99,exposed=99,area=0;
    for(const auto& [key,b]:w.batches){
        float t=rank.along(b.center);
        if(b.parked&&t>0&&t<rank.end&&fabsf(rank.inset(b.center)+1.46f)<.15f){
            float lo=99,hi=-99;
            for(const auto& v:b.vert){
                float s=rank.along(v.p.flat());
                lo=min(lo,s);hi=max(hi,s);
            }
            bounds.emplace_back(lo,hi);
        }
        if(b.detail!=1||(b.center-rank.at(15,-1)).len()>70)continue;
        for(size_t i=0;i+2<b.idx.size();i+=3){
            const auto& a=b.vert[b.idx[i]];
            if((a.color>>24)!=RoadPaint)continue;
            bool paint=false;
            for(auto color:TaxiRank::enamel)paint|=a.color==Paint(color,RoadPaint).code();
            if(!paint)continue;
            V p=a.p.flat(),q=b.vert[b.idx[i+1]].p.flat(),r=b.vert[b.idx[i+2]].p.flat();
            float size=.5f*cross(q-p,r-p);
            if(!std::isfinite(size)||size<.0001f||size>.015f){
                if(!errors)std::cout<<"Rank triangle "<<rank.along(p)<<" "<<rank.inset(p)<<" area "<<size<<"\n";
                ++errors;
            }
            area+=size;
            ++triangles;
            for(int k=0;k<3;++k){
                P v=b.vert[b.idx[i+k]].p;
                float s=rank.along(v.flat()),d=rank.inset(v.flat());
                if(s< -2.71f||s>rank.end+.07f||d<rank.outer-.07f||d>rank.curbLine+.07f||
                   fabsf(v.y-w.ground(v.flat())-.021f)>.0002f){
                    if(!errors)std::cout<<"Rank paint edge "<<s<<" "<<d<<" lift "<<v.y-w.ground(v.flat())<<"\n";
                    ++errors;
                }
                if(s>22.63f&&s<23.8f&&d> -2.11f&&d<-.9f)++strokes;
            }
        }
    }
    std::sort(bounds.begin(),bounds.end());
    for(size_t i=1;i<bounds.size();++i){
        float separation=bounds[i].first-bounds[i-1].second;
        gap=min(gap,separation);
        if(i==4)exposed=separation;
    }
    for(float t:{22.67f,23.f,23.24f})for(int i=0;i<70;++i){
        V p=rank.at(t,.04f-.05f*i),q=rank.at(t,.04f-.05f*(i+1));
        if(!w.validSpawn(p)||!w.clear(q,.30f)||(w.step(p,q-p)-q).len()>.003f||
           (w.step(q,p-q)-p).len()>.003f){
            if(!errors)std::cout<<"Rank paint passage "<<t<<" at "<<i<<"\n";
            ++errors;
        }
        steps+=2;
    }
    // Just past the open passage the rail end clips the last step.
    // Approach it from the road and make sure the player can back out.
    V rail=rank.at(23.418f,.361f),goal=rank.at(23.34f,.04f);
    bool installed=!w.clear(rail,.01f);
    V p=rank.at(23.34f,-3.46f);
    for(int i=0;i<70;++i){
        p=w.step(p,-rank.line.u.left()*.05f);
        if(!w.validSpawn(p))++errors;
        ++steps;
    }
    if(installed&&(w.validSpawn(goal)||(p-rail).len()<.335f||(p-goal).len()>.01f))++errors;
    for(int i=0;i<70;++i){
        p=w.step(p,rank.line.u.left()*.05f);
        if(!w.validSpawn(p))++errors;
        ++steps;
    }
    if(rank.inset(p)>-3.45f)++errors;
    std::cout<<"Rank paint "<<triangles<<" area "<<area<<" strokes "<<strokes
             <<" cabs "<<bounds.size()<<" closest "<<gap<<" open "<<exposed
             <<" steps "<<steps<<" rail "<<installed<<" errors "<<errors<<"\n";
    return !errors&&bounds.size()==6&&gap>.22f&&exposed>1.94f&&exposed<2.3f&&
           triangles>3000&&triangles<5000&&area>11&&area<17&&strokes>160;
}
inline bool inspectCivicArrows(const World& w,const TaxiRank& rank){
    using Slice=vector<std::pair<float,float>>;
    // Trace each stem, then the bend and tip as two connected segments.
    // Coordinates are along the road and inset from the rank.
    struct Scan {V from,to;Slice spans;};
    Scan scans[]={{{30.33f,-7.53f},{34.58f,-7.53f},{}},
                  {{30.33f,-4.45f},{34.58f,-4.45f},{}},
                  {{31.368f,-7.53f},{31.835f,-7.89f},{}},
                  {{31.835f,-7.89f},{31.835f,-8.67f},{}},
                  {{35.46f,-9.02f},{35.46f,-.50f},{}}};
    float area[3]{},gap=0,spare=99;
    int errors=0,triangles=0;
    for(const auto& [key,b]:w.batches)if(b.detail==1&&!b.parked&&(b.center-rank.at(33,-6)).len()<55)
        for(size_t i=0;i+2<b.idx.size();i+=3){
            const auto& a=b.vert[b.idx[i]];
            auto tint=[&](unsigned c){return a.color==Paint(c,RoadPaint).code();};
            if(!tint(0xf5f3e9)&&!tint(0xece9df)&&!tint(0xdeddd6)&&!tint(0xfaf8ed))continue;
            float t=rank.along(a.p.flat()),d=rank.inset(a.p.flat());
            if(t<30||t>36||d< -10||d>0)continue;
            int part=t>35?2:d< -6?0:1;
            V p[3];
            for(int k=0;k<3;++k){
                P pt=b.vert[b.idx[i+k]].p;
                float s=rank.along(pt.flat()),x=rank.inset(pt.flat()),h=pt.y-w.ground(pt.flat());
                if(!std::isfinite(s+x+h)||fabsf(h-.021f)>.0002f||w.pixel(pt.flat()).asphalt<128)++errors;
                if(part==2){
                    if(fabsf(s-35.46f)>.194f||x< -9.031f||x>-.489f)++errors;
                }else{
                    spare=min(spare,35.2665f-s);
                    if(s<30.319f||s>34.591f||(part==0?(x< -8.681f||x> -7.164f):fabsf(x+4.45f)>.366f))++errors;
                }
                p[k]={s,x};
            }
            float size=.5f*fabsf(cross(p[1]-p[0],p[2]-p[0]));
            area[part]+=size;
            if(!(size>.0000005f&&size<.032f))++errors;
            ++triangles;
            // Scan the actual triangles. Paint chips may interrupt the
            // line, but a detached arrowhead leaves a much larger gap.
            auto slice=[&](Scan& scan){
                V axis=scan.to-scan.from,unit=axis.unit();
                float lo=99,hi=-99;
                for(int j=0;j<3;++j){
                    V u=p[j]-scan.from,v=p[(j+1)%3]-scan.from;
                    float a=cross(unit,u),b=cross(unit,v);
                    if((a<0)==(b<0))continue;
                    float hit=dot(unit,u+(v-u)*(a/(a-b)));
                    lo=min(lo,hit);hi=max(hi,hit);
                }
                lo=max(0.f,lo);hi=min(axis.len(),hi);
                if(hi>lo)scan.spans.emplace_back(lo,hi);
            };
            slice(scans[part==2?4:part]);
            if(!part){slice(scans[2]);slice(scans[3]);}
        }
    for(auto& scan:scans){
        auto& cut=scan.spans;
        std::sort(cut.begin(),cut.end());
        if(cut.empty()){++errors;continue;}
        float x=0;
        for(auto [a,b]:cut){
            if(a-x>.033f)std::cout<<"Civic gap from "<<scan.from.x<<"/"<<scan.from.z<<" at "<<x<<" to "<<a<<"\n";
            gap=max(gap,a-x);
            if(a<x-.0005f)++errors;
            x=max(x,b);
        }
        gap=max(gap,(scan.to-scan.from).len()-x);
    }
    // Areas in square metres before weathering the two arrow outlines
    // and the 8.54 m stop line.
    float full[]={1.62994f,1.11672f,3.30498f};
    for(int i=0;i<3;++i)if(area[i]<full[i]*.83f||area[i]>full[i]*.997f)++errors;
    std::cout<<"Civic arrows "<<triangles<<" areas "<<area[0]<<"/"<<area[1]<<"/"<<area[2]
             <<" gap "<<gap<<" stop spare "<<spare<<" errors "<<errors<<"\n";
    return !errors&&gap<.034f&&spare>.66f&&triangles>500&&triangles<3500;
}
inline bool inspectRankExit(const World& w,const TaxiRank& rank){
    int samples=0,first=0,second=0,westA=0,westB=0,errors=0;
    float grade=0,crossfall=0;
    for(float d:{-4.45f,-7.53f,-13.12f,-16.26f}){
        for(int i=0;i<380;++i){
            float t=35+i*.25f;
            float y=w.ground(rank.at(t,d));
            grade=max(grade,fabsf(w.ground(rank.at(t+.25f,d))-y)*4);
            crossfall=max(crossfall,fabsf(w.ground(rank.at(t,d+1))-y));
            ++samples;
        }
    }
    for(const auto& [key,b]:w.batches)if(b.detail==1&&(b.center-rank.at(42,-4)).len()<68)
        for(const auto& v:b.vert)if(v.color==Paint(0xe6e2d6,RoadPaint).code()){
            V p=v.p.flat();
            float t=rank.along(p),d=rank.inset(p);
            bool west=d< -9.69f;
            float edge=west?-19.4f-d:d;
            if(t<37.86f||t>46.26f||edge< -9.42f||edge>-.5f||fabsf(t-41.68f)<.219f||
               fabsf(v.p.y-w.ground(p)-.025f)>.001f||w.pixel(p).asphalt<128)++errors;
            if(west){if(t<41.68f)++westA;else ++westB;}
            else if(t<41.68f)++first;
            else ++second;
        }
    std::cout<<"Rank exit grade "<<grade<<" cross "<<crossfall<<" samples "<<samples
             <<" stripes "<<first<<"/"<<second<<" west "<<westA<<"/"<<westB<<" errors "<<errors<<"\n";
    return inspectCivicArrows(w,rank)&&samples==1520&&grade<.072f&&crossfall<.034f&&!errors&&
           first==132&&second==176&&westA==132&&westB==176;
}
inline bool inspectNorthMouth(const World& w){
    auto& road=w.find(1395);
    if(road.pts.size()<2)return false;
    auto frame=district::line(road.pts[1],road.pts[0]);
    int bars=0,marks[2]{},caps[2]{},tiles=0,stop=0,posts=0,rings=0,errors=0;
    float height=0,outside=100,open=10;
    for(auto& [id,b]:w.batches)if(b.detail==1&&(b.center-frame.at(14)).len()<64)
        for(auto& v:b.vert){
            V p=v.p.flat(),l=p-frame.p;
            float t=dot(l,frame.u),d=dot(l,frame.u.left()),x=fabsf(d);
            if(t<9.8f||t>22.2f||x>6)continue;
            float h=v.p.y-w.ground(p);
            int i=d>0;
            if(v.color==Paint(0xe9e7d9,RoadPaint).code()){
                if(x>road.width*.5f-.25f||fabsf(h-.026f)>.001f||t<10.51f||t>14.99f)++errors;
                ++bars;
            }else if(v.color==Paint(0xdddacf,RoadPaint).code()){
                if(t<15.89f||t>16.19f||d<.13f||d>3.02f)++errors;
                ++stop;
            }else if(v.color==Paint(0xd3ab48,CarPaint).code()){
                if(x<3.89f||x>4.03f||t<11.13f||t>14.43f)++errors;
                open=min(open,2*min(fabsf(t-11.99f),fabsf(t-13.57f)));
                ++marks[i];
            }else if(v.color==Paint(0xcc5739,CarPaint).code()){
                if(d<2.98f||d>3.1f||t<16.74f||t>21.73f)++errors;
                ++posts;
            }else if(v.color==Paint(0xf1e2c8,CarPaint).code())++rings;
            else if((v.color>>24)==Granite&&t>10.58f&&t<14.92f&&x>3.17f&&x<3.46f&&h>0){
                height=max(height,h);
                ++caps[i];
            }else continue;
            outside=min(outside,p.len()-radius);
        }
    for(float s:{-1.f,1.f})for(int j=0;j<22;++j)for(int k=0;k<10;++k){
        auto px=w.pixel(frame.at(10.86f+.4f*j,s*(3.81f+.24f*k)));
        if(px.path<128||px.asphalt>127)++errors;
        ++tiles;
    }
    std::cout<<"North mouth bars "<<bars<<" stop "<<stop<<" posts "<<posts<<" rings "<<rings
             <<" markers "<<marks[0]<<"/"<<marks[1]<<" caps "<<caps[0]<<"/"<<caps[1]
             <<" lip "<<height<<" open "<<open<<" paving "<<tiles
             <<" outside "<<outside<<" errors "<<errors<<"\n";
    return !errors&&bars==176&&stop==12&&posts==128&&rings==384&&marks[0]==96&&marks[1]==96&&
           caps[0]>=32&&caps[1]>=32&&height<.025f&&open>1.44f&&tiles==440&&outside>10;
}
inline bool inspectMedianStripe(const World& w,district::Axis axis,float start,float finish,int count){
    struct Stud {int rim=0,cap=0,peak=0;};
    vector<Stud> studs(2*count);
    float length=finish-start,area[2]{},shoulder=99,lip=0;
    int errors=0,dark=0;
    for(const auto& [key,b]:w.batches){
        if(b.parked||b.detail<1||(b.center-axis.at((start+finish)*.5f)).len()>length*.5f+48)continue;
        for(size_t i=0;i+2<b.idx.size();i+=3){
            const auto& v=b.vert[b.idx[i]];
            auto matches=[&](unsigned color,int material){return v.color==Paint(color,material).code();};
            bool line=matches(0xe8cf88,RoadPaint)||matches(0xdbbe75,RoadPaint)||
                      matches(0xc2a76a,RoadPaint)||matches(0xf2db9a,RoadPaint);
            bool rim=matches(0x716454,Steel)||matches(0xbaab93,Steel);
            bool cap=matches(0x735b48,CarPaint)||matches(0xf6b646,CarPaint);
            if(!line&&!rim&&!cap)continue;
            V p=v.p.flat()-axis.p;
            float x=dot(p,axis.u.left()),t=dot(p,axis.u)-start;
            if(t<-.05f||t>length+.05f||fabsf(fabsf(x)-.52f)>.12f)continue;
            int side=x>0,station=clamp(int(t*count/length),0,count-1);
            auto& stud=studs[station*2+side];
            if(line){
                V q=b.vert[b.idx[i+1]].p.flat(),r=b.vert[b.idx[i+2]].p.flat();
                float size=.5f*cross(q-v.p.flat(),r-v.p.flat());
                if(!(size>.0001f&&size<.015f))++errors;
                area[side]+=size;
            }else if(rim)++stud.rim;
            else{
                ++stud.cap;
                dark+=matches(0x735b48,CarPaint);
                if(v.n.y<.96f)++errors;
            }
            for(int k=0;k<3;++k){
                P pt=b.vert[b.idx[i+k]].p;
                float h=pt.y-w.ground(pt.flat());
                float s=dot(pt.flat()-axis.p,axis.u)-start;
                float d=fabsf(dot(pt.flat()-axis.p,axis.u.left()));
                if(!std::isfinite(s+d+h)||s<-.001f||s>length+.001f)++errors;
                if(line){
                    if(fabsf(h-.021f)>.0002f||fabsf(d-.52f)>.0581f)++errors;
                    continue;
                }
                float dist=hypotf(s-(station+.5f)*length/count,d-.52f);
                if(dist>.0481f||h<.0189f||h>.0411f)++errors;
                if(cap&&dist<.0001f&&fabsf(h-.041f)<.0001f)++stud.peak;
                shoulder=min(shoulder,d-.415f);
                lip=max(lip,h-.021f);
            }
        }
    }
    for(const auto& s:studs)if(s.rim!=40||s.cap!=10||s.peak!=10)++errors;
    for(float& a:area){
        a/=length*.116f;
        if(a<.78f||a>.96f)++errors;
    }
    std::cout<<"Median studs "<<studs.size()<<" dark "<<dark/10<<" paint "<<area[0]<<"/"<<area[1]
             <<" spare "<<shoulder<<" lip "<<lip<<" errors "<<errors<<"\n";
    return !errors&&shoulder>.056f&&lip<.021f&&dark>0&&dark<6*count;
}
inline bool inspectMedianBed(const World& w,district::Axis axis,float start,float finish,bool south){
    float leafGap=99,shoeGap=99,low=99,high=0,soilLow=99,soilHigh=0;
    int leaves=0,stone=0,soil=0,errors=0,arc=0,paint=0,cover=0;
    float west=-99,extreme=0,lip=0,side=south?1.f:-1.f;
    float end=south?finish:start,center=end+side*(south?.38f:.22f);
    float tip=south?36.70f:-2.06f;
    int segments=int(ceilf(finish-start));
    vector<int> lower(segments),upper(segments);
    vector<int> back(segments);
    for(const auto& [key,b]:w.batches){
        if(b.parked||b.detail<1)continue;
        for(const auto& v:b.vert){
            auto rock=[&](unsigned c){return v.color==Paint(c,Granite).code();};
            bool shoot=(v.color>>24)==Sprig;
            bool dirt=rock(0x655341)||rock(0x574839);
            bool curb=rock(0xb0aba1)||rock(0xa7a29a)||rock(0x665e53)||rock(0x928e87)||rock(0xb8b6b0);
            bool round=rock(0xb0ada6)||rock(0xa9a7a1);
            bool fill=rock(0x594d36);
            auto mark=[&](unsigned c){return v.color==Paint(c,RoadPaint).code();};
            bool stripe=mark(0xeacb76)||mark(0xe1bd6a)||mark(0xc5a460)||mark(0xf1d58c);
            if(!shoot&&!dirt&&!curb&&!round&&!fill&&!stripe)continue;
            V d=v.p.flat()-axis.p;
            float x=dot(d,axis.u.left()),t=dot(d,axis.u);
            if(fabsf(x)>.7f||t<start-1.3f||t>finish+1.3f)continue;
            float h=v.p.y-w.ground(v.p.flat());
            if(!std::isfinite(h+v.uv.x+v.uv.z))++errors;
            if(stripe){
                float delta=(t-tip)*side;
                if(delta<-.001f||delta>.125f||fabsf(h-.021f)>.0003f||fabsf(x)>.579f)++errors;
                ++paint;
            }else if(shoot){
                int k=clamp(int((t-start)*segments/(finish-start)),0,segments-1);
                lower[k]+=h<.37f;
                upper[k]+=h>.56f;
                if(v.uv.x<0||v.uv.x>1||v.uv.z<0||v.uv.z>1)++errors;
                leafGap=min(leafGap,.251f+x);
                if(x>.367f)++errors;
                low=min(low,h);high=max(high,h);
                ++leaves;
            }else if(fill){
                if(fabsf(h-.228f)>.0003f||v.n.y<.96f)++errors;
                ++cover;
            }else if(dirt){
                if(fabsf(x-.062f)>.212f||fabsf(h-.228f)>.0003f||v.n.y<.96f)++errors;
                soilLow=min(soilLow,t);soilHigh=max(soilHigh,t);
                ++soil;
            }else{
                shoeGap=min(shoeGap,.245f+x);
                west=max(west,x);
                if(fabsf(x-.355f)<.001f&&fabsf(h-.125f)<.001f&&t>=start-.001f&&t<=finish+.001f)
                    ++back[clamp(int((t-start)*segments/(finish-start)),0,segments-1)];
                if(h<.007f||h>.257f)++errors;
                if(round){
                    if(fabsf(hypotf(x-.062f,t-center)-.28316f)>.0003f)++errors;
                    extreme=max(extreme,side*(t-center));
                    lip=max(lip,h);
                    ++arc;
                }
                ++stone;
            }
        }
    }
    for(int i=0;i<segments;++i)if(!lower[i]||!upper[i]||!back[i])++errors;
    if(fabsf(soilLow-start-(south?.06f:0))>.001f||fabsf(soilHigh-finish+(south?0:.06f))>.001f)++errors;
    if(arc!=64||cover!=52||paint!=64||extreme<.283f||lip<.255f||fabsf(west-.355f)>.001f)++errors;
    std::cout<<"Median return arc "<<arc<<" fill "<<cover<<" paint "<<paint<<" west "<<west
             <<" tip gap "<<side*(tip-center)-.293f<<" errors "<<errors<<"\n";
    std::cout<<"Median bed "<<segments<<" m sections "<<soil<<" soil "<<stone<<" stone "<<leaves
             <<" leaves height "<<low<<"/"<<high<<" post spare "<<leafGap<<" shoe "<<shoeGap<<" errors "<<errors<<"\n";
    return leaves>segments*120&&stone>segments*32&&soil==segments*16&&
           low>.15f&&high<1.04f&&leafGap>.022f&&shoeGap>.012f&&!errors;
}
inline bool inspectMedianRail(const World& w,district::Axis axis,float start,float finish,int count){
    struct Section {int stripes[3]{},lenses[2]{},rings[2][2]{};};
    vector<Section> sides(count);
    float span=(finish-start)/count,margin=99,offset=0;
    int errors=0,vertices=0;
    for(const auto& [key,b]:w.batches){
        if(b.detail!=1||b.parked)continue;
        for(const auto& v:b.vert){
            bool lens=v.color==Paint(0xffcf60,CarPaint).code();
            bool ring=v.color==Paint(0xe5ae39,CarPaint).code();
            bool stripe=v.color==Paint(0xf0c46a,CarPaint).code();
            bool base=v.color==Paint(0x68625c,Steel).code();
            if(!lens&&!ring&&!stripe&&!base)continue;
            V delta=v.p.flat()-axis.p;
            float x=dot(delta,axis.u.left()),t=dot(delta,axis.u)-start;
            if(t<-.1f||t>finish-start+.1f||fabsf(x)>.6f)continue;
            float h=v.p.y-w.ground(v.p.flat());
            float facing=dot(axis.u.left(),v.n.flat())*(x>0?1.f:-1.f);
            int i=clamp(int(t/span),0,count-1);
            auto& group=sides[i];
            margin=min(margin,.367f-fabsf(x));
            if(!std::isfinite(h+facing)||x>-.238f)++errors;
            if(stripe){
                int level=h<.33f?0:h<.59f?1:2;
                if(facing<.99f||fabsf(h-(.20f+.263f*level))>.042f)++errors;
                ++group.stripes[level];
            }else if(lens||ring){
                int end=t>(i+.5f)*span;
                float inset=(!end&&i==0)||(end&&i==count-1)?.045f:.109f;
                float station=(i+end)*span+(end?-inset:inset);
                float radius=hypotf(t-station,fabsf(x)-.303f);
                offset=max(offset,radius);
                if(lens){
                    if(h<.807f||h>.87f||v.n.y<.78f||facing<.5f)++errors;
                    ++group.lenses[end];
                }else{
                    if(fabsf(h-(h<.46f?.3165f:.5825f))>.036f)++errors;
                    ++group.rings[end][h>.46f];
                }
            }
            ++vertices;
        }
    }
    for(const auto& s:sides){
        for(int n:s.stripes)if(n!=4)++errors;
        for(int j=0;j<2;++j)
            if(s.lenses[j]!=36||s.rings[j][0]!=40||s.rings[j][1]!=40)++errors;
    }
    std::cout<<"Median rail spans "<<count<<" vertices "<<vertices<<" edge spare "<<margin
             <<" max radius "<<offset<<" errors "<<errors<<"\n";
    return !errors&&margin>.005f&&offset<.049f;
}
inline bool inspectCrossingIsland(const World& w,const TaxiRank& rank){
    V center=rank.at(41.68f,-9.69f),cover=rank.at(41.68f,-9.17f);
    int rings[2][3]{},feet[2]{},caps[2]{},lids[2]{},ends[2][2]{},errors=0;
    float open=99,clearance=99,outside=99,lip=0;
    for(const auto& [key,b]:w.batches)if(b.detail==1&&!b.parked&&(b.center-center).len()<51)
        for(const auto& v:b.vert){
            V p=v.p.flat();
            float t=dot(p-center,rank.line.u),d=dot(p-center,-rank.line.u.left());
            if(fabsf(t)>1.6f||fabsf(d)>1.f)continue;
            auto is=[&](unsigned c,int kind){return v.color==Paint(c,kind).code();};
            float h=v.p.y-w.ground(p);
            int side=t>0;
            if(is(0xe6e2d6,RoadPaint)){
                if(fabsf(fabsf(t)-.22f)<.001f)++ends[side][d>0];
                if(fabsf(d)<.294f)++errors;
            }else if(is(0x473c37,Cover)||is(0x725749,Cover)){
                int inner=is(0x725749,Cover);
                float r=inner?.347f:.375f;
                if(fabsf(fabsf(t)-r)>.001f||fabsf(fabsf(d-.52f)-r)>.001f||
                   fabsf(h-(inner?.034f:.030f))>.001f||v.n.y<.98f||
                   fabsf(fabsf(v.uv.x)-1)+fabsf(fabsf(v.uv.z)-1)>.001f)++errors;
                lip=max(lip,h-.025f);
                ++lids[inner];
            }else if(is(0xb17239,CarPaint)){
                if(fabsf(d)>.126f||h<.005f||h>.040f)++errors;
                clearance=min(clearance,(p-cover).len()-.375f);
                open=min(open,2*fabsf(t));
                ++feet[side];
            }else if(is(0xaaa59c,CarPaint)){
                int row=h<.52f?0:h<.65f?1:2;
                if(fabsf(h-(.4505f+.13f*row))>.037f||fabsf(d)>.053f)++errors;
                ++rings[side][row];
            }else if(is(0xf6a74c,CarPaint)){
                if(fabsf(h-.773f)>.019f||fabsf(d)>.048f)++errors;
                ++caps[side];
            }else continue;
            outside=min(outside,p.len()-radius);
            if(!std::isfinite(h+d+t))++errors;
        }
    for(int i=0;i<2;++i){
        if(lids[i]!=4||feet[i]!=48||caps[i]!=60||ends[i][0]!=2||ends[i][1]!=2)++errors;
        for(int n:rings[i])if(n!=48)++errors;
    }
    std::cout<<"Crossing island lids "<<lids[0]<<"/"<<lids[1]<<" feet "<<feet[0]<<"/"<<feet[1]
             <<" opening "<<open<<" lid spare "<<clearance<<" lip "<<lip<<" outside "<<outside<<" errors "<<errors<<"\n";
    return !errors&&open>2.2f&&open<2.3f&&clearance>.82f&&lip<.010f&&outside>0;
}
inline bool inspectRankContinuation(const World& w,const TaxiRank& rank){
    const auto& link=w.find(1407).pts;
    if(link.size()<3)return false;
    auto road=district::line(link[1],link[2]);
    int flex[2]{},bands=0,shoes=0,bay=0,diamonds[2]{},errors=0;
    int table[2]{},edge[2]{},turn=0,arrows[2]{},lids[2]{},endLine=0,warning=0;
    float dividerGap=99,outerGap=99;
    float margin=99;
    for(auto& [key,b]:w.batches)if(b.detail==1&&(b.center-road.at(21)).len()<88)
        for(auto& v:b.vert){
            V p=v.p.flat();
            float t=dot(p-road.p,road.u),x=dot(p-road.p,road.u.left());
            if(t< -10||t>51.5f||fabsf(x)>9.55f)continue;
            float h=v.p.y-w.ground(p);
            if(t<-2.4f&&fabsf(x)<.91f){
                if(v.color==Paint(0xd57a39,CarPaint).code()){
                    int i=rank.along(p)>41.68f;
                    if(fabsf(rank.inset(p)+9.69f)>.055f||fabsf(rank.along(p)-(i?42.92f:40.44f))>.055f||
                       h<.041f||h>.782f)++errors;
                    ++flex[i];
                }
                if(v.color==Paint(0xaaa59c,CarPaint).code())++bands;
            }
            if(t>=-2.3f&&fabsf(x)<.45f&&v.color==Paint(0x68625c,Steel).code()){
                if(h<-.005f||h>.062f)++errors;
                ++shoes;
            }
            if(v.color==Paint(0xe3dfd0,RoadPaint).code()){
                if(x> -6.5f||x< -9.26f||t<6.68f||t>29.49f||fabsf(h-.023f)>.001f)++errors;
                if(fabsf(t-29.42f)<.061f&&fabsf(x+7.88f)<.01f)++endLine;
                ++bay;
            }
            if(t>29.48f&&x<-.29f){
                float d=-x;
                bool gold=v.color==Paint(0xe6b43d,RoadPaint).code();
                if(gold||v.color==Paint(0xd6d3c9,RoadPaint).code()){
                    if(t<37.409f||t>41.031f||fabsf(h-.026f)>.001f||p.len()<=radius)++errors;
                    dividerGap=min(dividerGap,d);
                    outerGap=min(outerGap,9.69f-d);
                    ++table[gold];
                }else if(v.color==Paint(0xe3b642,RoadPaint).code()){
                    int n=d>9.21f;
                    if(fabsf(d-(n?9.337f:9.087f))>.058f||fabsf(h-.023f)>.001f)++errors;
                    ++edge[n];
                }else if(v.color==Paint(0xece9df,RoadPaint).code()){
                    if(t<31.7f||t>35.84f||d<7.18f||d>8.96f||fabsf(h-.023f)>.001f)++errors;
                    ++turn;
                }else if(v.color==Paint(0x5b4d49,Cover).code()){
                    if(d<7.53f||d>8.19f||fabsf(h-.027f)>.001f)++errors;
                    ++lids[t>48];
                }else if(v.color==Paint(0xf9f6e8,RoadPaint).code()&&t>31&&t<36){
                    if(d>6.1f)++errors;
                    ++arrows[d>3.52f];
                }else if(v.color==Paint(district::ivory,RoadPaint).code()){
                    if(t>37.41f&&t<41.03f)++errors;
                    if(t>44.1f&&t<48.2f&&d>4&&d<6)++warning;
                }
            }
            if(t>8.3f&&t<12.8f&&v.color==Paint(district::ivory,RoadPaint).code())
                for(int k:{0,1})if(fabsf(x+(k?5.05f:2.04f))<.8f)++diamonds[k];
            if(v.color==Paint(0xe3dfd0,RoadPaint).code()||fabsf(x)<.59f){
                if(w.pixel(p).asphalt<128)++errors;
                margin=min(margin,p.len()-radius);
            }
        }
    std::cout<<"Bus exit end "<<endLine<<" bars "<<table[0]<<"/"<<table[1]<<" front "<<dividerGap
             <<" outside "<<outerGap<<" edge "<<edge[0]<<"/"<<edge[1]<<" arrows "<<arrows[0]<<"/"
             <<arrows[1]<<"/"<<turn<<" warning "<<warning<<" lids "<<lids[0]<<"/"<<lids[1]<<"\n";
    std::cout<<"Rank far divider feet "<<shoes<<" flex "<<flex[0]<<"/"<<flex[1]<<" bands "<<bands
             <<" bay "<<bay<<" diamonds "<<diamonds[0]<<"/"<<diamonds[1]<<" spare "<<margin<<" errors "<<errors<<"\n";
    return inspectCrossingIsland(w,rank)&&inspectMedianRail(w,road,-2.06f,50.38f,22)&&
           inspectMedianStripe(w,road,-2.06f,50.38f,55)&&
           inspectMedianBed(w,road,-1.25f,50.38f-52.44f/22,false)&&
           !errors&&margin>6.f&&shoes==44*24&&flex[0]==48&&flex[1]==48&&bands==288&&
           bay>=240&&diamonds[0]==32&&diamonds[1]==32&&endLine==4&&table[0]==128&&table[1]==128&&
           dividerGap>.48f&&outerGap>.62f&&edge[0]>=60&&edge[1]>=60&&turn==26&&
           arrows[0]>arrows[1]&&arrows[1]>=10&&lids[0]==4&&lids[1]==4&&warning==32&&inspectNorthMouth(w);
}
inline bool inspectRankMedian(const World& w,const TaxiRank& rank){
    int runs=0,shoes=0,foliage=0,samples=0,errors=0;
    constexpr float median=-9.69f;
    float margin=99;
    for(auto& block:w.barriers){
        float t=rank.along((block.a+block.b)*.5f);
        if(t<-10.92f||t>36.71f||fabsf(rank.inset(block.a)-median)>.01f||
           fabsf(rank.inset(block.b)-median)>.01f||fabsf(block.r-.367f)>.002f)continue;
        ++runs;
        for(int j=0;j<=24;++j){
            V q=block.a+(block.b-block.a)*(j/24.f);
            if(w.clear(q,.02f))++errors;
            for(float side:{-1.f,1.f}){
                V n=rank.line.u.left()*side;
                if(w.clear(q+n*.65f,.29f)||!w.clear(q+n*.67f,.29f))++errors;
            }
        }
    }
    // Scenery continues past the 500 m limit. Sample the reachable
    // strip, then walk up to the circular boundary and back on each side.
    for(float side:{-1.f,1.f}){
        V n=rank.line.u.left()*side;
        for(int i=0;i<500;++i){
            V q=rank.at(-10.90f+i*.08f,median),p=q+n*.87f;
            if(!w.validSpawn(p))++errors;
            for(int k=0;k<12;++k)p=w.step(p,-n*.04f);
            if(!w.validSpawn(p)||fabsf(dot(p-q,n)-.657f)>.003f)++errors;
            ++samples;
        }
        V p=rank.at(29,median)+n*.68f;
        for(int i=0;i<240;++i){
            p=w.step(p,rank.line.u*(i<120?.05f:-.05f));
            if(!w.validSpawn(p)||dot(p-rank.at(29,median),n)<.656f)++errors;
            if(i==119&&p.len()<radius-.01f)++errors;
        }
        if(rank.along(p)>27.5f)++errors;
    }
    for(auto& [key,b]:w.batches)if(b.detail>=1&&(b.center-rank.at(13,median)).len()<83)
        for(auto& v:b.vert){
            V p=v.p.flat();
            float x=fabsf(rank.inset(p)-median),t=rank.along(p);
            if(t< -11.1f||t>36.9f||x>.52f)continue;
            if(v.color==Paint(0x68625c,Steel).code())++shoes;
            if((v.color>>24)==Sprig){++foliage;margin=min(margin,.462f-x);}
        }
    std::cout<<"Rank divider spans "<<runs<<" feet "<<shoes<<" foliage "<<foliage
             <<" stripe "<<margin<<" contacts "<<samples<<" errors "<<errors<<"\n";
    return inspectMedianRail(w,{rank.at(0,median),rank.line.u},-10.91f,36.7f,20)&&
           inspectMedianStripe(w,{rank.at(0,median),rank.line.u},-10.91f,36.7f,50)&&
           inspectMedianBed(w,{rank.at(0,median),rank.line.u},-10.91f+47.61f/10,35.65f,true)&&
           runs==20&&samples==1000&&!errors&&shoes==40*24&&foliage>5000&&margin>.08f;
}

inline bool inspect(const World& w){
    if(!w.localBuildings)return true;
    Lane lane(w);
    int failed=0,steps=0,through=0,parked=0;
    auto fail=[&](const char* issue,V p){
        if(failed<7)std::cout<<"North shops "<<issue<<" "<<lane.along(p)<<" offset "<<lane.across(p)<<"\n";
        ++failed;
    };
    auto walk=[&](V p,V q){
        if(!w.validSpawn(q)||(w.step(p,q-p)-q).len()>.003f)fail("walk",q);
        ++steps;
    };
    TaxiRank rank(lane);
    if(!inspectRankMedian(w,rank))++failed;
    if(!inspectRankContinuation(w,rank))++failed;
    if(!inspectRankMarkings(w,rank))++failed;
    if(!inspectRankKerb(w,rank))++failed;
    if(!inspectCabLamps(w,rank))++failed;
    if(!inspectCabWheels(w,rank))++failed;
    if(!inspectCabTreads(w,rank))++failed;
    if(!inspectCabGlass(w,rank))++failed;
    if(!inspectCabPanels(w,rank))++failed;
    if(!inspectCompactCabFront(w,rank))++failed;
    if(!inspectCabRoof(w,rank))++failed;
    if(!inspectRankExit(w,rank))++failed;
    if(!inspectRankCycle(w,rank))++failed;
    if(!inspectRankBasketCycle(w,rank))++failed;
    if(!inspectLampBed(w,rank))++failed;
    if(!inspectRailPaving(w,rank))++failed;
    if(!inspectRankGuide(w,rank))++failed;
    if(!inspectBankApron(w,rank))++failed;
    if(!inspectWestApron(w,rank))++failed;
    if(!inspectCivicGate(w,rank))++failed;
    if(!inspectCrossingWalk(w,rank))++failed;
    if(!inspectCivicCycles(w,rank))++failed;
    if(!inspectBusVerge(w,rank))++failed;
    if(!inspectRankLanding(w,rank))++failed;
    if(!inspectPlazaThroat(w,rank))++failed;
    int rankWalk=0,taxis=0,grilles=0,badges=0,cards=0;
    float rankGrade=0,crossSlope=0,spare=99,lowestLight=100;
    for(float d:{1.86f,2.50f,3.16f})for(float sign:{-1.f,1.f}){
        for(int j=0;j<700;++j){
            float t=17.5f+sign*(j-350)*.05f;
            V a=rank.at(t,d),b=rank.at(t+sign*.05f,d);
            auto mask=w.pixel(b);
            if(mask.asphalt>127||mask.path<128||!w.validSpawn(b)||!w.clear(b,.42f)||
               (w.step(a,b-a)-b).len()>.003f)fail("rank walk",b);
            rankGrade=max(rankGrade,fabsf(w.ground(a)-w.ground(b))/.05f);
            float fall=w.ground(rank.at(t,d+.5f))-w.ground(rank.at(t,d-.5f));
            crossSlope=max(crossSlope,fabsf(fall));
            ++rankWalk;
        }
    }
    for(float d:{-7.53f,-4.45f})
        spare=min(spare,sweptGap(w,rank.at(-6,d),rank.at(34,d),rank.line.u));
    for(auto& [key,b]:w.batches){
        if(b.parked&&rank.along(b.center)>0&&rank.along(b.center)<rank.end&&
           fabsf(rank.inset(b.center)+1.46f)<.15f){
            ++taxis;
            int plate=0,light=0;
            int first=0,green=0,amber=0,white=0,badge=0,card=0;
            for(const auto& vertex:b.vert){
                if(vertex.color==Paint(0xf7b82e,CarPaint).code()){
                    ++plate;
                    if(rank.along(b.center)<rank.spacing&&rank.along(vertex.p.flat())<rank.along(b.center)){
                        float high=vertex.p.y-w.ground(vertex.p.flat());
                        if(high<.54f||high>.75f)fail("taxi bumper plate",vertex.p.flat());
                    }
                }
                if(vertex.color==Paint(0xeff4f0,CarPaint).code()){
                    lowestLight=min(lowestLight,vertex.p.y-w.ground(vertex.p.flat()));
                    ++light;
                }
                if((vertex.color>>24)==53)++first;
                if(vertex.color==Paint(0x368779,CarPaint).code())++green;
                if(vertex.color==Paint(0xf0b333,CarPaint).code())++amber;
                if(vertex.color==Paint(0xe0e7ed,CarPaint).code())++white;
                bool taxiID=vertex.color==Paint(0x977b55,CarPaint).code();
                bool panel=vertex.color==Paint(0xf5f6f8,CarPaint).code();
                if(!panel&&!taxiID)continue;
                if(taxiID)++badge;
                if(panel)++card;
                V point=vertex.p.flat()-b.center;
                float side=dot(point,rank.line.u.left());
                float h=vertex.p.y-w.ground(vertex.p.flat());
                if(fabsf(side)<.75f||fabsf(side)>.996f||h<.36f||h>1.08f||
                   (panel&&(side<0||dot(point,rank.line.u)>-.1f)))
                    fail("taxi decal off door",vertex.p.flat());
            }
            int slot=int(rank.along(b.center)/rank.spacing);
            // Eight bevel quads and two six-triangle caps per sign.
            if((first>0)!=(slot==0)||white!=(slot==0?68:0)||green!=(slot==4?68:0)||
               amber!=(slot==4||slot==0?0:68)||badge!=48||card!=(slot==4?144:0))
                fail("taxi livery",b.center);
            cards+=card;
            badges+=badge;
            if(plate!=48||light!=(slot==4?16:8)||w.validSpawn(b.center))fail("taxi hardware",b.center);
            for(float side:{-1.f,1.f}){
                V q=b.center+rank.line.u.left()*(side*.92f);
                if(w.clear(q,.19f))fail("taxi side",q);
            }
        }
        if(b.detail==1&&(b.center-rank.at(10)).len()<82)for(auto& v:b.vert){
            if(v.color!=Paint(0x60605c,Steel).code())continue;
            float t=rank.along(v.p.flat());
            if(fabsf(rank.inset(v.p.flat())+.25f)<.17f&&
               (fabsf(t+.81f)<.43f||fabsf(t-20.89f)<.43f))++grilles;
        }
    }
    std::cout<<"Taxi rank steps "<<rankWalk<<" grade "<<rankGrade<<" cross "<<crossSlope
             <<" cars "<<taxis<<" badges "<<badges<<" card "<<cards<<" light "<<lowestLight<<" slots "<<grilles<<" spare "<<spare<<"\n";
    if(rankWalk!=4200||rankGrade>.055f||crossSlope>.032f||taxis!=6||
       lowestLight<1.33f||grilles!=104||spare<.39f)fail("taxi rank",rank.at(0));
    for(float side:{-1.f,1.f}){
        const auto& line=w.find(side>0?1585:1592);
        for(float s=14;s<=154;s+=.08f){
            V p=lane.kerb(s,side);
            if(w.lineDistance(p,line)>.036f)fail("edge",p);
            if(w.pixel(lane.kerb(s,side,-.38f)).asphalt<128||
               w.pixel(lane.kerb(s,side,.38f)).asphalt>=128)fail("asphalt",p);
        }
        for(float direction:{1.f,-1.f})for(float inset:{1.5f,2.12f,2.58f}){
            float s=direction>0?14.f:154.f;
            V p=lane.kerb(s,side,inset);
            for(int j=1;j<=1750;j++){
                V q=lane.kerb(s+.08f*j*direction,side,inset);
                if(w.pixel(q).path<128||w.pixel(q).asphalt>127)fail("pavement",q);
                walk(p,q);p=q;
            }
        }
    }
    for(auto c:crossings)for(float direction:{1.f,-1.f}){
        for(float offset:{-.74f,0.f,.74f}){
            float s=c.station+offset;
            V p=lane.kerb(s,-direction,2.43f),end=lane.kerb(s,direction,2.43f);
            if(lip(lane,lane.kerb(s,direction))>.009f)fail("kerb drop",p);
            for(int j=1;j<=160;j++){
                V q=p+(end-p)*(1.f/(161-j));
                walk(p,q);p=q;
            }
        }
    }
    // Check the entire return, including the part west of the fitted
    // lane. A stale rectangular road mask used to leave pavement here.
    int arcSteps=0,posts=0,meters=0,lids=0,guide=0;
    float arcGrade=0,margin=99,fit=0;
    const auto& edge=w.find(1585);
    for(int j=0;j<=240;++j){
        float angle=1.57079633f*j/240;
        V q=lane.turn(angle);
        fit=max(fit,w.lineDistance(q,edge));
        if(w.pixel(lane.turn(angle,-.38f)).asphalt<128||
           w.pixel(lane.turn(angle,.38f)).asphalt>127)fail("curved mask",q);
    }
    for(float inset:{1.63f,2.1f,2.54f})for(int dir:{-1,1}){
        auto p=[&](int j){return lane.turn((dir>0?j:240-j)*1.57079633f/240,inset);};
        for(int j=1;j<=240;++j){
            V a=p(j-1),b=p(j);
            if(w.pixel(b).asphalt>127||w.pixel(b).path<128||!w.validSpawn(b)||
               (w.step(a,b-a)-b).len()>.003f)fail("round walk",b);
            arcGrade=max(arcGrade,fabsf(w.ground(a)-w.ground(b))/(b-a).len());
            ++arcSteps;
        }
    }
    V pay=lane.kerb(19.16f,1,.65f);
    for(auto& block:w.barriers){
        if(((block.a+block.b)*.5f-pay).len()<.004f&&fabsf(block.r-.16f)<.001f)++meters;
        float s=lane.along(block.a);
        if(fabsf(s-crossings[0].station)>3||fabsf(block.r-.08f)>.001f||
           (block.a-lane.kerb(s,1,1.f)).len()>.16f)continue;
        ++posts;
        for(float offset:{-.74f,.74f}){
            float z=crossings[0].station+offset;
            V foot=nearest(block.a,lane.kerb(z,1,2.43f),lane.kerb(z,-1,2.43f));
            margin=min(margin,(foot-block.a).len()-block.r-.29f);
        }
    }
    for(auto& [id,b]:w.batches)if(b.detail==1&&(b.center-pay).len()<70)
        for(const auto& v:b.vert){
            V p=v.p.flat();
            if((p-pay).len()>14)continue;
            if(v.color==Paint(0x655249,Cover).code()&&v.uv.x==-1&&v.uv.z==-1)++lids;
            if(v.color==Paint(0xe4b43c,Guide).code()){
                if(!w.clear(p,.29f)||w.pixel(p).asphalt>127||w.pixel(p).path<128)
                    fail("north guide",p);
                ++guide;
            }
        }
    std::cout<<"North return "<<arcSteps<<" grade "<<arcGrade<<" fit "<<fit<<" posts "<<posts
             <<" margin "<<margin<<" meters "<<meters<<" covers "<<lids<<" guide "<<guide<<"\n";
    if(arcSteps!=1440||arcGrade>.09f||fit>.008f||posts!=4||margin<.16f||meters!=1||
       lids!=2||guide<240)fail("north turn detail",pay);
    auto& plaza=w.find(1191).pts;
    for(float side:{-1.f,1.f}){
        V v=(plaza[side>0?1:3]-plaza[2]).unit();
        for(float x:{-2.f,0.f,2.f}){
            V p=lane.kerb(crossings[1].station+x,side,2.f);
            for(int i=0;i<360;i++){
                V q=p+v*.08f;
                if(w.pixel(q).path<128||w.pixel(q).asphalt>127)fail("plaza surface",q);
                walk(p,q);p=q;
            }
        }
    }
    for(auto& [id,b]:w.batches)if(b.parked){
        float s=lane.along(b.center);
        if(s<13||s>154||fabsf(lane.across(b.center)-lane.section(s).centre)>4)continue;
        ++parked;
        for(auto c:crossings)if(fabsf(s-c.station)<c.half+3.2f)fail("parked across zebra",b.center);
    }
    if(parked<10)fail("missing bays",lane.center(65));
    // Follow the single running lane with a 4.9 x 2.06 m test body.
    for(float s=15;s<=153;s+=.08f){
        auto r=lane.frame(s);
        for(float x:{-2.45f,0.f,2.45f}){
            V p=r.at(x);
            if(!w.clear(p,1.03f))fail("running lane",p);
            for(float y:{-1.03f,1.03f})
                if(w.pixel(r.at(x,y)).asphalt<128)fail("off road",p);
            ++through;
        }
    }
    int lips=0,points=0,arms=0,grades=0,lanes=0;
    float longest=0,crossfall=0,roadGrade=0;
    auto slope=[&](V a,V b){return fabsf(w.ground(a)-w.ground(b))/(a-b).len();};
    float corridor=0.f;
    for(float offset:{-6.f,0.f,6.f}){
        V normal=lane.base.u.left()*offset;
        V prev=lane.center(13)+normal;
        for(int i=1;i<=1410;i++){
            V p=lane.center(13+.1f*i)+normal;
            float grade=slope(prev,p);
            if(!(grade<.065f))fail("end crossing grade",p);
            corridor=max(corridor,grade);
            prev=p;
        }
    }
    std::cout<<"North corridor samples 4230 grade "<<corridor*100<<"%\n";
    for(auto& c:lane.cuts){
        if(c.id==116&&!inspectPlazaGuide(w,lane,c))++failed;
        if(c.id==116&&!inspectPlazaIsland(w,lane,c))++failed;
        if(c.id==108&&!inspectLeaders(w,lane,c))++failed;
        if(c.id==103&&!inspectCityApron(w,lane,c))++failed;
        if(c.id==92){
            V centre=lane.kerb(c.s,c.side,c.depth-.82f);
            int foot=0,bands=0;
            for(auto& b:w.barriers)
                if((b.a-centre).len()<.002f&&(b.b-centre).len()<.002f&&fabsf(b.r-.12f)<.001f)++foot;
            for(auto& [key,b]:w.batches)if(b.detail==1)for(auto& v:b.vert){
                if(v.color!=Paint(0xdecac2,Steel).code()||(v.p.flat()-centre).len()>.09f)continue;
                float y=v.p.y-w.ground(centre)-.038f;
                if(fabsf(y-.448f)<.002f)bands|=1;
                if(fabsf(y-.581f)<.002f)bands|=2;
            }
            if(foot!=1||bands!=3||w.clear(centre,.18f))fail("Suseong separator",centre);
            std::cout<<"Suseong separator "<<foot<<" bands "<<bands<<"\n";
        }
        if(c.id==103&&!inspectDeliveryStop(w,lane,c))++failed;
        if(c.id==85&&!inspectSouthParking(w,lane,c))++failed;
        if(c.id==85&&!inspectLohasPaving(w,lane,c))++failed;
        if(c.id==78||c.id==80){
            const bool low=c.id==78;
            int grooves=0,rails=0,polished=0;
            int bolts=0,stones=0,marks=0;
            float inlet=low?c.basinStart():-1.31f;
            auto at=[&](float x,float d){return lane.kerb(c.s+x,c.side,d);};
            V mouth=at(0,c.depth);
            int dots=0,ribs=0,foot=0,lids=0;
            const auto& wall=w.find(c.id).pts;
            V footpoint=mouth;
            if(!low){
                V delta=wall[5]-wall[4],u=delta.unit();
                footpoint=wall[4]+u*((delta.len()*.15f+2.69f+8.95f)*.5f-1.815f)-u.left()*.550f;
            }
            for(const auto& [key,b]:w.batches){
                if((b.center-mouth).len()>50.f)continue;
                for(const auto& v:b.vert){
                    if(!low&&(v.p.flat()-footpoint).len()<4.8f){
                        V p=v.p.flat();
                        float x=c.s-lane.along(p)-c.half;
                        if(v.color==Paint(0x867b68,Granite).code()){
                            if(fabsf(v.p.y-w.ground(footpoint)-.032f)>.0002f||x<-.084f)
                                fail("diner casting seat",p);
                            ++foot;
                        }
                        if(v.color==Paint(0x554c45,Cover).code())++lids;
                        bool warning=v.color==Paint(0xd3ac55,Tactile).code()||v.color==Paint(0xc49b50,Tactile).code();
                        bool rib=v.color==Paint(0xd4ac59,Guide).code()||v.color==Paint(0xc69c51,Guide).code();
                        if(warning||rib){
                            if(x<.09f||fabsf(v.p.y-w.ground(p)-.039f)>.001f)
                                fail("diner walk over drive",p);
                            (warning?dots:ribs)++;
                        }
                    }
                    bool bolt=v.color==Paint(0x8c7964,Metal).code();
                    bool stone=v.color==Paint(0x918a82,Granite).code()||v.color==Paint(0xb8ada0,Granite).code();
                    if(bolt||stone||(v.color>>24)==RoadPaint){
                        V p=v.p.flat();
                        float x=lane.along(p)-c.s,d=dot(p-at(x,0),lane.base.u.left())*c.side;
                        if(fabsf(x)<c.half+.74f&&d<0&&d>-.72f){
                            float h=v.p.y-w.ground(p);
                            if(bolt){
                                if(x<inlet-.001f||x>inlet+.521f||d<-.42f||d>-.09f||
                                   fabsf(h-.043f)>.001f)fail("inlet frame",p);
                                ++bolts;
                            }else if(stone){
                                if(b.detail!=2||h>.028f||h<.024f||d>-.106f||d<-.30f)
                                    fail("broken edge",p);
                                ++stones;
                            }else if(fabsf(x)<c.half+.6f){
                                if(d>-.439f)fail("paint over gutter",p);
                                ++marks;
                            }
                        }
                    }
                    bool rub=v.color==Paint(0x757675,Plain).code()||v.color==Paint(0x81817f,Plain).code();
                    bool ring=rub||v.color==Paint(0x5e6061,Plain).code()||v.color==Paint(0x767876,Plain).code();
                    bool rail=v.color==Paint(0x737779,Metal).code()||v.color==Paint(0x444548,Metal).code();
                    if(!(ring||rail))continue;
                    V p=v.p.flat();
                    float x=lane.along(p)-c.s;
                    if(fabsf(x)>c.half||(p-mouth).len()>3.f)continue;
                    float offset=dot(p-at(x,c.depth),lane.base.u.left());
                    float height=v.p.y-w.ground(p);
                    if(ring){
                        if(b.detail!=2||fabsf(height-.036f)>.001f||
                           offset<(low?.60f:.04f)||offset>(low?1.29f:.85f))fail("sill impression",p);
                        ++grooves;
                        if(rub)++polished;
                    }else{
                        if(!low||b.detail!=1||fabsf(offset-.46f)>.119f||
                           fabsf(height-.044f)>.001f)fail("trench slat",p);
                        ++rails;
                    }
                }
            }
            if(grooves!=(low?57:92)*40||rails!=(low?60:0)||!polished||polished>=grooves)
                fail("garage sill",mouth);
            if(bolts!=16||stones<(low?160:28)||!marks)fail("drain and edge",mouth);
            if(!low&&(dots!=24||ribs!=48||foot!=4||lids!=8))
                fail("diner walk and covers",footpoint);
            float jump=0;
            auto contact=[&](V p){return w.ground(p)+w.crowd->loose.support(w,p);};
            for(int i=0;i<9;++i){
                float x=i?c.half*(i-4.5f)/4.f:inlet+.22f;
                for(int k=0;k<32;++k){
                    float d=-.88f+k*.04f;
                    V p=at(x,d),q=at(x,d+.04f);
                    walk(p,q);walk(q,p);
                    jump=max(jump,fabsf(contact(p)-contact(q)));
                }
            }
            if(jump>.052f)fail("gutter step",mouth);
            std::cout<<"Gutter "<<c.id<<" bolts "<<bolts<<" chips "<<stones/4
                     <<" paint "<<marks<<" peak "<<jump<<" steps 576\n";
            // The mobility branch also runs against the older shop
            // fronts. Only the full-width glazing adds a second wall
            // here. Allow its measured projection and extra thickness.
            float standOff=0;
            for(const auto& wall:w.barriers){
                if(fabsf(wall.r-.093f)>.001f||(wall.b-wall.a).len()<c.half*2)continue;
                V nearWall=nearest(mouth,wall.a,wall.b);
                if((nearWall-mouth).len()>.16f)continue;
                for(float x:{-.82f,.82f}){
                    V p=at(x,c.depth);
                    standOff=max(standOff,(nearest(p,wall.a,wall.b)-p).len()+wall.r-.065f);
                }
                if(standOff>.19f)fail("shop front over sill",mouth);
            }
            for(float x:{-.82f,0.f,.82f})for(int i=0;i<42;i++){
                float d=c.depth-1.56f-standOff+i*.028f;
                V a=at(x,d),b=at(x,d+.028f);
                walk(a,b);walk(b,a);
            }
            std::cout<<"North sill "<<c.id<<" rings "<<grooves/40<<" rubbed "<<polished/40
                     <<" bars "<<rails/4<<" facade offset "<<standOff<<" steps 252\n";
        }
        if(c.id==116||c.id==108){
            if(!inspectPlazaControls(w,lane,c))++failed;
            auto at=[&](float x,float d){return lane.kerb(c.s+x,c.side,d);};
            float inlet=-c.half+(c.id==108?.64f:-.61f);
            int slots=0,obsolete=0;
            float paintGap=100;
            V centre=at(inlet+.231f,-.31f);
            for(const auto& [key,b]:w.batches){
                if(b.detail!=1)continue;
                for(size_t j=1;j<b.vert.size();++j){
                    const auto& v=b.vert[j-1];
                    // Only the first edge of each painted quad. Consecutive
                    // quads in the batch are separated by unpainted gaps.
                    if(v.color==Paint(district::amber,RoadPaint).code()&&b.vert[j].color==v.color&&
                       v.uv.x==0&&v.uv.z==0&&b.vert[j].uv.x>0){
                        V p=v.p.flat(),q=b.vert[j].p.flat();
                        paintGap=min(paintGap,(nearest(centre,p,q)-centre).len()-.265f);
                    }
                    if(v.color!=Paint(0x252629,Metal).code())continue;
                    V p=v.p.flat(),q=b.vert[j].p.flat();
                    if(fabsf((p-q).len()-.037f)>.002f||fabsf(lane.along(p)-c.s)>4)continue;
                    auto slot=[&](float x){
                        return (p-at(x,-.257f)).len()<.003f&&(q-at(x+.037f,-.257f)).len()<.003f;
                    };
                    for(int i=0;i<7;++i){
                        if(slot(inlet+i*.071f)&&fabsf(v.p.y-w.ground(p)-.039f)<.002f)slots|=1<<i;
                        if(c.id==108&&slot(-c.half-.61f+i*.071f))++obsolete;
                    }
                }
            }
            std::cout<<"North inlet "<<c.id<<" slot mask "<<slots<<" old "<<obsolete<<" paint gap "<<paintGap<<"\n";
            if(!(paintGap>.06f&&paintGap<.37f))fail("inlet road marking",centre);
            if(slots!=127||obsolete||fabsf(c.basinStart()-inlet)>.001f)
                fail("inlet alignment",at(inlet,-.257f));
        }
        if(c.id==93){
            if(!inspectTowerWalk(w,lane,c))++failed;
            auto at=[&](float x,float d){return lane.kerb(c.s+x,c.side,d);};
            const auto& wall=w.find(93).pts;
            V u=(wall[1]-wall[0]).unit(),mouth=at(0,c.depth);
            float h=w.ground(mouth);
            int lights=0,trench=0,old=0;
            for(const auto& [key,b]:w.batches){
                if(b.detail!=1)continue;
                for(size_t j=1;j<b.vert.size();j++){
                    const auto& v=b.vert[j-1];
                    V p=v.p.flat(),q=b.vert[j].p.flat();
                    if(v.color==Paint(0xff3948,Bulb).code()&&v.uv.x==0&&v.uv.z==0&&
                       fabsf(v.p.y-h-.921f)<.004f&&fabsf((q-p).len()-.91f)<.005f){
                        V mid=(p+q)*.5f-mouth;
                        if(fabsf(dot(mid,u.left())-1.73f)<.015f)
                            lights|=dot(mid,u)<0?1:2;
                    }
                    if(v.color!=Paint(0x252629,Metal).code())continue;
                    auto grate=[&](float d){
                        return (p-at(-c.half+.25f,d-.119f)).len()<.005f&&
                               (q-at(c.half-.25f,d-.119f)).len()<.005f;
                    };
                    if(grate(c.depth-.55f))++trench;
                    if(grate(2.99f))++old;
                }
            }
            if(lights!=3||trench!=1||old||w.clear(mouth,.22f))fail("tower threshold",mouth);
            V start=at(-5.08f,2.08f),end=mouth+u*5.05f-u.left()*1.16f;
            for(int i=0;i<80;++i){
                V p=start+(end-start)*(i/80.f),q=start+(end-start)*((i+1)/80.f);
                walk(p,q);
                walk(q,p);
                if(slope(p,q)>.055f)fail("glass door grade",q);
            }
            std::cout<<"North tower lights "<<lights<<" trench "<<trench<<" old "<<old<<" glass walk 160\n";
        }
        if(c.id!=103){
            for(int track=-1;track<=1;++track){
                // Only Suseong has two marked lanes.
                if(c.id==92 ? track==0 : track!=0)continue;
                float offset=track*1.64f;
                auto at=[&](float d){return lane.kerb(c.s+offset,c.side,d);};
                // B retains a closed wall at the edge of the survey.
                // Stop the front bumper half a metre ahead of that line.
                float gap=sweptGap(w,at(-2.45f),at(c.depth-.50f-2.45f),lane.base.u.left());
                float side=(track?min(fabsf(offset),c.half-fabsf(offset)):c.half)-1.03f;
                std::cout<<"North sweep "<<c.id<<" lane "<<track<<" barrier "<<gap<<" lane edge "<<side<<"\n";
                if(!(gap>.15f&&side>.5f))fail("vehicle envelope",at(0));
                ++lanes;
            }
        }
        if(c.id==94||c.id==80){
            float h=.008f,peak=0,jump=0;
            for(int j=0;j<=230;++j){
                V p=lane.kerb(c.s+c.half+.01f*j,c.side);
                float next=lip(lane,p);
                jump=max(jump,fabsf(next-h));
                peak=max(peak,next);
                h=next;
            }
            if(jump>.0013f||peak<(c.id==80?.098f:.10f)||h>.009f)fail("island taper",lane.kerb(c.s+c.half,c.side));
            std::cout<<"North island "<<c.id<<" peak "<<peak<<" max step per cm "<<jump<<"\n";
        }
        for(float inset:{1.5f,2.12f,2.58f}){
            V prev=lane.kerb(c.s-4.5f,c.side,inset);
            for(int j=1;j<=150;++j){
                float s=c.s-4.5f+j*.06f;
                V p=lane.kerb(s,c.side,inset),n=lane.base.u.left()*.25f;
                float run=slope(prev,p),crossing=slope(p-n,p+n);
                float road=slope(lane.center(s-.25f),lane.center(s+.25f));
                longest=max(longest,run);
                crossfall=max(crossfall,crossing);
                roadGrade=max(roadGrade,road);
                if(!(run<.055f&&crossing<.03f&&road<.055f))fail("approach grade",p);
                if(w.pixel(p).asphalt>127||w.pixel(p).path<128||!w.validSpawn(p)||
                   (w.step(prev,p-prev)-p).len()>.003f)fail("approach surface",p);
                prev=p;
                ++grades;
            }
        }
        // Sample both sides of the lowered mouth, including the return
        // behind the drain. The opposite kerb has its own set of cuts.
        float stop=c.id==103?c.depth-.23f:c.depth;
        if(stop<2.52f)fail("short throat",lane.kerb(c.s,c.side));
        for(int i=0;i<=40;i++){
            float offset=c.half*(i-20)/20.f;
            V p=lane.kerb(c.s+offset,c.side);
            if(lip(lane,p)>.009f)fail("drive lip",p);
            ++lips;
        }
        int splitSamples=0,separatorHits=0;
        for(float d=-1.68f;d<stop-1.348f;d+=.056f){
            auto center=lane.kerb(c.s,c.side,d);
            if(c.id==92){
                // Two lanes straddle the red separator. Sweep both axes
                // while retaining the centre check for all other barriers.
                for(float x:{-1.64f,1.64f}){
                    V p=lane.kerb(c.s+x,c.side,d);
                    if(!w.clear(p,1.05f))fail("blocked Suseong lane",p);
                    ++splitSamples;
                }
                if(!w.clear(center,1.05f)){
                    V marker=lane.kerb(c.s,c.side,c.depth-.82f);
                    int expected=0;
                    for(auto& b:w.barriers)if((center-nearest(center,b.a,b.b)).len()<1.05f+b.r){
                        if((b.a-marker).len()<.002f&&(b.b-marker).len()<.002f&&
                           fabsf(b.r-.12f)<.001f)++expected;
                        else fail("unexpected centre barrier",center);
                    }
                    if(expected!=1)fail("missing Suseong post",center);
                    ++separatorHits;
                }
            }else if(!w.clear(center,1.05f))fail("blocked approach",center);
            for(float k:{-1.05f,0.f,1.05f}){
                V q=lane.kerb(c.s+k,c.side,d);
                auto mask=w.pixel(q);
                if(mask.asphalt<128&&mask.path<128)fail("gap in drive",q);
                ++points;
            }
        }
        if(c.id==92){
            std::cout<<"Suseong split "<<splitSamples<<" centre post samples "<<separatorHits<<"\n";
            if(splitSamples<310||!separatorHits)fail("split lane coverage",lane.center(c.s));
        }
        if(c.id==103){
            for(float x:{-1.18f,0.f,1.18f}){
                V p=lane.kerb(c.s+x,c.side,stop);
                if(w.clear(p,.22f))fail("raised arm",p);
                ++arms;
            }
        }
    }
    for(auto& [id,b]:w.batches)if(b.parked){
        float s=lane.along(b.center),side=lane.across(b.center)-lane.section(s).centre;
        if(fabsf(side)>4.64f)continue;
        for(auto c:lane.cuts)if(c.contains(s,side>0?1.f:-1.f,2.97f))fail("car in entrance",b.center);
    }
    if(arms!=3||lips!=369||points<1600||grades!=4050||lanes!=9)fail("drive coverage",lane.center(66));
    std::cout<<"North approach samples "<<grades<<" grade "<<longest*100
             <<"% crossfall "<<crossfall*100<<"% road "<<roadGrade*100<<"%\n";
    std::cout<<"North driveways "<<lane.cuts.size()<<" points "<<points<<" kerb "<<lips
             <<" arm "<<arms<<" errors "<<failed<<"\n";
    std::cout<<"North shops steps "<<steps<<" through "<<through<<" parked "<<parked<<" errors "<<failed<<"\n";
    return !failed;
}
}
