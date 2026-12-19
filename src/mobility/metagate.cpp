#include "metagate.hpp"
#include "streets.hpp"

namespace village::mobility::metagate {
Entry::Entry(const World& w){
    auto& p=w.find(1399).pts;
    axis=district::line(p.front(),p.back());
}
float Entry::lip(V p)const{
    float d=fabsf(north(p));
    if(d>11.4f||d<half-.21f)return .122f;
    float t=clamp((fabsf(along(p)-7.56f)-2.82f)/1.18f,0.f,1.f);
    return .008f+.114f*t*t*(3-2*t);
}
bool Entry::replaces(V p)const{
    float z=north(p);
    return z>=-54&&z<=47&&fabsf(along(p)-cycle(z))<4.85f;
}
float edge(float z){
    if(z<0)return 3.54f-.00335f*z+.25f*min(z+38.88f,0.f);
    return 3.52f+.0512f*z+.0227f*max(0.f,z-27.77f);
}
namespace {
float taper(float z){
    return clamp((fabsf(z)-31)/(z<0?23:16),0.f,1.f);
}
}
float walk(float z){
    // At the north end the row of trees splits the footway
    // from the red strip. Pass on their road side, clear of the rail.
    float t=clamp((z-23.f)/9.f,0.f,1.f);
    return edge(z)+2.74f-1.29f*t*t*(3-2*t);
}
float cycle(float z){
    float approach=edge(z)+4.99f;
    // Meet the original long path at each end of the new paving.
    return approach+(9.17f+.0503f*z-approach)*taper(z);
}
void fit(World& w){
    if(!w.localBuildings)return;
    Entry e(w);
    auto it=std::find_if(w.data.begin(),w.data.end(),[](auto& f){return f.type=='C'&&f.id==1599;});
    if(it==w.data.end())return;
    auto& curb=it->pts;
    // Only splice the two returns. Keep the survey ring, including
    // its inner island, and the road centre line used by other systems.
    auto near=[&](float s,float z){
        return std::find_if(curb.begin(),curb.end(),[&](V p){return (p-e.at(s,z)).len()<.26f;});
    };
    auto a=near(3.73f,3.73f),b=near(40.15f,12.48f);
    auto c=near(41.34f,-13.43f),d=near(3.67f,-38.88f);
    if(!(a<b&&b<c&&c<d&&d<curb.end()))return;
    vector<V> fresh(curb.begin(),a);
    auto corner=[&](float sign){
        float base=edge(11.22f*sign);
        vector<V> v={e.at(base,sign*11.22f),e.at(base+.18f,sign*10.47f),
                     e.at(base+.55f,sign*9.93f),e.at(base+1.06f,sign*9.62f),
                     e.at(base+1.7f,sign*half),e.at(33.42f,sign*half),
                     e.at(36.6f,sign*10.05f)};
        if(sign<0)std::reverse(v.begin(),v.end());
        fresh.insert(fresh.end(),v.begin(),v.end());
    };
    corner(1);
    fresh.insert(fresh.end(),b,c+1);
    corner(-1);
    fresh.insert(fresh.end(),d,curb.end());
    curb.swap(fresh);

    // Rebuild the drive mask before planting, so no vegetation can
    // grow through the crossing, roof or either pair of travel lanes.
    constexpr float scale=maskN/1280.f;
    auto px=[](float x){return clamp(int((x+640)*(maskN/1280.f)),0,maskN-1);};
    V origin=e.axis.p;
    for(int j=px(origin.z-59);j<=px(origin.z+49);j++)for(int i=px(origin.x-6);i<=px(origin.x+45);i++){
        V p={(i+.5f)/scale-640,(j+.5f)/scale-640};
        float z=e.north(p),s=e.along(p);
        if(z< -54||z>47||s<edge(z)-.1f)continue;
        auto& m=w.mask[j*maskN+i];
        float r=fabsf(z);
        if(s<38.84f&&r<13){
            float limit=half+.167f*max(0.f,s-33.42f)+.544f*max(0.f,s-36.6f);
            limit+=1.6f*powf(clamp(1-(s-edge(z))/1.66f,0.f,1.f),2.6f);
            float value=clamp(.5f+scale*(limit-r),0.f,1.f);
            m.asphalt=max(m.asphalt,uint8_t(255*value));
            if(s<33)m.path=r<limit-.24f?0:255;
        }
        if((s<cycle(z)+2.52f||(s<32&&r<14.3f))&&m.asphalt<128)m.path=255;
    }
}
namespace {
constexpr Paint graphite{0x414449,Metal},alloy{0xc4c4bf,Steel},guard{0xf5b632,RoadPaint};
constexpr uint32_t white=0xeeeae1;
void approaches(World& w,const Entry& e){
    // Independent strips for the cycleway and footway. Segment both
    // axes so the alternating stones and guide follow the terrain.
    for(float sign:{-1.f,1.f}){
        for(float r=half+.1f;r<(sign<0?54:47);r+=.5f){
            float start=sign*r,end=sign*(r+.5f);
            auto strip=[&](float lo,float hi,float y,Paint mat,auto offset){
                auto at=[&](float s,float z){
                    V p=e.at(offset(z)+s,z);
                    return P{p,w.ground(p)+y};
                };
                float a=min(start,end),b=max(start,end);
                w.select(e.at(offset(a)+lo,a),1);
                w.quad(at(lo,a),at(hi,a),at(hi,b),at(lo,b),mat,hi-lo,b-a,lo,a);
            };
            float corner=r<10?.94f:r<10.5f?.52f:r<11?.3f:.098f;
            float width=cycle(start)-edge(start)+1.77f;
            for(float d=corner;d<width;d+=.59f){
                bool band=int(r*2)%6==3||fabsf(d-1.28f)<.085f;
                strip(d,min(d+.59f,width),.023f,{band?0x838484u:0xb5afa6u,BrickGrey},edge);
            }
            for(int i=0;i<4;i++)strip(-.924f+i*.462f,-.462f+i*.462f,.036f,{0x984d4c},cycle);
            strip(-1.065f,-.924f,.037f,{0xc9bca5,Granite},cycle);
            if(r>10.1f)strip(-.155f,.155f,.037f,{0xe4b638,Guide},walk);
        }
        // Two rows of warning studs stop short of the red path.
        for(int j=0;j<12;j++){
            float s=4.97f+j*.3f;
            V p=e.at(s,sign*(half+.46f));
            w.select(p,1);
            w.box(p,e.axis.u,.298f,.596f,w.ground(p)+.028f,.027f,{0xf2be35,Tactile});
        }
        for(float r:{12.7f,24.7f,36.7f}){
            float z=sign*r,stop=sign*min(r+11.58f,42.f);
            district::railing(w,e.at(edge(z)+.29f,z),e.at(edge(stop)+.29f,stop));
        }
        // Light columns sit on the outer shoulders, off the tactile strip.
        V p=e.at(10.91f,sign*10.11f);
        float y=w.ground(p);
        w.select(p,1);
        w.block(p,p,.174f);
        w.pole({p,y},{p,y+.29f},.17f,graphite,9,.71f);
        w.pole({p,y+.2f},{p,y+3.66f},.092f,{0x48575d,Metal},8,.57f);
        w.pole({p,y+3.53f},{p,y+3.69f},.094f,alloy,12,4);
        w.oval({p,y+3.7f},.369f,.066f,.369f,{0xfff5cd,Lantern},12,4);
        for(float d:{5.21f,sign<0?7.61f:8.08f}){
            V q=e.at(d,sign*10.59f);
            float h=w.ground(q);
            w.select(q,1);
            w.pole({q,h},{q,h+.866f},.064f,graphite,8);
            for(float dy:{.61f,.77f})w.pole({q,h+dy},{q,h+dy+.046f},.067f,guard,8);
            w.block(q,q,.069f);
        }
    }
    for(int i=-10;i<=10;i++){
        float z=i*.87f;
        w.marking(e.at(4.72f,z),e.at(8.58f,z),.437f,white);
    }
    w.marking(e.at(9.24f,-9.27f),e.at(9.24f,9.27f),.111f,white,1.67f);
    w.marking(e.at(10.1f,-9.27f),e.at(10.1f,9.27f),.123f,white);
    for(float z=-46;z<44;z+=.5f){
        float s=edge(z);
        if(fabsf(z)>11.76f)w.marking(e.at(s-.236f,z),e.at(edge(z+.5f)-.236f,z+.5f),.107f,0xebb736);
    }
}
void wayfinding(World& w,const Entry& e){
    V u=e.axis.u,v=u.left();
    V post=e.at(edge(-12.45f)+1.03f,-12.45f);
    float y=w.ground(post);
    w.select(post,1);
    w.box(post,u,.92f,.41f,y-.04f,4.78f,{0x434952,Metal});
    w.solid(post,u,.92f,.41f);
    w.box(post,u,.98f,.478f,y,.154f,graphite);
    w.box(post-u*.432f,u,.043f,.425f,y+.22f,4.48f,{0x8d3b49,Metal});
    auto letters=[&](float a,float b,float c,float d){
        V t{c-a,d-b},g=t.unit().left()*.035f;
        auto at=[&](float x,float h){return P{post+u*x-v*.211f,y+h};};
        w.quad(at(a-g.x,b-g.z),at(c-g.x,d-g.z),at(c+g.x,d+g.z),at(a+g.x,b+g.z),{0xf0eee9});
    };
    // Parking, C and D read from the northbound carriageway.
    letters(-.174f,3.73f,-.174f,4.34f);
    letters(-.21f,4.31f,.032f,4.31f);letters(-.21f,4,.032f,4);
    letters(-.163f,.95f,-.163f,1.37f);
    letters(-.198f,1.37f,0,1.37f);letters(-.198f,.95f,0,.95f);
    auto ring=[&](float x,float height,float r,float angle,float end){
        for(int i=0;i<16;i++){
            float a=angle+(end-angle)*i/16,b=angle+(end-angle)*(i+1)/16;
            letters(x+r*cosf(a),height+r*sinf(a),x+r*cosf(b),height+r*sinf(b));
        }
    };
    ring(.031f,4.155f,.155f,-pi/2,pi/2);
    ring(0,1.884f,.206f,pi*.217f,pi*1.783f);
    ring(0,1.16f,.21f,-pi/2,pi/2);
    for(float sign:{-1.f,1.f}){
        // Return walls and stone shoulders only along the parking drive.
        float z=10.59f*sign;
        w.solid(e.at(21.98f,z),u,12.32f,.52f);
        for(int i=0;i<14;i++){
            V p=e.at(16.26f+.88f*i,z);
            w.select(p,1);
            float base=w.ground(p);
            w.box(p,u,.878f,.52f,base-.09f,1.36f,{0xaaa39c,Granite});
            w.box(p,u,.879f,.571f,base+1.27f,.06f,{0x827d75,Stone});
        }
        for(float s=10.37f;s<32;s+=.592f){
            float offset=sign*half;
            for(int j=0;j<7;j++){
                float d=offset+sign*(.11f+j*.59f);
                auto at=[&](float x,float t){
                    V p=e.at(x,t);return P{p,w.ground(p)+.026f};
                };
                float a=min(d,d+sign*.59f);
                w.select(e.at(s,a),1);
                w.quad(at(s,a),at(s+.592f,a),at(s+.592f,a+.59f),at(s,a+.59f),
                       {j==1?0x87857fu:0xaba399u,Granite},.592f,.59f);
            }
        }
    }
}
void drive(World& w,const Entry& e){
    // Square jointed grey paving under the canopy and dark wheel strips.
    for(float s=10.43f;s<30.38f;s+=.61f)for(float sign:{-1.f,1.f}){
        for(int k=0;k<16;k++){
            float z=sign*(k*.587f+.2935f);
            auto at=[&](float x,float d){
                V p=e.at(x,d);
                return P{p,w.ground(p)+.023f};
            };
            bool dark=k==1||k==8||k==15;
            w.select(e.at(s,z),1);
            uint32_t color=dark?0x635f5a:(int(s*10)+k*7)%5?0xaba59a:0xa09b91;
            w.quad(at(s,z-.2935f),at(s+.61f,z-.2935f),at(s+.61f,z+.2935f),
                   at(s,z+.2935f),{color,Granite},.61f,.587f);
        }
    }
    for(float sign:{-1.f,1.f}){
        V p=e.at(11.48f,sign*5.13f);
        w.select(p,1);
        w.box(p,e.axis.u.left(),8.4f,.174f,w.ground(p)+.025f,.012f,{0x494640,Grate});
    }
    V u=e.axis.u;
    w.block(e.at(11.72f),e.at(24.68f),.781f);
    for(int j=0;j<23;j++){
        V p=e.at(11.55f+j*.592f);
        float y=w.ground(p);
        w.select(p,1);
        w.box(p,u,.604f,1.53f,y-.06f,.21f,{0x9f978b,Granite});
        w.box(p,u,.61f,1.33f,y+.147f,.081f,{0x65573e,Stone});
        for(float d:{-.31f,.31f}){
            V q=p+u.left()*d;
            w.oval({q,y+.421f},.539f,.305f+.035f*(j%3),.44f,
                   {j%3?0x485e32u:0x384d29u,Plain},8,5);
        }
    }
    // Portable parking notice in front of the hedge. No unverified rates.
    V p=e.at(10.97f);
    float y=w.ground(p);
    w.select(p,1);
    for(float d:{-.319f,.319f}){
        V q=p+u.left()*d;
        w.pole({q,y},{q,y+1.32f},.023f,alloy,6);
        w.box(q,u,.48f,.07f,y,.06f,graphite);
    }
    w.box(p,u,.051f,.63f,y+.44f,.823f,{0xe7e4d9,Metal});
    for(int j=0;j<5;j++)
        w.box(p-u*.027f,u,.01f,j==4?.51f:.41f,y+.558f+j*.12f,.056f,j==4?Paint{0xa9392f}:graphite);
}
}
float soffit(const World& w,const Entry& e){
    // The grade falls towards the circle. Set the level roof from
    // the high side of the front beam, not the middle of the ramp.
    return w.ground(e.at(17,10.54f))+4.24f;
}
namespace {
void cover(World& w,const Entry& e){
    // This is the projecting parking canopy, with open shoulders and
    // through sightlines to the roundabout. No inferred shop interiors.
    V u=e.axis.u,v=u.left();
    float y=soffit(w,e);
    constexpr Paint concrete{0xc0bbb1,Stone},glass{0x4c6670,Glass},rib{0xb1c0bf,Metal};
    auto nose=[](float z){
        return 14.82f-1.34f*sinf(z*.363f+.13f)+.99f*powf(fabsf(z)/11.6f,6.f);
    };
    auto section=[&](float z){
        return e.at(nose(z),z);
    };
    constexpr float reach=11.6f;
    for(int j=0;j<80;j++){
        float z=-reach+.29f*j;
        V p=section(z),q=section(z+.29f),a=e.at(28.4f,z),b=e.at(28.4f,z+.29f);
        w.select(p);
        float high=y+3.32f;
        w.quad({p,y},{q,y},{b,y},{a,y},concrete);
        w.quad({q,high},{p,high},{a,high},{b,high},{0x858581,Metal});
        w.quad({a,y},{b,y},{b,high},{a,high},{0x747a77,Cladding});
        if(j==0||j==79){
            V edge=j==0?p:q,back=j==0?a:b;
            w.quad({edge,y},{back,y},{back,high},{edge,high},{0x638087,Cladding});
        }
        w.quad({p,y},{q,y},{q,y+.26f},{p,y+.26f},concrete);
        w.quad({p,y+.26f},{q,y+.26f},{q,high},{p,high},glass);
        V t=(q-p).unit();
        w.select(p,1);
        for(float dy:{.23f,1.74f,3.28f})
            w.box((p+q)*.5f-u*.026f,t,(q-p).len()+.018f,.103f,y+dy,.073f,rib);
        w.box(p-u*.091f,u,.225f,.065f,y+.29f,3.01f,rib);
    }
    for(float s:{17.6f,26.7f}){
        V centre=e.at(s);
        w.select(centre);
        w.box(centre,u,.998f,23.14f,y-beamDepth,beamDepth+.01f,concrete);
        w.quad({centre-u*.5f-v*11.57f,y-beamDepth},{centre-u*.5f+v*11.57f,y-beamDepth},
               {centre+u*.5f+v*11.57f,y-beamDepth},{centre+u*.5f-v*11.57f,y-beamDepth},concrete);
        for(float z:{-10.54f,-5.11f,5.11f,10.54f}){
            V p=e.at(s,z);
            float base=w.ground(p);
            w.select(p);
            w.box(p,u,1.134f,.982f,base-.21f,y-base+.21f,{0x393a3c,Granite});
            w.solid(p,u,1.22f,1.08f);
            w.select(p,1);
            w.box(p,u,1.212f,1.08f,base,.335f,guard);
            for(float a:{-1.f,1.f})for(float b:{-1.f,1.f})
                w.box(p+u*(a*.551f)+v*(b*.485f),u,.117f,.125f,base,.871f,graphite);
            w.box(p-u*.573f,u,.023f,.58f,y-.94f,.044f,alloy);
        }
    }
    for(float s:{19.34f,22.03f,24.74f}){
        w.select(e.at(s),1);
        w.box(e.at(s),u,.31f,23.13f,y-.149f,.16f,concrete);
        for(float z:{-7.33f,-2.63f,2.63f,7.33f}){
            V p=e.at(s,z);
            w.select(p,1);
            w.box(p,u,.138f,1.76f,y-.192f,.06f,graphite);
            w.quad({p-u*.058f-v*.83f,y-.194f},{p-u*.058f+v*.83f,y-.194f},
                   {p+u*.058f+v*.83f,y-.194f},{p+u*.058f-v*.83f,y-.194f},{0xfff6e6,Lantern});
        }
    }
}
}
void paint(World& w){
    if(!w.localBuildings)return;
    Entry e(w);
    approaches(w,e);
    drive(w,e);
    wayfinding(w,e);
    cover(w,e);
}
}
