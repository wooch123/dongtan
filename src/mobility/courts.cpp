#include "northshops.hpp"
#include "mallramp.hpp"
#include "crowd.hpp"
#include "city_entry.hpp"

namespace village::mobility::northshops {
Lane::Lane(const World& w)
    :base(district::line(w.find(1082).pts.front(),w.find(1082).pts[1])){
    if(!w.localBuildings)return;
    auto add=[&](int id,V threshold,float side,float width){
        float s=along(threshold);
        V o=kerb(s,side);
        float depth=dot(threshold-o,base.u.left())*side;
        cuts.push_back({id,s,side,width*.5f,depth});
    };
    auto facade=[&](int id,int end,float t,float width,float side){
        const auto& p=w.find(id).pts;
        add(id,p[end-1]+(p[end]-p[end-1])*t,side,width);
    };
    // Two separate mouths with a narrow raised divider in between.
    facade(116,4,.845f,5.48f,1);
    facade(108,3,.127f,4.36f,1);
    // Recessed entry between Leaders and City Plus. The mouth is in
    // the setback between the two buildings rather than a shop bay.
    V gap=(w.find(108).pts[3]+w.find(103).pts[2])*.5f;
    add(103,gap+base.u.left()*2.52f,1,3.69f);
    facade(94,3,.866f,4.13f,1);
    facade(92,4,.205f,6.59f,1);
    facade(80,5,.15f,5.02f,-1);
    facade(78,2,.873f,3.85f,-1);
    facade(93,1,.139f,4.72f,-1);
    facade(85,1,.867f,4.29f,-1);
}

void CityDeck::build(World& w)const{
    auto pt=[&](float x,float d,float h){
        V p=at(x,d);
        return P{p,w.ground(p)+h};
    };
    auto panel=[&](float l,float r,float a,float b,float h,Paint mat){
        // A single long quad bridges the shallow hollow in the terrain.
        // Keep UVs continuous while following the surface between joists.
        int count=max(1,int(ceilf((r-l)/.64f)));
        for(int i=0;i<count;++i){
            float x=l+(r-l)*i/count,y=l+(r-l)*(i+1)/count;
            w.quad(pt(x,b,h),pt(y,b,h),pt(y,a,h),pt(x,a,h),mat,y-x,b-a,x,a);
        }
    };
    auto board=[&](float l,float r,float a,float b,float h,Paint mat){
        panel(l,r,a,b,h,mat);
        Paint endgrain=mat.kind==Granite?Paint{0x776e65,Granite}:Paint{0x59443a,Wood};
        int count=max(1,int(ceilf((r-l)/.64f)));
        for(int i=0;i<count;++i){
            float x=l+(r-l)*i/count,y=l+(r-l)*(i+1)/count;
            w.quad(pt(x,b,.016f),pt(y,b,.016f),pt(y,b,h),pt(x,b,h),endgrain);
        }
        for(float x:{l,r}){
            float s=x==l?a:b,t=x==l?b:a;
            w.quad(pt(x,s,.016f),pt(x,t,.016f),pt(x,t,h),pt(x,s,h),endgrain);
        }
    };
    w.select(at(2.5f,1),1);
    // The recessed strip is open at the centre, with short sleepers
    // visible behind a separate low plank. Keep the glass door mat.
    constexpr Paint base{0x433732,Wood};
    panel(start,edge,back,lip,.082f,base);
    panel(start,.91f,lip,front,.082f,base);
    panel(.91f,edge,lip,slot,.029f,{0x2d2928,Granite});
    for(int i=0;i<9;++i){
        float x=.934f+i*.513f;
        board(x,x+.051f,lip,slot,.049f,{i%3?0x6e5c4au:0x52463du,Wood});
    }
    for(int i=0;i<10;++i){
        float a=i<8?back+(lip-back)*i/8:lip+(slot-lip)*(i-8);
        float b=i<8?back+(lip-back)*(i+1)/8:a+slot-lip;
        float r=i<8?edge:.91f;
        unsigned tone=0x9c8479u+((i*11+2)%7)*0x030303u;
        board(start,r,a+.003f,b-.003f,.086f,{tone,Wood});
    }
    board(.916f,edge,slot+.002f,front,.053f,{0x8b7e70,Wood});
    // Stone infill starts after the existing rubber mat, which projects
    // 915 mm from the wall. No second mat over the door or shop frame.
    for(int i=0;i<4;++i){
        float l=edge+(end-edge)*i/4,r=edge+(end-edge)*(i+1)/4;
        board(l+.002f,r-.002f,.919f,front,.058f,{i%2?0xb0a79bu:0xa7a198u,Granite});
    }
    w.select(at(2.5f,1),2);
    // Faded edges, dark countersunk fixings and thin worn grain.
    for(int i=0;i<8;++i){
        float a=back+(lip-back)*i/8;
        for(int j=0;j<5;++j){
            unsigned key=(i*127u+j*23u)*2654435761u;
            float l=.085f+j+.002f*(key%141),d=a+.018f+((key>>9)%106)*.001f;
            float r=l+.155f+((key>>6)%101)*.0049f;
            w.quad(pt(l,d+.003f,.088f),pt(r,d+.014f,.088f),pt(r,d+.008f,.088f),pt(l,d,.088f),
                   {(key>>17)%3?0x7f6857u:0xc1aa97u,Plain});
        }
        for(int j=0;j<=8;++j){
            float x=.101f+j*.618f;
            panel(x-.009f,x+.009f,a+.046f,a+.064f,.088f,{0x493833,Metal});
        }
    }
    for(int i=0;i<7;++i){
        float x=.124f+.729f*i;
        panel(x,x+.175f+i*.027f,lip-.022f,lip-.005f,.088f,{0xc4af9a,Wood});
    }
    // Narrow weathered ledge below the service window. Stop short of the
    // common entrance mat and retain a dark seam at the paving edge.
    constexpr float middle=(serviceLeft+serviceRight)*.5f;
    w.select(at(middle,.8f),1);
    // The short grey boards run out from the white wall. The joist
    // sits behind the chipped ends, above the existing paving.
    board(serviceLeft+.012f,serviceRight-.012f,back,serviceFront-.024f,serviceTop-.017f,{0x493c34,Wood});
    // A narrow seam reads dark without dropping the base of an entire
    // crate to the bearer whenever its centre crosses a board joint.
    panel(serviceLeft,serviceRight,back,serviceFront-.014f,serviceTop-.0015f,{0x494342,Wood});
    constexpr int boards=17;
    constexpr float width=(serviceRight-serviceLeft)/boards;
    for(int i=0;i<boards;++i){
        float x=serviceLeft+i*width;
        float face=serviceFront-.002f*((i*5)%7);
        unsigned wood=0x6a7480u+((7*i+3)%5)*0x040404u;
        float l=x+.002f,r=x+width-.002f;
        w.quad(pt(r,face,serviceTop),pt(r,back,serviceTop),
               pt(l,back,serviceTop),pt(l,face,serviceTop),{wood,Wood},face-back,r-l,0,x);
        w.quad(pt(x+.002f,face,serviceTop-.019f),pt(x+width-.002f,face,serviceTop-.019f),
               pt(x+width-.002f,face,serviceTop),pt(x+.002f,face,serviceTop),{0x695449,Wood});
        for(int side=0;side<2;side++){
            float sx=side?x+width-.002f:x+.002f;
            float from=side?face:back,to=side?back:face;
            w.quad(pt(sx,from,serviceTop-.019f),pt(sx,to,serviceTop-.019f),
                   pt(sx,to,serviceTop),pt(sx,from,serviceTop),{0x504137,Wood});
        }
    }
    w.select(at(middle,.8f),2);
    for(int i=0;i<boards;++i){
        float x=serviceLeft+width*i;
        float end=serviceFront-.016f-.002f*((i*5)%7);
        panel(x+.013f,x+.066f+.016f*(i%4),end-.008f,end,serviceTop+.001f,{0xbcaa94,Plain});
        for(float dx:{.025f,width-.025f})
            panel(x+dx,x+dx+.008f,end-.049f,end-.041f,serviceTop+.001f,{0x413936,Metal});
        float l=x+.03f+.018f*(i%5),t=back+.036f+.052f*((i*3)%11);
        panel(l,l+.006f,t,t+.16f+.055f*(i%4),serviceTop+.0008f,{i%2?0x63564cu:0xa29986u,Plain});
    }
}

namespace {
constexpr Paint cream{0xb4ab9e,Granite},black{0x252629,Metal},yellow{0xe2ae3d,Metal},steel{0x787771,Steel};
struct Apron {
    World& w;
    const Lane& lane;
    const Cut& c;
    V at(float x,float t)const{return lane.kerb(c.s+x,c.side,t);}
    void tile(float l,float r,float a,float b,Paint mat,float y){
        auto pt=[&](float x,float z){
            V p=at(x,z);
            return P{p,w.ground(p)+y};
        };
        w.select(at(l,a),1);
        w.quad(pt(l,a),pt(r,a),pt(r,b),pt(l,b),mat,r-l,b-a,l,a);
    }
    // At Suseong, pairs of pavers rotate together. The faded tracks
    // cross several pairs and lead up to the two separate drains.
    void weave(float end){
        const float edge=c.half-.082f;
        constexpr int cols=29,rows=12;
        for(int j=0;j<rows;++j)for(int i=0;i<cols;++i){
            float x=-edge+2*edge*i/cols,z=.16f+(end-.16f)*j/rows;
            bool horizontal=(i+j)%2;
            const float dx=2*edge/cols/(horizontal?1:2),dz=(end-.16f)/rows/(horizontal?2:1);
            for(int k=0;k<2;++k){
                float l=x+(horizontal?0:k*dx),a=z+(horizontal?k*dz:0);
                unsigned key=(i*41u+j*137u+k*11u+i*j*19u)%101u;
                float track=fabsf(fabsf(l+dx*.5f+.054f*(a-1.5f))-1.58f);
                float wear=clamp(1.f-fabsf(track-.79f)*2.15f,0.f,1.f);
                unsigned tone=0x736f71u+unsigned(wear*(6+key%10))*0x010102u;
                if(j>=5&&key<unsigned((j-4)*8*(1.f-wear*.66f)))tone=key%3?0x987b70u:0xa68c71u;
                tile(l+.002f,l+dx-.002f,a+.002f,a+dz-.002f,
                     {tone+(key%13u)*0x010101u,Granite},.029f);
            }
        }
        for(float side:{-1.f,1.f})for(int j=0;j<4;++j){
            float x=side*(c.half-.041f);
            tile(x-.041f,x+.041f,.16f+(end-.16f)*j/4,.16f+(end-.16f)*(j+1)/4,{0x888580,Granite},.031f);
        }
    }
    // Pale blocks laid lengthwise into City Plus. Two darker wheel
    // runs stop at the joint with the small blocks inside the ramp.
    void cityPaving(float end){
        float edge=c.half-.082f;
        int rows=max(1,int(roundf((end-.16f)/.34f)));
        constexpr int cols=16;
        for(int j=0;j<rows;j++){
            float a=.16f+(end-.16f)*j/rows,b=.16f+(end-.16f)*(j+1)/rows;
            tile(-edge,edge,a,b,{0x767477,Granite},.021f);
            for(int i=0;i<cols;i++){
                float l=edge*(2.f*i/cols-1),r=edge*(2.f*(i+1)/cols-1);
                unsigned k=(i*65267u+j*139057u+103u)*2654435761u;
                k^=k>>12;
                float tread=fabsf(fabsf(.5f*(l+r))-.84f);
                unsigned tone=tread<.21f?0xa19e99u:0xb1adaau;
                if(k%31==4)tone=0x918e8cu;
                if(j==0||i==0||i==cols-1)tone-=0x090909u;
                tile(l+.0035f,r-.0035f,a+.0035f,b-.0035f,{tone+(k%20)*0x010101u,Granite},.029f);
            }
            for(float side:{-1.f,1.f}){
                float x=side*(c.half-.041f);
                tile(x-.041f,x+.041f,a,b,{0x898b89,Granite},.031f);
            }
        }
        tile(-edge,edge,end-.021f,end+.021f,{0x686765,Granite},.032f);
        // Broken, narrow scuffs on the two wheel paths, darkest as a
        // tyre turns in from the street. Leave the joints exposed.
        for(int i=0;i<9;i++){
            float d=.16f+(end-.16f)*(1+(i*7)%rows)/rows;
            float x=(i%2?.84f:-.84f)+.11f*sinf(3.7f*i);
            float drift=.054f*cosf(1.7f*i);
            auto point=[&](float a,float z){
                V p=at(x+a,z);
                return P{p,w.ground(p)+.032f};
            };
            w.select(at(x,d),1);
            w.quad(point(0,d-.19f),point(.021f,d-.19f),point(drift+.009f,d-.04f),point(drift,d-.04f),
                   {i%3?0x908d88u:0x807f7du,Granite});
        }
    }
    // The shop-side return and the warning field at the eastern end
    // of the apron do not extend across the vehicle path.
    void cityWalk(){
        float left=c.half,right=lane.along(w.find(103).pts[3])-c.s;
        if(right-left<1.f)return;
        auto& wall=w.find(103).pts;
        auto& deck=w.crowd->city;
        deck={wall[2],(wall[3]-wall[2]).unit()};
        deck.build(w);
        int cols=int(roundf((right-left)/.30f));
        for(int i=0;i<cols;i++){
            float x=left+(right-left)*i/cols,r=left+(right-left)*(i+1)/cols;
            for(int j=0;j<18;j++){
                float z=.19f+j*.3f;
                unsigned k=(i*71u+j*829u+i*j*17u)*2654435761u;
                k^=k>>15;
                unsigned tone=j<3?0x737780u:0x858891u;
                if(i%5==2&&j%4==2)tone=0xb1aea5u;
                if(k%17==4)tone=0x686e75u;
                if(j>12)tone-=0x0f0f0fu;
                tile(x+.003f,r-.003f,z,z+.294f,{tone+(k%14)*0x010101u,Granite},.024f);
            }
        }
        for(int j=0;j<11;j++)for(int i=0;i<2;i++){
            float x=left+.27f+i*.3f,z=1.31f+j*.3f;
            tile(x-.148f,x+.148f,z,z+.296f,{0xc8a95c,Tactile},.036f);
        }
        float start=left+plazaLead,stop=cityGuideJoint-c.s;
        int count=max(1,int(roundf((stop-start)/.6f)));
        for(int i=0;i<count;i++){
            float l=start+(stop-start)*i/count,r=start+(stop-start)*(i+1)/count;
            tile(l+.001f,r-.001f,1.91f,2.21f,{0xc4a362,Guide},.035f);
        }
    }
    // June 2026 street views. The three adjacent entrances have
    // different laying patterns even where their kerbs are continuous.
    void approach(){
        const bool park=c.id==94,city=c.id==103;
        const float length=c.depth-.042f;
        const float seam=min(length,city?5.38f:park?3.18f:2.76f);
        auto shade=[&](int row,int column){
            unsigned key=(unsigned(row)*139057u+unsigned(column)*65267u)^unsigned(c.id);
            key=(key^(key>>12))*2654435761u;
            unsigned k=key>>24;
            unsigned tone=0x655f61u;
            if(park){
                bool patch=(column<=4&&row>=17&&row<=21)||(column>=12&&column<=14&&row>=9&&row<=11);
                if(patch||k<5)tone=k<130?0x9b958bu:0x976f61u;
            }
            return tone+((key>>16)&15u)*0x010101u;
        };
        // A narrow joint exposes the bedding course. Follow the terrain
        // at all corners, including the two rounded curb returns.
        float step=.112f;
        int row=0;
        if(c.id==92)weave(seam);
        if(city){cityPaving(seam);cityWalk();}
        for(float a=c.id==92||city?seam:.16f;a<length-.001f;++row){
            bool street=a<seam;
            float end=street?seam:length;
            float b=a+(street?step:park?.62f:.19f);
            if(b>end-.012f)b=end;
            float pitch=street?step*2:park?.87f:.19f;
            float shift=street&&row%2?pitch*.5f:0;
            float edge=c.half-.082f;
            for(int col=0;;++col){
                float l=-edge+col*pitch-shift,r=min(edge,l+pitch);
                if(l>=edge)break;
                l=max(l,-edge);
                if(r-l<.009f)continue;
                unsigned color=street?shade(row,col):park?0xafa99fu:city?0x938d84u:0x999999u;
                if(c.id==92)color=0x85878au+((row*37u+col*53u)%23u)*0x010101u;
                tile(l+.0025f,r-.0025f,a+.0025f,b-.0025f,{color,Granite},.029f);
            }
            for(float side:{-1.f,1.f}){
                float x=side*(c.half-.041f);
                tile(x-.041f,x+.041f,a,b,{0x888580,Granite},.031f);
            }
            a=b;
        }
        int n=int(ceilf(c.half*2/.91f));
        for(int j=0;j<n;++j){
            float l=c.half*(2.f*j/n-1),r=c.half*(2.f*(j+1)/n-1);
            tile(l+.003f,r-.003f,-.108f,.16f,{0x989690,Granite},.031f);
            tile(l+.003f,r-.003f,-.12f,-.085f,{0x777571,Granite},.032f);
        }
        if(park)tile(-c.half,c.half,seam-.082f,seam+.082f,{0xd6d2c9,Granite},.036f);
        for(float side:{-1.f,1.f})roundReturn(side,.67f);
        if(city||park)cover(city?-c.half-.49f:c.half+.56f,1.11f,.253f);
    }
    // Flush stone transition on the pedestrian side of a dropped kerb.
    void roundReturn(float side,float radius){
        auto pt=[&](int i,float r){
            float theta=(pi*.5f)*i/12;
            float x=side*(c.half+radius-r*sinf(theta)),d=radius+.17f-r*cosf(theta);
            V p=at(x,d);
            return P{p,w.ground(p)+(c.id==103?islandHeight(x,d)+.009f:.035f)};
        };
        for(int i=0;i<12;++i){
            w.select(pt(i,radius).flat(),1);
            w.quad(pt(i,radius-.06f),pt(i+1,radius-.06f),pt(i+1,radius+.07f),pt(i,radius+.07f),{0x928e85,Granite});
            if(c.id==103){
                auto fill=[&](int j,bool arc){
                    float theta=(pi*.5f)*j/12;
                    float x=side*(c.half+(arc?radius-radius*sinf(theta):0.f));
                    float d=radius+.17f-radius*cosf(theta);
                    V p=at(x,d);
                    return P{p,w.ground(p)+islandHeight(x,d)+.004f};
                };
                w.quad(fill(i,side<0),fill(i,side>0),fill(i+1,side>0),fill(i+1,side<0),
                       {0xaca8a4,Granite});
            }
        }
    }
    void cover(float x,float d,float radius){
        // Cover clips a unit disc from a signed UV square.
        auto lid=[&](float s,float t){
            V p=at(x+s*radius,d+t*radius);
            return P{p,w.ground(p)+.038f};
        };
        w.select(at(x,d),1);
        w.quad(lid(-1,-1),lid(1,-1),lid(1,1),lid(-1,1),{0x554c45,Cover},2,2,-1,-1);
    }
    // The collection area beside the low entrance has a pale, patched
    // surface with a dark joint across the front. Follow the actual jamb.
    void collectionPad(V edge,V u){
        auto point=[&](float t,float d,float h){
            V p=edge+u*t-u.left()*d;
            return P{p,w.ground(p)+h};
        };
        auto strip=[&](float a,float b,float inner,float outer,float height,Paint mat){
            w.quad(point(a,outer,height),point(b,outer,height),point(b,inner,height),
                   point(a,inner,height),mat,b-a,outer-inner,a,inner);
        };
        w.select(edge,1);
        constexpr unsigned shades[]={0x817c75,0x969085,0x85817b,0x87837c,0x777572,0x878077};
        for(int i=0;i<3;i++)for(int j=0;j<2;j++){
            float t=.103f+.581f*i,d=.348f+.801f*j;
            strip(t,t+.581f,d,d+.801f,.031f,{0x544e48,Granite});
            strip(t+.003f,t+.578f,d+.002f,d+.796f,.034f,{shades[2*i+j],Granite});
        }
        w.select(edge,2);
        strip(.103f,1.846f,1.95f,1.964f,.031f,{0x464440,Granite});
        for(int i=0;i<8;i++){
            float t=.143f+.204f*i;
            float d=1.913f+.019f*sinf(i*3.6f);
            strip(t,t+.079f+.019f*(i%4),d,d+.009f,.035f,{0xa7a295,Plain});
        }
    }
    // The last band before each opening has dark impressions in pale
    // concrete. Keep the small rings in the close mesh, flush with the
    // landing, and break the pattern at the low entrance's trench.
    void stampedSill(float edge,float from,float to){
        const bool low=c.id==78;
        const int cols=low?19:23,rows=low?3:4;
        const float pitch=.193f,dy=(to-from)/rows;
        tile(-edge,edge,from,to,{0x898984,Granite},.031f);
        for(int i=-cols/2;i<=cols/2;i++){
            float x=i*pitch;
            for(int j=0;j<rows;j++){
                float d=from+dy*(j+.5f);
                unsigned tone=(i*17+j*23+i*j*5+500)%13;
                float path=fabsf(fabsf(x)-.78f-.027f*(j-1));
                float wear=clamp(1.f-path/.34f,0.f,1.f);
                bool worn=wear>.40f;
                unsigned base=0xa4a5a2u+tone*0x010101u-unsigned(16*wear)*0x010101u;
                tile(x-.095f,x+.095f,d-dy*.49f,d+dy*.49f,{base,Granite},.034f);
                w.select(at(x,d),2);
                auto rim=[&](int k,float r){
                    float angle=2*pi*k/10;
                    V p=at(x+r*cosf(angle),d+r*sinf(angle));
                    return P{p,w.ground(p)+.036f};
                };
                float inside=.041f+.008f*wear;
                P outer=rim(0,.064f),inner=rim(0,inside);
                for(int k=0;k<10;k++){
                    unsigned ink=worn?0x757675u:0x5e6061u;
                    if((k+tone)%10<3)ink=worn?0x81817fu:0x767876u;
                    P nextOuter=rim(k+1,.064f),nextInner=rim(k+1,inside);
                    w.quad(outer,nextOuter,nextInner,inner,{ink,Plain});
                    outer=nextOuter;inner=nextInner;
                }
            }
        }
    }
    void passageGutter(bool low){
        // Narrow, broken asphalt beside the lower garage. A lighter
        // poured channel surrounds the grate at the higher one.
        float drain=low?c.basinStart():-1.31f;
        float end=drain+(low?.463f:.52f);
        const float l=low?drain-.11f:-c.half-.07f,r=c.half+.09f;
        auto course=[&](float a,float b){
            int n=max(1,int(ceilf((b-a)/.81f)));
            for(int i=0;i<n;i++){
                float x=a+(b-a)*i/n,t=a+(b-a)*(i+1)/n;
                unsigned col=low?0x676563u:0x9e9a92u;
                tile(x,t,-.42f,-.109f,{0x535252,Granite},.017f);
                tile(x+.004f,t-.004f,-.413f,-.116f,{col+(i*7u%12)*0x010101u,Granite},.019f);
            }
        };
        course(l,drain-.035f);course(end+.035f,r);
        if(low){
            tile(drain-.035f,end+.035f,-.42f,-.044f,{0x675d53,Metal},.033f);
            tile(drain-.009f,end+.009f,-.385f,-.279f,{0x454240,Metal},.036f);
            for(float z:{-.226f,-.138f})
                tile(drain-.004f,end+.004f,z,z+.013f,{0x746a61,Metal},.039f);
        }else{
            tile(drain-.035f,end+.035f,-.429f,-.097f,{0x766f65,Granite},.030f);
            for(float z:{-.371f,-.181f})
                tile(drain+.014f,end-.014f,z,z+.011f,{0x68635d,Metal},.041f);
        }
        for(float x:{drain+.011f,end-.029f})for(float z:{-.411f,-.119f})
            tile(x,x+.018f,z,z+.017f,{0x8c7964,Metal},.043f);
        auto pt=[&](float x,float d,float h){
            V p=at(x,d);
            return P{p,w.ground(p)+h};
        };
        // The filled edge breaks into exposed stones, with gaps between
        // the fragments. Stay clear of the iron plate and yellow paint.
        float start=low?-.98f:end+.065f;
        int count=low?21:11;
        float width=low?.094f:.063f;
        w.select(at(start,-.22f),2);
        auto fracture=[&](int i){return -.138f-(low?.128f:.066f)*((i*17+i*i*13)%29)/29;};
        for(int i=0;i<count;i++){
            float x=start+i*width,t=x+width;
            float a=fracture(i),b=fracture(i+1);
            w.quad(pt(x,a,.022f),pt(t,b,.022f),pt(t,-.111f,.022f),pt(x,-.111f,.022f),
                   {i%3?0x484548u:0x555051u,Plain});
            if(i%5==1)continue;
            for(int j=0;j<(low?3:1);j++){
                float u=x+width*(.12f+.27f*j),d=a+(b-a)*(.12f+.27f*j);
                float size=.009f+.004f*((i+3*j)%5);
                unsigned shade=(i+2*j)%4?0x918a82u:0xb8ada0u;
                w.quad(pt(u-size*.43f,d,.025f),pt(u,d-size*.57f,.025f),
                       pt(u+size,d+.002f,.027f),pt(u+.003f,d+size*.82f,.026f),{shade,Granite});
            }
        }
        for(float x:{-.97f,.51f,1.27f}){
            if(x<=end+.1f)continue;
            for(int i=0;i<6;i++){
                float z=-.406f+.043f*i,t=x+((i%3)?-.037f:.062f);
                w.quad(pt(x,z,.024f),pt(x+.009f,z,.024f),pt(t+.009f,z+.043f,.024f),
                       pt(t,z+.043f,.024f),{0x494647,Plain});
                x=t;
            }
        }
    }
    void dinerWalk(V u){
        // Extend the kerb-side squares into the deep setback. The last row
        // meets the angled shop wall. Keep the red drive's stone border.
        const auto& wall=w.find(80).pts;
        const V v=-u.left(),origin=at(0,c.depth);
        const float centre=(wall[5]-wall[4]).len()*.15f;
        const V base=wall[4]+u*((centre+2.13f+.56f+8.95f)*.5f-1.815f)+v*.550f;
        const float top=w.ground(base)+.032f;
        auto level=[&](V p){
            V d=p-base;
            float radius=max(fabsf(dot(d,u)),fabsf(dot(d,v)));
            float level=top-.004f;
            return level+(w.ground(p)+.024f-level)*clamp((radius-.22f)*6.f,0.f,1.f);
        };
        auto seam=[&](float x,float d){
            V p=at(-c.half-x,d);
            return P{p,level(p)};
        };
        w.select(base,1);
        for(int i=0;i<13;i++){
            float l=.30f*i+.003f,r=l+.294f;
            auto depth=[&](float x){
                return c.depth-dot(at(-c.half-x,c.depth)-origin,v)/dot(lane.base.u.left(),v);
            };
            for(int j=0;;j++){
                float d=2.89f+.30f*j;
                if(d+.01f>=min(depth(l),depth(r)))break;
                unsigned n=(i*47u+j*87u+i*j*31u)%103u;
                unsigned color=n<6?0x827673u:n>96?0x736f6eu:0x93908au;
                w.quad(seam(l,d),seam(r,d),seam(r,min(d+.294f,depth(r))),seam(l,min(d+.294f,depth(l))),
                       {color+((n%18)*0x010101u),Granite},.294f,.294f,l,d);
            }
        }
        // Flat repair at the casting. It straddles the 84 mm edge trim,
        // so break that trim locally instead of drawing over it.
        auto pt=[&](float x,float t){
            V p=base+u*x+v*t;
            return P{p,top};
        };
        w.quad(pt(-.119f,-.299f),pt(.184f,-.299f),pt(.184f,.179f),pt(-.119f,.179f),{0x867b68,Granite});
        for(int i=0;i<12;i++){
            auto mark=[&](int j,float r){
                float a=j*pi/6;
                return P{base+u*(r*cosf(a))+v*(r*sinf(a)),top+.002f};
            };
            float r=.109f+.003f*(i%4);
            w.quad(mark(i,.093f),mark(i,r),mark(i+1,r),mark(i+1,.093f),{i%3?0x715042u:0x845e48u,Plain});
        }
        // A row of dots beside the driveway meets the longitudinal ribs.
        // The two oxidised covers sit between the rail and the ribs.
        float back=c.depth-.69f;
        for(int j=0;j<6;j++){
            float d=back-.30f*(j+1);
            tile(-c.half-.39f,-c.half-.094f,d,d+.296f,{j%3?0xd3ac55u:0xc49b50u,Tactile},.039f);
        }
        for(int i=0;i<12;i++){
            float x=-c.half-.394f-i*.30f;
            tile(x-.296f,x,back-.90f,back-.604f,{i%5?0xd4ac59u:0xc69c51u,Guide},.039f);
        }
        for(float x:{.76f,1.42f})cover(-c.half-x,back-.285f,.153f);
    }
    void passage(){
        // The two neighbouring drives have different depths and brick
        // patterns. Keep the raised separator between them open to view.
        bool low=c.id==78;
        // Both warning boxes project past the jambs. The shorter drive
        // has a recessed backing below the lintel.
        const auto& wall=w.find(c.id).pts;
        int i=low?1:4;
        V u=(wall[i+1]-wall[i]).unit();
        V box=at(0,c.depth)+u*(low?2.006f:-2.39f)-u.left()*(low?.338f:.516f);
        // Allow 22 mm on each side for the hinge and the tilt of
        // a metre-tall wheel bin on the sloping approach.
        w.solid(box,u,.324f,.224f);
        passageGutter(low);
        float edge=c.half-.084f;
        float landing=c.depth-(low?1.29f:4.55f);
        for(int j=0;;++j){
            float a=.18f+j*.128f;
            if(a>=landing-.006f)break;
            float b=min(landing,a+.128f);
            for(int i=0;;++i){
                float l=-edge+(i-.5f*(j%2))*.242f,r=min(edge,l+.242f);
                if(l>=edge)break;
                l=max(l,-edge);
                unsigned k=(i*1171u+j*2843u)*2654435761u;
                k=(k^(k>>13))*2246822519u;
                unsigned shade=low?0x7a7070u:0x806769u;
                if(low&&(k>>24)<58)shade=k%2?0x9a866fu:0x8f7068u;
                if((k>>24)>227)shade=low?0x675c5eu:0x725b60u;
                tile(l+.003f,r-.003f,a+.003f,b-.003f,{shade+((k>>16)&15)*0x010101u,Granite},.029f);
            }
        }
        float sill=low?landing:c.depth-.849f;
        for(float a=landing;a<sill-.004f;a+=.294f)
            for(float x=-edge;x<edge-.003f;x+=.342f)
                tile(x,min(edge,x+.342f),a,min(sill,a+.294f),{0x986e65u,BrickGrey},.029f);
        stampedSill(edge,sill,c.depth-(low?.598f:.04f));
        if(low){
            // Short pale brick courses continue behind the trench up
            // to the building line. Leave the stamped strip in front.
            tile(-edge,edge,c.depth-.598f,c.depth-.337f,{0x696a6b,Granite},.029f);
            for(int j=0;j<3;j++)for(int i=0;i<16;i++){
                float x=edge*(i/8.f-1.f),d=c.depth-.337f+j*.099f;
                tile(x,x+edge/8,d,d+.099f,{0xa39c91,BrickGrey},.029f);
            }
        }
        for(float sign:{-1.f,1.f}){
            float x=sign*(c.half-.042f);
            bool repair=!low&&sign<0;
            float end=repair?c.depth-.78f:c.depth-.04f;
            for(float d=.18f;d<end-.004f;d+=.48f)
                tile(x-.042f,x+.042f,d,min(d+.48f,end),{0x928f89,Granite},.032f);
            if(repair)tile(x-.042f,x+.042f,c.depth-.22f,c.depth-.04f,{0x928f89,Granite},.032f);
        }
        for(int j=0;j<6;++j){
            float x=c.half*(j/3.f-1.f);
            tile(x+.004f,x+c.half/3-.004f,-.115f,.18f,{0x97948d,Granite},.032f);
        }
        float side=low?1.f:-1.f;
        roundReturn(side,low?1.09f:.76f);
        // Cool square pavers under the shop entrances. End each patch
        // at the actual edge and keep the tactile strips above it.
        for(int j=0;j<9;++j)for(int i=0;i<13;++i){
            float x=side*(c.half+.15f+.30f*i),d=.19f+j*.30f;
            unsigned k=(i*39u+j*83u+i*j*7u)%97;
            unsigned base=k<5?0xa69c8fu:0x828387u;
            tile(x-.147f,x+.147f,d,d+.294f,{base+(k%17)*0x010101u,Granite},.024f);
        }
        auto guide=[&](float x,float end,float a,float b,Paint p){tile(min(x,end),max(x,end),a,b,p,.038f);};
        float offset=c.half+.42f;
        guide(side*(offset+(low?.30f:0.f)),side*(offset+5.68f),1.94f,2.24f,{0xcaaa64,Guide});
        for(int j=0;j<6;++j)for(int k=0;k<(low?2:1);++k){
            float x=offset+k*.3f;
            guide(side*(x-.297f),side*x,1.19f+j*.3f,1.486f+j*.3f,{0xc5a159,Tactile});
        }
        if(low){
            // The yellow bands fade as they cross the patched pavers.
            for(int j=0;j<3;++j)for(int i=0;i<13;++i){
                float x=(i-6)*.266f,d=1.985f+j*.097f;
                tile(x-.128f,x+.128f,d,d+.044f,{i%4?0xa68b60u:0x927e69u,Granite},.036f);
            }
            cover(c.half+1.96f,1.03f,.262f);
            // Narrow patched island between the two garages.
            for(const auto& high:lane.cuts)if(high.id==80){
                float l=high.s+high.half-c.s,r=-c.half;
                for(int j=0;j<15;++j)for(int i=0;i<8;++i){
                    float x=l+(r-l)*i/8,d=.18f+j*.243f;
                    unsigned k=(j*37u+i*47u+j*i*13u)%73u;
                    unsigned tone=k<18?0x8d7867u:0x746e68u;
                    tile(x+.003f,x+(r-l)/8-.003f,d,d+.237f,{tone+(k%22)*0x010101u,Granite},.026f);
                }
                cover(l+(r-l)*.62f,1.57f,.215f);
            }
            // Two shallow stone steps under the timber storefront.
            // Align the treads with the actual facade, not the road.
            const auto& wall=w.find(78).pts;
            V u=(wall[2]-wall[1]).unit(),v=-u.left(),p=at(0,c.depth)-u*3.814f;
            collectionPad(at(0,c.depth)+u*1.59f,u);
            float h=w.ground(p+v*.038f);
            for(int i=0;i<2;++i)for(int j=-2;j<2;++j){
                V q=p+u*((j+.5f)*.728f)+v*(.72f-.34f*i);
                float top=h+.087f+i*.084f;
                w.select(q,1);
                w.box(q,u,.723f,.356f,top-.327f,.327f,{0x8c8174,Granite});
                w.box(q+v*.165f,u,.723f,.031f,top-.031f,.032f,{0x645950,Granite});
            }
        }else{
            dinerWalk(u);
            for(int j=0;j<12;++j){
                float d=c.depth-.22f-j*.286f;
                tile(edge-.233f,edge,d-.286f,d,j%2?black:yellow,.045f);
            }
            tile(-1.31f,-.79f,-.425f,-.105f,steel,.036f);
            for(int j=0;j<8;++j)tile(-1.28f+.061f*j,-1.247f+.061f*j,-.406f,-.12f,black,.039f);
            tile(-1.29f,-.81f,-.276f,-.254f,steel,.042f);
        }
    }
    // The two red strips are visible in the shadow behind the white
    // jambs. The closed building line still bounds travel at street level.
    void towerGate(V u){
        V mouth=at(0,c.depth),in=u.left(),run=in+u*.0645f;
        V pivot=mouth+run*1.78f;
        float y=w.ground(mouth);
        w.select(mouth,1);
        for(float side:{-1.f,1.f})for(int k=0;k<10;k++){
            V p=mouth+run*(.285f*k-.272f)+u*(side*1.931f);
            float h=w.ground(p);
            w.box(p,run.unit(),.285f,.224f,h-.04f,.19f,k%2?black:Paint{0xc79032,Metal});
        }
        V post=pivot-u*1.624f;
        w.box(post,u,.39f,.43f,y-.07f,1.21f,{0x33343b,Steel});
        w.box(post,u,.396f,.442f,y+1.09f,.065f,black);
        w.face(post-in*.222f,u,.23f,y+1.03f,.021f,{0x9cc254,Bulb});
        w.box(pivot+u*.12f,u,3.16f,.086f,y+.887f,.109f,{0x42363b,Metal});
        for(float x:{-.89f,.97f}){
            V strip=pivot+u*x-in*.045f;
            w.face(strip,u,.94f,y+.906f,.071f,{0x872534,Plain});
            w.face(strip-in*.004f,u,.91f,y+.921f,.039f,{0xff3948,Bulb});
        }
    }
    // Shallow, worn imprints on the concrete. Draw each shared edge
    // once, conforming the corners to the ground below the two tracks.
    void stampedJoints(){
        constexpr float dx=.218f,dz=.126f;
        for(int i=-5;i<=5;++i)for(int j=0;j<13;++j){
            V centre={i*dx*2+(j%2)*dx,.16f+j*dz*3};
            auto edge=[&](V a,V b){
                a=a+centre; b=b+centre;
                if(max(fabsf(a.x),fabsf(b.x))>=c.half||min(a.z,b.z)<.153f)return;
                V width=(a-b).unit().left()*.005f;
                auto corner=[&](V q){
                    V p=at(q.x,q.z);
                    return P{p,w.ground(p)+.032f};
                };
                w.select(at(a.x,a.z),2);
                w.quad(corner(a-width),corner(a+width),corner(b+width),corner(b-width),
                       {((i-j)%3)?0x797775u:0x83817eu,Plain});
            };
            edge({dx,-dz},{dx,dz});
            edge({dx,dz},{0,2*dz});
            edge({0,2*dz},{-dx,dz});
        }
    }
    // North-facing pair next to the western crossing. The warning
    // blocks stop before each cut, outside the width used by a car.
    void lohasApron(){
        const auto& wall=w.find(85).pts;
        V u=(wall[1]-wall[0]).unit(),out=-u.left();
        auto pt=[&](float x,float d,float rise){
            V p=wall[1]+u*x+out*d;
            return P{p,w.ground(p)+rise};
        };
        auto slab=[&](float x,float r,float inner,float outer,float y,Paint m){
            w.quad(pt(x,inner,y),pt(r,inner,y),pt(r,outer,y),pt(x,outer,y),m,r-x,outer-inner);
        };
        // Narrow patch under the connections, ending at the actual wall
        // return rather than extending through the gap to the next parcel.
        w.select(wall[1],1);
        slab(-1.93f,.29f,.29f,1.57f,.032f,{0x676560,Granite});
        for(int i=0;i<4;++i){
            float x=-1.928f+.555f*i;
            unsigned tint=i==0?0x87817a:i==2?0x96928e:0x908e89;
            slab(x,x+.549f,.293f,1.563f,.037f,{tint,Granite});
        }
        // The end of the short granite upstand is exposed next to
        // the hydrants. Its bed follows the slope back to the pillar.
        constexpr float l=.239f,r=.352f,a=.287f,b=1.335f,top=.218f;
        auto rim=[&](float x,float d,float x1,float d1){
            auto course=[&](float lo,float hi,Paint paint){
                w.quad(pt(x,d,lo),pt(x1,d1,lo),pt(x1,d1,hi),pt(x,d,hi),paint);
            };
            course(-.008f,.066f,{0x4d4b48,Granite});
            course(.066f,top-.009f,{0x696966,Granite});
            course(top-.009f,top,{0x898781,Granite});
        };
        rim(l,b,l,a);rim(l,a,r,a);rim(r,a,r,b);rim(r,b,l,b);
        slab(l,r,a,b,top,{0x94918a,Granite});
        slab(l,r,b,1.572f,.044f,{0x807e74,Granite});
        slab(l+.007f,l+.025f,a+.003f,b-.012f,top+.0015f,{0xb4ada3,Granite});
        constexpr float radius=(r-l)*.5f;
        w.block(pt(l+radius,a+radius,0).flat(),pt(l+radius,b-radius,0).flat(),radius+.005f);
        // Two remnants of the dotted paving on the hydrant side of the
        // garage. The intervening grey infill runs down to the pavement.
        slab(-2.196f,.35f,1.575f,3.382f,.028f,{0x57595b,Granite});
        for(int j=0;j<6;++j){
            float d=1.58f+.30f*j;
            slab(-.383f,.345f,d,d+.294f,.034f,{j<3?0x77787bu:0x80828au,Granite});
            slab(-1.588f,-.994f,d,d+.294f,.035f,{j%3?0x6a6d77u:0x70747du,Granite});
            for(int i:{0,1,4,5}){
                float x=-2.19f+.30f*i;
                bool infill=i>1&&j==0;
                unsigned tint=i<2?0x706659u:0x716d67u;
                if((i*5+j)%7==1)tint+=0x070603;
                if((3*i+j)%5==0)tint-=0x080604;
                slab(x,x+.295f,d,d+.295f,.036f,infill?Paint(0x707173,Granite):Paint(tint,Tactile));
            }
        }
        slab(-1.59f,.35f,1.58f,1.666f,.038f,{0x666b71,Granite});
        w.select(wall[1],2);
        for(int i=0;i<12;++i){
            float x=-1.55f+.144f*i,d=1.60f+.011f*(i%4);
            slab(x,x+.035f+.009f*(i%5),d,d+.012f,.0395f,{i%3?0x535659u:0x91918du,Plain});
        }
        for(int i=0;i<9;++i){
            float x=-1.88f+.222f*i;
            float d=1.51f+.016f*sinf(i*17.f);
            slab(x,x+.068f+.015f*(i%4),d,d+.008f,.0385f,{0xbbb5a6,Plain});
        }
    }

    void northPair(){
        bool glass=c.id==93;
        // Parking equipment projects beyond the wall collision line.
        // Match both housings and the two stencilled faces at the jambs.
        const auto& wall=w.find(c.id).pts;
        V edge=wall[1]-wall[0],u=edge.unit();
        V mouth=wall[0]+edge*(glass?.139f:.867f);
        V alarm=mouth+u*(glass?-3.305f:2.135f)-u.left()*.391f;
        w.solid(alarm,u,.29f,.29f);
        float side=glass?-1.f:1.f;
        float margin=c.half+.12f;
        float end=glass?towerApron:southApron;
        auto pad=[&](float l,float r,float a,float b,Paint m,float h){
            tile(glass?-r:l,glass?-l:r,a,b,m,h);
        };
        // Staggered pavement with scattered darker replacement blocks.
        for(int j=0;j<26;++j){
            float d=.176f+j*.146f;
            for(int i=0;;++i){
                float l=margin+.283f*(i-(j%2)*.5f);
                if(l>=end)break;
                float r=min(end,l+.283f);
                l=max(margin,l);
                if(r-l<.009f)continue;
                unsigned k=(i*8609u+j*7907u)*2654435761u;
                k=(k^(k>>12))*2246822519u;
                unsigned tone=(k>>24)<25?0x797777u:(k>>24)>234?0xb1ada6u:0x989797u;
                pad(l+.003f,r-.003f,d,d+.141f,{tone+((k>>17)&15u)*0x010101u,Granite},.022f);
            }
        }
        for(float d=.15f;d<c.depth-.04f;){
            float b=min(c.depth-.04f,d+(glass?.48f:.17f));
            float pitch=glass?.77f:.322f;
            for(float x=-c.half;x<c.half-.008f;x+=pitch){
                float r=min(c.half,x+pitch);
                float gap=glass?.0004f:.003f;
                unsigned tint=glass?(d>c.depth-.83f?0x706f71u:0x929193u):
                                    (fabsf(x+.16f)<.37f?0x979698u:0x89898au);
                if(b-d>gap*2)tile(x+gap,r-gap,d+gap,b-gap,{tint,Granite},.029f);
            }
            d=b;
        }
        // The rounded return is level with the driveway throat.
        for(int j=0;j<10;++j){
            auto pt=[&](int i,float rad){
                float t=i*pi/20;
                V p=at(side*(c.half+.90f-rad*sinf(t)),1.04f-rad*cosf(t));
                return P{p,w.ground(p)+.034f};
            };
            w.select(pt(j,.9f).flat(),1);
            w.quad(pt(j,.8f),pt(j+1,.8f),pt(j+1,.915f),pt(j,.915f),{0x868480,Granite});
        }
        tile(-c.half,c.half,-.08f,.15f,{0x85817b,Granite},.031f);
        pad(c.half,c.half+.11f,1.04f,c.depth-.14f,{0x8c8a85,Granite},.033f);
        pad(margin+(glass?.60f:.62f),end,apronInset-.15f,apronInset+.15f,{0xbda054,Guide},.036f);
        for(int i=0;i<2;++i)for(int j=0;j<5;++j)
            pad(margin+.30f*i,margin+.30f*i+.296f,1.33f+j*.3f,1.626f+j*.3f,{0xc8a959,Tactile},.036f);
        if(!glass){
            lohasApron();
            // Stone at the end of the shop walk, flush with the pavers.
            for(int i=0;i<15;i++){
                float l=margin+i*.418f;
                pad(l,l+.412f,4.f,4.32f,{0x807d79,Granite},.027f);
            }
            return;
        }
        // Two different lids. The red one sits in front of the glass
        // return, the darker one has a square frame in the grey walk.
        V door=at(0,c.depth)+u*5.05f-u.left()*.655f;
        towerGate(u);
        stampedJoints();
        // Grey stone landing. Follow the angled glazing instead of
        // extending the path's warning strip across the service lid.
        for(int i=0;i<10;i++)for(int j=0;j<3;j++){
            V p=door+u*(i*.53f-2.48f)-u.left()*(j*.477f);
            auto corner=[&](float x,float z){
                V q=p+u*x+u.left()*z;
                return P{q,w.ground(q)+.028f};
            };
            w.select(p,1);
            w.quad(corner(-.26f,-.236f),corner(.26f,-.236f),corner(.26f,.236f),corner(-.26f,.236f),
                   {(i+3*j)%4?0x858487u:0x777679u,Granite});
        }
        auto lid=[&](V p,float size,Paint color,Paint edging){
            auto pt=[&](float x,float z,float scale,float h){
                V q=p+(u*x+u.left()*z)*(scale*size);
                return P{q,w.ground(q)+h};
            };
            w.select(p,1);
            auto square=[&](float r,float h,Paint m){
                w.quad(pt(-1,-1,r,h),pt(-1,1,r,h),pt(1,1,r,h),pt(1,-1,r,h),m,2,2,-1,-1);
            };
            square(1.22f,.035f,edging);
            square(1,.041f,color);
        };
        lid(door-u.left()*.97f,.311f,{0xb5453f,Cover},{0xafaaa2,Granite});
        lid(at(-c.half-5.9f,1.38f),.321f,{0x765b52,Cover},{0x806861,Steel});
        // Hairline repairs run across the poured apron, clear of the grate.
        for(int i=0;i<3;++i)for(int j=0;j<9;++j){
            auto pt=[&](int k,float t){
                float x=-1.64f+i*1.47f+.069f*k+.089f*sinf(i+2.6f*k);
                V p=at(x+t,.45f+.219f*k+.043f*sinf(5.f*i+k));
                return P{p,w.ground(p)+.034f};
            };
            w.select(pt(j,0).flat(),2);
            w.quad(pt(j,0),pt(j+1,0),pt(j+1,.009f),pt(j,.009f),{0x6e6c68,Plain});
        }
    }
    // From the end of the curved crossing to the red utility inset.
    // Follow the taper between the north kerb and the shop windows.
    void plazaFront(){
        const auto& pts=w.find(116).pts;
        V wall=pts[4]-pts[3];
        float start=lane.along(pts[3]),span=dot(wall,lane.base.u);
        float end=c.s-c.half-.12f;
        if(span<1||end<=Lane::tangent)return;
        auto back=[&](float s){
            V p=pts[3]+wall*((s-start)/span);
            return dot(p-lane.kerb(s,1),lane.base.u.left());
        };
        auto strip=[&](float a,float b,float l,float r,float u,float v,Paint m){
            auto ground=[&](float s,float d){
                V p=lane.kerb(s,1,d);
                return P{p,w.ground(p)+.022f};
            };
            w.select(lane.kerb(a,1,l),1);
            w.quad(ground(a,l),ground(b,r),ground(b,v),ground(a,u),m,b-a,u-l,a,l);
        };
        // The final 4.8 m already has its own paving and tree border.
        // Wrap the remaining bands behind it without covering the inset.
        const float joint=end-4.8f;
        for(int row=0;row<19;row++){
            float d=.19f+row*.30f;
            float limit=row<10?joint:end;
            int count=int(roundf((limit-Lane::tangent)/.30f));
            for(int i=0;i<count;i++){
                float a=Lane::tangent+(limit-Lane::tangent)*i/count+.003f;
                float b=Lane::tangent+(limit-Lane::tangent)*(i+1)/count-.003f;
                float left=min(d+.294f,back(a)-.64f),right=min(d+.294f,back(b)-.64f);
                if(min(left,right)-d<.008f)continue;
                unsigned k=(i*3299u+row*457u+row*i*71u)*2654435761u;
                k=(k^(k>>15))*2246822519u;
                unsigned tone=k%21==1?0xb1b4b6u:k%21<4?0x707988u:0x8a939eu;
                if(row<=2||fabsf(d-2.2f)<.20f)tone-=0x090909u;
                strip(a,b,d,d,left,right,{tone+((k>>16)%14)*0x010101u,Granite});
            }
        }
        // Light stone sill with a darker joint along its weathered lip.
        int n=int(roundf((end-start)/.57f));
        for(int i=0;i<n;i++){
            float a=start+(end-start)*i/n+.004f,b=start+(end-start)*(i+1)/n-.004f;
            float l=back(a),r=back(b);
            strip(a,b,l-.64f,r-.64f,l-.595f,r-.595f,{0x686463,Granite});
            strip(a,b,l-.59f,r-.59f,l-.12f,r-.12f,{i%6?0xb5b7b6u:0x989da3u,Granite});
        }
    }
    // Alternating paving under the shop canopies. Leave the through strip
    // flush with the sloping sidewalk, including the small square repairs.
    void plazaWalk(bool west){
        if(!west){
            for(auto& next:lane.cuts)if(next.id==103){
                const float left=c.half,right=next.s-c.s-next.half;
                if(right-left<=2*plazaLead)return;
                const int cols=int(roundf((right-left)/.30f));
                const float dx=(right-left)/cols;
                for(int i=0;i<cols;i++){
                    const float l=left+dx*i;
                    for(int row=0;row<17;row++){
                        float z=.19f+row*.30f;
                        unsigned k=(i*3347u+row*713u+i*row*29u)*2654435761u;
                        k^=k>>12;
                        unsigned tone=row<3?0x727780u:row>11?0x71757bu:0x868995u;
                        if(i%5==2&&row%4==2)tone=0xb6b4a9u;
                        if(k%19==3||((i==9||i==10)&&row>=3&&row<=6))tone=0x606875u;
                        tile(l+.003f,l+dx-.003f,z,z+.294f,{tone+(k%15)*0x010101u,Granite},.024f);
                    }
                }
                // Finish against the warning pad before the 103 ramp.
                // Cut the last run to fit the two independently located aprons.
                for(int i=0;i<2;i++)for(int j=0;j<5;j++){
                    // Offset the first row past the round service cover.
                    float x=right-.27f-i*.30f,z=1.42f+j*.30f;
                    tile(x-.148f,x+.148f,z,z+.296f,{0xc8a95c,Tactile},.036f);
                }
                float a=left+plazaLead,b=right-plazaLead;
                int n=max(1,int(roundf((b-a)/plazaPitch)));
                for(int i=0;i<n;i++)
                    tile(a+(b-a)*i/n+.001f,a+(b-a)*(i+1)/n-.001f,
                         plazaInset-.15f,plazaInset+.15f,{0xbca05a,Guide},.035f);
            }
            return;
        }
        for(int row=0;row<10;++row)for(int j=0;j<16;++j){
            float x=-(c.half+.15f+j*.30f),z=.19f+row*.30f;
            unsigned h=(j*19u+row*47u+row*j*33u)%79u;
            unsigned tone=0x888788u;
            if(j%4==3&&row%4==2)tone=0xa9a59bu;
            tile(x-.147f,x+.147f,z,z+.294f,{tone+(h%15u)*0x010101u,Granite},.024f);
        }
        plazaFront();
        // Rectangular red inset beside the tree, outside the tactile turn.
        float x=-c.half-1.68f;
        tile(x-.574f,x+.574f,.51f,1.378f,{0x4e4a49,Metal},.032f);
        for(int j=0;j<3;++j)for(int i=0;i<4;++i){
            float l=x-.549f+i*.275f,z=.538f+j*.272f;
            tile(l,l+.269f,z,z+.266f,{(i+j)%3?0x996154u:0x915951u,Granite},.035f);
        }
    }
    // The two drives share one pale gutter, interrupted by the iron
    // inlets. Cast the joints along the slope, not through either grate.
    void plazaGutter(const Cut& next){
        float left=-c.half-.94f,right=next.s-c.s+next.half+.64f;
        float a=c.basinStart(),b=next.s-c.s+next.basinStart();
        auto run=[&](float start,float end){
            int count=max(1,int(roundf((end-start)/.91f)));
            for(int i=0;i<count;i++){
                float l=start+(end-start)*i/count,r=start+(end-start)*(i+1)/count;
                unsigned tone=i%4==1?0xa4a4a1u:i%4==2?0xbab7afu:0xb0aeabu;
                if(r>b-2.05f&&l<b)tone=i%2?0x898882u:0x999992u;
                tile(l+.004f,r-.004f,-.421f,-.084f,{tone,Granite},.018f);
                tile(l,r,-.442f,-.422f,{0x514e49,Plain},.016f);
                tile(l,r,-.133f,-.089f,{0x797975,Granite},.021f);
            }
        };
        run(left,a-.034f);
        run(a+.496f,b-.034f);
        run(b+.496f,right);
        for(float d:{a,b}){
            tile(d-.034f,d+.496f,-.421f,-.365f,{0x706e69,Granite},.022f);
            // Short ties crossing the seven slots in the old iron grid.
            for(float z:{-.209f,-.148f,-.093f})
                tile(d-.012f,d+.475f,z,z+.011f,{0x504c48,Metal},.042f);
        }
        // Broken joint just upstream of the lower drain.
        float x=b-.428f;
        for(int i=0;i<7;i++){
            float r=x+(i%3==0?.087f:-.038f);
            auto v=[&](float t,float d){
                V p=at(t,d);
                return P{p,w.ground(p)+.024f};
            };
            float z=-.411f+i*.047f;
            w.select(at(x,z),1);
            w.quad(v(x,z),v(x+.012f,z),v(r+.012f,z+.047f),v(r,z+.047f),{0x53504a,Plain});
            x=r;
        }
    }
    float islandHeight(float x,float z)const{
        if(z>=1.05f)return .028f;
        float top=lip(lane,at(x,0));
        return .028f+max(0.f,top-.035f)*clamp((1.05f-z)/.96f,0.f,1.f);
    }
    // The display stands in front of the left pier of Leaders Plaza.
    // Its yellow footing ends before the corner guard and the cable.
    void vacancyBoard(float right,float depth){
        V p=at(right-.417f,depth-.704f),u=lane.base.u,n=-u.left();
        float y=w.ground(p)+.028f;
        const Paint frame{0x353437,Steel},rubber{0x222125},yellowFoot{0xc79537,Granite};
        auto box=[&](float x,float d,float h,float width,float length,float height,Paint mat){
            w.box(p+u*x+n*d,u,width,length,y+h,height,mat);
        };
        w.select(p,1);
        w.solid(p,u,.446f,.429f);
        box(0,0,-.024f,.446f,.429f,.157f,yellowFoot);
        box(0,0,.132f,.426f,.407f,.014f,{0xe3b854,Plain});
        box(0,0,.146f,.216f,.211f,.021f,frame);
        box(0,0,.16f,.081f,.084f,1.88f,frame);
        box(0,.016f,1.045f,.449f,.165f,.531f,{0x252630,Plain});
        box(0,.023f,1.574f,.465f,.189f,.021f,frame);
        box(0,.10f,1.099f,.388f,.019f,.173f,rubber);
        // The photographed digits are a momentary reading, not a capacity.
        for(int i=0;i<3;++i)for(int j=0;j<2;++j)
            box(.03f+i*.043f,.114f,1.137f+.062f*j,.022f,.009f,.018f,
                i==1&&!j?Paint(0x295143):Paint(0x82d998));
        mallramp::lettering(w,p+n*.108f,u,y+1.456f,.057f,L"주차가능대수",{0xe2dfcd});
        w.pole({p,y+1.988f},{p,y+2.032f},.073f,rubber,10);
        w.pole({p,y+2.032f},{p,y+2.14f},.064f,{0x98242b,CarPaint},10,.88f);
        w.pole({p,y+2.14f},{p,y+2.157f},.057f,{0xb73b3a,CarPaint},10,.58f);
        w.select(p,2);
        for(float s:{-1.f,1.f}){
            for(float k:{-1.f,1.f})
                box(.079f*s,.075f*k,.167f,.023f,.023f,.016f,{0x8c8274,Steel});
            box(.201f*s,.102f,1.087f,.011f,.012f,.423f,{0x454850,Metal});
            box(.198f*s,.216f,.025f,.032f,.006f,.014f,{0x755f45,Plain});
        }
        for(int i=0;i<5;++i)box(-.172f+.053f*i,.101f,1.504f,.038f,.008f,.012f,{0x918c77,Plain});
        for(int i=0;i<4;++i)box(0,.044f,1.665f+i*.064f,.046f,.008f,.029f,{0x9a4136,Plain});
    }
    void plazaRepairs(float left,float right,float rear){
        // The large lid interrupts the grey blocks. The smaller cap is
        // in the interlocking bricks east of the return, not on the kerb.
        auto point=[&](V q,float h){
            V p=at(q.x,q.z);
            return P{p,w.ground(p)+islandHeight(q.x,q.z)+h};
        };
        auto collar=[&](V p,float radius,float spread){
            w.select(at(p.x,p.z),1);
            auto rim=[&](int j,bool outer){
                float extra=spread*(.6f+.17f*((j%28*11+3)%5));
                return point(p+dir(j*pi/14)*(radius+(outer?extra:-.004f)),.006f);
            };
            for(int i=0;i<28;i++){
                unsigned color=i%7==4?0x66554au:i%3?0x554944u:0x494344u;
                w.quad(rim(i,false),rim(i,true),rim(i+1,true),rim(i+1,false),{color,Granite});
            }
        };
        collar({left+1.16f,1.37f},.238f,.041f);
        collar({right+.26f,2.77f},.117f,.023f);

        // Worn mortar bleeds into the paving around the lid and across
        // the tracks by the bins. Vary the scatter within each small patch.
        w.select(at(left+1.82f,1.71f),2);
        constexpr float pools[][3]={{.88f,1.24f,.067f},{1.41f,1.55f,.064f},
            {1.92f,.582f,.095f},{1.83f,.34f,.095f},{2.35f,2.13f,.127f},
            {2.67f,2.38f,.083f},{.879f,3.87f,.146f},{1.601f,3.27f,.118f}};
        int seed=0;
        for(auto [x,z,r]:pools){
            for(int i=0;i<29;++i){
                unsigned k=++seed*2654435761u;
                k^=k>>13;
                V center=V{left+x,z}+dir(.398f*(k%83))*(r*(.63f+.08f*(k%15)));
                V u=dir((k%11)*.327f)*(.007f+(k%21)*.00146f);
                V v=u.left()*(.36f+.095f*(k%7));
                w.quad(point(center-u,.003f),point(center+v,.003f),point(center+u,.003f),
                       point(center-v*.52f,.003f),{k%7==3?0x8d8579u:k%3?0x524d48u:0x5f5854u,Granite});
            }
        }

        // Chipped bedding and a rusty rectangular patch between the bins
        // and the small yellow plinth. Keep the side passage level.
        w.select(at(right-.5f,3.7f),1);
        for(int j=0;j<7;++j){
            float a=rear-2.19f+j*.278f;
            float l=right-.458f+(j%3)*.022f;
            tile(l,right-.08f,a,a+.269f,{j%2?0x837868u:0x988b79u,Granite},.035f);
            if(j==1||j==4)tile(l+.027f,right-.094f,a-.025f,a+.031f,{0x373333,Plain},.038f);
        }
        float d=rear-2.36f;
        w.quad(point({right-.511f,d},.012f),point({right-.124f,d+.034f},.012f),
               point({right-.097f,d+.68f},.012f),point({right-.494f,d+.65f},.012f),
               {0x996343,Granite});
        for(int j=0;j<15;++j){
            float x=right-.474f+(j*17%31)*.0103f,z=d+.054f+(j*11%19)*.029f;
            tile(x,x+.023f+(j%4)*.009f,z,z+.015f,{j%3?0x805943u:0xb68357u,Plain},.043f);
        }

        // The diagonal fracture on the tapered concrete is also visible
        // in winter. Sample the changing apron slope along each segment.
        auto crack=[&](std::initializer_list<V> path,float width,float lift){
            auto i=path.begin();
            V a=*i++;
            for(;i!=path.end();++i){
                V b=*i,v=(b-a).unit().left();
                float r=width*.5f;
                w.quad(point(a-v*r,lift),point(b-v*(r*.75f),lift),
                       point(b+v*r,lift),point(a+v*(r*1.15f),lift),{0x46413e,Plain});
                a=b;
            }
        };
        crack({{right-.16f,.417f},{right-.121f,.367f},{right-.126f,.316f},
               {right-.081f,.238f},{right-.043f,.214f},{right,.18f}},.017f,.009f);
        crack({{right+.008f,.188f},{right+.131f,.208f},{right+.22f,.185f},
               {right+.26f,.19f},{right+.364f,.173f}},.011f,.006f);
        crack({{right-.126f,.316f},{right-.178f,.291f},{right-.214f,.241f}},.007f,.009f);
        crack({{left+1.354f,1.534f},{left+1.425f,1.578f},{left+1.507f,1.563f},
               {left+1.568f,1.604f},{left+1.609f,1.692f}},.009f,.005f);
    }
    // The narrow landing between the garages falls to both carriage
    // entrances. Meet the inside of the kerb at its actual height and
    // finish the bevel before the lid and the through walking line.
    void plazaIsland(const Cut& next){
        const float left=c.half,right=next.s-c.s-next.half;
        if(right-left<1.8f)return;
        plazaGutter(next);
        const float length=min(c.depth,next.depth)-.14f;
        const int rows=max(4,int(roundf((length-.09f)/.31f)));
        const int cols=max(6,int(roundf((right-left)/.31f)));
        float dx=(right-left)/cols,dz=(length-.09f)/rows;
        for(int j=0;j<rows;j++)for(int i=0;i<cols;i++){
            float l=left+dx*i,r=l+dx,a=.09f+j*dz,b=a+dz;
            unsigned k=(i*1601u+j*3917u+i*j*257u)*2654435761u;
            k^=k>>13;
            unsigned shade=(k%16)*0x010101u;
            float x=(l+r)*.5f-left;
            unsigned base=j<5?0x65656bu:0x656264u;
            if(i<2&&j>4&&j<11)base=k%4?0x917853u:0x786857u;
            if(i>=cols-3&&j>5&&j<10)base=k%3?0x786852u:0x726051u;
            if(j>9)base=i>cols/2?0x60574du:0x655957u;
            if(j<4&&(i==0||i==cols-1))base=0x787575u;
            // Uneven darkening straddles the module joints at the two
            // ends of the landing, without painting over the covers.
            float stain=min((V{x,a}-V{2.4f,2.31f}).len(),(V{x,a}-V{1.94f,.31f}).len());
            float fade=clamp((.98f-stain)*1.15f,0.f,1.f);
            base-=unsigned(22*fade)*0x010101u;
            if(k%11==0||((i==3||i==4)&&j>3&&j<9))base-=0x101010u;
            if(k%29==2)base+=0x13120fu;
            auto point=[&](float x,float z,float drop){
                V p=at(x,z);
                return P{p,w.ground(p)+islandHeight(x,z)-drop};
            };
            w.select(at(l,a),1);
            // Recess the joint bed slightly so it does not disappear
            // into the slope behind the raised middle of the kerb.
            w.quad(point(l,a,.005f),point(r,a,.005f),point(r,b,.005f),point(l,b,.005f),{0x494a50,Granite});
            float inset=.0011f+(k%6)*.0002f;
            l+=inset;r-=inset;a+=inset;b-=inset;
            w.quad(point(l,a,0),point(r,a,0),point(r,b,0),point(l,b,0),
                   {base+shade,Granite},r-l,b-a,l,a);
            if((k%5==0||stain<.46f)&&j<12){
                float size=.018f+.006f*(k%8);
                if(k%3==0){std::swap(l,r);std::swap(a,b);size=-size;}
                w.tri(point(l,a,-.002f),point(l+size,a,-.002f),point(l,a+size*.54f,-.002f),
                      {k%2?0x4f4845u:0x625b52u,Granite});
            }
        }
        cover(left+1.16f,1.37f,.238f);
        cover(right+.26f,2.77f,.117f);
        plazaRepairs(left,right,length);
        vacancyBoard(right,next.depth);
    }
    // On the shop side of I Plaza a square beacon faces both the walk
    // and the drive. The casing projects beyond the masonry line.
    void exitBeacon(V face,V u){
        V out=-u.left(),p=face-u*2.846f+out*.159f;
        float y=w.ground(p)+.025f;
        w.select(p,1);
        w.solid(p,u,.284f,.28f);
        w.box(p,u,.284f,.28f,y-.035f,.097f,{0x8e867d,Granite});
        w.box(p,u,.157f,.154f,y+.062f,.025f,{0x494544,Steel});
        w.box(p,u,.063f,.063f,y+.087f,.346f,{0x806b5f,Steel});
        w.box(p,u,.238f,.238f,y+.421f,.648f,{0x484445,Metal});
        for(V right:{u,u.left()}){
            V panel=p-right.left()*.121f;
            w.face(panel,right,.217f,y+.435f,.618f,{0x212536,Plain});
            constexpr std::wstring_view sign=L"출차주의";
            for(int i=0;i<4;++i)
                mallramp::lettering(w,panel-right.left()*.003f,right,y+1.027f-i*.147f,
                                    .108f,sign.substr(i,1),{0xf3eedb});
        }
        w.pole({p,y+1.069f},{p,y+1.11f},.086f,{0x272527,Metal},10);
        w.pole({p,y+1.11f},{p,y+1.23f},.077f,{0xaf2131,CarPaint},10,.91f);
        w.pole({p,y+1.23f},{p,y+1.256f},.07f,{0xd13745,CarPaint},10,.65f);
        w.select(p,2);
        for(float dx:{-.057f,.057f})for(float dz:{-.054f,.054f})
            w.box(p+u*dx+out*dz,u,.018f,.018f,y+.087f,.016f,{0x938474,Steel});
        for(int i=0;i<3;++i)
            w.pole({p,y+1.122f+i*.033f},{p,y+1.13f+i*.033f},.078f-i*.002f,{0x77242d,Metal},10);
    }
    void shopLanding(V mouth,V u){
        auto& strip=w.crowd->leaders;
        strip={mouth,u};
        auto pt=[&](float x,float d,float lift=0.f){
            V p=strip.at(x,d);
            return P{p,w.ground(p)+strip.level(x,d)+lift};
        };
        w.select(mouth,1);
        // The stone lip is uninterrupted below the display. Keep the
        // tactile route and the end of the driveway outside the lip.
        constexpr float a=Landing::start,b=Landing::end,d=Landing::front;
        constexpr float rows[]={Landing::back,.47f,.711f,1.165f,1.55f,d};
        for(int j=0;j<9;++j){
            float l=a+(b-a)*j/9,r=a+(b-a)*(j+1)/9;
            for(int k=0;k<5;++k){
                float t=rows[k],s=rows[k+1];
                unsigned c=k==4?0x8a7161u:0x735749u+((j*11+k*7)%5)*0x030303u;
                w.quad(pt(l,s),pt(r,s),pt(r,t),pt(l,t),{c,Granite},r-l,s-t,l,t);
                if(j)w.quad(pt(l,s,.002f),pt(l+.006f,s,.002f),pt(l+.006f,t,.002f),
                            pt(l,t,.002f),{0x483b35,Plain});
            }
            w.quad(pt(l,d,-.082f),pt(r,d,-.082f),pt(r,d),pt(l,d),{0x584336,Granite});
            w.quad(pt(l,d+.002f,-.015f),pt(r,d+.002f,-.015f),pt(r,d+.002f,-.005f),
                   pt(l,d+.002f,-.005f),{j%4?0x957866u:0x735b4au,Plain});
        }
        for(float edge:{a,b})for(int i=0;i<5;++i){
            float l=rows[i],r=rows[i+1];
            if(edge==b)std::swap(l,r);
            w.quad(pt(edge,l,-.08f),pt(edge,r,-.08f),pt(edge,r),pt(edge,l),{0x533f34,Granite});
        }
        // Worn green mat at the door, behind the winter boxes.
        for(int i=0;i<2;++i){
            float l=rows[i],r=rows[i+1];
            w.quad(pt(3.11f,r,.006f),pt(4.35f,r,.006f),pt(4.35f,l,.006f),pt(3.11f,l,.006f),
                   {0x364836,Grate},1.24f,r-l,0,l);
        }
        // A striped hoop stands just ahead of the existing corner plate.
        // Two feet and a cross tube leave the entire garage width clear.
        constexpr Paint yellow{0xe0ab24,Metal},dark{0x29272b,Metal};
        const float mid=2.23f,half=.175f,bend=.076f;
        V p=strip.at(mid,.448f);
        float h=w.ground(p)+.036f;
        w.block(p-u*half,p+u*half,.057f);
        auto point=[&](float x,float z){return P{p+u*x,h+z};};
        for(float side:{-1.f,1.f}){
            float x=side*half;
            w.pole(point(x,-.026f),point(x,.022f),.065f,dark,10);
            for(int j=0;j<4;++j)
                w.pole(point(x,.022f+j*.103f),point(x,.022f+(j+1)*.103f),.034f,j%2?dark:yellow,9);
            P last=point(x,.434f);
            for(int k=1;k<=5;++k){
                float t=pi*k/10;
                P q=point(x-side*bend*(1-cosf(t)),.434f+bend*sinf(t));
                w.pole(last,q,.034f,k<3?dark:yellow,9);
                last=q;
            }
        }
        w.pole(point(-half+bend,.51f),point(half-bend,.51f),.034f,yellow,9);
        w.pole(point(-half,.218f),point(half,.218f),.026f,yellow,8);
        w.select(p,2);
        for(float x:{-half,half})for(float side:{-1.f,1.f}){
            w.pole(point(x+side*.048f,.021f),point(x+side*.048f,.032f),.009f,{0x918675,Steel},6);
        }
        for(int j=0;j<7;++j){
            float x=-.089f+.026f*j;
            V start=point(x,.51f).flat()-u.left()*.035f;
            w.face(start,u,j%2?.009f:.015f,h+.501f+(j%3)*.005f,.005f,{0x7c6137,Plain});
        }
    }
    // Match the skew of the two visible wall returns. These ramps
    // terminate at the existing building boundary for simulation.
    void plazaControls(bool west){
        const auto& wall=w.find(c.id).pts;
        int end=west?4:3;
        V u=(wall[end]-wall[end-1]).unit(),in=u.left();
        V mouth=at(0,c.depth),face=mouth-in*.245f;
        V run=in+u*(west?.0485f:.0462f);
        float y=w.ground(mouth);
        if(west)exitBeacon(face,u);
        else shopLanding(mouth,u);
        w.select(face,1);
        // Stop the exterior paving at the drain / sill. Shade the
        // concrete and the worn tyre tracks towards the back wall.
        float half=west?2.50f:1.92f;
        constexpr unsigned shades[]={0x696561,0x544f4d,0x3e3a3a,0x302c2e,0x252327,0x1c1b20,0x17171c,0x14151a};
        const float seams[]={-half,-1.024f,-.672f,.672f,1.024f,half};
        for(int j=0;j<8;++j){
            auto point=[&](float x,int i){
                V q=face+run*(.166f+i*.428f)+u*x;
                return P{q,w.ground(q)+.037f};
            };
            for(int k=0;k<5;++k){
                float l=seams[k],r=seams[k+1];
                unsigned shade=shades[j]-(k%2?0x060605u:0u);
                w.quad(point(l,j),point(r,j),point(r,j+1),point(l,j+1),
                       {shade,Granite},r-l,.428f,l,j*.428f);
            }
        }
        if(west){
            // The low wheel kerb starts behind the transverse drain.
            for(int j=0;j<8;++j){
                V centre=face+run*(.477f+.413f*j)-u*2.367f;
                float h=w.ground(centre);
                w.box(centre,run.unit(),.413f,.238f,h-.041f,.177f,
                      j%2?Paint(0xb98d30,Granite):Paint(0x29282c,Granite));
            }
            return;
        }
        // A single recessed red bar with its drive on the right. Keep
        // the two small wall lights at different depths along that side.
        V axle=face+run*2.901f,post=axle+u*1.392f;
        w.box(post,u,.32f,.405f,y-.14f,1.288f,{0x292c34,Metal});
        w.box(post,u,.332f,.417f,y+1.148f,.051f,{0x41444c,Steel});
        w.face(post-in*.206f,u,.096f,y+.894f,.032f,{0xc4e37d,Illuminated});
        V arm=axle+u*.013f;
        w.box(arm,u,2.51f,.077f,y+.784f,.092f,{0x55262c,Metal});
        w.face(arm-in*.041f,u,2.462f,y+.795f,.07f,{0x9f262d,Plain});
        w.face(arm-in*.044f,u,2.442f,y+.815f,.03f,{0xfa3936,Bulb});
        for(float d:{1.32f,2.74f}){
            // Recess the housing into the return. The lower lamp
            // passes through eye level alongside the clear opening.
            V lamp=face+run*d+u*1.908f;
            float h=y+(d<2?1.813f:1.533f);
            w.box(lamp,u,.038f,.247f,h,.137f,{0x434449,Steel});
            w.box(lamp-u*.023f-in*.017f,u,.027f,.223f,h+.016f,.101f,{0xd5f0f2,Illuminated});
        }
    }
    // I Plaza and Leaders open onto the same street but have distinct
    // aprons. The grey island between them is continuous at the back.
    void plazaPair(){
        bool west=c.id==116;
        float length=c.depth-.05f;
        float pitch=west?.87f:.279f,step=west?.88f:.142f;
        plazaWalk(west);
        plazaControls(west);
        for(int row=0;;++row){
            float z=.17f+row*step;
            if(z>=length-.004f)break;
            float end=min(z+step,length);
            // Dark bedding in the joints is also visible in full sun.
            if(!west)tile(-c.half,c.half,z,end,{0x544f4d,Granite},.021f);
            for(int col=0;;++col){
                float l=-c.half+(col-(!west&&row%2?.5f:0.f))*pitch;
                if(l>=c.half)break;
                float r=min(l+pitch,c.half);
                l=max(-c.half,l);
                if(r-l<.009f)continue;
                unsigned hash=(col*7523u+row*3769u)*2654435761u;
                float wheel=fabsf(fabsf((l+r)*.5f)-.83f);
                unsigned tone=west?0xaca29fu+(hash>>30)*0x010101u:
                    (wheel<.26f?0x817e7cu:0x8c8784u)+(hash>>28)*0x010101u;
                if(west){
                    tile(l+.001f,r-.001f,z+.002f,end-.002f,{tone,Granite},.029f);
                }else{
                    // Alternate the narrow sections of the joints on
                    // successive rows. Keep the perimeter half blocks.
                    float third=(r-l)/3;
                    for(int i=0;i<3;++i){
                        float a=l+third*i,b=l+third*(i+1);
                        float inset=((i==1)!=bool(row%2))?.009f:.002f;
                        tile(a+(i==0?.003f:0),b-(i==2?.003f:0),z+inset,end-inset,{tone,Granite},.029f);
                    }
                }
            }
        }
        for(int i=0;i<6;i++){
            float l=c.half*(i/3.f-1);
            tile(l+.003f,l+c.half/3-.003f,-.114f,.17f,{0x969492,Granite},.032f);
        }
        // Curve the corners back from the road. Terminate the guidance
        // strip on the shop side of each drive, clear of the wheel path.
        for(float side:{-1.f,1.f}){
            bool inner=side==(west?1.f:-1.f);
            auto pt=[&](int i,float radius){
                float angle=i*pi/24;
                float x=side*(c.half+.82f-radius*sinf(angle)),z=.951f-radius*cosf(angle);
                V p=at(x,z);
                return P{p,w.ground(p)+(inner?islandHeight(x,z)+.009f:.038f)};
            };
            if(inner){
                // The rounded returns expose two slivers of the drive
                // surface. Continue each finish as far as its own arc.
                auto shoulder=[&](int i,bool edge){
                    float angle=max(0,i)*pi/24;
                    float x=side*(c.half+(edge?.82f-.803f*sinf(angle):0.f));
                    float z=i<0?.085f:.951f-.803f*cosf(angle);
                    V p=at(x,z);
                    return P{p,w.ground(p)+islandHeight(x,z)+.005f};
                };
                for(int i=-1;i<12;++i){
                    P a=shoulder(i,!west),b=shoulder(i,west);
                    w.select(a.flat(),1);
                    w.quad(a,b,shoulder(i+1,west),shoulder(i+1,!west),
                           {west?0xaba19cu:0x908a86u,Granite});
                }
            }
            for(int j=0;j<12;++j){
                w.select(pt(j,.82f).flat(),1);
                unsigned tint=!inner?0x777578u:j<4?0x858381u:j<9?0x8e8b85u:0x817f7du;
                w.quad(pt(j,.721f),pt(j+1,.721f),pt(j+1,.848f),pt(j,.848f),
                       {tint,Granite});
                if(inner&&(j==3||j==8)){
                    // A narrow joint follows the same curved surface.
                    auto edge=[&](float t,float r){
                        P a=pt(j,r);
                        return a+(pt(j+1,r)-a)*t+P{0,.003f,0};
                    };
                    w.quad(edge(0,.722f),edge(.081f,.722f),edge(.072f,.847f),edge(0,.847f),
                           {0x524e4c,Plain});
                    w.tri(edge(.068f,.723f),edge(.246f,.723f),edge(.078f,.778f),
                          {0x6d665f,Granite});
                }
            }
            float x=side*(c.half+.046f);
            for(float a=.95f;a<length-.01f;a+=.62f)
                tile(x-.056f,x+.056f,a,min(a+.618f,length),{0x787574,Granite},.034f);
        }
        float outside=west?-1.f:1.f;
        for(int i=0;i<2;++i)for(int j=0;j<5;++j){
            float x=outside*(c.half+.27f+i*.30f),z=1.27f+j*.30f;
            tile(x-.148f,x+.148f,z,z+.296f,{0xc8a95c,Tactile},.036f);
        }
        if(!west)return;
        for(int i=0;i<plazaUnits;++i){
            float x=outside*(c.half+plazaLead+(i+.5f)*plazaPitch);
            float half=plazaPitch*.5f-.001f;
            tile(x-half,x+half,plazaInset-.15f,plazaInset+.15f,{0xbca05a,Guide},.035f);
        }
        for(auto& next:lane.cuts)if(next.id==108)plazaIsland(next);
    }
    void paving(){
        if(c.id==93||c.id==85){northPair();return;}
        if(c.id==78||c.id==80){passage();return;}
        if(c.id==92||c.id==94||c.id==103){approach();return;}
        if(c.id==116||c.id==108)plazaPair();
    }
    void grate(float start,float end,float d){
        if(d<=.18f)return;
        tile(start,end,d-.119f,d+.119f,black,.041f);
        if(c.id==78){
            // Long bars run across the mouth in three sections. The
            // right plate (negative station) has bright exposed edges.
            for(int i=0;i<3;i++){
                float x=start+i*(end-start)/3;
                float r=x+(end-start)/3;
                for(int j=-2;j<=2;j++){
                    float z=d+j*.047f;
                    tile(x+.008f,r-.008f,z-.011f,z+.011f,{i?0x444548u:0x737779u,Metal},.044f);
                }
                tile(x,x+.008f,d-.118f,d+.118f,{0x555659,Metal},.045f);
            }
            return;
        }
        if(c.id==80){
            // Pale transverse strip on the red pavers. The openings
            // themselves are indistinct, so retain the surveyed axis.
            tile(start,end,d-.112f,d+.112f,{0x9c9e9e,Steel},.044f);
            for(float x=start+.06f;x<end-.03f;x+=.29f)
                tile(x,x+.014f,d-.11f,d+.11f,{0x58595c,Metal},.046f);
            return;
        }
        for(float x=start;x<end-.05f;x+=.094f)
            tile(x,x+.035f,d-.124f,d+.124f,steel,.044f);
    }
    void post(float x,float t,float lean=0){
        V p=at(x,t),top=at(x+lean,t);
        float h=w.ground(p);
        w.select(p,1);
        auto point=[&](float y){return P{p+(top-p)*(y/.805f),h+y};};
        w.pole(point(0),point(.805f),.073f,black,9);
        w.pole(point(.018f),point(.058f),.105f,steel,9);
        for(float y:{.65f,.73f})w.pole(point(y),point(y+.031f),.075f,yellow,9);
        w.pole(point(.799f),point(.812f),.074f,steel,9);
        w.block(p,top,.076f);
    }
    void warning(float x,float from,float to){
        for(int i=0;i<6;i++){
            float d=1.16f+i*.30f;
            tile(x-.148f,x+.148f,d,d+.296f,{0xc5a159,Tactile},.041f);
        }
        tile(from,to,1.91f,2.21f,{0xc6a255,Guide},.038f);
    }
    void cityGutter(){
        float inlet=c.basinStart();
        // The concrete channel stops against the two sides of the
        // cast frame. Leave a dark gap around the removable iron grid.
        auto bed=[&](float a,float b){
            int n=max(1,int(roundf((b-a)/.86f)));
            for(int i=0;i<n;i++){
                float l=a+(b-a)*i/n,r=a+(b-a)*(i+1)/n;
                tile(l,r,-.452f,-.099f,{0x706e6d,Granite},.016f);
                tile(l+.004f,r-.004f,-.432f,-.116f,{i%3?0xaaa9a7u:0xb5b4afu,Granite},.019f);
                tile(l,r,-.166f,-.139f,{0x868482,Granite},.022f);
            }
        };
        bed(-c.half-.99f,inlet-.047f);
        bed(inlet+.512f,c.half+.90f);
        tile(inlet-.047f,inlet+.512f,-.452f,-.067f,{0x514e4c,Metal},.034f);
        tile(inlet-.008f,inlet+.47f,-.398f,-.108f,{0x27292a,Metal},.036f);
        for(int i=0;i<7;i++)
            tile(inlet+i*.071f,inlet+i*.071f+.037f,-.397f,-.081f,{0x595754,Metal},.039f);
        for(float z:{-.356f,-.248f,-.14f})
            tile(inlet-.012f,inlet+.478f,z,z+.015f,{0x686460,Metal},.042f);
        for(float x:{inlet-.025f,inlet+.491f})for(float z:{-.408f,-.106f}){
            V p=at(x,z);
            float y=w.ground(p);
            w.select(p,1);
            w.pole({p,y+.033f},{p,y+.04f},.012f,{0x958575,Steel},6);
        }
        for(float x:{-2.29f,-.45f,2.05f}){
            float end=min(x+.79f,cityMeter(c)-c.s-.155f);
            w.marking(at(x,-.565f),at(end,-.565f),.112f,district::amber);
        }
    }
    // In the June view a broken pale fan crosses the lip by the
    // out lane. The material and cause of the mark are undetermined.
    void suseongWear(){
        w.select(at(-1.09f,-.91f),2);
        auto pt=[&](float x,float d,float h){
            V p=at(x,d);
            return P{p,w.ground(p)+h};
        };
        // Scatter fragments on both sides of the gutter and along
        // the bricks. Leave the yellow stripe and drain clear.
        constexpr float left[]={-1.65f,-1.97f,-1.81f,-1.90f,-1.69f,-1.77f,-1.61f,-1.52f,-1.39f};
        constexpr float right[]={-1.35f,-1.14f,-1.01f,-.76f,-.84f,-.57f,-.34f,-.49f,-.38f};
        for(int i=0;i<8;i++){
            float a=-1.56f+i*.112f,b=a+.112f;
            w.quad(pt(left[i],a,.010f),pt(right[i],a,.010f),
                   pt(right[i+1],b,.010f),pt(left[i+1],b,.010f),
                   {i%3?0x999895u:0x939392u,Granite},right[i]-left[i],b-a,0,a);
        }
        auto fleck=[&](int i,float x,float d,float r,float h){
            auto edge=[&](float a,float b){return pt(x+a*r,d+b*r,h);};
            w.quad(edge(-.8f,-.47f),edge(.63f,-.68f),edge(1,.25f),edge(-.53f,.79f),
                   {i%5?0xb0ada8u:0xc4c3bdu,Granite},r*2,r*1.4f,x,d);
        };
        for(int i=0;i<64;i++){
            unsigned k=(i*199u+113u)%883u;
            float x=-2.22f+(k%101)*.022f,d=-1.79f+(k*37%91)*.012f;
            fleck(i,x,d,.014f+.005f*(k%8),.014f);
        }
        for(int i=0;i<35;i++){
            float x=-1.83f+.033f*((i*23)%46),d=.18f+.022f*((i*31)%48);
            fleck(i,x,d,.009f+.0031f*(i%8),.033f);
        }
    }
    void gutter(){
        // Split the water grate at the white centre channel in front
        // of Suseong. Keep the gap between its entrance and the ramp.
        if(c.id==116){
            grate(-c.half+.06f,c.half-.06f,c.depth-.34f);
        }else if(c.id==92){
            suseongWear();
            grate(-c.half+.07f,-.23f,3.14f);
            grate(.23f,c.half-.07f,3.14f);
            tile(-.125f,.125f,3.25f,c.depth-.21f,cream,.038f);
            // A single red post separates the two tracks below the OUT
            // and IN signs. No gate or basement is inferred behind it.
            V base=at(0,c.depth-.82f);
            float h=w.ground(base)+.038f;
            auto ring=[&](float low,float high,float radius,Paint surface){
                w.pole({base,h+low},{base,h+high},radius,surface,12);
            };
            w.select(base,1);
            ring(-.009f,.041f,.120f,{0x59272a,Plain});
            ring(.041f,.101f,.102f,{0x8a2724,Metal});
            ring(.101f,.683f,.078f,{0xa82726,Panels});
            ring(.683f,.736f,.082f,{0x802527,Metal});
            for(float y:{.448f,.581f})ring(y,y+.051f,.080f,{0xdecac2,Steel});
            w.block(base,base,.120f);
            for(int i=0;i<12;i++){
                float d=c.depth-.25f-i*.296f;
                for(float side:{-1.f,1.f}){
                    float x=side*(c.half-.229f);
                    tile(x-.131f,x+.131f,d-.296f,d,i%2?black:yellow,.041f);
                }
            }
            post(-c.half-.27f,.68f,-.096f);
            post(c.half+.28f,.68f);
            post(c.half+.37f,3.26f);
            warning(c.half+.22f,c.half+.37f,c.half+2.41f);
            cover(c.half+.79f,1.38f,.252f);
            cover(c.half-.41f,-.79f,.147f);
            cover(c.half-.53f,-1.19f,.144f);
            // The inlet is on the road under the out lane, clear of
            // the bollard on the island and separate from the trench.
            float x=-c.half+.82f;
            tile(x-.281f,x+.281f,-.438f,-.106f,steel,.037f);
            for(int i=-4;i<=4;++i)
                tile(x+i*.058f-.018f,x+i*.058f+.018f,-.414f,-.134f,black,.041f);
        }else if(c.id==94){
            // This is the separate ramp beside the larger garage.
            post(-c.half-.49f,.66f);
            warning(-c.half-.28f,-c.half-1.92f,-c.half-.43f);
            for(const auto& next:lane.cuts)if(next.id==92){
                float end=next.s-c.s-next.half;
                warning(end-.32f,c.half+.47f,end-.47f);
                // Stone base around the end of the equipment divider.
                // Stop behind the three through paths on the footway.
                float l=c.half+.09f,r=end-.12f;
                for(int i=0;i<8;++i){
                    float a=l+(r-l)*i/8,b=l+(r-l)*(i+1)/8;
                    float front=3.34f+.044f*fabsf(i-3.5f);
                    tile(a+.003f,b-.003f,front,4.88f,{0x8f8c86,Granite},.035f);
                    tile(a+.003f,b-.003f,front,front+.155f,{0xb2afa5,Granite},.046f);
                }
            }
            for(float side:{-1.f,1.f})for(int j=0;j<8;j++){
                float d=c.depth-.16f-j*.252f;
                float x=side*(c.half-.19f);
                tile(x-.135f,x+.135f,d-.252f,d,j%2?yellow:black,.042f);
            }
        }else if(c.id==93){
            // A fine expansion joint precedes the dark channel by
            // the white pier. Neither crosses the public walking line.
            const float d=c.depth-.55f;
            tile(-c.half,c.half,d-.95f,d-.901f,{0x555456,Metal},.037f);
            grate(-c.half+.25f,c.half-.25f,d);
        }else if(c.id!=108){
            float drain=c.id==103?c.depth-1.29f:c.id==78?c.depth-.46f:min(c.depth-.75f,2.99f);
            grate(-c.half+.25f,c.half-.25f,drain);
            if(c.id==103){
                cityGutter();
                CityEntry{w,lane,c}.build();
            }
        }
        // Rainwater catch basins at the edge of the travel lane.
        if(c.id==116||c.id==78||c.id==108){
            float d=c.basinStart();
            bool frame=c.id==108||c.id==116;
            if(frame){
                tile(d-.034f,d+.496f,-.365f,-.042f,{0x585453,Metal},.033f);
                tile(d-.008f,d+.47f,-.334f,-.292f,{0x343538,Metal},.037f);
            }
            for(int i=0;i<7;i++)
                tile(d+i*.071f,d+i*.071f+.037f,-.257f,-.058f,black,frame?.039f:.035f);
        }
    }
};
}
void thresholds(World& w,const Lane& lane){
    for(auto& c:lane.cuts){
        Apron apron{w,lane,c};
        w.roadMask(apron.at(0,.98f),apron.at(0,c.depth-.51f),c.half-.16f,3,.3f);
        apron.paving();
        apron.gutter();
    }
}
}
