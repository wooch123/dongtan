#pragma once
#include "../../src/mobility/crowd.hpp"
#include "../../src/mobility/northshops.hpp"
#include "../../src/mobility/taxi_rank.hpp"
#include "../../src/mobility/leaders_bins.hpp"
#include "../../src/mobility/plaza_bins.hpp"
#include "../../src/mobility/tower_bin.hpp"
#include "../../src/mobility/jiseong.hpp"
#include "../../src/mobility/hanbit.hpp"
#include <type_traits>
#include <iostream>

namespace village::mobility {
inline bool inspectLanding(const World& w,const LooseItems& scene){
    using Props=LooseItems;
    const auto& pad=w.crowd->leaders;
    V u=pad.right,out=-u.left();
    int errors=0,steps=0,boxes=0,open=0,drills=0,sheets=0;
    float high=0,drop=0,flight=0;
    // Walk onto the shop threshold and back. The guard must catch a
    // head-on approach but leave both the door and the driveway free.
    for(float x:{1.32f,3.41f,3.78f,4.04f})for(int direction:{-1,1}){
        V prev;
        float last=0;
        for(int i=0;i<=96;++i){
            float d=.79f+(direction>0?i:96-i)*.023f;
            V p=pad.at(x,d);
            float h=levels::floor(w,levels::Layer::street,p);
            if(!w.validSpawn(p))++errors;
            if(i){
                if((w.step(prev,p-prev)-p).len()>.003f)++errors;
                high=max(high,fabsf(last-h));
                ++steps;
            }
            if(d<1.41f&&fabsf(h-w.ground(p)-(x>3?.082f:0.f))>.001f)++errors;
            last=h;prev=p;
        }
    }
    V rail=pad.at(2.23f,.448f),walk=rail+out*.93f;
    if(w.validSpawn(rail)||!w.validSpawn(walk))++errors;
    for(int k=0;k<40;++k)walk=w.step(walk,-out*.026f);
    if(fabsf(dot(walk-rail,out)-.347f)>.004f)++errors;
    for(int k=0;k<30;++k)walk=w.step(walk,out*.026f);
    if(!w.validSpawn(walk)||dot(walk-rail,out)<1.11f)++errors;
    auto onLanding=[&](const auto& b){return b.type==Props::Carton&&(b.p-pad.at(4.8f,1.2f)).len()<1.5f;};
    for(auto& b:scene.items)if(onLanding(b)){
        ++boxes;open+=b.open;
        if(fabsf(b.lift-.083f)>.004f||!w.clear(b.p,b.radius+.008f))++errors;
    }
    // A diagonal push sends the near box down and deflects the far
    // one towards the display. Also push each box straight off the lip.
    for(int hz:{30,60,120})for(float pace:{1.7f,5.4f})for(int path=0;path<3;++path){
        Props sim;sim.floors=scene.floors;
        for(auto& a:scene.items)if(onLanding(a))sim.items.push_back(a);
        if(sim.items.size()!=2)return false;
        auto before=sim.items;
        V start=pad.at(3.78f,.752f),dir=(u+out*.641f).unit();
        if(path){start=sim.items[path-1].p-out*.237f;dir=out;}
        if(!w.validSpawn(start))++errors;
        V foot=start;
        float air=0;
        sim.advance(w,0,foot);
        for(int j=1;j<=hz*5;++j){
            V target=start+dir*min(2.5f,pace*j/hz);
            foot=w.step(foot,target-foot);
            sim.advance(w,float(j)/hz,foot);
            if(!w.validSpawn(foot)||(target-foot).len()>.003f)++errors;
            for(const auto& a:sim.items){
                if(a.type==Props::Carton)air=max(air,a.hop);
                else if(a.type==Props::Wrapping)flight=max(flight,a.hop);
                if(!w.clear(a.p,a.radius)||fabsf(a.lift-sim.support(w,a.p))>.001f)++errors;
            }
        }
        if(air<.032f)++errors;
        if(path==2&&pace>5){
            if(sim.items.size()!=3||!sim.items[1].spilled)++errors;
            else{
                const auto& paper=sim.items.back();
                if(paper.type!=Props::Wrapping||paper.active||paper.hop||
                   (paper.p-sim.items[1].p).len()<.37f)++errors;
                ++sheets;
                // A second touch moves the loose sheet without creating
                // another one or dragging the empty carton back with it.
                V rest=paper.p,empty=sim.items[1].p;
                V from=rest-u*.56f;
                sim.advance(w,6,from);
                for(int k=1;k<=hz*3;++k)
                    sim.advance(w,6+float(k)/hz,from+u*min(1.08f,1.72f*k/hz));
                if(sim.items.size()!=3||sim.items.back().active||
                   (sim.items.back().p-rest).len()<.1f||(sim.items[1].p-empty).len()>.001f)++errors;
            }
        }
        if(pace<2&&sim.items.size()!=2)++errors;
        drop=max(drop,air);
        for(int i=0;i<2;++i){
            auto& a=sim.items[i];
            if(a.active||a.hop)++errors;
            if(!path&&i==1){
                if((a.p-before[i].p).len()<.08f||a.lift<.076f)++errors;
            }else if(!path||i==path-1){
                if(a.lift>.045f||dot(a.p-pad.origin,out)<pad.front+.18f)++errors;
            }
        }
        ++drills;
    }
    if(high>.012f||boxes!=2||open!=1||sheets!=3||flight<.23f)++errors;
    std::cout<<"Leaders landing "<<steps<<" steps peak "<<high<<" cartons "<<boxes<<" open "<<open
             <<" pushes "<<drills<<" drop "<<drop<<" sheets "<<sheets<<" flight "<<flight
             <<" errors "<<errors<<"\n";
    return !errors;
}

// Roll loose material into the City Plus mirror from the pavement.
// The player must be able to withdraw and neither body may pass the post.
inline bool inspectCityMirror(const World& w,const LooseItems& scene,const northshops::Lane& lane){
    using Props=LooseItems;
    auto it=std::find_if(lane.cuts.begin(),lane.cuts.end(),[](const auto& c){return c.id==103;});
    if(it==lane.cuts.end())return false;
    auto at=[&](float x,float z){return lane.kerb(it->s+x,1,z);};
    V post=at(-1.736f,northshops::cityMirrorDepth),in=lane.base.u.left();
    int errors=0,drills=0,steps=0;
    auto paper=std::find_if(scene.items.begin(),scene.items.end(),[&](const auto& a){
        return a.type==Props::Wrapping&&(a.p-(post-in*.63f)).len()<.02f;
    });
    if(paper==scene.items.end()||w.validSpawn(post)||w.validSpawn(at(-1.922f,5.72f)))return false;
    float minimum=10.f,moved=10.f;
    for(int hz:{30,60,120})for(float pace:{1.7f,5.4f}){
        Props sim;sim.floors=scene.floors;
        sim.items.push_back(*paper);
        V start=post-in*1.29f,foot=start;
        sim.advance(w,0,foot);
        for(int j=1;j<=hz*4;++j){
            // Use the same approach distance at both speeds. Sustained
            // forward input can slide around an isolated post on maps
            // without the neighbouring bins.
            float forward=clamp(1.26f-(j-1)*pace/hz,0.f,pace/hz);
            V delta=in*(j<=hz?forward:j<=hz*2?-1.1f/hz:0.f);
            foot=w.step(foot,delta);
            sim.advance(w,float(j)/hz,foot);
            const auto& item=sim.items.front();
            float gap=(item.p-post).len()-item.radius-.057f;
            minimum=min(minimum,gap);
            if(!w.validSpawn(foot)||!w.clear(item.p,item.radius)||gap<-.001f)++errors;
            // The oblique rim lets a running player slide sideways.
            if(j==hz&&((post-foot).len()<.346f||(post-foot).len()>.41f||dot(post-foot,in)<.27f))++errors;
        }
        const auto& a=sim.items.front();
        moved=min(moved,(a.p-paper->p).len());
        if(a.active||a.hop>0||dot(post-foot,in)<1.32f)++errors;
        ++drills;
    }
    // Test the inside and outside of the corner, including the space
    // vacated by the original post and the full width of the lowered arm.
    V armLeft=at(-1.58f,it->depth-.23f),armRight=at(1.64f,it->depth-.23f);
    for(float x:{-1.03f,0.f,1.03f}){
        V p=at(x,2.32f);
        for(int i=0;i<500;i++){
            p=w.step(p,in*(i<250?.025f:-.025f));
            if(!w.validSpawn(p))++errors;
            // The dropped kerb tapers across the ramp. Measure from
            // the straight arm itself, not a parallel offset of the kerb.
            if(i==249&&fabsf((p-nearest(p,armLeft,armRight)).len()-.381f)>.004f)++errors;
            ++steps;
        }
        if(dot(p-at(x,1.84f),in)>.1f)++errors;
    }
    if(moved<.18f||minimum>.05f||drills!=6)++errors;
    std::cout<<"City mirror pushes "<<drills<<" moved "<<moved<<" gap "<<minimum
             <<" arm walk "<<steps<<" errors "<<errors<<"\n";
    return !errors;
}

// Press a bag, a rolling container and a long broom against the back of
// each rail. Check the full footprint while the player backs away.
inline bool inspectCityFences(const World& w,const LooseItems& scene,const northshops::Lane& lane){
    using Props=LooseItems;
    int count=0,errors=0;
    float closest=10,least=10;
    for(const auto& c:lane.cuts)if(c.id==103)for(int k:{2,4}){
        float s=cityMeter(c)+k*northshops::bayHalf;
        V u=lane.frame(s).u,out=u.left(),rear=lane.kerb(s,1,.65f)+out*.356f;
        for(auto type:{Props::Sack,Props::Bottle,Props::Broom}){
            auto it=std::find_if(scene.items.begin(),scene.items.end(),[&](const auto& a){return a.type==type;});
            if(it==scene.items.end())return false;
            for(int hz:{30,60,120})for(float pace:{1.7f,5.4f}){
                Props sim;sim.floors=scene.floors;
                V start=rear+out*.978f,foot=rear+out*1.956f;
                sim.items.push_back({type,start,u,it->radius,it->halfHeight,it->drag,it->kick,
                                     sim.support(w,start,*it,u),it->color});
                sim.advance(w,0,foot);
                const auto& item=sim.items.front();
                // This guide strip is beyond the initial clutter cells.
                // Turn the broom across it with either end on the strip.
                if(k==4&&type==Props::Broom){
                    if(fabsf(sim.support(w,start)-.036f)>.002f)++errors;
                    for(float t:{-.42f,.42f}){
                        V p=start+out*t;
                        if(sim.support(w,p,item,out)<.034f)++errors;
                    }
                }
                float travel=0,gap=10;
                for(int j=1;j<=hz*6;++j){
                    float step=clamp(2.f-pace*(j-1)/hz,0.f,pace/hz);
                    if(j>2*hz&&j<=3*hz)step=-1.32f/hz;
                    foot=w.step(foot,-out*step);
                    sim.advance(w,float(j)/hz,foot);
                    if(!w.validSpawn(foot))++errors;
                    if(type==Props::Broom&&fabsf(item.lift-sim.support(w,item.p,item,item.axis))>.001f)++errors;
                    travel=max(travel,dot(start-item.p,out));
                    for(int i=-6;i<=6;++i){
                        V q=item.p+item.axis*(item.reach()*i/6.f);
                        if(!w.clear(q,item.radius))++errors;
                        gap=min(gap,dot(q-rear,out)-.034f-item.radius);
                    }
                }
                if(gap<-.001f||gap>.08f||item.active||dot(foot-rear,out)<1.48f)++errors;
                least=min(least,travel);
                closest=min(closest,gap);
                ++count;
            }
        }
    }
    if(count!=36||least<.58f)++errors;
    std::cout<<"City fence pushes "<<count<<" travel "<<least<<" gap "<<closest<<" errors "<<errors<<"\n";
    return !errors;
}

inline bool inspectCityDeck(const World& w,const LooseItems& scene,const northshops::Lane& lane){
    const auto& deck=w.crowd->city;
    using Props=LooseItems;
    auto paper=std::find_if(scene.items.begin(),scene.items.end(),[&](const auto& a){
        return a.type==Props::Leaflet&&(a.p-deck.at(3.25f,1.103f)).len()<.01f;
    });
    auto cut=std::find_if(lane.cuts.begin(),lane.cuts.end(),[](const auto& c){return c.id==103;});
    if(cut==lane.cuts.end()||paper==scene.items.end())return false;
    int errors=0,steps=0,drills=0;
    float jump=0,drop=1,travel=10;
    // Step across the boards, the transition to the stone and the two
    // halves of the existing shop door. Test both directions.
    for(float x:{.63f,1.41f,3.25f,4.91f,5.62f,6.16f,6.72f})for(int dir:{-1,1}){
        V prev;
        float last=0;
        for(int i=0;i<=120;++i){
            float d=.61f+.025f*(dir>0?i:120-i);
            V p=deck.at(x,d);
            float h=levels::floor(w,levels::Layer::street,p);
            if(!w.validSpawn(p))++errors;
            if(i){
                if((w.step(prev,p-prev)-p).len()>.003f)++errors;
                jump=max(jump,fabsf(last-h));++steps;
            }
            if(d<1.21f&&fabsf(h-w.ground(p)-(x>5.12f?.058f:.086f))>.001f)++errors;
            if(d>2.f&&fabsf(h-w.ground(p))>.001f)++errors;
            prev=p;last=h;
        }
    }
    V out=-deck.right.left();
    for(int hz:{30,60,120})for(float speed:{1.7f,5.4f}){
        Props sim;sim.floors=scene.floors;
        sim.items={*paper};
        V start=paper->p-out*.451f,foot=start;
        sim.advance(w,0,start);
        for(int i=1;i<=hz*4;++i){
            V target=start+out*min(1.62f,i*speed/hz);
            foot=w.step(foot,target-foot);
            sim.advance(w,float(i)/hz,foot);
            const auto& a=sim.items.front();
            if((foot-target).len()>.003f||!w.validSpawn(foot)||a.hop<0||
                fabsf(a.lift-scene.support(w,a.p))>.001f||!w.clear(a.p,a.radius))++errors;
        }
        const auto& a=sim.items.front();
        drop=min(drop,paper->lift-a.lift);
        travel=min(travel,dot(a.p-paper->p,out));
        if(a.hop||a.active||a.velocity.len()>.0001f)++errors;
        ++drills;
    }
    // Stop at the striped rail before reaching the meter from the road.
    float s=cityMeter(*cut);
    V u=lane.frame(s).u,in=u.left(),post=lane.kerb(s,1,.65f),guard=post-in*.314f;
    for(float x:{-.18f,0.f,.18f}){
        V target=guard+u*x,foot=target-in*.91f;
        for(int j=0;j<60;++j)foot=w.step(foot,in*.018f);
        if(fabsf(dot(target-foot,in)-.342f)>.005f||!w.validSpawn(foot))++errors;
        for(int j=0;j<60;++j)foot=w.step(foot,-in*.018f);
        if(!w.validSpawn(foot)||dot(target-foot,in)<1.39f)++errors;
    }
    if(jump>.009f||drop<.044f||travel<1.2f||fabsf(paper->lift-.087f)>.004f)++errors;
    std::cout<<"City deck steps "<<steps<<" jump "<<jump<<" leaflet pushes "<<drills
             <<" drop "<<drop<<" travel "<<travel<<" errors "<<errors<<"\n";
    return !errors;
}

inline bool inspectLohasSweep(const World& w,const LooseItems& scene){
    using Props=LooseItems;
    auto& wall=w.find(85).pts;
    V u=(wall[1]-wall[0]).unit(),out=-u.left();
    auto at=[&](float x,float d){return wall[1]+u*x+out*d;};
    Props pair;pair.floors=scene.floors;
    for(const auto& a:scene.items)
        if((a.p-at(-1.44f,1.33f)).len()<.93f&&(a.type==Props::Broom||a.type==Props::Sack))
            pair.items.push_back(a);
    if(pair.items.size()!=2||pair.items[0].type!=Props::Sack||pair.items[1].type!=Props::Broom)return false;
    int errors=0,drills=0,falls=0,blocked=0;
    float least=10,closest=10;
    if(fabsf(pair.items[0].lift-.038f)>.004f)++errors;
    // Press towards the wall and from nine more directions. A sack
    // blocked mid-fall must come to rest without going through the wall.
    for(int angle=-1;angle<10;++angle)for(int hz:{30,60,120})for(float pace:{1.7f,5.4f}){
        auto sim=pair;
        const auto& target=sim.items[angle<0?1:0];
        V start=target.p;
        float t=angle*.37f;
        V toward=angle<0?u:u*sinf(t)-out*cosf(t);
        // The available run-up against the wall changes with the fittings.
        V foot=start-toward*.95f;
        if(!w.validSpawn(foot))foot=start-toward*.72f;
        if(!w.validSpawn(foot))++errors;
        sim.advance(w,0,foot);
        float shift=0,peak=0;
        for(int i=1;i<=hz*6;++i){
            float step=clamp(1.41f-pace*(i-1)/hz,0.f,pace/hz);
            if(i>hz&&i<=2*hz)step=-1.08f/hz;
            foot=w.step(foot,toward*step);
            sim.advance(w,float(i)/hz,foot);
            peak=max(peak,target.lean);
            shift=max(shift,dot(target.p-start,toward));
            if(!w.validSpawn(foot))++errors;
            for(const auto& a:sim.items){
                if(fabsf(a.lift-sim.support(w,a.p,a,a.axis))>.001f)++errors;
                for(int j=-6;j<=6;++j)
                    if(!w.clear(a.p+a.axis*(a.reach()*j/6.f),a.radius))++errors;
            }
            auto& sack=sim.items[0];
            auto& broom=sim.items[1];
            V handle=broom.axis*broom.reach(),span=sack.axis*sack.reach();
            for(int j=-3;j<=3;++j){
                V p=sack.p+span*(j/3.f);
                closest=min(closest,(p-nearest(p,broom.p-handle,broom.p+handle)).len()-sack.radius-broom.radius);
            }
        }
        if(angle>=0&&pace>5){
            if(target.lean>1.5f)++falls;
            if(angle==0&&peak>.1f&&target.lean<.01f)++blocked;
        }
        for(auto& a:sim.items)if(a.active||a.hop)++errors;
        least=min(least,shift);
        ++drills;
    }
    if(least<.17f||closest<-.003f||falls<3||blocked!=3||drills!=66)++errors;
    std::cout<<"Lohas collection pushes "<<drills<<" falls "<<falls<<" wall "<<blocked<<" travel "<<least
             <<" gap "<<closest<<" errors "<<errors<<"\n";
    return !errors;
}

inline bool inspectServiceBin(const World& w,const LooseItems& scene){
    using Props=LooseItems;
    const auto& wall=w.find(85).pts;
    V u=(wall[1]-wall[0]).unit(),out=-u.left();
    V target=wall[1]-u*2.17f+out*.987f;
    V alarm=wall[0]+(wall[1]-wall[0])*.867f+u*2.135f+out*.391f;
    const auto& tower=w.find(93).pts;
    V t=(tower[1]-tower[0]).unit();
    V low=tower[0]+(tower[1]-tower[0])*.139f-t*3.305f-t.left()*.391f;
    if(w.validSpawn(alarm)||w.validSpawn(low))return false;
    // Check the rotating lid independently of the static collision grid.
    float signGap=10;
    Props group;group.floors=scene.floors;
    for(auto type:{Props::WheelBin,Props::Sack,Props::Broom})
        for(auto& a:scene.items)if(a.type==type&&(a.p-target).len()<1.46f)group.items.push_back(a);
    if(group.items.size()!=3||group.items[0].type!=Props::WheelBin||!group.items[0].plainLid||
       (group.items[0].p-target).len()>.005f||group.items[1].type!=Props::Sack||
       group.items[2].type!=Props::Broom)return false;
    int errors=0,drills=0,changed=0,blocked=0;
    float gap=10,roll=0,displaced=0;
    for(int k=0;k<3;k++)for(int angle=0;angle<360;angle+=30){
        V dir=u*cosf(angle*rad)+out*sinf(angle*rad);
        V start=group.items[k].p-dir*1.02f;
        if(!w.validSpawn(start)){++blocked;continue;}
        for(int hz:{30,60,120})for(float pace:{1.7f,5.4f}){
            Props sim=group;
            V foot=start;
            sim.advance(w,0,foot);
            bool moved=false;
            for(int frame=1;frame<=hz*6;frame++){
                float delta=clamp(1.68f-pace*(frame-1)/hz,0.f,pace/hz);
                if(frame>hz&&frame<=2*hz)delta=-1.28f/hz;
                foot=w.step(foot,dir*delta);
                sim.advance(w,float(frame)/hz,foot);
                if(!w.validSpawn(foot))++errors;
                const auto& bin=sim.items[0];
                float separation=-10;
                for(V n:{u,out,bin.axis,bin.axis.left()}){
                    float housing=.141f*fabsf(dot(n,out))+.145f*fabsf(dot(n,u));
                    float lid=.274f*fabsf(dot(n,bin.axis))+.274f*fabsf(cross(n,bin.axis));
                    separation=max(separation,fabsf(dot(n,alarm-bin.p))-housing-lid);
                }
                signGap=min(signGap,separation);
                roll=max(roll,fabsf(bin.roll));
                if((bin.p-target).len()>.07f)moved=true;
                displaced=max(displaced,(bin.p-target).len());
                for(int j=0;j<3;j++){
                    const auto& a=sim.items[j];
                    V span=a.axis*a.reach();
                    if(fabsf(a.lift-sim.support(w,a.p,a,a.axis))>.001f)++errors;
                    for(int i=-3;i<=3;i++)if(!w.clear(a.p+span*(i/3.f),a.radius))++errors;
                    if(j)gap=min(gap,(bin.p-nearest(bin.p,a.p-span,a.p+span)).len()-bin.radius-a.radius);
                }
            }
            for(auto& a:sim.items)if(a.active||a.hop)++errors;
            if(moved)++changed;
            ++drills;
        }
    }
    if(drills<120||gap<0||signGap<0||roll<.5f||changed<20||displaced<.32f)++errors;
    std::cout<<"Service bin "<<drills<<" blocked starts "<<blocked<<" shifted "<<changed
             <<" travel "<<displaced<<" roll "<<roll<<" gap "<<gap<<" sign "<<signGap<<" errors "<<errors<<"\n";
    return !errors;
}

inline bool inspectWrapping(const World& w,const LooseItems& scene){
    using Props=LooseItems;
    Props group;group.floors=scene.floors;
    for(auto& a:scene.items)if(a.type==Props::Cover)
        for(auto& b:scene.items)if(b.type==Props::Wrapping&&(b.p-a.p).len()<1.25f)
            group.items.push_back(b);
    if(group.items.size()!=1)return false;
    const V centre=group.items.front().p;
    for(auto& a:scene.items)if(a.type!=Props::Wrapping&&(a.p-centre).len()<3.25f)
        group.items.push_back(a);
    int trials=0,moved=0,lifted=0,errors=0;
    float height=0,gap=10;
    for(int deg=0;deg<360;deg+=15){
        V dir{cosf(deg*rad),sinf(deg*rad)};
        V from=centre-dir*.87f;
        if(!w.validSpawn(from))continue;
        for(int hz:{30,60,120})for(float pace:{1.72f,5.36f}){
            Props sim=group;
            V foot=from;
            sim.advance(w,0,foot);
            float travel=0,peak=0;
            for(int i=1;i<=5*hz;i++){
                float step=clamp(1.44f-pace*(i-1)/hz,0.f,pace/hz);
                if(i>hz&&i<=2*hz)step=-1.21f/hz;
                foot=w.step(foot,dir*step);
                sim.advance(w,float(i)/hz,foot);
                const auto& sheet=sim.items.front();
                if(!w.validSpawn(foot)||!w.clear(sheet.p,sheet.radius)||sheet.hop<0||
                   fabsf(sheet.lift-sim.support(w,sheet.p))>.001f)++errors;
                peak=max(peak,sheet.hop);
                travel=max(travel,(sheet.p-centre).len());
                for(size_t j=1;j<sim.items.size();j++){
                    const auto& b=sim.items[j];
                    V span=b.axis*b.reach();
                    gap=min(gap,(sheet.p-nearest(sheet.p,b.p-span,b.p+span)).len()-sheet.radius-b.radius);
                }
            }
            for(auto& a:sim.items)if(a.active||a.rise||a.hop)++errors;
            if(travel>.15f)++moved;
            if(peak>.005f)++lifted;
            height=max(height,peak);
            ++trials;
        }
    }
    // The 1.472 m/s kick lofts the sheet by at most 111 mm. Its air
    // gap can also increase as it clears the sill and drops to paving.
    // An adjacent bin can also move the wrapping along the ground
    // before the shoe arrives. A direct strike must always lift it.
    if(trials<108||moved!=trials||lifted<trials*9/10||height<.085f||height>.15f||gap<0)++errors;
    for(int hz:{30,60,120})for(float pace:{1.72f,5.36f}){
        Props sim=group;
        sim.items.resize(1);
        const V dir=sim.items.front().axis;
        const V from=centre-dir*.39f;
        V foot=from;
        sim.advance(w,0,foot);
        float peak=0;
        for(int i=1;i<=3*hz;i++){
            foot=w.step(foot,dir*clamp(.58f-pace*(i-1)/hz,0.f,pace/hz));
            sim.advance(w,i/float(hz),foot);
            peak=max(peak,sim.items.front().hop);
        }
        if(!w.validSpawn(from)||peak<(pace>3?.08f:.005f)||sim.items.front().active)++errors;
    }
    std::cout<<"Passage sheet "<<trials<<" moved "<<moved<<" lifted "<<lifted<<" peak "<<height
             <<" gap "<<gap<<" errors "<<errors<<"\n";
    return !errors;
}

inline bool inspectCover(const World& w,const LooseItems& scene){
    using Props=LooseItems;
    Props group;group.floors=scene.floors;
    for(auto& a:scene.items)if(a.type==Props::Cover)group.items.push_back(a);
    if(group.items.size()!=1)return false;
    const V centre=group.items.front().p;
    for(auto& a:scene.items)if(a.type!=Props::Cover&&(a.p-centre).len()<2.8f)group.items.push_back(a);
    if(group.items.size()<5)return false;
    int errors=0,trials=0,moved=0,rocked=0;
    float gap=10,peak=0,slide=0;
    for(int deg=0;deg<360;deg+=15){
        V dir{cosf(deg*rad),sinf(deg*rad)};
        V start=centre-dir*1.12f;
        if(!w.validSpawn(start))continue;
        for(int hz:{30,60,120})for(float pace:{1.72f,5.36f}){
            Props sim=group;
            V foot=start;
            sim.advance(w,0,foot);
            float tilt=0,travel=0;
            for(int frame=1;frame<=hz*5;++frame){
                float step=clamp(1.64f-pace*(frame-1)/hz,0.f,pace/hz);
                if(frame>hz&&frame<=2*hz)step=-1.24f/hz;
                foot=w.step(foot,dir*step);
                sim.advance(w,float(frame)/hz,foot);
                const auto& disk=sim.items.front();
                if(!w.validSpawn(foot)||!w.clear(disk.p,disk.radius)||
                   fabsf(disk.lift-sim.support(w,disk.p,disk,disk.axis))>.001f)++errors;
                tilt=max(tilt,disk.lean);
                travel=max(travel,(disk.p-centre).len());
                for(size_t j=1;j<sim.items.size();++j){
                    const auto& b=sim.items[j];
                    V span=b.axis*b.reach();
                    gap=min(gap,(disk.p-nearest(disk.p,b.p-span,b.p+span)).len()-disk.radius-b.radius);
                }
            }
            for(auto& a:sim.items)if(a.active||a.hop)++errors;
            if(sim.items.front().lean||sim.items.front().fallRate)++errors;
            if(tilt>.06f)++rocked;
            if(travel>.12f)++moved;
            peak=max(peak,tilt);
            slide=max(slide,travel);
            ++trials;
        }
    }
    if(trials<96||moved<48||rocked<18||slide<.35f||peak>.24f||gap<0)++errors;
    std::cout<<"Round cover "<<trials<<" moved "<<moved<<" rocked "<<rocked<<" tilt "<<peak
             <<" travel "<<slide<<" gap "<<gap<<" errors "<<errors<<"\n";
    return !errors;
}

template<class Site>
inline bool inspectCornerBins(const World& w,const LooseItems& scene,const Site& site,const char* name,float frontHeight){
    using Props=LooseItems;
    Props base;
    base.floors=scene.floors;
    for(const auto& a:scene.items)if(a.type==Props::WheelBin&&(a.p-site.corner).len()<2)base.items.push_back(a);
    if(base.items.size()!=2)return false;
    int errors=0,trials=0,blocked=0,linked=0;
    int shifted[2]{},opened[2]{};
    float gap=10,spin[2]{};
    for(int k:{0,1}){
        const auto& a=base.items[k];
        if((a.p-site.centre(k)).len()>.002f||a.plainLid||a.color!=site.lids[k]||
           fabsf(2*a.halfHeight-(k?frontHeight:1.f))>.001f)++errors;
        // Do not leave the old static bin in the player's path.
        V old=site.oldCentre(k);
        if(!w.clear(old,.04f))++errors;
    }
    for(const auto& a:scene.items)
        if(a.type!=Props::WheelBin&&(a.p-site.corner).len()<4)base.items.push_back(a);
    V sign{},along{};
    float signGap=10.f,signHalf=.115f;
    bool posted=false;
    if constexpr(std::is_same_v<Site,northshops::PlazaBins>){
        // Only the combined map has the board mounted on this jamb.
        // Check the whole segment even when a bin rolls past an end.
        const auto& wall=w.find(116).pts;
        V edge=wall[4]-wall[3];
        along=edge.unit();
        sign=wall[3]+along*(edge.len()*.845f+2.50f+.777f)-along.left()*.297f;
        posted=!w.clear(sign,.002f);
        auto placed=[&](Props::Type t,V p){
            return std::count_if(base.items.begin(),base.items.end(),[&](const auto& a){
                return a.type==t&&(a.p-p).len()<.002f;
            })==1;
        };
        if(!placed(Props::Sack,site.at(-2.11f,.81f))||!placed(Props::Box,site.at(-.92f,1.39f))||
           !placed(Props::Cardboard,site.at(-1.50f,.86f)))++errors;
        for(int i=0;i<2;i++){
            V p=base.items[i].p-site.corner;
            if(.77f-dot(p,site.out)-base.items[i].radius-.29f<.035f)++errors;
        }
    }else if constexpr(std::is_same_v<Site,northshops::LeadersBins>){
        // Preserve the clear strip between the ramp mirror and the
        // cabinets. The wall-mounted notice is absent in the A-only map.
        along=site.along;
        sign=site.corner-along*.852f+site.out*.364f;
        signHalf=.172f;
        posted=!w.clear(sign,.002f);
        for(const auto& a:base.items)if(a.type==Props::WheelBin){
            if(a.lift>.06f||!w.clear(a.p,a.radius+.018f))++errors;
        }
    }
    for(int k:{0,1})for(int j=0;j<16;j++){
        float angle=j*(pi/8);
        V d=site.out*cosf(angle)+site.along*sinf(angle);
        V start=site.centre(k)-d*.99f;
        if(!w.validSpawn(start)){++blocked;continue;}
        for(int hz:{30,60,120})for(float speed:{1.72f,5.4f}){
            Props sim=base;
            V foot=start;
            float moved[2]{},tilt=0;
            sim.advance(w,0,foot);
            for(int frame=1;frame<=hz*5;frame++){
                float dx=clamp(1.61f-speed*(frame-1)/hz,0.f,speed/hz);
                if(frame>hz&&frame<=2*hz)dx=-1.22f/hz;
                foot=w.step(foot,d*dx);
                sim.advance(w,frame/float(hz),foot);
                if(!w.clear(foot,.289f))++errors;
                for(int i:{0,1}){
                    const auto& a=sim.items[i];
                    moved[i]=max(moved[i],(a.p-site.centre(i)).len());
                    spin[i]=max(spin[i],fabsf(a.roll));
                    if(k==i)tilt=max(tilt,a.lid);
                    if(posted){
                        V edge=nearest(a.p,sign-along*signHalf,sign+along*signHalf);
                        signGap=min(signGap,(a.p-edge).len()-a.radius);
                    }
                    if(!w.clear(a.p,a.radius)||fabsf(a.lift-sim.support(w,a.p,a,a.axis))>.0011f)++errors;
                    for(size_t m=i+1;m<sim.items.size();m++){
                        const auto& b=sim.items[m];
                        if(b.type==Props::Wrapping&&b.hop>.16f)continue;
                        V span=b.axis*b.reach();
                        gap=min(gap,(a.p-nearest(a.p,b.p-span,b.p+span)).len()-a.radius-b.radius);
                    }
                }
            }
            for(auto& a:sim.items)if(a.active||a.hop||a.lid||a.lidRate)++errors;
            if(moved[k]>.08f)++shifted[k];
            if(moved[0]>.08f&&moved[1]>.08f)++linked;
            if(tilt>.001f)++opened[k];
            ++trials;
        }
    }
    for(int i:{0,1})if(shifted[i]<3||opened[i]<3||spin[i]<.5f)++errors;
    if(trials<36||trials+blocked*6!=192||gap<0)++errors;
    if(posted){
        std::cout<<name<<" moving bin to sign "<<signGap<<" m\n";
        if(signGap<.006f||signGap>.15f)++errors;
    }
    std::cout<<name<<" bins "<<trials<<" blocked starts "<<blocked<<" shifted "<<shifted[0]<<"/"<<shifted[1]
             <<" linked "<<linked<<" lids "<<opened[0]<<"/"<<opened[1]<<" spin "<<spin[0]<<"/"<<spin[1]
             <<" gap "<<gap<<" errors "<<errors<<"\n";
    return errors==0;
}

inline bool inspectWheelBins(const World& w,const LooseItems& scene){
    using Props=LooseItems;
    northshops::Lane lane(w);
    struct Warning {V centre,u;float gap=10;};
    std::vector<Warning> signs;
    for(const auto& c:lane.cuts)if(c.id==78||c.id==80){
        const auto& wall=w.find(c.id).pts;
        int i=c.id==78?1:4;
        V u=(wall[i+1]-wall[i]).unit();
        V face=lane.kerb(c.s,c.side,c.depth);
        signs.push_back({face+u*(c.id==78?2.006f:-2.39f)-u.left()*(c.id==78?.338f:.516f),u});
    }
    if(signs.size()!=2)return false;
    float lift=0;
    int raised=0;
    auto checkLids=[&](const Props& sim){
        for(auto& sign:signs)for(int j=0;j<3;++j){
            const auto& bin=sim.items[j];
            const V v=sign.u.left();
            if((bin.p-sign.centre).len()>1.5f)continue;
            // The wheels follow the slope. Project the rim, rear hinge
            // and front handle separately at their actual heights.
            auto slope=[&](V d){return (w.ground(bin.p+d*.13f)-w.ground(bin.p-d*.13f))/.26f;};
            V f=bin.axis,r=-f.left();
            P x=P(r,slope(r)).unit(),y=cross(P(f,slope(f)),x).unit(),z=cross(x,y);
            V pin{};
            auto part=[&](float h,float offset,float width,float depth,float height){
                float gap=-10;
                V centre=bin.p+pin+y.flat()*h+z.flat()*offset;
                for(V n:{sign.u,v,f,r}){
                    float box=.14f*fabsf(dot(n,sign.u))+.09f*fabsf(dot(n,v));
                    float extent=width*fabsf(dot(n,x.flat()))+depth*fabsf(dot(n,z.flat()))+
                                 height*fabsf(dot(n,y.flat()));
                    gap=max(gap,fabsf(dot(n,centre-sign.centre))-box-extent);
                }
                sign.gap=min(sign.gap,gap);
            };
            part(.932f,0,.274f,.269f,.070f);
            part(.937f,-.277f,.236f,.019f,.044f);
            // Pivot the moving panel and handle about the rear hinge.
            pin=y.flat()*.928f-z.flat()*.266f;
            float s=sinf(bin.lid),c=cosf(bin.lid);
            P up=y;
            y=up*c-z*s;
            z=z*c+up*s;
            pin=pin-y.flat()*.928f+z.flat()*.266f;
            part(.966f,0,.267f,.266f,.038f);
            part(.942f,.266f,.102f,.016f,.009f);
        }
    };
    Props group;group.floors=scene.floors;
    northshops::LeadersBins corner(w);
    northshops::PlazaBins plaza(w);
    northshops::TowerBin curb(lane);
    for(auto& a:scene.items)if(a.type==Props::WheelBin&&!a.plainLid&&
        (a.p-corner.corner).len()>2.f&&(a.p-plaza.corner).len()>2.f&&
        (a.p-curb.bin).len()>.01f)group.items.push_back(a);
    if(group.items.size()!=3)return false;
    for(auto& a:scene.items)if(a.type!=Props::WheelBin)
        for(size_t i=0;i<3;++i)if((a.p-group.items[i].p).len()<3.8f){
            group.items.push_back(a);break;
        }
    int errors=0,drills=0;
    float nearestGap=10,least=10,spin=100;
    for(int k=0;k<3;++k){
        auto& bin=group.items[k];
        if(bin.lift<.004f||bin.lift>.05f)++errors;
        for(int hz:{30,60,120})for(float pace:{1.7f,5.4f})for(int side:{-1,0,1}){
            Props sim=group;
            V toward=side?bin.axis.left()*float(side):-bin.axis;
            V foot=bin.p-toward*1.08f;
            if(!w.validSpawn(foot))++errors;
            sim.advance(w,0,foot);
            float shift=0,roll=0,peak=0;
            int first=-1,last=-1;
            for(int i=1;i<=hz*6;++i){
                float advance=clamp(1.36f-pace*(i-1)/hz,0.f,pace/hz);
                if(i>hz&&i<=2*hz)advance=-1.05f/hz;
                foot=w.step(foot,toward*advance);
                if(!w.validSpawn(foot))++errors;
                sim.advance(w,float(i)/hz,foot);
                checkLids(sim);
                const auto& target=sim.items[k];
                shift=max(shift,(target.p-bin.p).len());
                peak=max(peak,target.lid);
                if(target.lid>0){
                    if(first<0)first=i;
                    last=i;
                }
                if(target.lid<0||target.lid>.075f)++errors;
                roll=max(roll,fabsf(target.roll));
                for(size_t j=0;j<sim.items.size();j++){
                    auto& a=sim.items[j];
                    if(!w.clear(a.p,a.radius)||fabsf(sim.support(w,a.p,a,a.axis)-a.lift)>.001f)++errors;
                    if(j>=3)continue;
                    for(size_t l=j+1;l<sim.items.size();l++){
                        auto& b=sim.items[l];V v=b.axis*b.reach();
                        nearestGap=min(nearestGap,(a.p-nearest(a.p,b.p-v,b.p+v)).len()-a.radius-b.radius);
                    }
                }
            }
            for(auto& a:sim.items)if(a.active||a.hop)++errors;
            if(sim.items[k].lid||sim.items[k].lidRate)++errors;
            if(!side&&peak>.001f)++raised;
            if(!side&&pace>5&&peak<.025f)++errors;
            if(!side&&pace>5&&(last-first<.06f*hz||last-first>.35f*hz))++errors;
            lift=max(lift,peak);
            ++drills;
            least=min(least,shift);
            if(!side)spin=min(spin,roll);
        }
    }
    if(least<.07f||nearestGap<0||spin<.20f||drills!=54||raised!=18)++errors;
    std::cout<<"Hinged lids "<<raised<<" peak "<<lift<<" rad\n";
    // Two glancing pushes can wedge a sack between the two bins even
    // when the first stroke has already come to rest. Sweep the full
    // circle, omitting starts inside a facade or other fixed obstacle.
    int pairs=0,blocked=0,shifts=0;
    float pairGap=10;
    for(int k=0;k<3;k++)for(int deg=0;deg<360;deg+=5){
        const auto& bin=group.items[k];
        V u=bin.axis*cosf(deg*rad)+bin.axis.left()*sinf(deg*rad);
        V start=bin.p-u*1.11f;
        if(!w.validSpawn(start)){++blocked;continue;}
        for(int hz:{30,60,120})for(float pace:{1.72f,5.36f}){
            Props sim=group;
            V foot=start;
            sim.advance(w,0,foot);
            float shift=0;
            for(int i=1;i<=7*hz;i++){
                float t=(i-1)/float(hz);
                float step=clamp(1.91f-pace*t,0.f,pace/hz);
                if(t>=2.25f)step=clamp(1.87f-pace*(t-2.25f),0.f,pace/hz);
                if((t>=1.2f&&t<2.2f)||(t>=3.45f&&t<4.45f))step=-1.6f/hz;
                foot=w.step(foot,u*step);
                if(!w.validSpawn(foot))++errors;
                sim.advance(w,i/float(hz),foot);
                checkLids(sim);
                shift=max(shift,(sim.items[k].p-bin.p).len());
                for(int j=0;j<3;j++){
                    const auto& a=sim.items[j];
                    if(!w.clear(a.p,a.radius))++errors;
                    for(size_t l=j+1;l<sim.items.size();l++){
                        const auto& b=sim.items[l];
                        V v=b.axis*b.reach();
                        pairGap=min(pairGap,(a.p-nearest(a.p,b.p-v,b.p+v)).len()-a.radius-b.radius);
                    }
                }
            }
            for(auto& a:sim.items)if(a.active||a.hop)++errors;
            if(shift>.07f)++shifts;
            ++pairs;
        }
    }
    if(pairs<900||shifts!=pairs||pairGap<0)++errors;
    std::cout<<"Bin repeat "<<pairs<<" blocked starts "<<blocked<<" shifted "<<shifts<<" gap "<<pairGap<<"\n";
    // Same impulse in both directions on the open drive. The wheels
    // spin only on longitudinal travel and must stop with the body.
    for(auto& sign:signs)if(sign.gap<.005f||sign.gap>1.f||w.validSpawn(sign.centre))++errors;
    std::cout<<"Passage warning gaps "<<signs[0].gap<<" "<<signs[1].gap<<"\n";
    int glides=0;
    for(const auto& c:lane.cuts)if(c.id==78||c.id==80){
        V origin=lane.kerb(c.s,c.side,2.38f);
        for(int hz:{30,60,120}){
            float distance[2]{};
            for(int side:{0,1}){
                Props sim;sim.floors=scene.floors;
                sim.items={group.items[0]};
                auto& a=sim.items.front();
                a.p=origin;a.lift=scene.support(w,origin);
                a.axis=lane.base.u.left();
                V toward=side?a.axis.left():a.axis;
                a.velocity=toward*1.85f;a.active=true;
                V observer=origin+lane.base.u*1.3f;
                sim.advance(w,0,observer);
                for(int j=1;j<=hz*2;++j){
                    sim.advance(w,float(j)/hz,observer);
                    if(!w.clear(a.p,a.radius)||fabsf(a.roll*.10f-dot(a.p-origin,a.axis))>.001f)++errors;
                }
                if(a.active||a.velocity.len()>.001f)++errors;
                distance[side]=dot(a.p-origin,toward);
                ++glides;
            }
            if(distance[0]<1.6f*distance[1]||distance[1]<.08f)++errors;
        }
    }
    if(glides!=12)++errors;
    std::cout<<"Passage bins "<<drills<<" travel "<<least<<" spin "<<spin
             <<" gap "<<nearestGap<<" glides "<<glides<<" errors "<<errors<<"\n";
    return !errors;
}

inline bool inspectServiceParcel(const World& w,const LooseItems& scene){
    using Props=LooseItems;
    const auto& deck=w.crowd->city;
    V start=deck.at(16.5f,1.09f),right=deck.right,out=-right.left();
    Props row;row.floors=scene.floors;
    for(auto& a:scene.items)
        if(a.type==Props::Crates||(a.type==Props::Carton&&(a.p-start).len()<.015f))row.items.push_back(a);
    if(row.items.size()!=5||row.items.back().type!=Props::Carton)return false;
    const auto& parcel=row.items.back();
    if(parcel.open||parcel.radius>.14f||fabsf(parcel.lift-deck.serviceTop-.001f)>.003f)return false;
    float gap=10,drop=0,travel=0;
    int errors=0,drills=0,shifted=0;
    for(int k=0;k<5;k++)for(float angle:{-55.f,-25.f,0.f,25.f,55.f,90.f}){
        V d=right*sinf(angle*rad)-out*cosf(angle*rad);
        V origin=row.items[k].p-d*1.02f;
        if(!w.validSpawn(origin))continue;
        for(int hz:{30,60,120})for(float speed:{1.72f,5.6f}){
            Props trial=row;
            V foot=origin;
            trial.advance(w,0,foot);
            float moved=0;
            for(int i=1;i<=hz*5;++i){
                float stride=clamp(1.5f-speed*(i-1)/hz,0.f,speed/hz);
                if(i>hz&&i<=2*hz)stride=-1.32f/hz;
                foot=w.step(foot,d*stride);
                trial.advance(w,float(i)/hz,foot);
                const auto& a=trial.items.back();
                moved=max(moved,(a.p-start).len());
                drop=max(drop,parcel.lift-a.lift);
                if(!w.validSpawn(foot))++errors;
                for(auto& b:trial.items){
                    if(!w.clear(b.p,b.radius)||fabsf(trial.support(w,b.p)-b.lift)>.001f)++errors;
                    if(b.type==Props::Crates)gap=min(gap,(b.p-a.p).len()-a.radius-b.radius);
                }
            }
            for(auto& b:trial.items)if(b.active||b.hop)++errors;
            if(moved>.08f)++shifted;
            travel=max(travel,moved);
            ++drills;
        }
    }
    if(drills<150||shifted<18||travel<.30f||drop<.024f||gap<-.0002f)++errors;
    std::cout<<"Service parcel "<<drills<<" shifted "<<shifted<<" travel "<<travel
             <<" drop "<<drop<<" gap "<<gap<<" errors "<<errors<<"\n";
    return !errors;
}

inline bool inspectCrates(const World& w,const LooseItems& scene){
    using Props=LooseItems;
    const auto& deck=w.crowd->city;
    Props row;row.floors=scene.floors;
    int tiers=0,steps=0,errors=0,drills=0;
    for(const auto& a:scene.items)if(a.type==Props::Crates){
        row.items.push_back(a);
        tiers+=a.tiers;
        if(fabsf(a.lift-(deck.serviceTop+.001f))>.002f)++errors;
    }
    if(row.items.size()!=4||tiers!=15)return false;
    // Both jambs must stay clear. No stack belongs under the pickup
    // window, on the mat or in front of the old inspection panel.
    for(const auto& a:row.items){
        V delta=a.p-deck.origin;
        float x=dot(delta,deck.right),depth=-dot(delta,deck.right.left());
        if(x-.191f<16.36f||x+.191f>17.69f||depth+.136f>deck.serviceFront||
           depth-.136f<deck.back)++errors;
    }
    if(fabsf(deck.feet(deck.at(18.23f,.75f))-deck.serviceTop)>.001f||
       deck.feet(deck.at(12.51f,.80f))>0||deck.feet(deck.at(15.07f,.80f))>0)++errors;
    float jump=0,least=10,room=10;
    // Cross the worn edge in both directions and check the adjacent mat.
    for(float x:{10.63f,11.48f,12.51f,13.29f,15.07f,16.62f,17.026f,17.432f,18.23f})for(int dir:{-1,1}){
        V before;
        float h=0;
        for(int i=0;i<=80;i++){
            float d=.69f+.025f*(dir==1?i:80-i);
            // Pass right of the pickup fan, keeping the original test
            // line across the lip in both directions.
            float bend=x==18.23f?.27f*clamp((1.14f-d)/.36f,0.f,1.f):0;
            V p=deck.at(x+bend,d);
            float y=levels::floor(w,levels::Layer::street,p);
            if(!w.validSpawn(p))++errors;
            if(i){
                jump=max(jump,fabsf(y-h));
                if((w.step(before,p-before)-p).len()>.003f)++errors;
                ++steps;
            }
            before=p;h=y;
        }
    }
    // Check the visible rims independently of the larger simulation bounds.
    auto separation=[](const Props::Item& a,const Props::Item& b){
        float best=-1.f;
        for(V n:{a.axis,a.axis.left(),b.axis,b.axis.left()}){
            float width=0;
            for(V axis:{a.axis,b.axis})
                width+=.135f*fabsf(dot(axis,n))+.190f*fabsf(cross(axis,n));
            best=max(best,fabsf(dot(a.p-b.p,n))-width);
        }
        return best;
    };
    for(int hz:{30,60,120})for(float speed:{1.72f,5.6f})for(size_t k=0;k<4;++k)
        for(float side:{-.55f,0.f,.55f}){
            Props sim=row;
            V inward=(deck.right.left()+deck.right*side).unit();
            V foot=row.items[k].p-inward*1.10f;
            sim.advance(w,0,foot);
            float travel=0;
            for(int i=1;i<=hz*5;++i){
                float run=clamp(1.25f-speed*(i-1)/hz,0.f,speed/hz);
                if(i>hz&&i<=2*hz)run=-1.15f/hz;
                foot=w.step(foot,inward*run);
                if(!w.validSpawn(foot))++errors;
                sim.advance(w,float(i)/hz,foot);
                for(size_t j=0;j<4;++j){
                    const auto& a=sim.items[j];
                    if(!w.clear(a.p,a.radius)||fabsf(sim.support(w,a.p)-a.lift)>.001f)++errors;
                    for(size_t l=0;l<j;++l)room=min(room,separation(a,sim.items[l]));
                }
                travel=max(travel,(sim.items[k].p-row.items[k].p).len());
            }
            least=min(least,travel);
            for(const auto& a:sim.items)if(a.active||a.hop)++errors;
            ++drills;
        }
    if(drills!=72||room<0||least<.12f||jump>.009f)++errors;
    std::cout<<"City crates "<<tiers<<" steps "<<steps<<" jump "<<jump<<" pushes "<<drills
             <<" travel "<<least<<" gap "<<room<<" errors "<<errors<<"\n";
    return !errors;
}

inline bool inspectFolded(const World& w,const LooseItems& scene){
    using Props=LooseItems;
    auto found=std::find_if(scene.items.begin(),scene.items.end(),
        [](const auto& a){return a.type==Props::Folded;});
    if(found==scene.items.end())return false;
    int errors=0,trials=0,fallen=0,arrested=0,moved=0;
    float gap=10.f;
    Props local;
    local.floors=scene.floors;
    local.items.push_back(*found);
    for(const auto& b:scene.items)if(&b!=&*found&&(b.p-found->p).len()<4.f)local.items.push_back(b);
    for(int hz:{30,60,120})for(float speed:{1.72f,5.4f})for(int j=0;j<32;j++){
        float angle=pi*j/16;
        V d=found->axis*cosf(angle)+found->axis.left()*sinf(angle);
        V start=found->p-d*.67f;
        bool valid=true;
        for(int k=0;k<=56;k++){
            V p=start+d*(k*.02f);
            if(!w.validSpawn(p)||!w.clear(p,.29f)){valid=false;break;}
        }
        if(!valid)continue;
        Props sim=local;
        float peak=0;
        for(int frame=0;frame<=3*hz;frame++){
            float t=frame/float(hz);
            sim.advance(w,t,start+d*min(speed*t,1.12f));
            const auto& a=sim.items.front();
            peak=max(peak,a.lean);
            V span=a.axis*a.reach();
            for(int k=-4;k<=4;k++)if(!w.clear(a.p+span*(k*.25f),a.radius))++errors;
            for(size_t i=1;i<sim.items.size();i++){
                const auto& b=sim.items[i];
                V p=nearest(b.p,a.p-span,a.p+span);
                gap=min(gap,(b.p-p).len()-b.radius-a.radius);
            }
        }
        const auto& a=sim.items.front();
        if(a.active||a.hop||a.fallRate||fabsf(a.lift-sim.support(w,a.p,a,a.axis))>.0011f)++errors;
        if(a.lean==pi*.5f)++fallen;
        else if(a.lean!=0)++errors;
        else if(peak>.04f)++arrested;
        if((a.p-found->p).len()>.05f)++moved;
        ++trials;
    }
    if(trials<36||fallen<6||moved<30||gap<0)++errors;
    std::cout<<"Folded packing "<<trials<<" moved "<<moved<<" fallen "<<fallen
             <<" stopped "<<arrested<<" gap "<<gap<<" errors "<<errors<<"\n";
    return errors==0;
}

inline bool inspectDrum(const World& w,const LooseItems& scene){
    using Props=LooseItems;
    const auto& deck=w.crowd->city;
    auto found=std::find_if(scene.items.begin(),scene.items.end(),
        [](const auto& a){return a.type==Props::Drum;});
    if(found==scene.items.end()||(found->p-deck.at(18.50f,.68f)).len()>.002f||
       fabsf(found->lift-deck.serviceTop)>.004f)return false;
    int errors=0,moved=0,fallen=0,rolled=0,dropped=0,trials=0;
    V out=-deck.right.left();
    // On the combined map walk straight up to the appliance. This also
    // exercises the former walking line before it bends around the corner.
    bool fan=!w.clear(deck.at(17.98f,.51f),.04f);
    if(fan){
        V q=deck.at(17.98f,1.38f);
        for(int k=0;k<44;k++)q=w.step(q,-out*.02f);
        if((q-deck.at(17.98f,.801f)).len()>.007f||!w.clear(q,.289f))++errors;
    }
    Props local;
    local.floors=scene.floors;
    local.items.push_back(*found);
    for(const auto& b:scene.items)if(&b!=&*found&&(b.p-found->p).len()<4.f)local.items.push_back(b);
    float gap=10.f;
    for(int hz:{30,60,120})for(float speed:{1.72f,5.4f})for(int j=0;j<24;j++){
        float angle=pi*j/12;
        V d=out*cosf(angle)+deck.right*sinf(angle),p=found->p-d*.70f;
        if(!w.validSpawn(p))continue;
        Props sim=local;
        float peak=0,turn=0,drop=0;
        for(int frame=0;frame<=4*hz;frame++){
            float t=frame/float(hz);
            if(frame)p=w.step(p,d*clamp(1.34f-speed*(frame-1)/hz,0.f,speed/hz));
            float roll=sim.items.front().roll;
            sim.advance(w,t,p);
            const auto& a=sim.items.front();
            if(a.lean==pi*.5f)turn+=fabsf(a.roll-roll);
            peak=max(peak,a.lean);
            drop=max(drop,a.hop);
            V span=a.axis*a.reach();
            for(int k=-4;k<=4;k++)if(!w.clear(a.p+span*(k*.25f),a.radius))++errors;
            for(size_t i=1;i<sim.items.size();i++){
                const auto& b=sim.items[i];
                V q=nearest(b.p,a.p-span,a.p+span);
                gap=min(gap,(b.p-q).len()-b.radius-a.radius);
            }
        }
        const auto& a=sim.items.front();
        if(a.active||a.hop||a.fallRate||fabsf(a.lift-sim.support(w,a.p,a,a.axis))>.0011f)++errors;
        if(speed<2&&peak>0)++errors;
        if(a.lean==pi*.5f)++fallen;
        else if(a.lean!=0)++errors;
        if(turn>.05f)++rolled;
        if(drop>.012f)++dropped;
        if((a.p-found->p).len()>.05f)++moved;
        ++trials;
    }
    // A head-on run can topple a drum without rolling it. Give the
    // fallen drum an independent lateral push on the clear pavement.
    int sideRolls=0;
    for(int hz:{30,60,120})for(float sign:{-1.f,1.f}){
        Props sim=local;
        auto& a=sim.items.front();
        V start=deck.at(18.50f,2.53f),d=deck.right*sign;
        a.p=start;
        a.lean=pi*.5f;
        a.lift=sim.support(w,a.p,a,a.axis);
        V p=start-d*.72f;
        if(!w.validSpawn(p))++errors;
        for(int i=0;i<=hz*3;i++){
            if(i&&i<=hz)p=w.step(p,d*(1.72f/hz));
            sim.advance(w,i/float(hz),p);
            if(!w.clear(a.p,a.radius))++errors;
        }
        float travel=dot(a.p-start,d);
        if(a.active||travel<.25f||fabsf(fabsf(a.roll)*a.radius-travel)>.035f)++errors;
        else ++sideRolls;
    }
    if(trials<36||fallen<3||sideRolls!=6||moved<30||dropped<3||gap<0)++errors;
    std::cout<<"Pickup drum "<<trials<<" moved "<<moved<<" fallen "<<fallen
             <<" rolled "<<rolled<<" side rolls "<<sideRolls<<" dropped "<<dropped
             <<" gap "<<gap<<" fan "<<fan<<" errors "<<errors<<"\n";
    return errors==0;
}

// Exercise the east side of the blue meter with the occupied ramp
// approach and the actual kerb. Use a fresh copy for each direction.
inline bool inspectTowerBin(const World& w,const LooseItems& scene,const northshops::Lane& lane){
    using Props=LooseItems;
    northshops::TowerBin site(lane);
    Props group;group.floors=scene.floors;
    for(auto& a:scene.items)if((a.p-site.bin).len()<1.22f)group.items.push_back(a);
    if(group.items.size()!=4||group.items[0].type!=Props::WheelBin||group.items[0].color!=site.lid||
       group.items[1].type!=Props::Sack||group.items[2].type!=Props::Wrapping||
       group.items[3].type!=Props::Leaflet)return false;
    V places[]={site.bin,site.sack,site.wrap,site.scrap};
    int errors=0,drills=0,opened=0,fallen=0,flown=0;
    float spin=0,spare=10,gap=10;
    int moved[4]{};
    for(int i=0;i<4;i++){
        const auto& item=group.items[i];
        if((item.p-places[i]).len()>.002f)++errors;
        float s=lane.along(item.p);
        float depth=dot(lane.kerb(s,-1)-item.p,lane.base.u.left());
        spare=min(spare,min(depth-.10f,1.50f-depth-.29f)-item.radius);
    }
    if(!w.clear(site.bin,.423f)||spare<.06f)++errors;
    // A leftover static shell can be picked up as the floor even after
    // removing its collision segment. Check all four contacts at rest.
    const auto& parked=group.items[0];
    V stop=lane.kerb(northshops::towerStop,-1,-.209f);
    V cabinet=lane.kerb(northshops::towerMeter,-1,.65f);
    V rail=cabinet+site.out*.314f;
    float baseGap=(parked.p-cabinet).len();
    if(!parked.paperLabel||baseGap<.64f||baseGap>.72f||
       w.clear(rail,.045f)||w.clear(cabinet,.045f))++errors;
    int studs=0,repair=0;
    for(auto& [key,b]:w.batches){
        if((b.center-stop).len()>50.f)continue;
        for(auto& a:b.vert){
            V p=a.p.flat();
            if(a.color==Paint{0xe9af26,CarPaint}.code()&&(p-stop).len()<.42f)++studs;
            if(a.color==Paint{0x9d9893,Granite}.code()&&(p-stop).len()<1.3f){
                float d=dot(p-stop,site.out);
                if(d<-.175f||d>.271f||fabsf(a.p.y-w.ground(p)-.009f)>.001f)++errors;
                ++repair;
            }
        }
    }
    // At the end of the last stall, sample the whole rubber face.
    // It must not float on the old kerb, hit a parked car or cross
    // the garage cut. Keep both the cabinet and front hoop solid.
    int probes=0;
    for(int i=-7;i<=7;i++){
        V p=stop+site.out.left()*(i*.05f);
        float h=scene.support(w,p);
        if(h<.115f||h>.133f||w.pixel(p).asphalt<128||!w.clear(p,.103f))++errors;
        for(auto& cut:lane.cuts)if(cut.id==93&&cut.contains(lane.along(p),-1,.43f))++errors;
        ++probes;
    }
    if(studs!=72||repair!=64)++errors;
    std::cout<<"Tower curb stop "<<probes<<" reflector vertices "<<studs
             <<" repair "<<repair<<" meter to bin "<<baseGap<<"\n";
    float air=0;
    for(float sign:{-1.f,1.f}){
        V side=parked.axis.left()*sign;
        auto contact=[&](V p,float h){
            float delta=parked.lift+h-scene.support(w,p);
            if(delta<-.001f)++errors;
            air=max(air,delta);
        };
        contact(parked.p+side*.232f-parked.axis*.146f,.003f);
        contact(parked.p+side*.158f+parked.axis*.144f,.001f);
    }
    if(air>.012f||parked.lift>.05f)++errors;
    for(int k=0;k<4;k++)for(int side=0;side<8;side++){
        float angle=pi*side*.25f;
        V d=site.out*cosf(angle)+site.out.left()*sinf(angle);
        V start=places[k]-d*.97f;
        if(!w.validSpawn(start))continue;
        for(int hz:{30,60,120})for(float speed:{1.72f,5.4f}){
            auto sim=group;
            sim.advance(w,0,start);
            V foot=start;
            float lid=0,lean=0,hop=0,shift=0;
            for(int i=1;i<=hz*5;i++){
                float dx=clamp(1.42f-(i-1)*speed/hz,0.f,speed/hz);
                if(i>hz&&i<=hz*2)dx=-1.12f/hz;
                foot=w.step(foot,d*dx);
                sim.advance(w,float(i)/hz,foot);
                if(!w.validSpawn(foot))++errors;
                auto& bin=sim.items[0];
                spin=max(spin,fabsf(bin.roll));
                lid=max(lid,bin.lid);
                lean=max(lean,sim.items[1].lean);
                hop=max(hop,sim.items[2].hop);
                shift=max(shift,(sim.items[k].p-places[k]).len());
                for(auto& a:sim.items){
                    if(!w.clear(a.p,a.radius))++errors;
                    if(&a==&bin||(a.type==Props::Wrapping&&a.hop>.16f))continue;
                    V r=a.axis*a.reach();
                    gap=min(gap,(bin.p-nearest(bin.p,a.p-r,a.p+r)).len()-bin.radius-a.radius);
                }
            }
            for(auto& a:sim.items)if(a.active||a.hop||a.lid||a.lidRate)++errors;
            if(shift>.08f)++moved[k];
            if(lid>.001f)++opened;
            if(lean>1.5f)++fallen;
            if(hop>.025f)++flown;
            ++drills;
        }
    }
    for(int count:moved)if(count<3)++errors;
    if(drills<144||opened<3||fallen<3||flown<3||spin<.5f||gap<0)++errors;
    std::cout<<"Tower bin drills "<<drills<<" moved "<<moved[0]<<"/"<<moved[1]<<"/"<<moved[2]<<"/"<<moved[3]
             <<" lid "<<opened<<" sack "<<fallen<<" wrap "<<flown<<" spin "<<spin
             <<" spare "<<spare<<" gap "<<gap<<" support "<<parked.lift<<" air "<<air<<" errors "<<errors<<"\n";
    return !errors;
}

inline bool inspectSigns(const World& w,const LooseItems& scene){
    using Props=LooseItems;
    jiseong::Street road(w);
    int boards=0,cones=0,markers=0,tests=0,fell=0,slid=0,errors=0;
    int awning=0,awningWalk=0,awningFall=0,awningTrials=0;
    float laneGap=10;
    for(const auto& sign:scene.items)if(sign.type==Props::AFrame||sign.type==Props::Cone||sign.type==Props::Marker){
        boards+=sign.type==Props::AFrame;
        cones+=sign.type==Props::Cone;
        markers+=sign.type==Props::Marker;
        int first=tests,down=fell,slow=slid;
        float station=road.along(sign.p);
        bool bank=sign.type==Props::AFrame&&sign.paperLabel;
        if(bank){
            const auto& pts=w.find(116).pts;
            V wall=pts[2]-pts[1],along=wall.unit(),out=-along.left();
            V bay=pts[1]+wall*.375f;
            float t=dot(sign.p-bay,along),offset=dot(sign.p-bay,out);
            if(fabsf(t+2.565f)>.01f||offset<1.45f||offset>1.51f||
               !w.clear(sign.p,sign.radius+.085f))++errors;
            Props preview;
            preview.items.push_back(sign);
            Batch mesh;
            preview.draw(w,mesh,sign.p);
            int dots=0,feet=0;
            float bottom=99;
            for(auto& v:mesh.vert){
                float y=v.p.y-w.ground(v.p.flat())-sign.lift;
                bottom=min(bottom,y);
                if(v.color==sign.color)++dots;
                if(v.color==0x4d4948&&fabsf(y)<.009f)++feet;
            }
            if(dots!=8||feet!=8||fabsf(bottom)>.009f)++errors;
            std::cout<<"Awning board face "<<dots<<" feet "<<feet<<" foot "<<bottom
                     <<" triangles "<<mesh.idx.size()/3<<" errors "<<errors<<"\n";
        }else{
            float gap=station<78?road.width(station)-7.19f:1.45f;
            laneGap=min(laneGap,(sign.p-road.edge(station,-gap)).len()-sign.radius-.96f);
            if(fabsf(station-75.5f)<2.95f)++errors;
        }
        if(!w.validSpawn(sign.p)||sign.lift>.054f)++errors;
        if(sign.tapered()){
            // The wide base and the narrow end must both reach the ground
            // after falling. A horizontal centreline leaves the tip floating.
            Props flat;
            flat.items.push_back(sign);
            flat.items.back().lean=pi*.5f;
            Batch model;
            flat.draw(w,model,sign.p);
            float low[2]={10,10};
            for(auto& v:model.vert){
                V p=v.p.flat();
                float along=dot(p-sign.p,sign.axis);
                if(fabsf(along)<sign.halfHeight*.75f)continue;
                int end=along>0;
                low[end]=min(low[end],v.p.y-w.ground(p)-sign.lift);
            }
            for(float height:low)if(fabsf(height)>.007f)++errors;
        }
        for(int hz:{30,60,120})for(float speed:{1.72f,5.4f})for(int k=0;k<12;k++){
            V d=sign.axis*cosf(pi*k/6)+sign.axis.left()*sinf(pi*k/6);
            V p=sign.p-d*.61f;
            if(!w.validSpawn(p))continue;
            Props sim;
            sim.floors=scene.floors;
            sim.items.push_back(sign);
            for(auto& b:scene.items)if(&b!=&sign&&(b.p-sign.p).len()<4)sim.items.push_back(b);
            sim.advance(w,0,p);
            for(int frame=1;frame<=hz*3;frame++){
                float t=frame/float(hz);
                float dx=clamp(1.18f-speed*(t-1.f/hz),0.f,speed/hz);
                p=w.step(p,d*dx);
                sim.advance(w,t,p);
                auto& a=sim.items.front();
                V span=a.axis*a.reach();
                for(int i=-4;i<=4;i++)if(!w.clear(a.p+span*(i*.25f),a.radius))++errors;
                if(!w.validSpawn(p)||fabsf(a.lift-sim.support(w,a.p,a,a.axis))>.002f)++errors;
            }
            auto& a=sim.items.front();
            if(a.lean>1.56f){
                ++fell;
                if(speed<2||(a.type==Props::AFrame&&a.legSpread()>.04f))++errors;
            }else if(speed<2&&(a.p-sign.p).len()>.08f)++slid;
            tests++;
        }
        if(tests==first||fell==down||slid==slow)++errors;
        if(bank){
            ++awning;
            awningWalk+=slid-slow;awningFall+=fell-down;awningTrials+=tests-first;
            if(slid==slow||fell==down||tests-first<24)++errors;
        }
        std::cout<<(bank?"Awning sign":"Verge sign")<<" at "<<station<<" tests "<<tests-first<<" slid "<<slid-slow
                 <<" fallen "<<fell-down<<" lift "<<sign.lift<<" errors "<<errors<<"\n";
    }
    std::cout<<"A-frame boards "<<boards<<" cones "<<cones<<" markers "<<markers<<" trials "<<tests<<" slid "<<slid
             <<" fallen "<<fell<<" lane gap "<<laneGap<<" errors "<<errors<<"\n";
    return awning==1&&boards==4&&cones==1&&markers==1&&tests-awningTrials>=180&&
           slid-awningWalk>=45&&fell-awningFall>=15&&laneGap>0&&errors==0;
}
inline bool inspectFallenPost(const World& w,const LooseItems& scene){
    using Props=LooseItems;
    northshops::Lane lane(w);
    int fixed=0,found=0,tests=0,moved=0,turned=0,errors=0;
    float minGap=10,low=10,high=-10;
    for(auto& c:lane.cuts)if(c.id==92||c.id==94){
        auto pinned=[&](float x){
            V p=lane.kerb(c.s+x,c.side,-1.45f);
            for(auto& b:w.barriers)if((p-b.a).len()<.002f&&fabsf(b.r-.075f)<.001f)++fixed;
        };
        if(c.id==94){
            for(float x:{1.01f,2.43f})pinned(-c.half-x);
            continue;
        }
        for(float x:{1.441f,2.63f})pinned(c.half+x);
        int road=0,paving=0;
        for(auto& [key,b]:w.batches)if(b.detail==2){
            for(auto& v:b.vert){
                if(v.color!=Paint(0xb0ada8,Granite).code()&&v.color!=Paint(0xc4c3bd,Granite).code())continue;
                V p=v.p.flat();
                float s=lane.along(p),d=dot(p-lane.kerb(s,c.side),lane.base.u.left());
                if(fabsf(s-c.s)>2.35f||fabsf(d)>2)continue;
                float h=v.p.y-w.ground(p);
                if(d<-.64f&&fabsf(h-.014f)<.001f)++road;
                else if(d>.15f&&fabsf(h-.033f)<.001f)++paving;
                else ++errors;
            }
        }
        std::cout<<"Suseong fleck vertices "<<road<<"/"<<paving<<"\n";
        if(road!=256||paving!=140)++errors;
        for(auto& sign:scene.items)if(sign.type==Props::Delineator){
            ++found;
            V u=lane.frame(c.s).u;
            if(sign.lean<1.56f||dot(sign.axis,u.left())>-.94f)++errors;
            Props model;model.items={sign};
            for(float dist:{0.f,9.f}){
                Batch m;
                model.draw(w,m,sign.p+u*dist);
                float foot[2]={10,10};
                for(auto& v:m.vert){
                    V p=v.p.flat();
                    float s=dot(p-sign.p,sign.axis);
                    if(fabsf(s)<.245f)continue;
                    foot[s>0]=min(foot[s>0],v.p.y-w.ground(p)-sign.lift);
                }
                for(float dy:foot){
                    low=min(low,dy);high=max(high,dy);
                    if(fabsf(dy)>.008f)++errors;
                }
            }
            for(int hz:{30,60,120})for(float speed:{1.72f,5.4f})for(int i=0;i<12;i++){
                V d=u*cosf(i*pi/6)+u.left()*sinf(i*pi/6);
                V p=sign.p-d*.94f;
                if(!w.validSpawn(p)||!w.clear(p,.30f))continue;
                Props sim;sim.floors=scene.floors;sim.items={sign};
                auto& a=sim.items[0];
                sim.advance(w,0,p);
                for(int k=1;k<=hz*4;k++){
                    p=w.step(p,d*clamp(1.53f-speed*(k-1)/hz,0.f,speed/hz));
                    sim.advance(w,k/float(hz),p);
                    if(!w.validSpawn(p)||fabsf(a.lift-sim.support(w,a.p,a,a.axis))>.002f)++errors;
                    V span=a.axis*a.reach();
                    for(int j=-4;j<=4;j++){
                        V q=a.p+span*(j*.25f);
                        if(!w.clear(q,a.radius))++errors;
                        float gap=lane.along(q)-c.s-1.64f-1.03f-a.radius;
                        minGap=min(minGap,gap);
                    }
                }
                if(a.active||a.hop>0||!std::isfinite(a.p.x+a.p.z+a.axis.x))++errors;
                if((a.p-sign.p).len()>.09f)moved++;
                if(dot(a.axis,sign.axis)<.98f)turned++;
                ++tests;
            }
        }
    }
    std::cout<<"Suseong fixed "<<fixed<<" loose "<<found<<" trials "<<tests
             <<" moved "<<moved<<" turned "<<turned<<" height "<<low<<"/"<<high
             <<" lane gap "<<minGap<<" errors "<<errors<<"\n";
    return fixed==4&&found==1&&tests>=24&&moved>=12&&turned>0&&minGap>0&&errors==0;
}
inline bool inspectStationVerge(const World& w,const LooseItems& scene){
    using Props=LooseItems;
    jiseong::Street road(w);
    V u=(road.edge(50)-road.edge(49)).unit();
    const V fence=road.edge(49.59f,4.54f),back=road.edge(49.59f,17.78f);
    const V lane=road.edge(jiseong::fireLanes[4]),end=road.edge(jiseong::fireLanes[4],18.5f);
    Props sim;
    sim.floors=scene.floors;
    vector<Props::Item> group;
    int tests=0,errors=0,lost=0,spills=0,slides=0,falls=0;
    float drive=99,rail=99;
    auto& wall=w.find(79).pts;
    if(wall.size()!=4)return false;
    V dir=(wall[1]-wall[0]).unit();
    for(V want:{road.edge(49.107f,5.31f),road.edge(50.038f,4.864f),wall[0]+dir*.72f-dir.left()*.495f}){
        auto before=group.size();
        for(auto& item:scene.items)if((item.p-want).len()<.034f)group.push_back(item);
        if(group.size()!=before+1)++lost;
    }
    if(lost||group[0].type!=Props::Sack||group[1].type!=Props::Sack||
       group[2].type!=Props::Carton||!group[2].open){
        std::cout<<"Station verge missing "<<lost<<" placed "<<group.size()<<"\n";
        return false;
    }
    const auto& carton=group.back();
    float gap=(carton.p-nearest(carton.p,wall[0],wall[1])).len()-carton.radius;
    if(gap<.17f||gap>.27f)++errors;
    for(size_t index=0;index<group.size();++index){
        auto& a=group[index];
        int moved=0;
        for(int hz:{30,60,120})for(float speed:{1.72f,5.4f})for(int k=0;k<12;++k){
            V d=u*cosf(k*pi/6)+u.left()*sinf(k*pi/6);
            V p=a.p-d*.69f;
            if(!w.validSpawn(p)||!w.clear(p,.30f))continue;
            sim.items=group;
            sim.last=-1;
            sim.advance(w,0,p);
            for(int i=1;i<=4*hz;++i){
                p=w.step(p,d*clamp(1.17f-speed*(i-1)/hz,0.f,speed/hz));
                sim.advance(w,i/float(hz),p);
                if(!w.validSpawn(p))++errors;
                for(auto& item:sim.items){
                    auto q=item.p;
                    if(!w.clear(q,item.radius)||!std::isfinite(q.x+q.z+item.lean+item.hop))++errors;
                    for(float f:{-1.f,0.f,1.f}){
                        V tip=q+item.axis*(item.reach()*f);
                        drive=min(drive,(tip-nearest(tip,lane,end)).len()-item.radius-1.31f);
                        rail=min(rail,(tip-nearest(tip,fence,back)).len()-item.radius-.155f);
                    }
                }
            }
            auto& hit=sim.items[index];
            if(sim.items.size()>4||hit.active||hit.hop>0)++errors;
            if((hit.p-a.p).len()>.065f){
                ++moved;
                if(speed<2)++slides;
            }
            if(hit.lean>1.56f&&speed>2&&hit.type==Props::Sack)++falls;
            if(sim.items.size()==4&&sim.items.back().type==Props::Wrapping&&hit.spilled)++spills;
            if(fabsf(hit.lift-sim.support(w,hit.p,hit,hit.axis))>.002f)++errors;
            ++tests;
        }
        if(moved<9)++errors;
    }
    std::cout<<"Station verge pushes "<<tests<<" walking "<<slides<<" tips "<<falls
             <<" spills "<<spills<<" drive "<<drive<<" fence "<<rail<<" errors "<<errors<<"\n";
    return !errors&&tests>=72&&slides>=9&&falls>=6&&spills>=3&&drive>.09f&&rail>-.001f;
}

inline bool inspectHotelBag(const World& w,const LooseItems& scene){
    hanbit::Street street(w);
    auto& side=street.arms[0];
    V u=side.road.u,spot=side.at(street.hotel-5.68f,1,5.43f);
    int tests=0,slides=0,tips=0,errors=0,found=0;
    for(auto& a:scene.items)if(a.type==LooseItems::Sack&&(a.p-spot).len()<.04f){
        found++;
        if(a.lift<.020f||a.lift>.086f)++errors;
        for(int hz:{30,60,120})for(float speed:{1.72f,5.4f}){
            for(int k=0;k<12;k++){
                V d=u*cosf(k*pi/6)+u.left()*sinf(k*pi/6);
                V p=a.p-d*.67f;
                if(!w.validSpawn(p)||!w.clear(p,.30f))continue;
                LooseItems sim;
                sim.floors=scene.floors;
                sim.items={a};
                sim.advance(w,0,p);
                auto& bag=sim.items[0];
                for(int i=1;i<=hz*4;i++){
                    p=w.step(p,d*clamp(1.16f-speed*(i-1)/hz,0.f,speed/hz));
                    sim.advance(w,i/float(hz),p);
                    if(!w.clear(bag.p,bag.radius)||!w.validSpawn(p)||
                       fabsf(bag.lift-sim.support(w,bag.p,bag,bag.axis))>.002f)++errors;
                }
                if(bag.active||bag.hop>0||!std::isfinite(bag.lean+bag.p.x+bag.p.z))++errors;
                if(speed<2&&(bag.p-a.p).len()>.08f)slides++;
                if(bag.lean>1.56f&&speed>2)tips++;
                tests++;
            }
        }
    }
    std::cout<<"Hotel sack "<<found<<" trials "<<tests<<" slid "<<slides
             <<" fell "<<tips<<" errors "<<errors<<"\n";
    return found==1&&tests>=18&&slides>=3&&tips>=3&&!errors;
}
inline bool inspectSackContact(const World& w,const LooseItems& scene){
    int count=0,samples=0,errors=0;
    float tallest=0,shortest=10,low=10,high=-10,reach=0;
    LooseItems bag;
    Batch b;
    for(auto& start:scene.items)if(start.type==LooseItems::Sack){
        ++count;
        bag.items={start};
        auto& a=bag.items.front();
        for(int i=0;i<=12;i++)for(int j=0;j<8;j++)for(int lod=0;lod<2;lod++){
            a.lean=i*pi/24;
            a.roll=j*pi/4;
            a.velocity=i>0&&i<12?a.axis*1.6f:V{};
            b.vert.clear();b.idx.clear();
            bag.draw(w,b,a.p+a.axis*(lod?9.f:0.f));
            float base=10,top=-10;
            V d=a.axis*a.reach();
            for(auto& v:b.vert){
                V p=v.p.flat();
                float h=v.p.y-w.ground(p)-a.lift;
                if(!std::isfinite(h))++errors;
                base=min(base,h);
                top=max(top,h);
                reach=max(reach,(p-nearest(p,a.p-d,a.p+d)).len()-a.radius);
            }
            low=min(low,base);high=max(high,base);
            if(i==0){tallest=max(tallest,top);shortest=min(shortest,top);}
            if(b.vert.empty()||b.vert.size()>(lod?480:960)||base<-.005f||base>.006f)++errors;
            samples++;
        }
    }
    std::cout<<"Soft bags "<<count<<" poses "<<samples<<" contact "<<low<<"/"<<high
             <<" height "<<shortest<<"/"<<tallest<<" overhang "<<reach<<" errors "<<errors<<"\n";
    return count>=3&&tallest-shortest>.10f&&reach<.035f&&errors==0;
}
inline bool inspectRankParcels(const World& w,const LooseItems& scene,const northshops::Lane& lane){
    using Props=LooseItems;
    northshops::TaxiRank rank(lane);
    V u=rank.line.u;
    Props sim;
    sim.floors=scene.floors;
    vector<Props::Item> group;
    for(V p:{rank.at(14.04f,1.116f),rank.at(14.085f,.493f),rank.at(12.63f,.968f),rank.at(12.635f,.418f)})
        for(auto& a:scene.items)if((a.p-p).len()<.02f)group.push_back(a);
    if(group.size()!=4||group[0].type!=Props::Carton||group[1].type!=Props::Carton||
       !group[0].open||group[1].open||group[2].type!=Props::Cardboard||group[3].type!=Props::Folded){
        std::cout<<"Rank parcels placed "<<group.size()<<" expected 4\n";
        return false;
    }
    int trials=0,errors=0,walking=0,running=0,sheets=0,falls=0;
    float access=99,room=99;
    float flex=0,exitHeight=0,overhang=-10,heights[2]{};
    int forward=0,reverse=0;
    auto& pack=group[3];
    if(pack.lean<.13f||pack.lean>.16f||dot(pack.axis,u)>-.9f)++errors;
    sim.items=group;
    for(int i=0;i<=120;++i)sim.advance(w,i/60.f,rank.at(12.6f,2.f));
    auto& rest=sim.items[3];
    if(rest.active||rest.lean!=pack.lean||(rest.p-pack.p).len()>.0001f)++errors;
    sim.items={pack};
    Batch binding;
    sim.draw(w,binding,pack.p+u);
    float bottom=99;
    for(const auto& v:binding.vert){
        V p=v.p.flat(),arm=pack.axis*pack.reach();
        if((p-nearest(p,pack.p-arm,pack.p+arm)).len()>pack.radius+.001f)++errors;
        bottom=min(bottom,v.p.y-w.ground(p)-pack.lift);
    }
    if(fabsf(bottom)>.005f)++errors;
    for(int n:{0,1})for(float distance:{0.f,9.f})for(float angle:{-.06f,0.f,.23f}){
        auto a=group[n];
        if(a.tiers!=2)++errors;
        if(a.open)a.lid=angle;
        sim.items={a};
        Batch b;
        sim.draw(w,b,a.p+u*distance);
        float bottom=10,top=0;
        for(auto& v:b.vert){
            V p=v.p.flat();
            float h=v.p.y-w.ground(p)-a.lift;
            if(!std::isfinite(h+p.x+p.z))++errors;
            bottom=min(bottom,h);top=max(top,h);
            overhang=max(overhang,(p-a.p).len()-a.radius);
        }
        if(b.vert.empty()||fabsf(bottom)>.005f||top<(a.open?.65f:.40f)||top>.76f)++errors;
        heights[n]=max(heights[n],top);
    }
    for(size_t n=0;n<group.size();++n){
        auto& a=group[n];
        for(float t:{11.57f,13.35f})
            access=min(access,fabsf(rank.along(a.p)-t)-.09f-.30f-a.radius-a.reach()*fabsf(dot(a.axis,u)));
        access=min(access,1.86f-.42f-rank.inset(a.p)-a.radius-a.reach()*fabsf(cross(a.axis,u)));
        int moved=0;
        for(int hz:{30,60,120})for(float speed:{1.72f,5.4f})for(int k=0;k<12;++k){
            V d=u*cosf(k*pi/6)+u.left()*sinf(k*pi/6);
            V p=a.p-d*.74f;
            if(!w.validSpawn(p)||!w.clear(p,.30f))continue;
            sim.items=group;
            sim.last=-1;
            sim.advance(w,0,p);
            float least=pack.lean,most=pack.lean;
            for(int i=1;i<=4*hz;++i){
                p=w.step(p,d*clamp(1.17f-speed*(i-1)/hz,0.f,speed/hz));
                sim.advance(w,i/float(hz),p);
                least=min(least,sim.items[3].lean);
                most=max(most,sim.items[3].lean);
                if(!w.validSpawn(p))++errors;
                flex=max(flex,sim.items[0].lid);
                if(sim.items[1].lid||sim.items[1].lidRate||fabsf(sim.items[0].lid)>.24f)++errors;
                if(sim.items.size()>group.size())exitHeight=max(exitHeight,sim.items.back().hop);
                for(size_t j=0;j<sim.items.size();++j){
                    auto& item=sim.items[j];
                    if(!w.clear(item.p,item.radius)||!std::isfinite(item.p.x+item.p.z+item.hop))++errors;
                    if(j>=group.size())continue;
                    V arm=item.axis*item.reach();
                    if(!w.clear(item.p-arm,item.radius)||!w.clear(item.p+arm,item.radius))++errors;
                    for(size_t l=0;l<j;++l){
                        const auto& b=sim.items[l];
                        V foot=nearest(b.p,item.p-arm,item.p+arm);
                        room=min(room,(foot-b.p).len()-item.radius-b.radius);
                    }
                }
            }
            for(auto& item:sim.items)if(item.active||item.hop>0||item.lid||item.lidRate||
                fabsf(item.lift-sim.support(w,item.p,item,item.axis))>.002f)++errors;
            if((sim.items[n].p-a.p).len()>.065f){
                ++moved;
                if(speed<2)++walking;else ++running;
            }
            if(sim.items[3].lean>1.56f)++falls;
            if(n==3){
                if(dot(d,pack.axis)>.6f&&most>pack.lean+.12f)++forward;
                if(dot(d,pack.axis)<-.6f&&least<.01f)++reverse;
                if(sim.items[3].fallRate||sim.items[3].lean<0||sim.items[3].lean>pi*.5f)++errors;
            }
            if(sim.items[0].spilled){
                if(sim.items.size()!=group.size()+1||sim.items.back().type!=Props::Wrapping)++errors;
                else ++sheets;
            }else if(sim.items.size()!=group.size())++errors;
            ++trials;
        }
        if(moved<9)++errors;
    }
    if(access<.025f||room<-.001f||!sheets||!walking||!running||!falls)++errors;
    if(!forward||!reverse)++errors;
    std::cout<<"Rank packing forward "<<forward<<" reverse "<<reverse<<" bottom "<<bottom<<"\n";
    if(overhang>.001f||flex<.1f||exitHeight<.58f||exitHeight>.66f)++errors;
    std::cout<<"Rank parcels "<<trials<<" walking "<<walking<<" running "<<running<<" sheets "<<sheets
             <<" falls "<<falls<<" boarding "<<access<<" gap "<<room<<" tops "<<heights[0]<<"/"<<heights[1]
             <<" reach "<<overhang<<" flex "<<flex<<" exit "<<exitHeight<<" errors "<<errors<<"\n";
    return !errors;
}

inline bool inspectLoose(World& w){
    using Props=LooseItems;
    auto& live=w.crowd->loose;
    Props original=live;
    int errors=0,drills=0,contacts=0,moved=0,areas=0;
    unsigned types=0;
    std::array<bool,4> quadrant{};
    for(auto& item:original.items){
        types|=1u<<item.type;
        quadrant[(item.p.x>0)+2*(item.p.z>0)]=true;
        if(!w.validSpawn(item.p)||!w.clear(item.p,item.radius)||
           fabsf(original.support(w,item.p,item,item.axis)-item.lift)>.0011f)++errors;
        for(int i=-4;i<=4;i++)if(!w.clear(item.p+item.axis*(item.reach()*i*.25f),item.radius))++errors;
    }
    for(bool q:quadrant)areas+=q;
    std::cout<<"Street items "<<original.items.size()<<" kinds "<<types<<" quadrants "<<areas<<" invalid "<<errors<<"\n";
    // The sheet on the ramp is independent of the one inside the carton.
    if(original.items.empty()||(w.localBuildings&&(types!=(1u<<Props::TypeCount)-1||areas<3)))return false;
    if(!w.localBuildings)return errors==0;
    if(!inspectSackContact(w,original))++errors;
    if(!inspectSigns(w,original))++errors;
    if(!inspectHotelBag(w,original))++errors;
    if(!inspectStationVerge(w,original))++errors;
    if(!inspectFallenPost(w,original))++errors;
    if(!inspectLanding(w,original))++errors;
    northshops::Lane lane(w);
    if(!inspectRankParcels(w,original,lane))++errors;
    if(!inspectCityMirror(w,original,lane))++errors;
    if(!inspectTowerBin(w,original,lane))++errors;
    if(!inspectCityDeck(w,original,lane))++errors;
    if(!inspectCityFences(w,original,lane))++errors;
    if(!inspectLohasSweep(w,original))++errors;
    if(!inspectServiceBin(w,original))++errors;
    if(!inspectWheelBins(w,original))++errors;
    if(!inspectCornerBins(w,original,northshops::LeadersBins(w),"Leaders",1.f))++errors;
    if(!inspectCornerBins(w,original,northshops::PlazaBins(w),"I Plaza",.873f))++errors;
    if(!inspectFolded(w,original))++errors;
    if(!inspectDrum(w,original))++errors;
    if(!inspectCover(w,original))++errors;
    if(!inspectWrapping(w,original))++errors;
    if(!inspectCrates(w,original))++errors;
    if(!inspectServiceParcel(w,original))++errors;
    V u=lane.base.u,n=u.left();
    auto find=[&](Props::Type type)->Props::Item{
        for(auto& a:original.items)if(a.type==type)return a;
        ++errors;return original.items.front();
    };
    auto bottle=find(Props::Bottle),sack=find(Props::Sack),broom=find(Props::Broom);
    auto cup=find(Props::Cup),can=find(Props::Can),box=find(Props::Box);
    // Replay a short path on the actual pavement. At each refresh rate use
    // the same endpoints; the collider must never become a walking barrier.
    auto exercise=[&](Props::Item a,int hz,float pace,V toward,bool fallen=false){
        Props sim;sim.floors=original.floors;
        a.p=lane.kerb(lane.along(sack.p),1,2.36f);
        a.axis=toward.left();a.lean=fallen?pi*.5f:0;
        a.lift=sim.support(w,a.p,a,a.axis);
        sim.items={a};
        V from=a.p-toward*1.12f;
        auto& b=sim.items.front();
        sim.advance(w,0,from);
        for(int i=1;i<=hz*5;++i){
            V foot=from+toward*min(1.32f,pace*i/hz);
            sim.advance(w,float(i)/hz,foot);
            if(!w.clear(b.p,b.radius)||!std::isfinite(b.lean+b.p.x+b.p.z+b.roll)
                ||b.lean<0||b.lean>pi*.5f+.0001f)++errors;
        }
        float shift=dot(b.p-a.p,toward);
        if(b.active||b.hop>0||shift<.15f||shift>5.5f)++errors;
        V resting=b.p;
        sim.advance(w,5.01f,resting-toward*.35f);
        sim.advance(w,5.01f,resting+toward*.35f);
        sim.advance(w,5.02f,resting-toward*.35f);
        sim.advance(w,8,resting+toward*.35f);
        if(b.active||(b.p-resting).len()>.00001f)++errors;
        ++drills;
        return std::array<float,3>{shift,b.lean,fabsf(b.roll)};
    };
    for(int hz:{30,60,120}){
        auto slow=exercise(sack,hz,1.72f,u),fast=exercise(sack,hz,5.6f,u);
        auto knock=exercise(bottle,hz,1.72f,-n),carton=exercise(box,hz,1.72f,u);
        auto roll=exercise(can,hz,1.72f,u,true),paper=exercise(find(Props::Leaflet),hz,1.72f,u);
        auto brush=exercise(broom,hz,1.72f,u),coffee=exercise(cup,hz,1.72f,u);
        exercise(find(Props::Cardboard),hz,1.72f,u);
        if(slow[1]>.01f||fast[1]<1.5f||fast[0]<=slow[0]||knock[1]<1.5f||coffee[1]<1.5f||
           roll[2]<2||carton[1]!=0||brush[0]<=0||paper[0]<=0)++errors;
        std::cout<<"Loose "<<hz<<"Hz bag "<<slow[0]<<"/"<<fast[0]<<" tilt "<<fast[1]
                 <<" bottle "<<knock[0]<<" angle "<<knock[1]<<" can rad "<<roll[2]<<" errors "<<errors<<"\n";
    }
    Props coll;coll.floors=original.floors;
    can.p=lane.kerb(lane.along(sack.p),1,2.36f);can.axis=n;can.lean=pi*.5f;
    box.p=can.p-u*.51f;
    box.lift=coll.support(w,box.p);can.lift=coll.support(w,can.p);
    coll.items={box,can};coll.advance(w,0,box.p-u*.71f);
    for(int i=1;i<=150;++i)coll.advance(w,float(i)/60,box.p+u*(min(i,18)*.028f-.71f));
    if(dot(coll.items[1].p-can.p,u)<.10f)++errors;
    // Walk into each arrangement from both sides. The live player calls
    // World::step and then World::simulate, just as in the interactive app.
    for(auto& a:original.items){
        if(a.type!=Props::Sack&&a.type!=Props::Bottle&&a.type!=Props::Broom)continue;
        if(fabsf(lane.across(a.p))>12||lane.along(a.p)>140)continue;
        for(float sign:{-1.f,1.f}){
            V dir=n*sign;
            Player player;player.p=a.p-dir*.91f;
            if(!w.validSpawn(player.p))continue;
            player.yaw=atan2f(dir.x,dir.z);
            live=original;
            w.simulate(0,player.p);
            for(int i=1;i<=185;++i){
                player.move(w,1.f/60,i<50?1.f:0.f,0,false);
                w.simulate(i/60.f,player.p);
                if(!w.validSpawn(player.p))++errors;
                for(auto& b:live.items)if(b.active&&!w.clear(b.p,b.radius))++errors;
            }
            auto& b=live.items[size_t(&a-original.items.data())];
            if((b.p-a.p).len()>.05f)++moved;
            if(b.active)++errors;
            ++contacts;
        }
    }
    if(moved<5||contacts<6)++errors;
    live=original;
    std::cout<<"Loose drills "<<drills<<" live approaches "<<contacts<<" displaced "<<moved
             <<" errors "<<errors<<"\n";
    return errors==0;
}
}
