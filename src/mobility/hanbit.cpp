#include "hanbit.hpp"
#include "streets.hpp"
namespace village::mobility::hanbit {
Street::Street(const World& w){
    const auto& path=w.find(1022).pts;
    auto segment=[&](int i,float start,float end,int left,int right){
        return Arm{district::line(path[i],path[i-1]),start,end,3.5f,left,right};
    };
    arms[0]=segment(5,6.38f,64.84f,1592,1582);
    arms[1]=segment(4,5.0f,49.9f,1585,1583);
    arms[2]=segment(3,3.72f,50.32f,1585,1583);
    arms[3]={district::line(path[4],w.find(1082).pts[1]),5.55f,29.08f,3.3f,1583,1582};
    if(!w.localBuildings)return;
    // Anchor the neck between the two end piers adjoining the HOTEL J sign.
    const auto& a=w.find(71).pts;
    const auto& b=w.find(78).pts;
    V piers=(a[4]+b.back())*.5f;
    float depth=arms[0].across(piers)-arms[0].half;
    hotel=arms[0].along(piers)+.028f-.030f*depth;
}
float Street::lip(V p,int curb)const{
    float h=.122f;
    auto lower=[&](const Arm& a,float s,float half,int side=0){
        float z=a.across(p);
        if(curb!=(z>0?a.left:a.right)||side*z<0||fabsf(fabsf(z)-a.half)>.45f)return;
        float gap=fabsf(a.along(p)-s)-half;
        h=min(h,.008f+.114f*clamp((gap-.34f)/1.13f,0.f,1.f));
    };
    for(auto c:zebras)lower(arms[c.arm],c.station,c.half);
    lower(arms[0],hotel,2.22f,1);
    return h;
}

namespace {
void tile(World& w,const Axis& a,float start,float end,float lo,float hi,float y,Paint mat){
    if(hi<=lo||end<=start)return;
    auto pt=[&](float x,float z){V p=a.at(x,z);return P{p,w.ground(p)+y};};
    w.select(a.at(start,lo),1);
    w.quad(pt(start,lo),pt(end,lo),pt(end,hi),pt(start,hi),mat,end-start,hi-lo,start,lo);
}

void bollard(World& w,V p){
    if(!w.clear(p,.48f)||w.pixel(p).asphalt>127)return;
    float h=w.ground(p);
    w.select(p,1);
    w.pole({p,h},{p,h+.795f},.081f,{0x303339,Steel},9);
    for(float y:{.54f,.68f})w.pole({p,h+y},{p,h+y+.041f},.083f,{0xe0b036,Metal},9);
    w.block(p,p,.083f);
}

// June 2026, looking east past the corner of Platinum. The short
// hatched strip belongs on the road, not on the tactile landing.
void eastShoulder(World& w,const Axis& out){
    constexpr float start=10.27f,end=18.26f;
    auto mark=[&](float a,float z,float b,float t){
        w.marking(out.at(a,z),out.at(b,t),.108f,district::amber);
    };
    mark(start,-2.08f,end,-2.08f);
    for(int i=0;i<9;i++){
        float t=start+i*.92f;
        mark(t,-2.08f,t+.58f,-2.89f);
    }
    for(int i=0;i<5;i++){
        V p=out.at(start+.06f+1.948f*i,-2.08f);
        float g=w.ground(p);
        w.select(p,1);
        Paint rubber{i==2?0xac5234u:0xc84b29u,Plain};
        w.box(p,out.u,.191f,.184f,g+.014f,.036f,{0x562f28,Plain});
        w.pole({p,g+.049f},{p,g+.738f},.063f,rubber,9,.77f);
        w.block(p,p,.068f);
        w.select(p,2);
        for(float band:{.424f,.522f,.62f})
            w.pole({p,g+band},{p,g+band+.042f},.065f-.019f*band,{0xd9d2bb,Metal},9);
    }
    // Two drain panels set into the gutter just inside the yellow line.
    for(int i=0;i<2;i++){
        float s=11.02f+.54f*i;
        tile(w,out,s-.266f,s+.266f,-3.258f,-3.006f,.017f,{0x423f3b,Steel});
        for(int j=-5;j<=5;j++)
            tile(w,out,s+.043f*j-.012f,s+.043f*j+.012f,-3.23f,-3.032f,.021f,{0x201f1d,Plain});
    }
    // Flush metal covers in the intersection. Sample all four corners
    // of each decal so they follow the grade without floating rims.
    auto lid=[&](float s,float z,float r){
        V p=out.at(s,z);
        auto point=[&](float x,float y){
            V q=out.at(s+x*r,z+y*r);
            return P{q,w.ground(q)+.027f};
        };
        w.select(p,1);
        w.quad(point(-1,-1),point(1,-1),point(1,1),point(-1,1),
               {0x514c46,Cover},2,2,-1,-1);
    };
    lid(-2.46f,-2.18f,.31f);
    lid(-2.52f,-.75f,.36f);
    lid(-.88f,-.71f,.39f);
    lid(.47f,-1.52f,.418f);
    lid(.38f,-3.16f,.455f);
    lid(3.04f,1.49f,.28f);
}

void zebra(World& w,const Arm& a,Zebra c){
    float s=c.station;
    bool two=c.half>3;
    int n=c.arm==3?4:5;
    for(int j=-n;j<=n;j++){
        float z=j*(a.half-.44f)/n;
        if(two)for(float k:{-1.f,1.f})
            w.marking(a.road.at(s+k*.17f,z),a.road.at(s+k*c.half,z),.309f,district::ivory);
        else w.marking(a.road.at(s-c.half,z),a.road.at(s+c.half,z),.316f,district::ivory);
    }
    if(c.stop){
        float t=s-(c.half+1.08f)*c.stop;
        w.marking(a.road.at(t),a.road.at(t,-c.stop*(a.half-.38f)),.326f,district::ivory);
    }
    for(float side:{-1.f,1.f}){
        float z=side*(a.half+.71f);
        for(int j=two?-5:-3;j<(two?5:3);j++){
            float t=s+.6f*j;
            tile(w,a.road,t,t+.6f,z-.3f,z+.3f,.035f,{0xeab644,Tactile});
        }
        for(int j=0;j<3;j++){
            float h=z+side*(.6f+.6f*j);
            tile(w,a.road,s-.16f,s+.16f,h-.3f,h+.3f,.033f,{0xe4ac33,Guide});
        }
        // The posts on the west landing of the north zebra are
        // close to the curb, leaving a through route behind them.
        float post=c.arm==2&&side>0?.437f:.66f;
        for(float k:{-1.f,1.f})bollard(w,a.at(s+k*(c.half+.14f),side,post));
    }
}
// The public walking strip is narrower than the distance to the
// building envelope. Continue with a separately paved private setback.
float setback(const Arm& a,int arm,float side,float s){
    float depth=3.04f;
    if(side>0){
        if(arm==0)depth=6.46f;
        if(arm==1)depth=7.98f;
        if(arm==2)depth=5.96f;
    }else if(arm==0)depth=4.48f;
    else if(arm==3)depth=3.80f;
    float run=min(s-a.start,a.finish-s);
    return min(depth,2.8f+max(0.f,run));
}
constexpr float hotelWidth=6.44f;
constexpr float pavingStep=.42f;
constexpr float guideReach=hotelWidth+pavingStep;
void sidewalk(World& w,const Street& street,int arm,float side){
    const auto& a=street.arms[arm];
    float step=pavingStep;
    for(float s=a.start;s<a.finish;s+=step){
        float e=min(a.finish,s+step),m=(s+e)*.5f;
        float back=setback(a,arm,side,m);
        if(arm==0&&side<0&&m<8.7f)back=4.48f;
        w.roadMask(a.at(m,side,.49f),a.at(m,side,back-.36f),.49f,3,.25f);
        auto band=[&](float l,float r,Paint mat,float lift){
            float lo=side*(a.half+l),hi=side*(a.half+r);
            tile(w,a.road,s,e,min(lo,hi),max(lo,hi),lift,mat);
        };
        band(.11f,.34f,{0x847e73,Granite},.012f);
        band(.34f,1.31f,{0x827f7d,BrickGrey},.013f);
        band(1.31f,2.69f,{0xaaa59d,BrickGrey},.013f);
        band(2.69f,back,{0xb2aea3,Granite},.013f);
        bool guide=arm!=3||side>0||m<27.71f;
        if(arm==0&&side>0&&fabsf(m-street.hotel)<guideReach)guide=false;
        for(auto c:zebras)if(c.arm==arm&&fabsf(m-c.station)<c.half+.32f)guide=false;
        if(arm==0&&side<0&&s<8.68f){
            auto at=[&](float t,float z){
                V p=a.at(t,side,street.walkDepth(arm,side,t,z));
                return P{p,w.ground(p)+.025f};
            };
            float end=min(8.68f,e);
            w.quad(at(s,2.24f),at(end,2.24f),at(end,2.54f),at(s,2.54f),
                   {0xe0aa3d,Guide},end-s,.30f,s,0);
        }else if(guide&&arm==3&&side<0&&e>22.55f){
            auto at=[&](float t,float offset){
                float turn=clamp((t-22.55f)/3.f,0.f,1.f);
                float mid=street.walkDepth(arm,side,t,1.93f)+.46f*(1-turn);
                V p=a.at(t,side,mid+offset);
                return P{p,w.ground(p)+.023f};
            };
            w.select(at(s,0).flat(),1);
            w.quad(at(s,.15f),at(e,.15f),at(e,-.15f),at(s,-.15f),
                   {0xe0aa3d,Guide},e-s,.30f,s,0);
        }else if(guide)band(2.24f,2.54f,{0xe0aa3d,Guide},.021f);
    }
    auto edge=[&](float s){return a.at(s,side,-.405f);};
    auto line=[&](float s,float t,float gap=0){
        w.marking(edge(s),edge(t),.111f,district::amber,gap);
    };
    if(arm==0&&side>0){
        line(a.start,street.hotel-2.49f);
        line(street.hotel-2.49f,street.hotel+2.61f,1.70f);
        line(street.hotel+2.61f,a.finish);
    }else line(a.start,a.finish);
}
// June view from the north. Two low round fittings sit on the tile
// return by the hydrant. Only broken patches of old mortar remain
// between the lowered kerb and the road, short of the drain.
void hotelWear(World& w,const Axis& edge){
    auto at=[&](float x,float d,float h){
        V p=edge.at(x,d);
        return P{p,w.ground(p)+h};
    };
    w.select(edge.at(1.9f,4.43f),1);
    for(auto p:{V{1.782f,4.907f},V{2.172f,4.286f}}){
        auto lid=[&](float r,float lift,unsigned rgb){
            float l=p.x-r,h=p.x+r,a=p.z-r,b=p.z+r;
            w.quad(at(l,a,lift),at(h,a,lift),at(h,b,lift),at(l,b,lift),
                   {rgb,Cover},2,2,-1,-1);
        };
        lid(.143f,.027f,0x493f39);
        lid(.124f,.031f,0x786c60);
    }
    w.select(edge.at(0,-.18f),2);
    for(int i=0;i<19;i++){
        float x=-2.274f+i*.218f;
        float start=-.268f+.013f*(i*11%5);
        float depth=.062f+.011f*(i*7%9);
        auto patch=[&](float l,float s,float r,float t,float lift,Paint shade){
            w.quad(at(x+l,s,lift),at(x+r,s+.009f,lift),at(x+r-.026f,t,lift),
                   at(x+l+.012f,t-.015f,lift),shade);
        };
        patch(.004f,start-.012f,.212f,start+depth,.020f,{0x524f4d,Granite});
        if(i%6!=2)patch(.021f,start,.149f+.008f*(i%7),start+depth-.006f,.023f,
                         {i%4?0xaba59du:0x877e76u,Granite});
    }
    // Fine branching joint extends from the right edge into the
    // asphalt. It is a surface stain, not a kerb or a collision step.
    auto crack=[&](V a,V b,float width){
        V v=(b-a).unit().left()*width;
        auto top=[&](V p){return at(p.x,p.z,.033f);};
        w.quad(top(a-v),top(b-v*.73f),top(b+v*.73f),top(a+v),{0x514d52,Plain});
    };
    V seam[]={{1.424f,2.12f},{1.307f,2.326f},{1.293f,2.54f},{1.175f,2.68f},
              {1.193f,2.921f},{1.034f,3.097f},{1.026f,3.262f}};
    for(int k=0;k<6;k++)crack(seam[k],seam[k+1],.018f-.0017f*k);
    crack(seam[3],{1.015f,2.77f},.009f);
}

void hotelApproach(World& w,const Street& street){
    const auto& a=street.arms[0];
    const Axis edge{a.at(street.hotel,1),a.road.u};
    // Looking in from the street, World Plaza is on the left. The
    // edging curves at the kerb and runs straight up to the two piers.
    auto border=[&](float side,float d){
        float bevel=max(0.f,1.f-d/3.74f);
        return street.throat(d)-street.hotel+side*(1.196f+1.029f*bevel*bevel);
    };
    auto point=[&](float side,float d,float offset,float lift){
        V p=edge.at(border(side,d)+side*offset,d);
        return P{p,w.ground(p)+lift};
    };
    for(int i=0;i<16;i++){
        float d=.058f+i*.395f,e=d+.395f;
        auto at=[&](float s,float depth){return point(s,depth,0,.029f);};
        w.select(a.at(street.hotel,1,d),1);
        w.quad(at(1,d),at(-1,d),at(-1,e),at(1,e),{i<12?0x807e82u:0x686d74u,Granite},3.25f,e-d,0,d);
        for(float side:{1.f,-1.f}){
            float cut=e-(i%2?.008f:0.f);
            w.quad(at(side,d),at(side,cut),point(side,cut,.136f,.03f),point(side,d,.136f,.03f),
                   {i%5?0xa8a49eu:0x928f8bu,Granite},cut-d,.136f);
        }
    }
    for(float side:{-1.f,1.f}){
        // Square footway pavers give way to a narrower pale tile band at
        // the shop windows. Trim the innermost column to the curved edging.
        for(int j=0;j<24;++j){
            float lo=.16f+.247f*j,hi=lo+.241f;
            for(int i=0;i<21;++i){
                float r=hotelWidth-.247f*i,l=r-.241f;
                float x=max(l,side*border(side,lo)+.14f);
                if(x>=r-.009f)break;
                unsigned hash=(i*13+j*47+i*j*23+(side>0?9:0))%59;
                unsigned shade=j>=19?0xbab8b1u:side<0?0x777578u:0x858583u;
                if(hash<3)shade-=0x0a0a0au;
                tile(w,edge,side<0?-r:x,side<0?-x:r,lo,hi,.022f,
                     {shade+(hash%13)*0x010101u,Granite});
            }
        }
        // Match the ends of the public strip to the tile grid farther
        // down the street, and cut the other ends along the grey stones.
        float start=roundf((street.hotel+side*guideReach-a.start)/pavingStep);
        float end=a.start+pavingStep*start-street.hotel;
        auto corner=[&](float d,float x){V p=edge.at(x,d);return P{p,w.ground(p)+.034f};};
        constexpr float lo=2.24f,hi=2.54f;
        V p=edge.at(end,lo);
        float l=border(side,lo)+side*.142f,r=border(side,hi)+side*.142f;
        w.select(p,1);
        w.quad(corner(lo,l),corner(lo,end),corner(hi,end),corner(hi,r),{0xe0aa3d,Guide},fabsf(end-l),.30f);
    }
    Axis drive=district::line(a.at(street.hotel,1),a.at(street.throat(6),1,6));
    tile(w,drive,4.715f,4.831f,-1.314f,1.314f,.034f,{0xaca9a6,Granite});
    // Horizontal bars over the dark channel, continuous at the two jambs.
    tile(w,drive,5.81f,6.06f,-1.33f,1.33f,.039f,{0x24252a,Steel});
    for(int i=0;i<5;i++){
        float d=5.824f+i*.05f;
        tile(w,drive,d,d+.016f,-1.32f,1.32f,.044f,{0x56585d,Steel});
    }
    for(int i=-2;i<=2;i++)
        tile(w,drive,5.818f,6.056f,i*.53f-.01f,i*.53f+.01f,.045f,{0x505156,Metal});
    hotelWear(w,edge);
    // The second drain is in the gutter at the right end of the cut.
    // Keep the grate and worn surround clear of the yellow edge line.
    for(int i=-11;i<=10;i++){
        float l=i*.211f;
        tile(w,edge,l,l+.209f,-.308f,-.055f,.016f,{i%4?0x807c77u:0x6d6966u,Granite});
    }
    tile(w,edge,1.91f,2.43f,-.307f,-.035f,.027f,{0x3a3c3b,Steel});
    for(int i=0;i<8;i++){
        float l=1.924f+i*.062f;
        tile(w,edge,l,l+.045f,-.291f,-.051f,.031f,{0x232529,Metal});
    }
}
}

void pave(World& w){
    if(!w.localBuildings)return;
    Street street(w);
    for(int i=0;i<4;i++)for(float side:{-1.f,1.f})sidewalk(w,street,i,side);
    for(auto c:zebras)zebra(w,street.arms[c.arm],c);
    auto stripe=[&](int i,float s,float e){
        auto& axis=street.arms[i].road;
        w.marking(axis.at(s),axis.at(e),.138f,district::amber);
    };
    stripe(0,10.76f,16.6f);
    stripe(0,19.36f,60.22f);
    stripe(1,9.56f,48.24f);
    stripe(2,11.91f,49.66f);
    auto& south=street.arms[0].road;
    district::hump(w,{south.at(17.98f),south.u},6.27f);
    arrow(w,south.at(51,-1.62f),south.u,1,true,.92f);
    arrow(w,south.at(56,-1.62f),south.u,0,true,.87f);
    auto& mid=street.arms[1].road;
    arrow(w,mid.at(15.3f,1.66f),-mid.u,-1,true,.92f);
    w.marking(mid.at(48.1f),mid.at(48.1f,-3.11f),.314f,district::ivory);
    auto& out=street.arms[3].road;
    arrow(w,out.at(15.64f),out.u,0,true,.91f);
    district::oneWay(w,{out.at(11.98f),out.u});
    eastShoulder(w,out);
    hotelApproach(w,street);
}
}
