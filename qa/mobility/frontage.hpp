#pragma once
#include "../../src/mobility/frontage.hpp"
#include "../../src/mobility/market.hpp"
#include <iostream>
#include "culture.hpp"
#include "boulevard.hpp"
#include "northshops.hpp"
#include "jiseong.hpp"
#include "nojak.hpp"
#include "metagate.hpp"
#include "mallramp.hpp"
#include "mallnorth.hpp"
#include "mirae.hpp"
#include "whitearch.hpp"
#include "hanbit.hpp"
#include "hanbitlot.hpp"
#include "hanbitarch.hpp"
#include "platinum.hpp"

namespace village::mobility::frontage {
// Select only the three flexible separators on the centre of the hotel
// approach. Require the exact shape and placement, and reject overlaps.
inline bool soleSeparator(const World& w,const Drive& d,V q){
    if(d.style!=Style::Stars)return false;
    int count=0;
    for(auto& b:w.barriers){
        if((q-nearest(q,b.a,b.b)).len()>=.09f+b.r)continue;
        if(fabsf(b.r-.044f)>.0001f||(b.a-b.b).len()>.0002f)return false;
        bool matched=false;
        for(float z:{4.73f,6.28f,7.83f})
            if((b.a-(d.door+d.out*z)).len()<.001f)matched=true;
        if(!matched||++count>1)return false;
    }
    return count==1;
}
inline bool inspect(const World& w,bool vehicle){
    auto drives=locate(w);
    bool ok=int(drives.size())==(w.localBuildings?50:0);
    ok&=culture::inspect(w);
    ok&=boulevard::inspect(w);
    ok&=northshops::inspect(w);
    ok&=jiseong::inspect(w);
    ok&=nojak::inspect(w);
    ok&=metagate::inspect(w);
    ok&=mallramp::inspect(w);
    ok&=mallnorth::inspect(w);
    ok&=mirae::inspect(w);
    ok&=whitearch::inspect(w);
    ok&=hanbit::inspect(w);
    ok&=hanbitlot::inspect(w);
    ok&=hanbitarch::inspect(w);
    ok&=platinum::inspect(w);
    market::Lane lane(w);
    if(lane.active){
        int failures=0,samples=0,meters=0;
        auto point=[&](float s,float t){
            return lane.center(s)-lane.base.u.left()*(market::Lane::half+t);
        };
        // Test in both directions along the inner edge of the tree row.
        for(float t:{2.04f,2.42f,2.80f})for(float dir:{1.f,-1.f}){
            V prev=point(78.4f-dir*13,t);
            for(int j=1;j<=520;++j){
                V p=point(78.4f+dir*(.05f*j-13),t);
                if(!w.validSpawn(p)||w.pixel(p).asphalt>127||(w.step(prev,p-prev)-p).len()>.003f)++failures;
                ++samples;
                prev=p;
            }
        }
        for(float s:{67.36f,76.22f,85.48f})
            if(!w.clear(point(s,.68f),.058f))++meters;
        if(meters<2)++failures;
        std::cout<<"South shop walk "<<samples<<" meters "<<meters<<" errors "<<failures<<"\n";
        ok&=!failures;
    }
    if(lane.active){
        auto zebra=lane.walk();
        int failures=0;
        auto fail=[&](const char* what,V p){
            if(!failures)std::cout<<"Market "<<what<<" at "<<p.x<<","<<p.z<<"\n";
            ++failures;
        };
        for(auto& [id,mesh]:w.batches)
            if(mesh.parked&&lane.blocks(mesh.center,2.43f))fail("parked on crossing",mesh.center);
        auto end=lane.exit();
        for(float s:{1.f,-1.f}){
            for(float x:{-1.26f,0.f,1.26f}){
                V p=end.r.at(x,s*5.45f);
                if(lane.lip(end.r.at(x,s*end.half))>.009f)fail("west lip",p);
                for(int n=1;n<=109;n++){
                    V q=end.r.at(x,s*(5.45f-n*.10f));
                    if(!w.validSpawn(q)||(w.step(p,q-p)-q).len()>.003f)fail("west walk",q);
                    p=q;
                }
            }
            for(float x:{-1.45f,0.f,1.45f}){
                V lip=zebra.r.at(x,s*zebra.half);
                if(lane.lip(lip)>.009f)fail("kerb",lip);
                V p=zebra.r.at(x,-s*13);
                for(int j=1;j<=325;j++){
                    V q=zebra.r.at(x,s*(j*.08f-13));
                    if(!w.validSpawn(q)||(w.step(p,q-p)-q).len()>.003f)fail("passage",q);
                    p=q;
                }
            }
            // Sample both sides of both mapped kerbs including the two
            // blends. The virtual drive line must stay inside the asphalt.
            const auto& curb=w.find(s>0?1596:1597);
            for(float x=lane.east;x<lane.west;x+=.25f){
                V p=lane.center(x);
                if(!w.clear(p,1.04f)||w.pixel(p).asphalt<128)fail("centre",p);
                float h=w.lineDistance(p,curb);
                if(h<3.04f||h>3.84f)fail("half width",p);
                auto paved=[&](float t){return w.pixel(p+lane.base.u.left()*(s*t)).asphalt>127;};
                if(!paved(h-.43f)||paved(h+.43f))fail("paint",p);
                for(float z:{.48f,1.56f,2.41f}){
                    V q=p+lane.base.u.left()*(s*(z+h));
                    if(!w.pixel(q).path||w.pixel(q).asphalt)fail("paving",q);
                }
            }
        }
        std::cout<<"Market crossing and lane errors "<<failures<<"\n";
        ok&=!failures;
    }
    for(auto& d:drives){
        int failed=0,obstacles=0;
        for(auto& [id,mesh]:w.batches)
            if(mesh.parked&&d.blocksBay(mesh.center,2.43f))++failed;
        auto walk=[&](V p,V q){
            if(w.validSpawn(q)&&(w.step(p,q-p)-q).len()<=.003f)return;
            if(!failed)std::cout<<"First blocked path "<<d.id<<" along "<<dot(q-d.door,d.u)
                               <<" setback "<<dot(q-d.door,d.out)<<" clear "<<w.clear(q,.29f)<<"\n";
            ++failed;
        };
        if(d.style==Style::Boulevard){
            if(w.clear(d.door,.09f)||d.depth<4.82f||d.depth>6.74f)++failed;
            for(float lane:{-.42f,0.f,.42f}){
                for(float z=1.09f;z<d.depth+1.36f;z+=.065f){
                    V p=d.door+d.u*lane+d.out*z;
                    if(!w.clear(p,1.02f))++obstacles;
                }
            }
            for(float z:{2.95f,3.43f,3.89f})for(float dir:{1.f,-1.f}){
                V p=d.at(-5.5f*dir,z);
                for(int i=1;i<=220;++i){
                    V q=d.at((.05f*i-5.5f)*dir,z);
                    walk(p,q);
                    p=q;
                }
            }
        }
        // Follow the new shop-side path, including the vehicle cuts.
        // The separate exit at Paragon has a retaining wall and is
        // tested along its pedestrian ramp below.
        if(d.style==Style::ParagonIn||d.style==Style::Gold||d.style==Style::WeaverFront){
            float a=max(d.lo+.43f,-16.52f),b=min(d.hi-.43f,d.style==Style::WeaverFront?23.57f:16.57f);
            if(b-a<18.f)++failed;
            int n=int(ceilf((b-a)/.05f));
            for(float z:{1.35f,1.95f,2.51f})for(float sign:{-1.f,1.f}){
                float from=sign>0?a:b,to=sign>0?b:a;
                V p=d.door+d.u*from+d.out*z;
                for(int j=1;j<=n;++j){
                    V q=d.door+d.u*(from+(to-from)*j/n)+d.out*z;
                    walk(p,q);
                    p=q;
                }
            }
            std::cout<<"Arcade "<<d.id<<" steps "<<6*n<<" errors "<<failed<<"\n";
        }
        if(d.style==Style::HotelRow||d.style==Style::Bend||d.style==Style::CultureAccess){
            if(w.clear(d.door,.09f))++failed;
            if(d.style==Style::HotelRow&&(d.depth<2.41f||d.depth>3.28f))++failed;
            for(float t:{-.52f,0.f,.52f})
                for(float z=1.13f;z<d.distance(t)+1.2f;z+=.068f)
                    if(!w.clear(d.door+d.u*t+d.out*z,1.04f))++obstacles;
            if(d.style==Style::CultureAccess){
                if(d.depth<3.08f||d.depth>4.92f)++failed;
                for(float side:{-1.f,1.f}){
                    V p=d.at(-side*3.5f,2.19f);
                    for(int j=1;j<=140;++j){
                        V q=d.at(side*(j*.05f-3.5f),2.19f);
                        walk(p,q);
                        p=q;
                    }
                }
            }
            if(d.id==132){
                // The walkable disk ends inside this private forecourt.
                for(float dir:{-1.f,1.f})for(float z:{1.61f,2.15f,2.69f}){
                    V p=d.door-d.u*dir*3.f+d.out*z;
                    for(int j=1;j<=120;++j){
                        V q=d.door+d.u*dir*(j*.05f-3.f)+d.out*z;
                        if(q.len()<=radius&&p.len()<=radius)walk(p,q);
                        else if(!w.clear(q,.29f))++failed;
                        p=q;
                    }
                }
            }
        }
        if(d.style==Style::Bandal){
            if(w.clear(d.door,.09f))++failed;
            float rise=w.ground(d.door+d.out*4.11f)-w.ground(d.door);
            if(rise<.397f||rise>.626f)++failed;
            if(w.clear(d.door+d.u*3.36f+d.out*4.295f,.044f))++failed;
            std::cout<<"Bandal approach drop "<<rise<<" m\n";
            for(float offset:{-.46f,0.f,.46f})
                for(float z=1.43f;z<d.depth+1.2f;z+=.08f)
                    if(!w.clear(d.door+d.u*offset+d.out*z,1.03f))++obstacles;
            for(float inset:{1.94f,2.7f,3.44f})for(float side:{-1.f,1.f}){
                V p=d.at(-side*8.f,inset);
                for(int j=1;j<=200;++j){
                    V q=d.at(side*(.08f*j-8),inset);
                    walk(p,q);p=q;
                }
            }
        }
        if(d.style==Style::ParagonOut){
            for(float s:{-1.f,1.f}){
                for(float x:{-3.14f,-3.86f,-4.6f}){
                    V p=d.door+d.u*x+d.out*(s>0?1.3f:13.3f);
                    for(int i=0;i<120;i++){
                        V q=p+d.out*(.1f*s);
                        walk(p,q);
                        p=q;
                    }
                }
                // Walk behind the new fence to the next building.
                for(float inset:{1.92f,2.66f,3.43f}){
                    V p=d.at(s>0?2.39f:11.19f,inset);
                    for(int i=1;i<=110;i++){
                        V q=d.at((s>0?2.39f:11.19f)+s*.08f*i,inset);
                        walk(p,q);
                        p=q;
                    }
                }
            }
        }
        if(d.style==Style::Stars){
            auto at=[&](float x,float z){return d.door+d.u*x+d.out*z;};
            for(float z:{4.73f,6.28f,7.83f})
                if(!soleSeparator(w,d,at(0,z)))++failed;
            // Traverse the sidewalk over both cuts. Test the link past
            // the existing shelter and the crossing to the front door.
            for(float s:{-1.f,1.f}){
                for(float x:{-2.5f,0.f,2.5f})if(d.lip(d.at(hotelExit+x,0))>.009f)++failed;
                for(float depth:{1.59f,2.41f,3.27f}){
                    float x0=s>0?hotelExit-3.44f:3.62f;
                    V p=d.at(x0,depth);
                    for(int j=1;j<=475;j++){
                        V q=d.at(x0+j*.08f*s,depth);
                        walk(p,q);p=q;
                    }
                }
                V p=at(-6.69f,s>0?2.5f:12.f);
                for(int j=1;j<=95;j++){
                    V q=p+d.out*(s*.1f);
                    walk(p,q);p=q;
                }
                if(!vehicle)continue;
                for(float z=1.14f;z<d.depth+.8f;z+=.08f)
                    if(!w.clear(at(1.55f*s,z),1.03f))++obstacles;
                for(float z=7.5f;z<d.distance(hotelExit)+.9f;z+=.08f)
                    if(!w.clear(at(hotelExit+1.27f*s,z),1.03f))++obstacles;
                for(float x=hotelExit;x<-1.5f;x+=.10f){
                    V q=at(x,7.69f+1.66f*s);
                    if(!w.clear(q,1.03f)||w.pixel(q).asphalt<128)++obstacles;
                }
                for(float x:{-8.f,-14.f,-22.f}){
                    if(w.pixel(at(x,13.83f)).asphalt||w.pixel(at(x,13.83f)).path)++failed;
                    if(!w.pixel(at(x,20.f)).path)++failed;
                }
            }
        }
        if(northSide(d.style)){
            // Both car tracks must be clear through the walking strip.
            // The narrow Hyperion exits take a single car down the centre.
            for(float side:{-1.f,1.f}){
                float x=d.half<2.f||d.style==Style::ParagonOut?0:side*d.half*.5f;
                // The twin garage remains closed at the wall. Don't
                // allow the shop glass collider in front of either door.
                if(d.style==Style::Triumph&&w.clear(d.door+d.u*x,.09f))++failed;
                for(float z=1.13f;z<d.distance(x)+.96f;z+=.09f)
                    if(!w.clear(d.door+d.u*x+d.out*z,1.03f))++obstacles;
                for(float inset:{.61f,1.47f,2.64f,3.45f}){
                    V p=d.at(side*(d.half-.19f),inset);
                    if(w.pixel(p).asphalt>127||w.pixel(p).path<128)++failed;
                }
            }
        }
        if(d.style==Style::Blue){
            for(float x:{blueSide-2.9f,blueSide,blueSide+2.9f}){
                if(d.lip(d.at(x,0))>.009f)++failed;
                for(float z=1;z<26.f;z+=.1f)if(!w.clear(d.at(x,z),.16f))++obstacles;
            }
            for(float z:{1.19f,2.23f,3.44f})for(float sign:{-1.f,1.f}){
                V p=d.at(blueSide-sign*4.81f,z);
                for(int j=1;j<=120;++j){
                    V q=d.at(blueSide+sign*(j*.08f-4.81f),z);
                    walk(p,q);p=q;
                }
            }
        }
        if(d.style==Style::Passage){
            for(float x:{-1.08f,0.f,1.08f}){
                V p=d.door+d.u*x+d.out*2.f;
                for(int j=0;j<48;j++){
                    V q=p-d.out*.08f;
                    walk(p,q);p=q;
                }
            }
        }
        if(vehicle&&(d.style==Style::Paragon||d.style==Style::Star||d.style==Style::Pharmacy)){
            if(w.clear(d.door+d.out*1.65f,.09f))++failed;
            for(float s:{-1.f,1.f})
                for(float z=1.18f;z<d.depth+.9f;z+=.12f){
                    V p=d.door+d.u*(s*d.half*.5f)+d.out*z;
                    if(!w.clear(p,1.03f))++obstacles;
                }
        }
        float lowest=1,highest=0;
        for(float x=-d.half;x<=d.half;x+=.1f){
            V edge=d.at(x,0);
            highest=max(highest,d.lip(edge));
            if(!w.pixel(edge+d.out*.7f).asphalt||w.pixel(edge-d.out*.7f).asphalt)++failed;
        }
        for(float side:{-1.f,1.f}){
            if(side<0&&d.style==Style::Anycall){
                for(float x:{-5.05f,-4.43f,-3.87f}){
                    // Both ends of the pedestrian connection have their own ramp.
                    for(float z:{4.4f,15.68f})
                        if(d.lip(d.door+d.u*x+d.out*z)>.009f)++failed;
                    for(float dir:{-1.f,1.f}){
                        V p=d.door+d.u*x+d.out*(dir>0?1.4f:17.4f);
                        for(int n=0;n<160;n++){
                            V q=p+d.out*(dir*.1f);
                            walk(p,q);
                            p=q;
                        }
                    }
                }
            }else lowest=min(lowest,d.lip(d.at(side*(d.half+1.84f),0)));
            for(float inset:{1.94f,2.7f,3.44f}){
                if(d.style==Style::HotelRow)inset*=.51f;
                if(d.style==Style::CultureAccess)inset*=.68f;
                V p=d.at(-side*(d.half+.78f),inset);
                for(float t=.08f;t<2*(d.half+.78f);t+=.08f){
                    V q=d.at(side*(t-d.half-.78f),inset);
                    if(d.style==Style::Bend&&q.len()>radius){
                        if(w.validSpawn(q)||!w.clear(q,.29f))++failed;
                    }else walk(p,q);
                    p=q;
                }
            }
        }
        // Check both vehicle tracks all the way to the threshold and
        // the entire lowered mouth including the gore between the cars.
        if(vehicle)for(float x=.16f-d.half;x<d.half-.1f;x+=.12f){
            for(float s=1.1f;s<d.distance(x)+.5f;s+=.12f){
                if(s<3.f&&((d.half>2&&fabsf(x)<.36f)||fabsf(x)>d.half-.32f))continue;
                V p=d.door+d.u*x+d.out*s;
                if(!w.clear(p,.09f)&&!soleSeparator(w,d,p))++obstacles;
            }
        }
        std::cout<<"Frontage "<<d.id<<" drop "<<highest*1000<<" mm return "<<lowest*1000
                 <<" mm, walk/edge errors "<<failed;
        if(vehicle)std::cout<<" driveway obstructions "<<obstacles;
        std::cout<<"\n";
        ok&=highest<.009f&&lowest>.12f&&!failed&&!obstacles;
    }
    return ok;
}
}
