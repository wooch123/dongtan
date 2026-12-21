#pragma once
#include "../../src/mobility/jiseong.hpp"
#include "../../src/mobility/station_drive.hpp"
#include "../../src/mobility/bank_cycle.hpp"
#include "../../src/mobility/station_corner.hpp"
#include "../../src/mobility/station_cabs.hpp"
#include <iostream>

namespace village::mobility::jiseong {
// The geometry behind the dispatch wall is visible from the footway.
// Test it independently of the station's trim and collision perimeter.
inline bool inspectCabs(const World& w){
    using namespace stationCabs;
    const auto& wall=w.find(86).pts;
    if(wall.size()!=9)return false;
    V west=wall[7],side=wall[8]-west,u=side.unit(),n=u.left();
    const float span=side.len(),y=w.ground(west);
    constexpr float depth=11.35f;
    Hall hall{west,u,span,y+.089f,(w.ground(wall[8])-y)/span};
    auto sample=std::make_unique<World>();
    sample->terrain=w.terrain;
    install(*sample,west,u,span,depth);
    if(!sample->batches.empty())return false;
    sample->localBuildings=true;
    install(*sample,west,u,span,3.42f);
    if(!sample->batches.empty())return false;
    int errors=0,tris=0,contacts=0,points=0;
    float jamb=99,ceiling=99,minDeck=99,spare=99;
    float head=y;
    for(int i=1;i<=20;++i)head=max(head,w.ground(west+side*(i*.05f)));
    const float guide[]={.28f,.49f,.66f};
    for(int i=0;i<3;++i){
        auto cab=parked[i];
        if(fabsf(cab.station-guide[i])>.0001f)++errors;
        const float x=cab.station*span;
        const float l=span*(i?.405f:.020f),r=span*(i?.748f:.373f);
        sample->batches.clear();
        draw(*sample,hall,cab);
        float wheel[4]={99,99,99,99},lo=99,hi=-99;
        int shell=0;
        for(auto& [key,b]:sample->batches){
            tris+=int(b.idx.size()/3);
            for(auto& t:b.vert){
                const V diff=t.p.flat()-west;
                float a=dot(diff,u),d=dot(diff,n),h=t.p.y-hall.floor(a);
                if(d<3.3f||d>depth-.26f||h<-.005f)++errors;
                jamb=min(jamb,min(a-l,r-a));
                ceiling=min(ceiling,head+3.92f-t.p.y);
                lo=min(lo,a);hi=max(hi,a);
                if(t.color==Paint(cab.body,CarPaint).code())++shell;
                int k=(a>x)+2*(d>cab.nose+cab.length*.5f);
                wheel[k]=min(wheel[k],h);
            }
        }
        if(!shell||hi-lo<cab.width)++errors;
        if(i==1)spare=-hi;
        if(i==2)spare+=lo;
        for(float gap:wheel)if(fabsf(gap)<.005f)++contacts;
        for(float dx:{-1.25f,0.f,1.25f})for(int k=0;k<=92;++k){
            float a=x+dx,d=1.8f+.1f*k;
            minDeck=min(minDeck,hall.floor(a)-w.ground(hall.at(a,d)));
            ++points;
        }
    }
    if(!sample->barriers.empty()||!sample->lights.empty()||tris>3200||tris<500||
       contacts!=12||jamb<.27f||ceiling<.4f||spare<.56f||minDeck<.025f)++errors;
    std::cout<<"Dispatch cabs tires "<<contacts<<" deck "<<minDeck<<" samples "<<points
             <<" jamb "<<jamb<<" head "<<ceiling<<" mirrors "<<spare<<" triangles "<<tris
             <<" errors "<<errors<<"\n";
    return !errors;
}

inline bool inspectBankCycle(const World& w,const RearDrive& road){
    if(!BankCycle::fits(w,road))return false;
    BankCycle bike(w,road);
    auto model=std::make_unique<World>();
    model->terrain=w.terrain;
    bike.draw(*model);
    int errors=0,tris=0,contacts=0,guards=0,markers=0;
    const auto& wall=w.find(93).pts;
    V edge=wall[4]-wall[3];
    // The clear opening starts half a door width before the 34% point
    // of the first of five equal bays on this return.
    float limit=.34f*edge.len()/5-.955f;
    float lane=99,fence=99,warning=99,door=99;
    for(auto& barrier:model->barriers){
        auto found=std::find_if(w.barriers.begin(),w.barriers.end(),[&](const auto& other){
            return (other.a-barrier.a).len()+(other.b-barrier.b).len()<.001f&&
                   fabsf(other.r-barrier.r)<.001f;
        });
        if(found!=w.barriers.end())++guards;
    }
    vector<Barrier> rails;
    for(auto& b:w.barriers)if(road.offset(b.a)>=4.29f&&
        (bike.front-nearest(bike.front,b.a,b.b)).len()<2.f)rails.push_back(b);
    if(rails.empty())return false;
    for(auto& [key,part]:model->batches){
        tris+=int(part.idx.size()/3);
        auto actual=w.batches.find(key);
        if(actual==w.batches.end())return false;
        int index=0;
        for(auto& v:part.vert){
            V p=v.p.flat();
            lane=min(lane,road.offset(p)-road.farEdge);
            warning=min(warning,road.along(p)+3.11f);
            door=min(door,limit-dot(p-wall[3],edge.unit()));
            for(auto& b:rails)fence=min(fence,(p-nearest(p,b.a,b.b)).len()-b.r);
            if(index++%41==0){
                auto& vertices=actual->second.vert;
                if(std::any_of(vertices.begin(),vertices.end(),[&](auto& t){
                    return v.color==t.color&&(v.p-t.p).len()<.001f;
                }))++markers;
                else ++errors;
            }
        }
    }
    for(float x:{0.f,bike.base}){
        P foot=bike.at(x,0,0);
        if(fabsf(foot.y-w.ground(foot.flat()))<.002f&&!w.clear(foot.flat(),.01f))++contacts;
    }
    for(int i=0;i<19;++i){
        float x=(bike.base+2*bike.r)*i/18-bike.r;
        V p=bike.at(x,-.61f,0).flat();
        bool struck=false;
        for(int j=0;j<24;++j){
            V next=p+bike.u.left()*.04f;
            p=w.step(p,next-p);
            if((p-next).len()>.001f&&road.offset(p)<4)struck=true;
            if(!w.validSpawn(p)){++errors;break;}
        }
        // On continued input the player can slide around either wheel.
        if(!struck){std::cout<<"Cycle missed at "<<i<<"\n";++errors;}
    }
    std::cout<<"Bank cycle triangles "<<tris<<" contacts "<<contacts<<" guards "<<guards
             <<" lane "<<lane<<" fence "<<fence<<" warning "<<warning
             <<" door "<<door<<" markers "<<markers<<" errors "<<errors<<"\n";
    return !errors&&contacts==2&&guards==2&&markers>45&&tris<1450&&
           lane>.024f&&fence>.02f&&warning>.20f&&door>.045f;
}

inline bool inspectBankCourier(const World& w,const RearDrive& road){
    // The station approach has five through tracks. Extend the eastern
    // swept envelope through the scooter, beyond the end of the divider.
    auto axis=district::road(w,1418,70.6f);
    V p=road.bank(17.36f,-.568f),u=(road.bank(18.36f,-.568f)-p).unit();
    V path=axis.at(0,-7.42f);
    path=path+axis.u*dot(p-path,axis.u);
    int parked=0,panels=0,errors=0,bumps=0;
    float tyre[2]={10,10},lane=10,curb=10;
    for(auto& [key,b]:w.batches)if(b.parked&&(b.center-p).len()<.05f){
        ++parked;
        for(auto& v:b.vert){
            V q=v.p.flat();
            if(v.color==Paint(0xab2634,Steel).code())++panels;
            if(v.color==Paint(0x222429).code()){
                int axle=dot(q-p,u)>0;
                tyre[axle]=min(tyre[axle],v.p.y-w.ground(q));
            }
            lane=min(lane,-dot(q-path,axis.u.left())-1.31f);
            curb=min(curb,road.bankEdge(road.offset(q))-road.along(q));
        }
    }
    for(int i=-60;i<=60;++i){
        V q=path+axis.u*(.04f*i);
        if(!w.clear(q,1.31f)||w.pixel(q).asphalt<128)++errors;
    }
    // The square rear case must stop the player before the tyre hull.
    for(float side:{-1.f,1.f})for(float x:{-.73f,0.f,.73f}){
        V out=u.left()*side,q=p+u*x+out*.86f;
        if(!w.validSpawn(q))++errors;
        for(int j=0;j<28;++j){
            q=w.step(q,-out*.025f);
            if(!w.validSpawn(q))++errors;
        }
        if(fabsf(dot(q-p,out)-(x<0?.61f:.5816f))<.002f)++bumps;
    }
    std::cout<<"Bank scooter "<<parked<<" panels "<<panels<<" hits "<<bumps
             <<" tyres "<<tyre[0]<<"/"<<tyre[1]<<" lane "<<lane<<" curb "<<curb
             <<" errors "<<errors<<"\n";
    return !errors&&parked==1&&bumps==6&&panels>=48&&lane>.09f&&curb>.10f&&
           fabsf(tyre[0])<.012f&&fabsf(tyre[1])<.012f&&!w.validSpawn(p);
}

inline bool inspect(const World& w){
    if(!w.localBuildings)return true;
    if(!inspectCabs(w))return false;
    Street st(w);
    int errors=0,walk=0,kerb=0,access=0,lanes=0;
    auto fail=[&](const char* why,V p){
        float s=st.along(p);
        if(errors<7)std::cout<<"Jiseong "<<why<<" "<<s<<" left "<<(p-st.at(s)).len()<<"\n";
        ++errors;
    };
    auto& line=w.find(1592);
    if(!RearDrive::available(w))return false;
    RearDrive rear(w);
    if(!inspectBankCycle(w,rear))fail("bank cycle",rear.bank(4,3));
    if(!inspectBankCourier(w,rear))fail("bank scooter",rear.bank(17.36f,-.568f));
    int gateSteps=0,approaches=0,gatePads[2]={},slots=0;
    if((line.pts.back()-line.pts.front()).len()>.01f)fail("open curb",line.pts.front());
    float curbSpace=99;
    float gateGrade=0,camber=0;
    for(float x:{-4.47f,-3.86f,-3.34f})for(int dir:{-1,1}){
        V p=rear.at(x,dir>0?-1.2f:5.2f);
        for(int i=1;i<=128;++i){
            V q=rear.at(x,(dir>0?-1.2f:5.2f)+dir*i*.05f);
            if((w.step(p,q-p)-q).len()>.003f||!w.validSpawn(q))fail("rear walk",q);
            p=q;
            ++gateSteps;
        }
    }
    for(int i=0;i<=250;++i){
        float t=-7.86f+i*.05f;
        V q=rear.at(t,rear.centre);
        for(float d:{-.82f,0.f,.82f}){
            V p=rear.at(t,rear.centre+d);
            if(w.pixel(p).asphalt<128||!w.validSpawn(p)||!w.clear(p,.36f))fail("rear surface",p);
            gateGrade=max(gateGrade,fabsf(w.ground(p+rear.axis.u*.05f)-w.ground(p))/.05f);
        }
        camber=max(camber,fabsf(w.ground(rear.at(t,rear.centre+.82f))-w.ground(rear.at(t,rear.centre-.82f)))/1.64f);
        if(!w.clear(q,1.25f))fail("rear approach",q);
        curbSpace=min(curbSpace,w.lineDistance(q,line)-.10f);
        ++approaches;
    }
    for(int i=0;i<=30;++i){
        V p=rear.at(rear.hinge-.24f,.56f+i*.098f);
        if(w.clear(p,.02f))fail("missing rear boom",p);
    }
    for(auto& [key,b]:w.batches)if(b.detail==1&&(b.center-rear.axis.p).len()<72)
        for(const auto& v:b.vert){
            V p=v.p.flat();
            if(v.color==Paint(0xe2b542,Tactile).code()&&rear.pad(p)){
                if(w.pixel(p).asphalt>127||!w.clear(p,.20f))fail("rear warning",p);
                ++gatePads[rear.offset(p)>rear.centre];
            }
            if(v.color==Paint(0x292829,Metal).code()&&(p-rear.at(-5.75f,-2)).len()<1){
                if(w.pixel(p).asphalt<128||rear.offset(p)>-1.6f)fail("rear drain",p);
                ++slots;
            }
        }
    std::cout<<"Station rear walk "<<gateSteps<<" drive "<<approaches<<" grade "<<gateGrade
             <<" cross "<<camber<<" curb "<<curbSpace<<" warning "<<gatePads[0]<<"/"<<gatePads[1]
             <<" slots "<<slots<<"\n";
    if(gateSteps!=768||approaches!=251||gateGrade>.09f||camber>.055f||curbSpace<1.55f||
       gatePads[0]!=40||gatePads[1]!=40||slots!=40)
        fail("rear gate",rear.axis.p);
    // Check the shop walk against the real kerb, including the start
    // of the bevel at the north end of the tower.
    int bankSteps=0,hatches=0,bankLids=0;
    float bankRise=0,tilt=0,free=99;
    for(float x:{.64f,1.374f,1.94f})for(int dir:{-1,1}){
        float from=dir>0?4.56f:21.72f;
        V prev=rear.bank(from,x);
        for(int j=1;j<=343;++j){
            float d=from+dir*.05f*j;
            V p=rear.bank(d,x);
            if(!w.validSpawn(p)||(w.step(prev,p-prev)-p).len()>.003f||
               w.pixel(p).asphalt>127||w.pixel(p).path<128)fail("bank walk",p);
            // The return is closer than the long side near the turn.
            // Measure to the actual bank-side tangent of the closed ring.
            V foot=nearest(p,line.pts[line.pts.size()-2],line.pts.back());
            if(d>5.45f&&fabsf((p-foot).len()-x)>.02f)fail("bank width",p);
            bankRise=max(bankRise,fabsf(w.ground(prev)-w.ground(p))/(prev-p).len());
            tilt=max(tilt,fabsf(w.ground(rear.bank(d,1.94f))-w.ground(rear.bank(d,.64f)))/1.30f);
            if(x==1.374f&&dir>0&&j%5==0)for(auto& b:w.barriers)
                free=min(free,(nearest(p,b.a,b.b)-p).len()-b.r-.29f);
            prev=p;
            ++bankSteps;
        }
    }
    int guideEnds[53]={};
    for(auto& [key,b]:w.batches)if(b.detail==1&&(b.center-rear.bank(12,1)).len()<68)
        for(const auto& v:b.vert){
            V p=v.p.flat();
            float d=rear.offset(p),x=rear.along(p)-RearDrive::bankEdge(d);
            if(d<4.55f||d>21.73f||x<.1f||x>2.3f)continue;
            if(v.color==Paint(0xe6b641,Guide).code()){
                int i=int(roundf((d-4.56f)/.33f));
                if(i<0||i>52||fabsf(d-4.56f-i*.33f)>.003f||
                   fabsf(fabsf(x-1.374f)-.15f)>.003f||!w.clear(p,.29f))fail("bank guide",p);
                else ++guideEnds[i];
            }
            if(v.color==Paint(0x715950,Cover).code()&&v.uv.x==-1&&v.uv.z==-1)++bankLids;
            if(v.color==Paint(0x726960,Steel).code())++hatches;
        }
    for(int j=0;j<=52;++j)if(guideEnds[j]!=(j==0||j==52?2:4))fail("bank guide gap",rear.bank(4.56f+j*.33f,1.374f));
    std::cout<<"Bank walk "<<bankSteps<<" grade "<<bankRise<<" cross "<<tilt<<" free "<<free
             <<" round "<<bankLids<<" grille "<<hatches<<"\n";
    if(bankSteps!=2058||bankRise>.09f||tilt>.026f||free<.35f||bankLids!=2||hatches!=32)
        fail("bank walk detail",rear.bank(8,1.374f));
    // Approach the branch from both directions, turn into the zebra
    // and test the two outside tracks as well as the guide itself.
    northshops::Lane shopsLane(w);
    BankTurn corner{rear,shopsLane};
    int red=0,blue=0,letters=0,postsFound=0,overhead=0;
    float guideRoom=99;
    for(float d:{22.865f,24.61f,27.49f}){
        V post=rear.bank(d,d<24?.449f:d<25?.432f:.461f);
        for(auto& b:w.barriers)if((b.a-post).len()+(b.b-post).len()<.01f){
            ++postsFound;
            for(int j=0;j<2;++j)
                guideRoom=min(guideRoom,(post-nearest(post,corner.walk(j),corner.walk(j+1))).len()-b.r-.15f);
        }
        for(auto& [key,b]:w.batches)if(b.detail==1&&(b.center-post).len()<65)
            for(auto& t:b.vert)if((t.p.flat()-post).len()<2.32f){
                if(d>24&&d<25&&t.color==Paint(0x283f89,Plain).code()&&t.p.y-w.ground(t.p.flat())>4.62f)++overhead;
                if((t.p.flat()-post).len()>=.51f)continue;
                float h=t.p.y-w.ground(post);
                if(d<24&&t.color==Paint(0x262527,Plain).code()&&h>1.83f&&h<2.01f)++letters;
                if(d>24&&d<25){
                    if(t.color==Paint(0xb32633).code()&&h>2.35f&&h<3.02f)++red;
                    if(t.color==Paint(0x293c94).code()&&h>3.4f&&h<4.24f)++blue;
                }
            }
    }
    std::cout<<"Bank posts "<<postsFound<<" guide "<<guideRoom<<" crossing "<<blue
             <<" circle "<<red<<" one way "<<letters<<"\n";
    if(postsFound!=3||overhead!=4||guideRoom<.45f||blue<7||red<96||letters<150)
        fail("bank signs",corner.walk(0));
    int turnSteps=0,posts=0,rings=0,warning=0;
    float turnGrade=0,turnGap=99;
    auto sweep=[&](V start,V end,float spread,bool landing){
        int n=int(ceilf((end-start).len()/.05f));
        for(float side:{-spread,0.f,spread})for(int dir:{-1,1}){
            V a=start+(end-start).unit().left()*side,b=a+end-start;
            if(dir<0)std::swap(a,b);
            V prev=a;
            for(int j=1;j<=n;++j){
                V p=a+(b-a)*(float(j)/n);
                if(!w.validSpawn(p)||(w.step(prev,p-prev)-p).len()>.003f||
                   w.pixel(p).asphalt>127||w.pixel(p).path<128)fail("bank turn",p);
                float grade=fabsf(w.ground(prev)-w.ground(p))/(prev-p).len();
                turnGrade=max(turnGrade,grade);
                if(landing&&j%2==0)for(const auto& block:w.barriers)
                    turnGap=min(turnGap,(nearest(p,block.a,block.b)-p).len()-block.r-.29f);
                prev=p;
                ++turnSteps;
            }
        }
    };
    for(int i=0;i<5;++i)sweep(corner.walk(i),corner.walk(i+1),.46f,false);
    sweep(corner.walk(3),shopsLane.kerb(BankTurn::mid,-1,.43f),.74f,true);
    for(auto& block:w.barriers){
        if((block.a-block.b).len()>.01f||fabsf(block.r-.08f)>.002f)continue;
        float s=shopsLane.along(block.a);
        if(fabsf(s-BankTurn::mid)<3&&(block.a-shopsLane.kerb(s,-1,1)).len()<.17f)++posts;
    }
    for(auto& [key,b]:w.batches)if(b.detail==1&&(b.center-corner.walk(3)).len()<66)
        for(auto& v:b.vert){
            V p=v.p.flat();
            if((p-corner.walk(3)).len()>7)continue;
            if(v.color==Paint(0x584d49,Cover).code()&&v.uv.x==-1&&v.uv.z==-1)++rings;
            if(v.color==Paint(0xdfad3c,Tactile).code())++warning;
        }
    std::cout<<"Bank turn "<<turnSteps<<" grade "<<turnGrade<<" free "<<turnGap
             <<" posts "<<posts<<" covers "<<rings<<" warning "<<warning<<"\n";
    if(turnSteps<2100||turnGrade>.09f||turnGap<.12f||posts!=4||rings!=4||warning!=4)
        fail("bank turn detail",corner.walk(3));
    // Check actual clearances against the map centreline rather than
    // reconstructing the mitres used to paint the two unequal sides.
    int through=0,divider=0,lids=0,limits[2]={},oldLines=0,shoes=0;
    float spare=99,peakNorth=0,bank=0;
    for(int i=0;i<=640;++i){
        float z=14.94f+.059f*i;
        auto axis=district::road(w,1418,z);
        V mid=axis.at(0,-1.76f);
        if(w.clear(mid,.12f))fail("north median gap",mid);
        ++divider;
        for(float d:{-7.43f,-3.9f,-.38f,3.9f,7.42f}){
            V q=axis.at(0,-d);
            if(!w.clear(q,1.31f)||w.pixel(q).asphalt<128)fail("north lane",q);
            float delta=fabsf(w.ground(q+axis.u*.05f)-w.ground(q));
            peakNorth=max(peakNorth,delta/.05f);
            V half=axis.u.left()*.83f;
            bank=max(bank,fabsf(w.ground(q+half)-w.ground(q-half))/1.66f);
            if(i%10==0)for(auto& b:w.barriers){
                V foot=nearest(q,b.a,b.b);
                spare=min(spare,(q-foot).len()-b.r-1.31f);
            }
            ++through;
        }
    }
    const auto& north=district::stationNorth;
    for(int i=-20;i<=20;++i)for(int j=-5;j<=5;++j){
        V q=north.r.at(north.width*.096f*j,north.half*.05f*i);
        if(!w.clear(q,.45f))fail("north crossing",q);
    }
    auto axis=district::road(w,1418,23.49f);
    for(auto& [key,b]:w.batches)if((b.center-axis.p).len()<76)for(auto& v:b.vert){
        V p=v.p.flat();
        float z=dot(p-axis.p,axis.u)+23.49f,x=-dot(p-axis.p,axis.u.left());
        if(z<12.6f||z>54||fabsf(x)>10)continue;
        if(v.color==Paint(0x745d50,Cover).code()&&v.uv.x==-1&&v.uv.z==-1)++lids;
        if(v.color==Paint(0x625d57,Steel).code()&&fabsf(x-1.76f)<.35f)++shoes;
        if(v.color!=Paint(district::ivory,RoadPaint).code())continue;
        for(int k=0;k<2;++k){
            if(fabsf(z-23.49f)<1.48f&&fabsf(x-(k?7.42f:3.9f))<.97f)++limits[k];
        }
        if(z>16&&z<39&&fabsf(x-3.18f)<.13f&&fabsf(z-23.49f)>1.6f)++oldLines;
    }
    std::cout<<"Banseok lanes "<<through<<" spare "<<spare<<" grade "<<peakNorth
             <<" cross "<<bank<<" median "<<divider<<" shoes "<<shoes<<" covers "<<lids<<" 50s "<<limits[0]
             <<"/"<<limits[1]<<" old "<<oldLines<<"\n";
    if(through!=3205||spare<=0||peakNorth>.09f||bank>.04f||divider!=641||lids!=3||shoes!=19*24||
       limits[0]<92||limits[1]<92||oldLines)fail("north markings",axis.p);
    // Run actual steps all the way across the asymmetric road, including
    // both landings, rather than ending inside the old two-lane footprint.
    int crossingSteps=0;
    float crossingGrade=0;
    auto& arm=district::stationEast;
    if((arm.r.at(0,-arm.half)-st.at(crossingCenter,-5)).len()>.05f||
       (arm.r.at(0,arm.half)-st.edge(crossingCenter)).len()>.05f)
        fail("crossing alignment",arm.r.p);
    for(int i=-20;i<=20;i++){
        V p=arm.r.at(arm.width*.5f*i/20,-arm.half-.75f);
        if(!w.clear(p,.42f))fail("blocked landing",p);
    }
    for(float s:{crossingCenter-1.61f,crossingCenter,crossingCenter+1.61f}){
        V a=st.at(s,-5),b=st.edge(s);
        if(w.lineDistance(a,w.find(1593))>.04f||w.lineDistance(b,line)>.04f||
           st.lip(a)>.009f||st.lip(b)>.009f)fail("crossing kerb",b);
        for(int dir:{-1,1}){
            V p=dir>0?st.at(s,-7.1f):st.edge(s,2.1f);
            V to=dir>0?st.edge(s,2.1f):st.at(s,-7.1f);
            V step=(to-p)*(1.f/220);
            for(int i=1;i<=220;i++){
                V q=w.step(p,step);
                if(!w.validSpawn(q)||(q-p-step).len()>.003f)fail("crossing walk",q);
                float z=dot(q-a,(b-a).unit());
                auto mask=w.pixel(q);
                if(z<-.36f||z>(b-a).len()+.36f){
                    if(mask.path<128||mask.asphalt>127)fail("landing",q);
                }else if(z>.36f&&z<(b-a).len()-.36f&&mask.asphalt<128)fail("crossing gap",q);
                crossingGrade=max(crossingGrade,fabsf(w.ground(q)-w.ground(p))/step.len());
                p=q;
                ++crossingSteps;
            }
            if((p-to).len()>.012f)fail("crossing end",p);
        }
    }
    std::cout<<"Station crossing "<<crossingSteps<<" grade "<<crossingGrade<<"\n";
    if(crossingSteps!=1320||crossingGrade>.07f)fail("crossing slope",st.at(crossingCenter));
    int warnings[3]={},dropped[2]={};
    for(auto& [key,b]:w.batches)if(b.detail==1&&(b.center-st.at(crossingCenter)).len()<60){
        for(auto& v:b.vert){
            V p=v.p.flat();
            if((p-st.at(crossingCenter)).len()>13)continue;
            float s=st.along(p);
            float z=dot(p-st.at(s),(st.at(s,1)-st.at(s)).unit());
            if(v.color==Paint(0xe7b24b,Tactile).code()&&s>10&&s<17&&z>-7){
                if(w.pixel(p).asphalt>127||w.pixel(p).path<128)fail("warning over road",p);
                ++warnings[s<12?2:z>0?1:0];
            }
            if((v.color>>24)!=Granite||fabsf(s-crossingCenter)>2.62f)continue;
            if(fabsf(z-(z<0?-5:st.width(s)))>.11f)continue;
            float h=v.p.y-w.ground(p);
            if(h>.023f)fail("raised crossing lip",p);
            if(h>.002f)++dropped[z>0];
        }
    }
    std::cout<<"Station pads "<<warnings[0]<<" "<<warnings[1]<<" "<<warnings[2]
             <<" kerb tops "<<dropped[0]<<" "<<dropped[1]<<"\n";
    if(warnings[0]!=24||warnings[1]!=24||warnings[2]!=16||min(dropped[0],dropped[1])<24)
        fail("missing landing",st.edge(crossingCenter));
    // Recover the west kerb from the rendered polyline. Follow both
    // sides of the guide, including the change in direction beside 86.
    auto west=[&](float z,float inset){
        V p=st.at(0,z),u=(st.at(1,z)-p).unit();
        for(size_t j=1;j<line.pts.size();++j){
            V a=line.pts[j-1],d=line.pts[j]-a;
            float den=cross(d,u);
            if(fabsf(den)<.01f)continue;
            float t=cross(p-a,u)/den;
            if(t<0||t>1)continue;
            V q=a+d*t;
            if(st.along(q)>9&&st.along(q)<12)return q+u*inset;
        }
        fail("west return",p);
        return p;
    };
    int westSteps=0,inletBars=0,covers=0,guide=0;
    float run=0,fallWest=0,lowGuide=1;
    for(int dir:{1,-1})for(float inset:{1.32f,2.10f,2.6f}){
        float from=dir>0?10.4f:47.9f;
        V p=west(from,inset);
        for(int j=1;j<=500;j++){
            float z=from+.075f*j*dir;
            V q=west(z,inset);
            if(!w.validSpawn(q)||(w.step(p,q-p)-q).len()>.003f||
               w.pixel(q).path<128||w.pixel(q).asphalt>127)fail("west walk",q);
            run=max(run,fabsf(w.ground(q)-w.ground(p))/(q-p).len());
            if(z>=19)fallWest=max(fallWest,fabsf(w.ground(west(z,2.6f))-w.ground(west(z,1.32f)))/1.28f);
            p=q;
            ++westSteps;
        }
    }
    for(auto& [key,b]:w.batches)if(b.detail==1&&(b.center-st.at(12,26)).len()<72){
        for(const auto& v:b.vert){
            V p=v.p.flat();
            float s=st.along(p);
            if(s<9||s>14.9f)continue;
            V n=st.at(s,1)-st.at(s);
            float z=dot(p-st.at(s),n)/dot(n,n);
            if(v.color==Paint(0x282829,Metal).code()&&z>12.6f&&z<13.5f){
                if(w.pixel(p).asphalt<128)fail("grate off gutter",p);
                ++inletBars;
            }
            if(v.color==Paint(0x806253,Cover).code()&&v.uv.x==-1&&v.uv.z==-1&&z>5&&z<35)
                ++covers;
            if(z<10.4f||z>47.9f||v.color!=Paint(0xe6b641,Guide).code())continue;
            if((p-west(z,2.1f)).len()>.16f)fail("guide drift",p);
            lowGuide=min(lowGuide,v.p.y-w.ground(p));
            ++guide;
        }
    }
    std::cout<<"Station west walk "<<westSteps<<" grade "<<run<<" cross "<<fallWest
             <<" grate "<<inletBars<<" covers "<<covers<<" guide "<<guide<<" lift "<<lowGuide<<"\n";
    if(westSteps!=3000||run>.093f||fallWest>.026f||inletBars!=44||covers!=7||guide<300||lowGuide<.024f)
        fail("west paving",st.at(12,15));
    for(int j=0;j<=1700;j++){
        float s=14+.08f*j;
        V p=st.edge(s);
        if(w.lineDistance(p,line)>.04f)fail("boundary",p);
        if(w.pixel(st.edge(s,-.37f)).asphalt<128||w.pixel(st.edge(s,.37f)).asphalt>=128)
            fail("asphalt",p);
    }
    // Mesh copies can disagree with wheel and pedestrian heights even
    // when the collision masks are clear. Sample both sides of the kerb.
    int land=0;
    V mid=st.at(77,8);
    for(auto& [key,b]:w.batches)if(!b.detail&&(b.center-mid).len()<150){
        for(const auto& v:b.vert)if((v.color>>24)==Ground){
            V p=v.p.flat();
            float s=st.along(p);
            if(s<14||s>150||(p-st.at(s,8)).len()>14)continue;
            if(fabsf(v.p.y-w.ground(p))>.001f)fail("terrain seam",p);
            ++land;
        }
    }
    if(land<800)fail("missing terrain",mid);
    // Sample inside the resurfaced triangles as well as at their
    // corners. Vertices alone cannot detect penetration of a terrain seam.
    int patches=0,returns=0,pads=0,grille=0,roadCovers=0,redKerb=0,paintSamples=0;
    float minLift=100,maxLift=-100,minPaint=100;
    for(auto& [key,b]:w.batches){
        if(b.detail!=1||(b.center-st.edge(43)).len()>84)continue;
        for(size_t i=0;i<b.idx.size();i+=3){
            auto& a=b.vert[b.idx[i]];
            bool road=a.color==Paint(0x414149,Granite).code();
            bool paint=(a.color>>24)==RoadPaint;
            if(!road&&!paint)continue;
            auto& q=b.vert[b.idx[i+1]].p;
            auto& r=b.vert[b.idx[i+2]].p;
            if(road)++patches;
            for(P p:{(a.p+q+r)*(1.f/3),(a.p+q)*.5f,(q+r)*.5f,(r+a.p)*.5f}){
                float s=st.along(p.flat());
                float lift=p.y-w.ground(p.flat());
                if(paint){
                    if(s<12||s>73)continue;
                    V edge=st.edge(s),normal=(edge-st.at(s)).unit();
                    float depth=dot(edge-p.flat(),normal);
                    if(depth<.32f||depth>2.94f)continue;
                    minPaint=min(minPaint,lift);
                    ++paintSamples;
                    continue;
                }
                minLift=min(minLift,lift);
                maxLift=max(maxLift,lift);
                float off=(p.flat()-st.edge(s)).len();
                if(s<11.99f||s>73.01f||off<.30f||off>2.94f||w.pixel(p.flat()).asphalt<128)
                    fail("outside sealed lane",p.flat());
            }
        }
        for(auto& v:b.vert){
            V p=v.p.flat();
            if((p-st.edge(43)).len()>33)continue;
            if(v.color==Paint(0x2c2928,Metal).code()&&(p-st.edge(41.88f,-.2f)).len()<.26f)
                ++grille;
            if(v.color==Paint(0xa29e98,Granite).code())++returns;
            if(v.color==Paint(0xe9b643,Tactile).code()){
                for(float s:{27.29f,49.17f})
                    if((p-st.edge(s,2.115f)).len()<.91f)++pads;
            }
            if(v.color==Paint(0xbb453d,Granite).code()||v.color==Paint(0xc95247,Granite).code())
                if((p-st.edge(22.8f)).len()<1.55f)++redKerb;
            if(v.color==Paint(0x806253,Cover).code()){
                float s=st.along(p);
                V c=st.edge(s);
                if(dot(c-p,c-st.at(s))<=0)continue;
                for(float x:{31.8f,46.53f,70.65f})
                    if(fabsf(s-x)<.37f&&v.p.y>w.ground(p)+.033f)++roadCovers;
            }
        }
    }
    std::cout<<"Outer lane "<<patches<<" triangles lift "<<minLift<<".."<<maxLift
             <<" returns "<<returns<<" pads "<<pads<<" grate "<<grille<<" lids "<<roadCovers<<" red "<<redKerb<<"\n";
    if(patches!=1464||minLift<.001f||maxLift>.019f||grille!=28||returns!=64||pads!=8||roadCovers!=12||!redKerb)
        fail("resurfaced strip",st.edge(45,-1.5f));
    std::cout<<"Lane paint "<<paintSamples<<" separation lower bound "<<minPaint-maxLift<<"\n";
    if(paintSamples<48||minPaint<=maxLift)fail("buried paint",st.edge(35,-2.92f));
    // The west lobby strip must remain walkable both ways. The narrow
    // strip east of the doors is paved but not a through pedestrian route.
    float lobbySlope=0;
    int lobbySteps=0;
    for(float s:{25.1f,26.1f,27.1f})for(int dir:{-1,1}){
        auto at=[&](int i){return st.edge(s,2.1f+.066f*(dir>0?i:100-i));};
        V p=at(0);
        for(int i=1;i<=100;i++){
            V q=at(i);
            if(w.pixel(q).path<128||!w.validSpawn(q)||(w.step(p,q-p)-q).len()>.003f)
                fail("lobby walk",q);
            lobbySlope=max(lobbySlope,fabsf(w.ground(p)-w.ground(q))/(q-p).len());
            p=q;
            ++lobbySteps;
        }
    }
    for(float s:{49.f,50.f})for(float d=4;d<17;d+=.25f)
        if(w.pixel(st.edge(s,d)).path<128)fail("east paving",st.edge(s,d));
    std::cout<<"Station lobby "<<lobbySteps<<" grade "<<lobbySlope<<"\n";
    if(lobbySteps!=600||lobbySlope>.08f)fail("lobby grade",st.edge(26,6));
    // Follow both tyres all the way from the gutter to the fire doors.
    // The west pair must not drain back to the sill when the ground
    // changes crossfall. Test the actual triangulation, not the target.
    const auto& fire=entries[0];
    float rise=100,fall=100,peak=0,worstCross=0;
    int guides[5]={},pits=0,drainEnds=0;
    for(int j=0;j<5;j++){
        float s=fireLanes[j];
        auto at=[&](float x,float d){return st.edge(s+x,d);};
        float stop=fire.back-st.width(s);
        for(float side:{-1.f,1.f}){
            V p=at(side,-1.94f);
            float low=w.ground(at(side,fireChannel));
            rise=min(rise,w.ground(at(side,stop))-low);
            fall=min(fall,w.ground(at(side,.17f))-low);
            for(int i=1;i<=240;i++){
                float d=-1.94f+(stop+1.94f)*i/240;
                V q=at(side,d),r=at(-side,d);
                peak=max(peak,fabsf(w.ground(q)-w.ground(p))/(q-p).len());
                worstCross=max(worstCross,fabsf(w.ground(q)-w.ground(r))/(q-r).len());
                p=q;
            }
        }
    }
    for(auto& [key,b]:w.batches)if(b.detail==1&&(b.center-st.edge(fire.center,9)).len()<72){
        for(const auto& v:b.vert){
            if(v.color==Paint(0x26272a,Metal).code()&&(v.p.flat()-st.edge(fire.center-10,3.5f)).len()<.6f)++pits;
            if(v.color==Paint(0x343235,Metal).code()&&(v.p.flat()-st.edge(fire.center,3.55f)).len()<10.5f)++drainEnds;
            if(v.color!=Paint(0xd8b550,RoadPaint).code()&&v.color!=Paint(0xb6a062,RoadPaint).code())continue;
            V p=v.p.flat();
            float s=st.along(p);
            if(s<28||s>48.5f||(p-st.at(s,fire.back-2.35f)).len()>2.4f)continue;
            bool found=false;
            for(int k=0;k<5;k++)if(fabsf(fabsf(s-fireLanes[k])-1.39f)<.07f){
                guides[k]|=s<fireLanes[k]?1:2;
                found=true;
            }
            if(!found||fabsf(v.p.y-w.ground(p)-.026f)>.001f)fail("fire guides",p);
        }
    }
    for(int i=0;i<5;i++)if(guides[i]!=3)fail("missing pair",st.at(fireLanes[i],fire.back-1));
    std::cout<<"Fire channel rise "<<rise<<" fall "<<fall<<" peak "<<peak<<" cross "<<worstCross
             <<" grate "<<pits<<" joints "<<drainEnds<<"\n";
    if(peak>.055f||worstCross>.045f||rise<.035f||fall<.04f||pits!=32||drainEnds!=80)
        fail("fire surface",st.edge(fire.center,fireChannel));
    float walkGrade=0,endGrade=0;
    for(float sign:{1.f,-1.f})for(float z:{1.48f,2.1f,2.74f}){
        float from=sign>0?14.f:150.f;
        V p=st.edge(from,z);
        for(int j=1;j<=1700;j++){
            V q=st.edge(from+.08f*j*sign,z);
            if(w.pixel(q).path<128||w.pixel(q).asphalt>127)fail("tiles",q);
            if(!w.validSpawn(q)||(w.step(p,q-p)-q).len()>.003f)fail("walk",q);
            float slope=fabsf(w.ground(q)-w.ground(p))/(q-p).len();
            float s=from+.08f*j*sign;
            if(s>=30&&s<=134)walkGrade=max(walkGrade,slope);
            else endGrade=max(endGrade,slope);
            p=q;
            ++walk;
        }
    }
    std::cout<<"Jiseong land "<<land<<" walk grade "<<walkGrade<<" approaches "<<endGrade<<"\n";
    if(walkGrade>.055f||endGrade>.12f)fail("walk grade",st.edge(30));
    for(auto c:entries){
        if(c.building==72||c.building==77||c.building==79){
            auto at=[&](float x,float z){return st.edge(c.center+x,z);};
            bool clinic=c.building==79,sam=c.building==72;
            float offset=clinic?1.86f:3.26f,grade=0,crossfall=0,paintGap=100;
            int slots=0,lids=0,old=0,red=0,channels=0;
            int entrance=0,seam=0;
            for(auto& [key,b]:w.batches){
                if(b.detail!=1)continue;
                for(size_t j=1;j<b.vert.size();++j){
                    const auto& v=b.vert[j-1];
                    V p=v.p.flat(),q=b.vert[j].p.flat();
                    if((p-at(0,0)).len()>10.f)continue;
                    if(c.building==77){
                        if(v.color==Paint(0xa3665a,Granite).code()||v.color==Paint(0xac7365,Granite).code()){
                            ++entrance;
                            if(st.along(p)<c.center+c.half+.07f||
                               fabsf(v.p.y-w.ground(p)-.022f)>.001f)fail("lobby paving",p);
                        }
                        if(v.color==Paint(0x48423e,Stone).code())++seam;
                    }
                    if(v.color==Paint(0x282a2b,Metal).code()){
                        for(int k=-4;k<=4;k++){
                            float x=offset+k*.056f;
                            if((p-at(x-.019f,-.405f)).len()<.003f&&(q-at(x+.019f,-.405f)).len()<.003f&&
                               fabsf(v.p.y-w.ground(p)-.032f)<.002f)slots|=1<<(k+4);
                        }
                    }
                    if(v.color==Paint(0x494743,Steel).code()){
                        if((p-at(0,0)).len()<c.half+.1f)++old;
                        if((p-st.at(c.center-c.half+.27f,c.back-.55f)).len()<.003f)++channels;
                    }
                    if(v.color==Paint(0x806253,Cover).code()&&v.uv.x==-1&&v.uv.z==-1){
                        auto lid=[&](int bit,float x,float d,float radius){
                            if((p-at(x-radius,d-radius)).len()<.003f)lids|=bit;
                        };
                        if(clinic){lid(1,c.half+2.15f,3.02f,.262f);lid(2,c.half+4.34f,1.24f,.292f);}
                        else if(sam){lid(1,1.71f,3.13f,.265f);lid(2,2.91f,3.44f,.256f);}
                        else{lid(1,-c.half-1.38f,3.22f,.282f);lid(2,-c.half-1.65f,1.09f,.270f);}
                    }
                    if(v.color==Paint(0xbb453d,Granite).code()||v.color==Paint(0xc95247,Granite).code())++red;
                    if((clinic||sam)&&v.color==Paint(district::amber,RoadPaint).code()&&v.uv.x==0&&v.uv.z==0&&b.vert[j].uv.x>0){
                        V centre=at(offset,-.27f);
                        paintGap=min(paintGap,(nearest(centre,p,q)-centre).len()-.317f);
                    }
                }
            }
            float back=c.back-st.width(c.center);
            for(float x:{-.86f,.86f}){
                V prev=at(x,-.5f);
                for(int k=1;k<=120;k++){
                    V p=at(x,-.5f+k*back/120),q=at(-x,-.5f+k*back/120);
                    grade=max(grade,fabsf(w.ground(p)-w.ground(prev))/(p-prev).len());
                    crossfall=max(crossfall,fabsf(w.ground(p)-w.ground(q))/(p-q).len());
                    prev=p;
                }
            }
            std::cout<<"Jiseong "<<c.building<<" slots "<<slots<<" old "<<old<<" lid mask "<<lids;
            if(clinic||sam)std::cout<<" paint gap "<<paintGap;
            std::cout<<" red "<<red<<" rise "<<grade<<" cross "<<crossfall<<"\n";
            if(lids!=3||old||channels!=1||slots!=(clinic||sam?511:0)||(!clinic&&!sam&&!red)||paintGap<.04f)
                fail("apron details",at(0,0));
            if(c.building==77&&(entrance!=120||seam!=64))fail("entrance tiles",at(0,0));
            if(grade>.06f||crossfall>.04f)fail("apron grade",at(0,0));
        }
        for(int i=-20;i<=20;i++){
            V p=st.edge(c.center+c.half*i/20);
            if(st.lip(p)>.009f)fail("kerb",p);
            ++kerb;
        }
        int count=c.building==86?5:1;
        for(int j=0;j<count;j++){
            float s=c.center;
            if(c.building==86)s=fireLanes[j];
            float half=c.building==86?1.31f:1.056f;
            for(float z=st.width(s)-2;z<c.back-half-.28f;z+=.057f){
                V p=st.at(s,z);
                if(!w.clear(p,half))fail("drive",p);
                for(float x:{-half,0.f,half}){
                    auto mask=w.pixel(st.at(s+x,z));
                    if(z<st.width(s)+4.4f&&mask.path<128&&mask.asphalt<128)fail("drive surface",p);
                    ++access;
                }
            }
        }
    }
    auto lane=[&](float s,float z){
        V p=st.at(s,z);
        if(!w.clear(p,.96f)||w.pixel(p).asphalt<128)fail("traffic",p);
        ++lanes;
    };
    for(float s=14;s<226;s+=.16f){
        if(s>150&&s<172)continue;
        lane(s,-1.5f);lane(s,-3.59f);
        if(s<26){
            for(int j=0;j<3;j++)lane(s,st.width(s)*(j+.5f)/3);
        }else if(s<78){
            lane(s,1.54f);lane(s,4.41f);lane(s,7.19f);
        }else{
            lane(s,s>115&&s<147?2.25f:1.53f);
            lane(s,st.width(s)-1.45f);
        }
    }
    for(float s:{71.f,101.f,117.f,133.f,185.f,212.f}){
        V p=st.at(s);
        if(w.clear(p,.22f))fail("divider",p);
    }
    if(kerb!=205||access<6800||lanes<4700||walk!=10200)fail("coverage",st.at(20));
    std::cout<<"Jiseong walk "<<walk<<" drive "<<access<<" lip "<<kerb
             <<" traffic "<<lanes<<" errors "<<errors<<"\n";
    return !errors;
}
}
