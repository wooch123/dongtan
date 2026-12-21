#pragma once
#include "taxi_rank.hpp"
#include "mallramp.hpp"

namespace village::mobility::northshops {
// Across Banseok-ro from the rank. t follows the kerb north, x points
// inland. The two forecourts share a crossing but not a driveway.
struct WestApron {
    district::Axis edge;
    static constexpr float south=3.f,north=9.93f,split=5.36f,guide=1.98f;
    explicit WestApron(const TaxiRank& rank):edge{rank.at(0,-19.4f),rank.line.u}{}
    V at(float t,float x)const{return edge.at(t,x);}
    float along(V p)const{return dot(p-edge.p,edge.u);}
    float depth(V p)const{return dot(p-edge.p,edge.u.left());}
    V corner(float angle,float inset)const{
        float r=4-inset;
        return at(-1+r*sinf(angle),4-r*cosf(angle));
    }
    float lip(V p)const{
        float t=along(p),x=depth(p);
        if(t>20.8f&&t<24.5f&&x>=-.08f&&x<5.5f)
            return .009f+.113f*clamp((t-22.52f)/1.78f,0.f,1.f);
        if(t< -1||t>3.16f||x<-.12f||x>6.3f)return .122f;
        float a=atan2f(t+1,4-x);
        return .009f+.113f*clamp(max((.69f-a)/.46f,(x-5.05f)/1.15f),0.f,1.f);
    }
    void fit(World& w,vector<V>& curb)const{
        auto first=std::find_if(curb.begin(),curb.end(),[&](V p){return (p-at(3.29f,.10f)).len()<.16f;});
        auto last=std::find_if(first,curb.end(),[&](V p){return (p-at(17.80f,6.75f)).len()<.16f;});
        auto end=std::find_if(last,curb.end(),[&](V p){return (p-at(42.12f,.02f)).len()<.16f;});
        if(first==curb.end()||last==curb.end()||last-first!=16||
           end==curb.end()||end-last!=14)return;
        vector<V> points;
        for(int i=0;i<=16;++i)points.push_back(corner(i*pi/32,0));
        for(V v:{V{south,22.82f},V{3.18f,23.49f},V{3.65f,23.97f},V{4.33f,24.16f},
                 V{8.6f,24.16f},V{9.28f,23.97f},V{9.75f,23.49f},V{north,22.82f},
                 V{north,6.52f},V{10.09f,5.94f},V{10.51f,5.52f},V{11.09f,split},
                 V{14.29f,split},V{14.67f,5.48f},V{14.93f,5.78f},V{14.93f,6.94f},
                 V{20.99f,6.94f},V{20.99f,5.31f},V{21.46f,4.90f},V{21.88f,2.97f},
                 V{22.31f,.94f},V{22.46f,.54f},V{22.74f,.24f},V{23.1f,.06f},
                 V{23.53f,0},V{39.16f,0}})points.push_back(at(v.x,v.z));
        auto pos=curb.erase(first,end);
        curb.insert(pos,points.begin(),points.end());

        // Drain the shared crossing toward the street. Behind it, keep
        // a shallow landing instead of climbing the hill at the map edge.
        float base=w.ground(at(5,0));
        auto ease=[](float a){a=clamp(a,0.f,1.f);return a*a*(3-2*a);};
        gradeLand(w,at(4,13),78,[&](V p,float& h){
            float t=along(p),x=depth(p);
            float blend=ease((t+35)/17)*ease((55-t)/19)*ease((x+8)/7)*ease((49-x)/24);
            // Keep the two-metre terrain samples under both ends of the
            // shelter on one grade. Taper beyond the steps, not under them.
            float apron=ease((t-32)/4)*ease((68-t)/22)*ease((x+17)/12)*ease((32-x)/18);
            blend=max(blend,apron);
            if(blend<=0)return;
            float rise=.017f*max(0.f,t-6)+.004f*max(0.f,2-t);
            float target=base+rise+.014f*fabsf(x)-.025f*max(0.f,x-7.1f)*ease((21-t)/5);
            // Shed water away from the steps while keeping the length of
            // the first riser and both bench feet nearly level.
            target-=apron*(.011f*max(0.f,t-33)+.005f*max(0.f,x-4));
            // Grade the short covered threshold without pulling down the
            // crossing, adjoining parking pads or the centre's entrance.
            target-=.57f*ease((x-5.12f)/3.66f)*ease((13-x)/3.7f)*
                    ease((t-13)/2.84f)*ease((20.7f-t)/2.38f);
            h+=blend*(target-h);
        });

        // Replace the stub of the original side street with a forecourt.
        // The cycle strip resumes on the diagonal return to the north.
        constexpr float scale=maskN/1280.f;
        V mid=at(8,12);
        int cx=int((mid.x+640)*scale),cz=int((mid.z+640)*scale),n=int(44*scale);
        if(cx<n||cz<n||cx+n>=maskN||cz+n>=maskN)return;
        for(int j=cz-n;j<=cz+n;++j)for(int i=cx-n;i<=cx+n;++i){
            V p{(i+.5f)/scale-640,(j+.5f)/scale-640};
            float t=along(p),x=depth(p);
            if(t< -22.9f||t>44.8f||x<-.38f||x>25)continue;
            if(t>=14.9f&&x>=0){
                if(x>10.58f)continue;
                auto& m=w.mask[j*maskN+i];
                float lane=22.51f-x*.215f-t;
                bool bay=t>=21.f&&t<33.49f&&x>=5.17f;
                float road=max(lane,-x);
                if(bay)road=max(road,x-5.17f);
                m.asphalt=uint8_t(255*clamp(.5f+scale*road,0.f,1.f));
                m.path=!bay&&lane<=.18f?255:0;
                continue;
            }
            if((t< -1.1f&&x>8.7f)||(t>14.34f&&x>7.34f))continue;
            float bend=t<=-1?-x:x>=4?t-south:hypotf(t+1,x-4)-4;
            float dist=min(bend,min(24.16f-x,max(split-x,north-t)));
            if(x>22.82f)dist=min(dist,1.34f-hypotf(max(0.f,max(4.34f-t,t-8.59f)),x-22.82f));
            if(x<6.52f&&t>north&&t<11.09f)
                dist=hypotf(t-11.09f,x-6.52f)-1.16f;
            auto& m=w.mask[j*maskN+i];
            m.asphalt=uint8_t(255*clamp(.5f+scale*dist,0.f,1.f));
            bool bed=t>north&&x>split;
            m.path=!bed&&(dist<.18f||(t>=south&&t<4.64f&&x>split))?255:0;
        }
    }
    // The street view shows the covered mouth only. Stop at the back
    // of the short visible recess, close to the playable map limit.
    // Line up the reveal with the end of the shop wall. A half-metre
    // recess here wedged walkers between the two rounded colliders.
    static constexpr float front=18.77f,back=24.04f,headroom=2.62f;
    void portal(World& w)const{
        V u=edge.u;
        float floor=w.ground(at(6.46f,front));
        float soffit=floor+headroom;
        auto slab=[&](float a,float b,float x,float z,float h,float top,Paint paint){
            w.box(at((a+b)*.5f,(x+z)*.5f),u,b-a,z-x,floor+h,top-h,paint);
        };
        w.select(at(6,front));
        Paint concrete{0xbdb1a2,Granite},inside{0x484546,Granite},iron{0x434544,Steel};
        slab(-.21f,14.63f,front,back,headroom,4.68f,concrete);
        slab(-.21f,14.63f,front-.12f,back,4.68f,4.83f,{0x847e76,Stone});
        slab(-.21f,south,front,back,-.36f,headroom,inside);
        slab(north,14.63f,front,back,-.36f,headroom,inside);
        slab(south,north,back,back+.28f,-.36f,headroom,{0x1b1d20,Granite});
        w.solid(at((south-.21f)*.5f,(front+back)*.5f),u,south+.21f,back-front);
        w.solid(at((north+14.63f)*.5f,(front+back)*.5f),u,14.63f-north,back-front);
        w.block(at(south,back+.14f),at(north,back+.14f),.14f);
        w.select(at(6,front),1);
        // Mortar joints, stained base and reinforced lower corners.
        for(float side:{-1.f,1.f}){
            float a=side<0?-.21f:north,b=side<0?south:14.63f;
            slab(a,b,front-.047f,front,-.12f,headroom,concrete);
            slab(a,b,front-.063f,front-.047f,-.12f,.23f,{0x766f67,Granite});
            float t=side<0?south-.057f:north+.057f;
            slab(t-.071f,t+.071f,front-.077f,front+.065f,.02f,1.12f,iron);
            for(int i=0;i<4;++i){
                float y=.16f+i*.26f;
                slab(t-.073f,t+.073f,front-.081f,front+.067f,y,y+.111f,{0xe1ac38,Metal});
            }
            for(int i=0;i<3;++i){
                float x=front+.56f+i*1.48f;
                slab(t-.091f,t+.091f,x,x+.132f,-.06f,headroom,iron);
            }
        }
        for(int i=0;i<12;++i){
            float t=.18f+i*1.23f;
            bool pillar=t<south||t>north;
            slab(t,t+.016f,front-(pillar?.053f:.007f),front,pillar?.22f:headroom,4.68f,
                 {0x877e73,Granite});
        }
        for(int k=0;k<6;++k){
            float y=.76f+.71f*k;
            if(y>headroom)slab(-.21f,14.63f,front-.01f,front,y,y+.016f,{0x8d857b,Granite});
            else for(float a:{-.21f,north})
                slab(a,a<0?south:14.63f,front-.056f,front,y,y+.016f,{0x8d857b,Granite});
        }
        slab(3.83f,9.1f,front-.195f,front,2.68f,3.42f,{0x4d5050,Metal});
        slab(3.83f,9.1f,front-.212f,front,2.66f,2.70f,{0x919390,Steel});
        mallramp::lettering(w,at(6.465f,front-.244f),u,soffit+.69f,.49f,L"PARKING",{0xf5f5e9,Plain});
        V marker=at(2.62f,5.84f);
        float y=w.ground(marker);
        w.select(marker,1);
        w.block(marker,marker,.117f);
        w.box(marker,u,.16f,.154f,y-.02f,1.91f,{0x373430,Steel});
        w.box(marker,u,.21f,.201f,y-.02f,.119f,{0x837a70,Granite});
        int row=0;
        for(wchar_t c:std::wstring_view(L"PARKING")){
            mallramp::lettering(w,marker-u.left()*.091f,u,y+1.85f-.19f*row,
                                .133f,std::wstring_view(&c,1),{0xe4dfd1,Plain});
            ++row;
        }
        // Black and yellow clearance strip. The height on the banner
        // across the island is not the posted clearance of this opening.
        slab(3.51f,9.42f,front+.31f,front+.46f,2.37f,2.51f,iron);
        for(int i=0;i<11;++i){
            float t=3.55f+i*.537f;
            slab(t,t+.262f,front+.3f,front+.47f,2.368f,2.512f,{0xd9ac3e,Metal});
        }
        for(float t:{3.65f,9.26f})
            w.pole({at(t,front+.39f),floor+2.5f},{at(t,front+.39f),soffit},.016f,iron);
        slab(3.02f,9.91f,front,back,2.599f,headroom,{0x2d2f32,Granite});
        for(float t:{4.43f,8.12f})
            slab(t,t+.79f,front+1.35f,front+1.49f,2.565f,2.60f,{0xe6e4c8,Bulb});
        // Recessed floor follows the exact surface that the player walks.
        for(int j=0;j<12;++j){
            float x=front-.32f+j*.47f;
            auto pt=[&](float t,float d){V p=at(t,d);return P{p,w.ground(p)+.037f};};
            unsigned tone=unsigned(max(32,112-j*11))*0x010101;
            w.quad(pt(south,x),pt(south,x+.47f),pt(north,x+.47f),pt(north,x),
                   {tone,Granite},.47f,north-south,x,0);
        }
    }
    void bicycle(World& w,V bike)const{
        auto vertex=[&](V p,float h){return P{p,w.ground(p)+h};};
        auto stroke=[&](V a,V b){
            V z=(b-a).unit().left()*.023f;
            w.quad(vertex(a+z,.034f),vertex(b+z,.034f),vertex(b-z,.034f),vertex(a-z,.034f),
                   {0xe5d4c3,RoadPaint});
        };
        w.select(bike,1);
        for(float sign:{-1.f,1.f}){
            V wheel=bike+edge.u.left()*(.365f*sign)-edge.u*.165f;
            for(int k=0;k<16;++k)
                stroke(wheel+dir(k*pi/8)*.23f,wheel+dir((k+1)*pi/8)*.23f);
        }
        auto icon=[&](float x,float y){return bike+edge.u.left()*x+edge.u*y;};
        V rear=icon(-.365f,-.165f),pedal=icon(0,-.165f),seat=icon(-.14f,.188f),fork=icon(.268f,.188f);
        stroke(rear,pedal);stroke(pedal,seat);stroke(seat,rear);stroke(fork,seat);stroke(fork,pedal);
        stroke(icon(.365f,-.165f),icon(.23f,.33f));stroke(icon(.23f,.33f),icon(.35f,.33f));
        stroke(icon(-.22f,.202f),icon(-.07f,.202f));
    }
    // Shop 124. The diagonal shop wall hides the last cut blocks.
    // Shorten the first row of each tree bed on the cycle side.
    template<class Lay>
    void shopWalk(World& w,Lay&& lay)const{
        if(!w.localBuildings)return;
        const auto& shop=w.find(124);
        if(shop.type!='B'||shop.pts.size()!=4||shop.levels!=1||shop.use!=3999||!shop.name.empty())return;
        constexpr float pitch=.26f,first=-21.8f,strip=5.18f;
        for(int j=0;j<95;++j){
            float t=first+j*pitch;
            int rows=j<80?14:52;
            for(int k=0;k<rows;++k){
                float x=strip+k*pitch;
                unsigned key=unsigned(71*j+113*k+239*j*k+17);
                key=(key*2654435761u)^(key<<12);
                auto bed=[&](int l,int r){
                    int trim=k==0?1:0;
                    return j>=l+trim&&j<r-trim&&k<5;
                };
                if(bed(15,23)||bed(45,52)||bed(57,69)){
                    unsigned soil=0x41362au+(key%20)*0x010101u;
                    lay(t,t+pitch,x,x+pitch,.019f,{soil,Granite});
                    if(k==4)lay(t,t+pitch,x+.204f,x+pitch,.032f,{0x908476,Granite});
                    // Leaves accumulate in pockets beside the low edging.
                    if(k==0||k==4||key%7==1){
                        int n=1+key%6;
                        w.select(at(t,x),2);
                        for(int i=0;i<n;++i){
                            key=key*1664525u+1013904223u;
                            V p=at(t+.038f+.001f*(key%184),x+.038f+.001f*((key>>9)%127));
                            V l=dir((key>>22)*.023f)*(.017f+((key>>16)%16)*.001f);
                            V d=l.left()*.43f;
                            float y=w.ground(p)+.026f;
                            w.quad({p-l,y},{p+d,y+.002f},{p+l,y+.005f},{p-d,y},
                                   {key%7?0x937443u:0xb29451u,Granite});
                        }
                    }
                    continue;
                }
                lay(t,t+pitch,x,x+pitch,.018f,{0x817167,Granite});
                // Paired setts rotate around the corner. The pale worn
                // centre gives way to darker margins beside the kerb.
                bool lengthwise=(j+k)%2==0;
                float dt=lengthwise?pitch:pitch*.5f,dx=lengthwise?pitch*.5f:pitch;
                for(int n=0;n<2;++n){
                    float a=t+(lengthwise?0:n*dt),d=x+(lengthwise?n*dx:0);
                    unsigned tint=key>>(n*9);
                    unsigned base=k==0||j==94?0x8f796au:tint%13<3?0x9c7f71u:0xa38a79u;
                    lay(a+.0022f,a+dt-.0022f,d+.0022f,d+dx-.0022f,.026f,
                        {base+tint%11*0x010101u,Granite});
                }
            }
        }
        // The narrow stone strip turns from the red corner toward the
        // pipes. Sit it on the paving and bevel it back to walking height.
        V corner=shop.pts[0],u=(shop.pts[1]-corner).unit(),out=-u.left();
        auto pt=[&](float t,float x,float h){
            V p=corner+u*t+out*x;
            return P{p,w.ground(p)+h};
        };
        w.select(corner,1);
        for(int i=0;i<10;++i){
            float a=-.27f+i*.557f,b=a+.555f;
            Paint slab{i%3?0x8b8173u:0x97897du,Granite};
            float height=i<7?.091f:.069f;
            w.quad(pt(a,.47f,height),pt(a,.034f,height),pt(b,.034f,height),pt(b,.47f,height),slab);
            w.quad(pt(a,.527f,.022f),pt(a,.47f,height),pt(b,.47f,height),pt(b,.527f,.022f),
                   {0x62594c,Granite});
            for(float t:{a,b})w.quad(pt(t,.034f,.019f),pt(t,.527f,.019f),pt(t,.47f,height),
                                      pt(t,.034f,height),slab);
        }
    }
    // The two stone posts frame the footway behind the cycle strip.
    // Retain the gap toward the parking marker and the shop entrance.
    static constexpr float stoneInset=5.56f;
    static constexpr float stonePosts[]={.055f,1.793f};
    void stoneGuards(World& w)const{
        V u=edge.u;
        for(float t:stonePosts){
            V p=at(t,stoneInset);
            float y=w.ground(p);
            w.select(p,1);
            w.box(p,u,.414f,.406f,y-.022f,.057f,{0xd1c9b8,Granite});
            auto drum=[&](float lo,float hi,float r,unsigned rgb,float taper=1.f){
                w.pole({p,y+lo},{p,y+hi},r,{rgb,Granite},14,taper);
            };
            drum(.034f,.078f,.156f,0x817d73,.886f);
            drum(.078f,.182f,.138f,0xa09d94);
            drum(.182f,.212f,.138f,0x44423e);
            drum(.212f,.452f,.138f,0xb9b8b2);
            drum(.452f,.509f,.138f,0x474440);
            drum(.509f,.662f,.138f,0xcccac1);
            drum(.662f,.689f,.138f,0xaaa69f,.902f);
            for(int j=0;j<14;++j){
                V a=dir(j*pi/7),b=dir((j+1)*pi/7);
                w.tri({p,y+.689f},{p+b*.1245f,y+.689f},{p+a*.1245f,y+.689f},{0xc1c0b9,Granite});
                float h=.091f+.003f*((j*7)%11);
                w.quad({p+a*.139f,y+.08f},{p+b*.139f,y+.08f},{p+b*.139f,y+h},
                       {p+a*.139f,y+h+.009f},{0x877f73,Granite});
            }
            w.block(p,p,.156f);
        }
    }
    V scooter()const{return at(3.098f,4.145f);}
    V nose()const{return (-edge.u.left()-edge.u*.032f).unit();}
    void parkScooter(World& w)const{
        V p=scooter(),u=nose();
        for(float t:{-.77f,0.f,.77f}){
            V q=p+u*t;
            if(!w.clear(q,.432f)||w.pixel(q).asphalt<128)return;
        }
        parkCourier(w,p,u,true);
    }
    void paint(World& w)const{
        portal(w);
        auto vertex=[&](V p,float h){return P{p,w.ground(p)+h};};
        auto rect=[&](float a,float b,float x,float y,float h,Paint color){
            w.select(at(a,x),1);
            w.quad(vertex(at(a,x),h),vertex(at(a,y),h),vertex(at(b,y),h),vertex(at(b,x),h),
                   color,y-x,b-a,x,a);
        };
        shopWalk(w,rect);
        stoneGuards(w);
        // Granite edging and two courses of tactile warning studs run
        // around the dropped corner, not across the red cycle lane.
        for(int i=0;i<24;++i){
            float a=pi*i/48,b=pi*(i+1)/48;
            w.select(corner(a,.6f),1);
            for(int k=0;k<3;++k){
                if(i<7&&k)continue;
                float x=k?.23f+.3f*(k-1):.1f,y=k?x+.3f:.23f;
                float h=k?.034f:.014f;
                w.quad(vertex(corner(a,x),h),vertex(corner(a,y),h),
                       vertex(corner(b,y),h),vertex(corner(b,x),h),
                       k?Paint{0xe2b446,Tactile}:Paint{0xa99f90,Granite},
                       y-x,(4-x)*(b-a),0,(4-x)*a);
            }
        }
        for(int j=0;j<83;++j){
            float t=-21.9f+j*.3f,end=t+.3f;
            auto stop=[&](float x){
                if(x>=4)return south-.1f;
                return -1+sqrtf(max(0.f,3.90f*3.90f-(4-x)*(4-x)));
            };
            auto course=[&](float x,float y,float h,Paint color){
                float a=min(end,stop(x)),b=min(end,stop(y));
                if(a<=t)return;
                w.select(at(t,x),1);
                w.quad(vertex(at(t,x),h),vertex(at(t,y),h),vertex(at(b,y),h),
                       vertex(at(a,x),h),color,y-x,.30f,x,t);
            };
            for(int k=0;k<10;++k){
                float x=.12f+k*.30f;
                unsigned rgb=(j+3*k)%13==2?0xb5afa2u:(j+k*5)%11==1?0xd0c4b3u:0xc2b8a9u;
                course(x,x+.30f,.016f,{rgb,BrickGrey});
            }
            course(3.12f,3.30f,.018f,{0x918e86,Granite});
            course(3.30f,5.04f,.017f,{j%11?0xac544cu:0xb36257u,Granite});
            course(5.04f,5.18f,.018f,{0xa59881,Granite});
            if(t<1.48f)course(guide-.15f,guide+.15f,.033f,{0xe4b23c,Guide});
        }
        // Faded white bicycle stencil on the red strip by the tree bed.
        bicycle(w,at(-3.85f,4.15f));
        // Slight changes in block colour and the transverse drain distinguish
        // the garage apron from the asphalt in front of the two mouths.
        for(int i=0;i<31;++i){
            float x=5.46f+i*.55f;
            for(int k=0;k<12;++k){
                float t=3.12f+k*.556f;
                unsigned tone=(i+3*k)%7==1?0xc4b39bu:(i*5+k)%9<2?0xa68571u:0xb79a82u;
                rect(t,t+.556f,x,x+.55f,.014f,{tone,BrickGrey});
            }
        }
        for(int j=0;j<17;++j){
            float x=5.65f+j*.8f;
            rect(3.27f,4.57f,x,x+.37f,.033f,{j%6?district::ivory:0xd5cfbeu,RoadPaint});
        }
        for(int j=0;j<23;++j){
            float t=2.45f+j*.828f;
            // Cut the first bar back against the dropped curve. The next
            // bar ends by the front wheel, before the transverse channel.
            auto end=[&](float s){
                if(!j)return 4.f-sqrtf(4.065f*4.065f-(s+1)*(s+1));
                return j==1?2.972f:j==2?3.46f:3.75f;
            };
            auto point=[&](float s,float a,float h){
                return vertex(at(s,.56f+(end(s)-.56f)*a),h);
            };
            for(int i=0;i<5;++i){
                float a=.2f*i,b=a+.2f;
                unsigned rgb=(j+3*i)%11?0xeee9dbu:0xd9d4c5u;
                w.select(at(t,1),1);
                w.quad(point(t,a,.022f),point(t,b,.022f),
                       point(t+.39f,b,.022f),point(t+.39f,a,.022f),
                       {rgb,RoadPaint},(end(t)-.56f)*.2f,.39f,.56f+(end(t)-.56f)*a,t);
            }
            // Small, interrupted fissures where the wheel paths cross
            // the white paint. Leave the centre and iron cover legible.
            if(j>0&&j<12&&j!=6){
                unsigned seed=1741u*j;
                auto next=[&](){seed=1664525u*seed+1013904223u;return (seed>>16)/65536.f;};
                w.select(at(t,2),2);
                for(int k=0;k<6;++k){
                    float a=(k%2?.64f:.05f)+.212f*next();
                    for(int i=0;i<7;++i){
                        float x=t+.055f*i,b=a+.038f*(next()-.5f);
                        float width=.0014f+.0037f*next();
                        if(next()>.17f)
                            w.quad(point(x,a,.025f),point(x,a+width,.025f),
                                   point(x+.055f,b+width*.62f,.025f),point(x+.055f,b,.025f),
                                   {next()<.26f?0x999383u:0xb2ac9eu,RoadPaint});
                        a=clamp(b,.02f,.94f);
                    }
                }
            }
        }
        V lid=at(7.64f,3.12f);
        w.select(lid,1);
        for(int k=0;k<2;++k){
            V u=edge.u*(k?.274f:.307f),v=u.left();
            float h=k?.032f:.029f;
            w.quad(vertex(lid-u-v,h),vertex(lid-u+v,h),vertex(lid+u+v,h),vertex(lid+u-v,h),
                   {k?0x66564au:0x3c3935u,Cover},2,2,-1,-1);
        }
        for(int j=0;j<8;++j){
            float t=3.12f+j*.837f;
            rect(t,t+.824f,5.21f,5.43f,.019f,{0x494843,Steel});
            for(int i=0;i<12;++i){
                float a=t+.024f+i*.067f;
                rect(a,a+.027f,5.224f,5.415f,.023f,{0x77736a,Steel});
            }
        }
        auto post=[&](float t,float x,bool flex){
            V p=at(t,x);
            float y=w.ground(p);
            w.select(p,1);
            if(!flex)rect(t-.158f,t+.158f,x-.158f,x+.158f,.029f,{0xd3c5ab,Granite});
            w.pole({p,y},{p,y+.055f},flex?.139f:.088f,{0x464240,Steel},10);
            w.pole({p,y+.054f},{p,y+.794f},.066f,{flex?0xd45629u:0x343333u,Steel},10);
            for(float h:{.55f,.674f})
                w.pole({p,y+h},{p,y+h+.047f},.068f,{flex?0xdbdad1u:0xe5b242u,Metal},10);
            w.block(p,p,flex?.111f:.083f);
        };
        post(-4.18f,.76f,false);
        post(-2.28f,.74f,false);
        post(-.39f,.78f,false);
        post(.83f,1.20f,false);
        post(1.47f,3.03f,false);
        for(float t:{11.07f,12.43f,13.79f,14.59f})post(t,4.48f,true);
        for(float t:{11.75f,13.11f,14.47f})post(t,3.33f,true);
    }
};
}
