#include "estate.hpp"
#include "streets.hpp"
#include "sections.hpp"
#include "frontage.hpp"
#include "market.hpp"
#include "northshops.hpp"
#include "north_mouth.hpp"
#include "north_verge.hpp"
#include "west_apron.hpp"
#include "rank_kerb.hpp"
#include "jiseong.hpp"
#include "station_drive.hpp"
#include "hanbit.hpp"
#include "hanbitlot.hpp"
#include "hanbitarch.hpp"
#include "platinum.hpp"
#include "metagate.hpp"
#include "mallramp.hpp"
#include "mallnorth.hpp"
#include "mirae.hpp"
#include "whitearch.hpp"
#include <optional>

namespace village::mobility {
void curbs(World& w){
    auto drives=frontage::locate(w);
    market::Lane market(w);
    metagate::Entry tower(w);
    mallramp::Mouth mall(w);
    mallnorth::Entry mallA(w);
    mirae::Edge marketLot(w);
    whitearch::Passage white(w);
    northshops::Lane north(w);
    std::optional<northshops::WestApron> westApron;
    if(w.localBuildings)westApron.emplace(northshops::TaxiRank(north));
    std::optional<district::NorthMouth> northMouth;
    if(w.localBuildings)northMouth.emplace(w);
    std::optional<district::Axis> bus;
    if(w.localBuildings){
        const auto& path=w.find(1407).pts;
        if(path.size()>2)bus=district::line(path[1],path[2]);
    }
    jiseong::Street avenue(w);
    std::optional<jiseong::RearDrive> rear;
    if(jiseong::RearDrive::available(w))rear.emplace(w);
    V south=avenue.at(jiseong::crossingCenter,-5);
    hanbit::Street northLot(w);
    hanbitlot::Site surface(w);
    hanbitarch::Entry vault(w);
    std::optional<platinum::Site> pl;
    if(w.localBuildings)pl.emplace(w.find(70));
    vector<Entrance> gates;
    for(int id:entries)gates.push_back(entrance(w,id));
    // Split at slab joints, not every texture repeat. The upper bevel follows
    // the ramp at both ends, including the four lips of the two refuges.
    for(auto& f:w.data)if(f.type=='C')for(size_t i=1;i<f.pts.size();i++){
        V a=f.pts[i-1],b=f.pts[i],u=(b-a).unit(),v=u.left();
        float length=(b-a).len();
        bool central=nearest({},a,b).len()<250;
        bool passage=market.active&&(f.id==1596||f.id==1597)
            &&((nearest(market.walk().r.p,a,b)-market.walk().r.p).len()<6||
               (nearest(market.exit().r.p,a,b)-market.exit().r.p).len()<6);
        bool plaza=w.localBuildings&&(f.id==1585||f.id==1592)
            &&fabsf(north.across(a))<7&&fabsf(north.across(b))<7;
        bool axis=w.localBuildings&&(f.id==1582||f.id==1583||f.id==1585||f.id==1592)
            &&std::any_of(std::begin(northLot.arms),std::end(northLot.arms),[&](const hanbit::Arm& arm){
                return fabsf(arm.across(a))<5&&fabsf(arm.across(b))<5&&
                    max(arm.along(a),arm.along(b))>=arm.start-1&&min(arm.along(a),arm.along(b))<=arm.finish+1;
            });
        bool row=w.localBuildings&&(f.id==1582||f.id==1583)&&
            min(surface.along(a),surface.along(b))<106&&max(surface.along(a),surface.along(b))>1;
        bool arch=w.localBuildings&&f.id==1585&&vault.along(a)>3&&vault.along(b)>3&&
            min(vault.along(a),vault.along(b))<=hanbitarch::railEnd+.01f&&
            max(fabsf(vault.across(a)),fabsf(vault.across(b)))<8;
        bool service=w.localBuildings&&f.id==1592&&
            (a-avenue.edge(avenue.along(a))).len()<.35f&&(b-avenue.edge(avenue.along(b))).len()<.35f;
        bool stationRamp=w.localBuildings&&f.id==1593&&(nearest(south,a,b)-south).len()<4.3f;
        bool back=rear&&f.id==1592&&(rear->pad(a)||rear->pad(b));
        const bool eastCross=westApron&&f.id==1585&&
            (nearest(westApron->at(42,-19.4f),a,b)-westApron->at(42,-19.4f)).len()<5.87f;
        const bool westCross=westApron&&f.id==1533&&
            (nearest(westApron->at(42,0),a,b)-westApron->at(42,0)).len()<6.03f;
        bool westDrop=westApron&&f.id==1533&&
            ((nearest(westApron->at(1,2),a,b)-westApron->at(1,2)).len()<4||
             (nearest(westApron->at(22,2),a,b)-westApron->at(22,2)).len()<4);
        bool island=westApron&&f.id==1533&&westApron->along(a)>9.90f&&westApron->along(a)<14.96f&&
                    westApron->along(b)>9.90f&&westApron->along(b)<14.96f&&
                    westApron->depth(a)>5.32f&&westApron->depth(b)>5.32f&&
                    min(westApron->depth(a),westApron->depth(b))<6.56f;
        bool towers=w.localBuildings&&f.id==1599&&
            min(tower.along(a),tower.along(b))<12&&max(tower.along(a),tower.along(b))>3&&
            max(fabsf(tower.north(a)),fabsf(tower.north(b)))<12;
        bool terrace=w.localBuildings&&f.id==1599&&
            min(mall.into(a),mall.into(b))<20&&max(mall.into(a),mall.into(b))>6&&
            max(fabsf(mall.west(a)),fabsf(mall.west(b)))<10;
        bool northBlock=w.localBuildings&&f.id==1599&&
            min(mallA.along(a),mallA.along(b))<13&&max(mallA.along(a),mallA.along(b))>5&&
            max(fabsf(mallA.across(a)),fabsf(mallA.across(b)))<10;
        bool store=w.localBuildings&&f.id==1597&&marketLot.local(a)&&marketLot.local(b);
        bool canopy=white.half&&f.id==1596&&
            (nearest(white.origin,a,b)-white.origin).len()<6;
        bool portals=eastCross||westCross||westDrop||back||canopy||store||northBlock||terrace||towers||service||stationRamp||arch||row||axis||plaza||passage||std::any_of(drives.begin(),drives.end(),[&](const auto& d){
            if(d.style==frontage::Style::Blue){
                V q=d.at(frontage::blueSide,0);
                if((nearest(q,a,b)-q).len()<5.f)return true;
            }
            if(d.style==frontage::Style::Anycall){
                V q=d.door-d.u*4.48f+d.out*15.68f;
                if((nearest(q,a,b)-q).len()<2.2f)return true;
            }
            V p=d.at(0,0);return (nearest(p,a,b)-p).len()<d.half+2;
        });
        bool drop=northMouth&&(f.id==1534||f.id==1585)&&northMouth->touches(a,b);
        int count=max(1,int(ceilf(length/(drop?.38f:portals?.56f:central?1.16f:2.05f))));
        for(int j=0;j<count;j++){
            V p=a+u*(length*j/count),q=a+u*(length*(j+1)/count);
            V mid=(p+q)*.5f;
            if(row&&f.id==1583&&surface.opening(mid))continue;
            if(arch&&vault.along(mid)>hanbitarch::railEnd-.01f)continue;
            if(parkPavement(mid)||std::any_of(gates.begin(),gates.end(),[&](auto e){return e.contains(mid,1);}))continue;
            bool close=island||portals||(central&&mid.len()<250)||district::lip(mid,w.localBuildings)<.122f||
                       district::lip(p,w.localBuildings)<.122f||district::lip(q,w.localBuildings)<.122f;
            float hp=close?curbHeight(p,w.localBuildings):.122f,hq=close?curbHeight(q,w.localBuildings):.122f;
            hp=min(hp,levels::apron(p));hq=min(hq,levels::apron(q));
            if(drop){hp=min(hp,northMouth->lip(p));hq=min(hq,northMouth->lip(q));}
            if(canopy){hp=min(hp,white.lip(p));hq=min(hq,white.lip(q));}
            if(store){hp=min(hp,marketLot.lip(p));hq=min(hq,marketLot.lip(q));}
            if(northBlock){hp=min(hp,mallA.lip(p));hq=min(hq,mallA.lip(q));}
            if(terrace){hp=min(hp,mallramp::lip(mall,p));hq=min(hq,mallramp::lip(mall,q));}
            if(towers){hp=min(hp,tower.lip(p));hq=min(hq,tower.lip(q));}
            if(service||stationRamp){hp=min(hp,avenue.lip(p));hq=min(hq,avenue.lip(q));}
            if(back){hp=min(hp,rear->lip(p));hq=min(hq,rear->lip(q));}
            if(westDrop){hp=min(hp,westApron->lip(p));hq=min(hq,westApron->lip(q));}
            if(westCross||eastCross){
                auto edge=[&](V x){
                    float t=westApron->along(x);
                    return .016f+.106f*clamp((fabsf(t-42.06f)-4.46f)/1.24f,0.f,1.f);
                };
                hp=min(hp,edge(p));hq=min(hq,edge(q));
            }
            if(plaza){hp=min(hp,northshops::lip(north,p));hq=min(hq,northshops::lip(north,q));}
            if(axis){hp=min(hp,northLot.lip(p,f.id));hq=min(hq,northLot.lip(q,f.id));}
            if(f.id==1582&&pl){
                // There is bare asphalt through both lanes of the north
                // drive. Drop the ends of the returns, omit the flat run.
                if(pl->drop(mid)<.009f)continue;
                hp=min(hp,pl->drop(p));hq=min(hq,pl->drop(q));
            }
            if(arch){
                auto ramp=[&](V point){
                    float d=vault.along(point);
                    return .009f+.113f*clamp((fabsf(d-5.12f)-1.07f)/.84f,0.f,1.f);
                };
                hp=min(hp,ramp(p));hq=min(hq,ramp(q));
            }
            if(row){hp=min(hp,surface.lip(p,f.id));hq=min(hq,surface.lip(q,f.id));}
            if(passage){hp=min(hp,market.lip(p));hq=min(hq,market.lip(q));}
            if(portals)for(auto& d:drives){hp=min(hp,d.lip(p));hq=min(hq,d.lip(q));}
            bool cut=min(hp,hq)<.121f;
            float yp=w.ground(p)+hp,yq=w.ground(q)+hq;
            if(eastCross&&!cut&&westApron->along(mid)>0&&westApron->along(mid)<35.2f&&
               fabsf(westApron->depth(mid)+19.4f)<.01f&&dot(u,westApron->edge.u)<-.999f){
                northshops::rankKerb(w,p,q,yp,yq,j);
                continue;
            }
            Paint stone(0xbcb5a9+((j*7+f.id)%4)*0x030303,Granite);
            bool fire=bus&&f.id==1585&&
                (mid-bus->at(northshops::hydrantStation,-9.70f)).len()<5.02f;
            if(fire)stone=Paint(j%3?0xab4146:0xbd5553,Granite);
            if(service){
                // Both hydrants have red kerbs, including the longer
                // stretch beside the fire station signal cabinet.
                float s=avenue.along(mid);
                if((s>78.12f&&s<80.24f)||(s>21.65f&&s<27.43f))
                    stone=Paint(j%3?0xbb453d:0xc95247,Granite);
            }
            w.select(mid,1);
            float bevel=close?.016f:0.f;
            V t=v*(.099f-bevel);
            w.quad({p-t,yp},{q-t,yq},{q+t,yq},{p+t,yp},stone);
            // Join the outer ends of adjoining slabs at the two convex
            // returns. The inner edges already overlap under the soil.
            if(island&&j==0&&i>=2&&westApron->depth(p)<6.56f){
                V before=(p-f.pts[i-2]).unit().left();
                if(dot(before,u)>.01f){
                    P l{p-before*.099f,yp-bevel},r{p-v*.099f,yp-bevel};
                    P s{p-before*(.099f-bevel),yp},e{p-t,yp};
                    w.tri({p,yp},e,s,{0xb2a694,Granite});
                    w.quad(s,e,r,l,stone);
                    w.quad(l,r,r-P{0,.21f,0},l-P{0,.21f,0},stone);
                }
            }
            for(float s:{-1.f,1.f}){
                V side=v*s;
                P left{p+side*.099f,yp-bevel},right{q+side*.099f,yq-bevel};
                w.quad(left,right,right-P{0,.21f,0},left-P{0,.21f,0},stone);
                if(fire&&dot(side,bus->u.left())>.9f){
                    // Broken strokes on the road-facing paint, kept on
                    // the actual slope of the stone. No duplicate kerb.
                    auto chip=[&](float x,float y){
                        return left+(right-left)*x+P{side*.004f,-y};
                    };
                    for(int k=0;k<13;++k){
                        float x=.027f+k*.074f,span=.016f+.009f*((j+7*k)%5);
                        float y=k%4?.006f:.073f;
                        w.quad(chip(x,y),chip(x+span,y),chip(x+span,y+.012f),chip(x,y+.017f),
                               {0xd09b88,Granite});
                    }
                }
                if(close)w.quad({p+t*s,yp},{q+t*s,yq},right,left,stone);
            }
            if(!close)continue;
            w.select(mid,2);
            if(j>0&&!cut){
                P l{p-t,yp+.002f},r{p+t,yp+.002f};
                P gap{u*.011f,0};
                w.quad(l,l+gap,r+gap,r,{0x675f54});
            }
            if(cut||length<2)continue;
            // The footprint mask is authoritative at openings into parking lots.
            int side=int(w.pixel(mid+v*.48f).asphalt)-int(w.pixel(mid-v*.48f).asphalt);
            if(!side)continue;
            V normal=v*(side>0?1.f:-1.f);
            auto edge=[&](V x,float d){
                V m=x+normal*d;
                return P{m,w.ground(m)+.009f};
            };
            w.quad(edge(p,.098f),edge(q,.098f),edge(q,.322f),edge(p,.322f),
                   {j%3==1?0x89837bu:0x837f78u,Granite});
            w.quad(edge(p,.322f),edge(q,.322f),edge(q,.345f),edge(p,.345f),{0x464342});
            w.roadMask(p+normal*.26f,q+normal*.26f,-.095f,2,.76f);
        }
    }
}
}
