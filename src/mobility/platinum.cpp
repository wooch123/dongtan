#include "platinum.hpp"
#include "northshops.hpp"
#include "parking_sign.hpp"
#include "crowd.hpp"

namespace village::mobility::platinum {
V Site::gate(float d,float side)const{
    return at(centre+side+.061f*max(0.f,d),north+d);
}
float Site::drop(V p)const{
    if(z(p)<north-1||z(p)>north+5.7f)return .122f;
    return .008f+.114f*clamp((fabsf(x(p)-centre)-half-.257f)/.76f,0.f,1.f);
}
namespace {
constexpr Paint granite{0x484c53,Granite},charcoal{0x2d3038,Granite},sand{0xaba195,Granite},
        tile{0xa89e97,BrickGrey},trim{0x88878a,Steel},black{0x24262b,Metal},white{0xf4f0ea,Metal},
        gold{0xe7b542,Metal},glass{0x41545b,Glass},dark{0x15161a,Plain};
constexpr float chamfer=4.37f,curve=9.37f;
// The north-west landing, the one-way street and the tower share a
// grade. The coarse land grid rises several metres between the crossing
// and the tower centre. Matching only the footprint put that rise inside
// the narrow strip of paving with the tactile tiles.
void grade(World& w,const Site& s){
    northshops::Lane lane(w);
    const V entry=lane.center(northshops::crossings[2].station);
    const float datum=w.ground(entry);
    auto rise=[&](V p){return .012f*s.x(p)-.009f*s.z(p);};
    const float base=datum-rise(entry);
    auto fade=[](float f){
        f=clamp(f,0.f,1.f);
        return f*f*(3-2*f);
    };
    auto level=[&](int x,int z)->float&{return w.terrain[641*(320+z/2)+320+x/2];};
    // Leave the western shop entrances at their established crossfall.
    // Ease the two shoulders into Jiseong-ro and the hotel district.
    // Centre the bounds on the full blend rectangle, not on the tower.
    // Its half diagonal is under 244 m, plus rounding and the normal ring.
    const V mid=entry+lane.base.u*58+lane.base.u.left()*23.5f;
    constexpr int span=250;
    int cx=int(mid.x/2)*2,cz=int(mid.z/2)*2;
    int x0=max(cx-span,-636),x1=min(cx+span,636);
    int z0=max(cz-span,-636),z1=min(cz+span,636);
    for(int z=z0;z<=z1;z+=2)for(int x=x0;x<=x1;x+=2){
        V p{float(x),float(z)};
        float d=dot(p-entry,lane.base.u),v=dot(p-entry,lane.base.u.left());
        float width=25+43*fade((-v-9)/52)+84*fade((v-10)/46);
        float weight=fade(1+(d-12)/width)*fade((213-d)/120)*
                     fade((211-v)/98)*fade((164+v)/99);
        if(weight<=0)continue;
        float& g=level(x,z);
        // Keep the mountain profile beyond the eastern cycle path.
        // Ease out of the correction with a continuous first derivative.
        // The one-way street turns north along the parking rows.
        // Start climbing beyond the first row and ease into the grade
        // over 20 m, without bending the crossing or garage threshold.
        float ramp=clamp((v-10)/20,0.f,1.f);
        float climb=.045f*(10*ramp*ramp+max(0.f,v-30));
        float delta=base+rise(p)+climb-g;
        float t=clamp((fabsf(delta)-8.f)*.5f,0.f,1.f);
        float shift=min(fabsf(delta),8.f)+t*(2-t);
        g+=weight*copysignf(shift,delta);
    }
    // Synchronize all tile copies, including normals one vertex outside
    // the changed area, before the pavements are generated.
    for(auto& [key,b]:w.batches){
        if(b.detail||fabsf(b.center.x-cx)>span+64||fabsf(b.center.z-cz)>span+64)continue;
        for(auto& a:b.vert){
            if((a.color>>24)!=Ground)continue;
            int x=int(a.p.x),z=int(a.p.z);
            if(x<x0||x>x1||z<z0||z>z1)continue;
            a.p.y=level(x,z);
            a.n=P{level(x-2,z)-level(x+2,z),4,level(x,z-2)-level(x,z+2)}.unit();
        }
    }
}
}
void pave(World& w){
    if(!w.localBuildings)return;
    Site s(w.find(70));
    grade(w,s);
    constexpr float scale=maskN/1280.f;
    int cx=int((s.axis.p.x+640)*scale),cz=int((s.axis.p.z+640)*scale);
    for(int j=cz-174;j<=cz+174;j++)for(int i=cx-174;i<=cx+174;i++){
        V p{(i+.5f)/scale-640,(j+.5f)/scale-640};
        float x=s.x(p),z=s.z(p);
        if(x< -36.15f||x>35.2f||z< -36.96f||z>24.35f)continue;
        auto& px=w.mask[j*maskN+i];
        if(x<west+3||x>east-2||z<south+3||z>s.north-.18f||
           (fabsf(x-southDoor)<4.49f&&z<south+5.92f))px.path=255;
        float d=z-s.north;
        if(d<-.11f||d>4.44f||fabsf(x-centre)>half+.66f)continue;
        float span=half-fabsf(x-centre-.061f*d);
        px.asphalt=max(px.asphalt,uint8_t(255*clamp(.5f+span*scale,0.f,1.f)));
    }
}
namespace {
struct Base {
    World& w;
    const Site& s;
    float y,bottom,top;
    V u,v;
    Base(World& w,const Site& s,float grade,float base):w(w),s(s),y(grade),
        bottom(base),top(y+3.65f+3*2.91f),u(s.axis.u),v(u.left()){}
    void floor(Axis a,float start,float end,float lo,float hi,Paint mat,float lift){
        for(float x=start;x<end;x+=.71f){
            float r=min(end,x+.71f);
            w.select(a.at(x,lo),1);
            for(float z=lo;z<hi;z+=.71f){
                float b=min(z+.71f,hi);
                auto pt=[&](float i,float j){V p=a.at(i,j);return P{p,w.ground(p)+lift};};
                w.quad(pt(x,z),pt(r,z),pt(r,b),pt(x,b),mat,r-x,b-z,x,z);
            }
        }
    }
    // Build the mass that supports the residential tower. The outer
    // wall runs counter-clockwise. Storefront tenants belong to places.
    void wall(V a,V b,bool rounded=false){
        V p=(a+b)*.5f;
        float span=(b-a).len();
        V along=(b-a).unit(),out=-along.left();
        w.select(p);
        w.block(a,b,.072f);
        w.face(p,along,span,bottom,top-bottom,rounded?Paint{0xeeedea,Cladding}:Paint{0x925f54,Granite});
        w.tri({a,top},{b,top},{s.axis.p,top},{0x676560,Deck});
        int count=max(1,int(span/3.65f+.5f));
        float d=span/count;
        for(int n=0;n<4;n++){
            float low=y+(n?3.65f+(n-1)*2.91f:0);
            float high=n?2.91f:3.65f;
            w.box(p+out*.057f,along,span+.017f,.147f,low-.06f,.189f,granite);
            if(rounded&&n==0){
                w.box(p+out*.162f,along,span+.054f,.187f,low+2.49f,.667f,{0xd65f75,Cloth});
                w.box(p+out*.211f,along,span+.136f,.532f,low+2.42f,.134f,{0xdc7788,Cloth});
            }
            if(n==0)w.box(p+out*.094f,along,span+.037f,.228f,low+3.19f,.406f,granite);
            for(int i=0;i<count;i++){
                V m=a+along*(d*(i+.5f));
                float h=high-(n?1.12f:.51f),l=low+(n?.38f:.028f);
                w.box(m+out*.058f,along,d-(rounded?.061f:.215f),.105f,l,h,
                      rounded?Paint{0x638190,Glass}:glass);
                w.box(m+out*.124f,along,.045f,.071f,l,h,trim);
                w.box(m+out*.127f,along,d-.1f,.05f,l+.72f*h,.052f,trim);
                if(!n){
                    w.box(m+out*.12f,along,d-.16f,.096f,l,.156f,granite);
                    if(!rounded&&i%3==1){
                        for(float side:{-1.f,1.f}){
                            V jamb=m+along*(1.01f*side);
                            w.box(jamb+out*.149f,along,.082f,.081f,l,2.54f,trim);
                            w.box(m+out*.201f+along*(side*.107f),along,.041f,.05f,l+.79f,.71f,trim);
                        }
                        w.box(m+out*.143f,along,2.23f,.116f,l+2.49f,.131f,trim);
                        w.box(m+out*.236f,along,2.26f,.406f,l,.11f,sand);
                    }
                }
            }
        }
        w.box(p+out*.087f,along,span+.044f,.266f,top-.119f,.64f,
              rounded?Paint{0xf0efec,Cladding}:Paint{0x80594e,Granite});
        w.box(p+out*.092f,along,span+.044f,.296f,top+.48f,.08f,trim);
        // Recess the planting behind the parapet along the street faces.
        if(dot(out,v)<.1f){
            for(int j=0;j<int(span/.83f);j++){
                V q=a+along*((j+.5f)*.83f)-out*.81f;
                float height=.54f+.068f*((3*j+count)%6);
                w.oval({q,top+.37f},.72f,height,.657f,{j%3?0x446330u:0x4d6a35u,Sprig},7,4);
            }
        }
    }
    void projectName(V p,V along,float top,float size){
        int i=0;
        for(wchar_t c:std::wstring_view(L"쌍용플래티넘")){
            parking_sign::Letter{w,p+along*((i-2.5f)*size*1.085f),along,top,size,white}.glyph(c);
            ++i;
        }
    }
    void lintel(V p,V along,float width,float h,bool curved=false){
        V out=-along.left();
        w.select(p);
        w.box(p,along,width,.38f,h,top-h,{0x81594f,Granite});
        for(float lvl=h+.46f;lvl+1.86f<top;lvl+=2.91f){
            w.box(p+out*.219f,along,width-.42f,.1f,lvl,1.86f,glass);
            for(float offset=-width*.5f+1.16f;offset<width*.47f;offset+=1.23f)
                w.box(p+along*offset+out*.278f,along,.052f,.052f,lvl,1.86f,trim);
        }
        w.box(p+out*.135f,along,width+.04f,.252f,top-.119f,.64f,{0x80594e,Granite});
        w.box(p+out*.172f,along,width+.04f,.289f,top+.48f,.08f,trim);
        w.tri({p-along*(width*.5f),top},{p+along*(width*.5f),top},{s.axis.p,top},{0x676560,Deck});
        w.box(p+out*.216f,along,width,.165f,h-.18f,.847f,curved?granite:sand);
        if(curved){
            projectName(p+out*.306f,along,h+.531f,.522f);
            return;
        }
        int i=0;
        for(wchar_t c:std::wstring_view(L"PLATINUM")){
            parking_sign::Letter{w,p+out*.309f+along*((i-3.5f)*.438f),along,h+.475f,.389f,charcoal}.glyph(c);
            ++i;
        }
    }
    // Two separate pedestrians' approaches. The west side has a short
    // flight of steps with a sloping side path and stainless rails.
    void lobby(V p,V along,bool steps){
        V out=-along.left();
        auto at=[&](float x,float d){return p+along*x+out*d;};
        float width=steps?7.72f:8.98f,depth=steps?1.62f:5.71f;
        V back=at(0,-depth);
        float base=w.ground(p),h=y+(steps?3.77f:4.53f);
        lintel(p,along,width,h);
        w.box(back,along,width,.19f,bottom,h-bottom,steps?glass:dark);
        w.block(at(-width*.5f,-depth),at(width*.5f,-depth),.11f);
        for(float side:{-1.f,1.f}){
            float x=side*(width*.5f-.092f);
            w.box(at(x,-depth*.5f),out,depth,.20f,bottom,h-bottom,charcoal);
            w.block(at(x,-depth),at(x,0),.13f);
            w.box(at(x,.041f),along,.39f,.542f,bottom,h-bottom,granite);
            V door=at(side*1.12f,.15f-depth);
            w.box(door,along,2.19f,.082f,base+.08f,2.91f,glass);
            for(float d:{-.98f,.98f})w.box(door+along*d+out*.069f,along,.051f,.072f,base+.07f,2.92f,trim);
            w.box(door+out*.073f,along,2.13f,.048f,base+1.24f,.067f,sand);
            w.box(door+out*.077f,along,2.13f,.056f,base+2.59f,.066f,trim);
        }
        w.box(at(0,-depth*.5f),along,width,depth,h-.084f,.21f,sand);
        for(float x:{-2.6f,0.f,2.6f})w.box(at(x,-depth*.46f),along,.54f,.19f,h-.122f,.044f,{0xfff4dd,Bulb});
        floor({p,along},-width*.5f,width*.5f,-(steps?3.11f:2.91f),depth,tile,.033f);
        if(!steps)return;
        w.box(at(0,.248f),along,width,.14f,h+1.07f,.697f,{0x785147,Granite});
        projectName(at(0,.328f),along,h+1.63f,.41f);
        for(int n=0;n<4;n++)
            w.box(at(.78f,.35f*n-.194f),along,5.45f,.352f,base-.48f,.76f-n*.069f,sand);
        w.box(at(.78f,-.91f),along,5.45f,1.05f,base-.48f,.76f,sand);
        for(float x:{-3.42f,-2.11f}){
            auto a=at(x,-.42f),b=at(x,2.74f);
            for(int i=0;i<=4;i++){
                V q=a+(b-a)*(i*.25f);
                float low=base+.28f-i*.07f;
                w.pole({q,low-.28f},{q,low+.81f},.03f,black,6);
            }
            for(float t:{.46f,.8f})
                w.pole({a,base+.28f+t},{b,base+t},.033f,trim,6);
            w.block(a,b,.037f);
        }
        w.quad({at(-3.42f,-.42f),base+.28f},{at(-2.11f,-.42f),base+.28f},
               {at(-2.11f,2.74f),base+.012f},{at(-3.42f,2.74f),base+.012f},sand);
    }
    void edge(V a,V b){
        auto p=(a+b)*.5f;
        w.select(p,1);
        auto at=[&](V q,float h){return P{q,w.ground(q)+h};};
        int n=int(ceilf((b-a).len()/1.67f));
        for(int j=0;j<=n;j++){
            V q=a+(b-a)*(float(j)/n);
            w.pole(at(q,0),at(q,.871f),.041f,trim,7);
        }
        for(float h:{.241f,.537f,.819f})w.pole(at(a,h),at(b,h),.026f,trim,6);
        w.block(a,b,.048f);
    }
    // The June view shows a pale patch and a dark seam beside the
    // leading post. These are colours on the road, not a raised island.
    void islandWear(V sign,V along){
        auto skin=[&](float x,float d,float h){
            V p=s.gate(d,x);
            return P{p,w.ground(p)+h};
        };
        w.select(sign,1);
        // Follow the curve along the rail. Keep the opposite leg short
        // and the tar-coloured return between it and the rounded nose.
        auto seam=[&](float x,float d,float r,float e){
            w.quad(skin(x-.012f,d,.017f),skin(x+.012f,d,.017f),
                   skin(r+.012f,e,.017f),skin(r-.012f,e,.017f),{0x494643,RoadPaint});
        };
        seam(-.41f,1.31f,-.494f,2.59f);
        seam(-.494f,2.59f,-.612f,3.31f);
        seam(-.612f,3.31f,-.723f,4.07f);
        seam(-.723f,4.07f,-.56f,4.54f);
        constexpr float rims[]={.98f,.89f,1.f,.94f,.97f,.87f,1.f,.94f,.83f,.98f,.91f,.95f,.82f,1.f,.93f,.87f};
        auto outline=[&](int i,bool inner){
            i%=16;
            float r=(inner?.71f:.98f)*rims[i];
            float a=2*pi*i/16;
            return skin(.452f+r*.205f*cosf(a),4.411f+r*.448f*sinf(a),.016f);
        };
        P centre=skin(.452f,4.411f,.016f);
        for(int i=0;i<16;i++){
            auto a=outline(i,true),b=outline(i+1,true);
            w.tri(centre,a,b,{i%5?0xc8c7c0u:0xbcbcb5u,RoadPaint});
            w.quad(a,outline(i,false),outline(i+1,false),b,
                {i%3?0x9e9d97u:0x888984u,RoadPaint});
        }
        w.select(sign,2);
        for(float end:{-1.f,1.f}){
            V q=sign+along*(.645f*end);
            float h=w.ground(q);
            for(float dx:{-.055f,.055f})for(float dz:{-.054f,.054f}){
                V b=q+u*dx+v*dz;
                w.box(b,u,.017f,.017f,h+.047f,.016f,{0x9a8164,Steel});
            }
        }
    }
    void shopSteps(){
        ShopStairs stairs(s);
        w.crowd->shopStairs=stairs;
        constexpr float l=ShopStairs::left,r=ShopStairs::right;
        constexpr float mid=(l+r)*.5f,front=ShopStairs::nose;
        auto at=[&](float x,float d){return stairs.at(x,d);};
        float h=w.ground(at(mid,front))+.019f;
        w.select(at(mid,1),1);
        for(int i=0;i<ShopStairs::count;i++){
            float d=front-i*ShopStairs::run,back=i==ShopStairs::count-1?.165f:d-ShopStairs::run;
            float top=h+(i+1)*ShopStairs::rise;
            V p=at(mid,(back+d)*.5f);
            w.box(p,u,r-l,d-back,h-.08f,top-h+.08f,{i%2?0xaaa6a2u:0xb7b5b2u,Granite});
            w.box(at(mid,d),u,r-l,.025f,top-.032f,.033f,{0xbdbcb5,Stone});
            for(int j=1;j<3;j++){
                float x=l+(r-l)*j/3.f;
                w.box(at(x,(d+back)*.5f),u,.009f,d-back,top,.002f,{0x6c6864,Plain});
            }
        }
        // The side cheeks prevent stepping sideways off the landing.
        for(float x:{l,r}){
            V a=at(x,.18f),b=at(x,front);
            w.block(a,b,.046f);
            P a0{a,h-.06f},b0{b,h-.06f};
            P a1{a,h+.64f},b1{b,h+.094f};
            P t{u*.044f,0};
            w.quad(a1-t,a1+t,b1+t,b1-t,granite);
            for(float sign:{1.f,-1.f}){
                P k=t*sign;
                w.quad(a0+k,b0+k,b1+k,a1+k,{0x888686,Granite});
            }
            w.quad(b0-t,b0+t,b1+t,b1-t,granite);
            if(x==r)w.pole(a1+P{0,.044f,0},b1+P{0,.044f,0},.023f,trim,7);
        }
    }
    void portal(){
        float h=y+5.91f;
        auto at=[&](float x,float d){return s.gate(d,x);};
        V middle=at(0,0);
        float base=w.ground(middle);
        lintel(middle,-u,half*2+1.68f,h,true);
        // The cross street ends at this curb return. A side island
        // separates outbound traffic from the eastbound approach.
        w.box(at(0,-6.39f),u,half*2,.11f,bottom,h-bottom,dark);
        w.box(at(0,-3.18f),u,half*2,6.43f,h-.15f,.193f,granite);
        w.block(at(-half,0),at(half,0),.07f);
        for(float side:{-1.f,1.f}){
            V pier=at(side*(half+.42f),0);
            w.box(pier,u,.84f,.87f,bottom,h-bottom+.62f,charcoal);
            w.solid(pier,u,.84f,.87f);
            w.box(pier+v*.448f,u,.124f,.086f,base+3.1f,.479f,trim);
            w.box(pier+v*.503f,u,.099f,.045f,base+3.13f,.416f,{0xe3e1d0,Bulb});
            V p=at(side*half,-3.16f);
            w.box(p,u,.154f,6.4f,bottom,h-bottom,granite);
            for(float z:{-.97f,-3.5f,-5.81f})
                w.box(at(side*1.89f,z),u,1.11f,.15f,h-.196f,.052f,{0xd2d3c6,Bulb});
            // Two partly staggered arms. The interior stays out of
            // bounds at the building perimeter, even in preview tools.
            float d=side<0?-.74f:-1.83f;
            V basePost=at(side*.31f,d);
            w.box(basePost,u,.356f,.481f,base+.041f,1.187f,white);
            w.box(basePost,u,.374f,.526f,base+1.196f,.107f,black);
            w.box(basePost+v*.249f,u,.229f,.032f,base+.786f,.26f,black);
            // White beam with a narrow red reflective strip. The exit
            // board hangs from the left arm, away from the reader.
            V arm=at(side*1.966f,d);
            w.box(arm,u,2.976f,.070f,base+.923f,.088f,white);
            w.box(arm+v*.038f,u,2.845f,.009f,base+.951f,.032f,{0xbd272c,CarPaint});
            w.box(basePost+v*.250f,u,.219f,.028f,base+.55f,.107f,{0x8498a2,Plain});
            if(side>0){
                V panel=at(1.18f,d)+v*.057f;
                w.box(panel,u,.31f,.027f,base+.685f,.31f,white);
                P c{panel+v*.0155f,base+.84f};
                auto rim=[&](int j){
                    return c+P{u*(.124f*cosf(j*pi/8)),.124f*sinf(j*pi/8)};
                };
                for(int j=0;j<16;j++)w.tri(c,rim(j),rim(j+1),{0xc62b30,Plain});
                w.box(panel+v*.019f,u,.177f,.004f,base+.82f,.04f,{0xe9e6df,Plain});
            }
            w.box(at(side*.66f,-2.72f),u,.093f,.117f,base+.126f,1.65f,trim);
            w.box(at(side*.66f,-2.72f),u,.176f,.279f,base+1.752f,.154f,black);
        }
        w.box(at(0,-2.5f),u,1.13f,4.75f,base-.347f,.524f,granite);
        for(int i=0;i<14;i++)for(float side:{-1.f,1.f})
            w.box(at(.556f*side,-.28f-i*.333f),u,.061f,.331f,base-.06f,.239f,i%2?black:gold);
        // Drain on the paving slope. A single long, level box left the
        // high end buried and the low end floating above the threshold.
        auto panel=[&](float x,float r,float lo,float hi,float lift,Paint mat){
            auto p=[&](float i,float d){V q=at(i,d);return P{q,w.ground(q)+lift};};
            w.quad(p(x,lo),p(r,lo),p(r,hi),p(x,hi),mat);
        };
        w.select(middle,1);
        panel(-half,half,.014f,.238f,.027f,black);
        for(int i=0;i<58;i++){
            float x=half*((i+.5f)/29-1);
            panel(x-.025f,x+.025f,.024f,.228f,.032f,trim);
        }

        // The rail faces the east shop. The blue tariff board stands
        // lengthwise between the lanes, separate from the two gate posts.
        V sign=at(-.055f,3.43f),postDir=(u*.061f+v).unit();
        Paint blue{0x243e7c,Metal};
        float gy=w.ground(sign);
        for(float d:{-.645f,.645f}){
            V q=sign+postDir*d;
            float g=w.ground(q);
            w.box(q,u,.155f,.158f,g+.005f,.042f,{0x735847,Steel});
            w.pole({q,g+.032f},{q,gy+1.46f},.026f,blue,8);
        }
        w.box(sign,postDir,1.414f,.065f,gy+.563f,.914f,blue);
        w.box(sign,postDir,1.348f,.074f,gy+.734f,.542f,white);
        w.block(sign-postDir*.682f,sign+postDir*.682f,.043f);
        w.select(sign,2);
        for(float side:{-1.f,1.f}){
            V r=postDir*side,n=-r.left();
            auto label=[&](float x,float z,float size,wchar_t c,Paint mat){
                parking_sign::Letter{w,sign+n*.045f+r*x,r,gy+z,size,mat}.glyph(c);
            };
            // Retain the blue header and white inset without presenting
            // historical rates from the panorama as current prices.
            label(0,1.449f,.131f,L'P',white);
            label(-.27f,1.111f,.218f,L'주',blue);
            label(0,1.111f,.218f,L'차',blue);
            label(.27f,1.111f,.218f,L'장',blue);
            for(float z:{.799f,1.188f})w.box(sign+n*.039f,r,1.266f,.006f,gy+z,.012f,trim);
        }
        auto post=[&](float x,float d){
            V p=at(x,d);
            float g=w.ground(p);
            w.select(p,1);
            const bool faded=d>4;
            Paint rubber{faded?0xac514bu:0xd45038u,Plain};
            w.pole({p,g+.011f},{p,g+.036f},.089f,rubber,8,.068f/.089f);
            w.pole({p,g+.036f},{p,g+.118f},.068f,rubber,8,.70f);
            w.pole({p,g+.118f},{p,g+.706f},.047f,rubber,8,.89f);
            w.pole({p,g+.706f},{p,g+.714f},.047f*.89f,rubber,8,0);
            for(float t:{.37f,.50f,.626f})w.pole({p,g+t},{p,g+t+.042f},.048f,
                faded?Paint{0xb2ada8,Metal}:white,8);
            w.block(p,p,.052f);
        };
        for(float side:{-1.f,1.f}){
            post(side*.226f,.68f);
            post(side*.284f,4.59f);
        }
        post(3.48f,2.13f);
        post(3.64f,2.96f);
        islandWear(sign,postDir);

        auto yellow=[&](V a,V b){w.marking(a,b,.103f,district::amber);};
        for(float side:{-1.f,1.f}){
            V prior=at(side*.317f,.36f);
            for(int i=1;i<=16;i++){
                float f=i/16.f;
                V q=at(side*(.317f+.252f*f*f),.36f+f*4.29f);
                if(side<0){
                    if(i<=3)yellow(prior,q);
                }else if(i>=13){
                    w.marking(prior,q,i==15?.062f:.086f,i%2?0xe1c563:0xdcbf56);
                }else yellow(prior,q);
                prior=q;
            }
            for(int i=1;i<=6;i++){
                float t=pi*i/12.f;
                V q=at(side*(.359f+.21f*cosf(t)),4.65f+.218f*sinf(t));
                if(side>0)w.marking(prior,q,.083f,i%3==1?0xb6a269:0xe1c563);
                else yellow(prior,q);
                prior=q;
            }
        }
        yellow(at(-.359f,4.868f),at(.359f,4.868f));
        V prior=at(3.12f,.45f);
        for(int i=1;i<=14;i++){
            float f=i/14.f;
            V q=at(3.12f+.95f*f*f,.45f+f*3.51f);
            yellow(prior,q);
            prior=q;
        }
        V a=at(3.87f,.55f),b=at(3.92f,2.33f),c=at(4.15f,3.14f);
        edge(a,b);
        edge(b,c);
        edge(c,at(5.21f,3.49f));
        w.select(b,2);
        for(int i=0;i<11;i++){
            V p=a+(b-a)*((i+.5f)/11);
            float y=w.ground(p);
            w.pole({p,y+.071f},{p,y+.819f},.013f,trim,6);
        }
    }
    void envelope(){
        auto p=[&](float x,float z){return s.at(x,z);};
        // Follow the two cut corners instead of closing the intersection
        // with a square plinth. The south-east end is a rounded drum.
        float back=s.north;
        // Keep starting positions out of the overhang beyond the
        // tower footprint without sealing either pedestrian recess.
        auto inside=[&](float l,float r,float a,float b){
            w.interiors.push_back({p((l+r)*.5f,(a+b)*.5f),u,(r-l)*.5f,(b-a)*.5f});
        };
        inside(west+1.62f,east-curve,south+5.71f,back-1.1f);
        inside(west,west+2,south+chamfer,westDoor-3.86f);
        inside(west,west+2,westDoor+3.86f,back-2.52f);
        inside(west+2.52f,east-3.13f,back-2,back);
        inside(west+chamfer,southDoor-4.49f,south,south+6.5f);
        inside(southDoor+4.49f,east-curve,south,south+6.5f);
        inside(east-curve,east,south+curve,back-3.13f);
        for(int i=0;i<12;i++){
            float l=curve*i/12,r=curve*(i+1)/12;
            float z=south+curve-sqrtf(max(0.f,curve*curve-r*r));
            if(i<11)inside(east-curve+l,east-curve+r,z,south+curve);
        }
        wall(p(west,back-2.52f),p(west,westDoor+3.86f));
        lobby(p(west,westDoor),-v,true);
        wall(p(west,westDoor-3.86f),p(west,south+chamfer));
        wall(p(west,south+chamfer),p(west+chamfer,south));
        wall(p(west+chamfer,south),p(southDoor-4.49f,south));
        lobby(p(southDoor,south),u,false);
        wall(p(southDoor+4.49f,south),p(east-curve,south));
        auto turn=[&](int j){
            float t=pi*j/20;
            return p(east-curve+curve*sinf(t),south+curve-curve*cosf(t));
        };
        for(int i=0;i<10;i++)wall(turn(i),turn(i+1),true);
        wall(p(east,south+curve),p(east,back-3.13f));
        wall(p(east,back-3.13f),p(east-3.13f,back));
        wall(p(east-3.13f,back),p(centre+half+.84f,back));
        portal();
        wall(p(centre-half-.84f,back),p(west+2.52f,back));
        shopSteps();
        wall(p(west+2.52f,back),p(west,back-2.52f));
        floor(s.axis,west-3.51f,west+1.15f,south+chamfer,back+.52f,tile,.015f);
        floor(s.axis,-33.44f,32.59f,-35.64f,south+.93f,tile,.016f);
        // Nojak-ro owns the outside footway and cycle track. End the
        // lobby paving here so it cannot cover the track on the slope.
        floor(s.axis,east-.37f,east+1.64f,south+.93f,back+1.56f,tile,.015f);
        floor(s.axis,west-3.51f,west+chamfer,south+.93f,south+chamfer,tile,.015f);
        floor(s.axis,east-curve,east-.37f,south+.93f,south+curve,tile,.015f);
        floor(s.axis,centre+half+.52f,28,back+.04f,back+2.16f,tile,.019f);
        floor(s.axis,west-2.45f,centre-half-.72f,back+.52f,back+2.16f,tile,.019f);
        floor(s.axis,west+1.15f,centre-half-.72f,back+.05f,back+.52f,tile,.019f);
        auto saved=w.rng;
        for(float x:{-20.f,-12.f,-4.f,4.f,12.f,20.f}){
            // A planted strip and stainless rail separate the main road
            // from the broad south walk. Keep both corner landings free.
            V a=p(x-3.78f,-35.99f),b=p(x+3.78f,-35.99f);
            w.select(a,1);
            w.landscaping(a,b,.568f,.65f,true);
            edge(a,b);
        }
        w.rng=saved;
    }
};
}
void build(World& w,const Feature& f,float y,float base){
    Site s(f);
    Base(w,s,y,base).envelope();
}
}
