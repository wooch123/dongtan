#include "frontage.hpp"
#include "district.hpp"
#include "parking_sign.hpp"
#include "entrance_grade.hpp"

namespace village::mobility::frontage {
namespace {
void arch(World& w,const Drive& d){
    V u=d.u,v=d.out;
    auto at=[&](float x,float s){return d.door+u*x+v*s;};
    float y=w.ground(at(0,4.04f));
    constexpr Paint black{0x171724,Metal},sage{0x8baf97,Steel},pale{0xedeaf6,Bulb};
    auto arc=[&](float x){return y+3.189f-.438f*(x*x/(d.half*d.half));};
    for(int j=0;j<24;++j){
        float a=(j-12)*d.half/12,b=(j-11)*d.half/12;
        auto point=[&](float x,float s,float h=0){return P{at(x,s),arc(x)+h};};
        w.select(at(a,4.04f));
        w.quad(point(a,4.127f),point(b,4.127f),point(b,4.127f,.514f),point(a,4.127f,.514f),black);
        w.quad(point(a,.308f),point(b,.308f),point(b,4.127f),point(a,4.127f),{0x688e77,Cladding});
        w.select(at(a,4.04f),1);
        for(float t:{.308f,1.566f,2.833f,4.109f})w.pole(point(a,t),point(b,t),.028f,sage,5);
    }
    // Pillars and retaining walls belong to the two short sides
    // of the recess. Keep the inner edges outside the wheel stops.
    for(float side:{-1.f,1.f}){
        V p=at(side*(d.half+.129f),2.17f);
        w.select(p);
        w.box(p,v,3.92f,.226f,y-.821f,2.749f,sage);
        w.box(p,v,3.86f,.289f,y+1.922f,.082f,{0x447454,Steel});
        for(float t:{.34f,1.56f,2.83f,4.061f}){
            V q=at(side*(d.half+.058f),t);
            w.box(q,u,.111f,.096f,y+1.998f,.816f,sage);
        }
        V post=at(side*(d.half+.115f),4.022f);
        w.box(post,u,.23f,.191f,y-.169f,3.411f,black);
        w.block(at(side*(d.half+.129f),.31f),at(side*(d.half+.129f),4.072f),.113f);
        w.select(post,1);
        for(int i=1;i<29;++i){
            V q=at(side*(d.half+.06f),.293f+i*.129f);
            w.pole({q,y+1.99f},{q,y+2.731f},.009f,sage,4);
        }
    }
    // The hotel name straddles a yellow crescent on a dark panel.
    auto name=[&](std::wstring_view word,float start,float spacing){
        int j=0;
        for(wchar_t c:word){
            float x=start+spacing*j++;
            parking_sign::Letter{w,at(x,4.154f),u,arc(x)+.397f,.259f,pale}.glyph(c);
        }
    };
    name(L"HOTEL",-1.761f,.337f);
    name(L"BANDAL",.337f,.305f);
    V mark=at(-.036f,4.15f);
    w.box(mark,u,.415f,.03f,arc(0)+.044f,.425f,{0x43424a,Steel});
    auto disc=[&](float dx,float dz,float dy,float radius,Paint color){
        V p=mark+u*dx+v*dz;
        auto pt=[&](float a){return P{p+u*(radius*cosf(a)),arc(0)+dy+radius*sinf(a)};};
        for(int i=0;i<10;i++){
            float t=i*pi/10,k=(i+1)*pi/10;
            w.quad(pt(t),pt(k),pt(-k),pt(-t),color);
        }
    };
    disc(0,.019f,.25f,.173f,{0xffd844,Bulb});
    disc(-.046f,.034f,.295f,.129f,{0x38373d,Steel});
}
}
void fitBandal(World& w){
    if(!w.localBuildings)return;
    for(auto& d:locate(w))if(d.style==Style::Bandal){
        float h=w.ground(d.door+d.out*4.13f);
        auto along=[&](V p){return dot(p-d.door,d.out);};
        auto margin=[&](V p){
            float z=along(p);
            return min(min((z+6.92f)/2.64f,(5.46f-z)/1.49f),(4.04f-fabsf(dot(p-d.door,d.u)))/1.78f);
        };
        gradeEntrance(w,d.door,margin,[&](V p){
            float depth=clamp(4.14f-along(p),0.f,7.46f);
            float run=depth<1.2f?depth*depth/2.4f:depth-.60f;
            return h-.142f*run;
        });
    }
}
// This ramp occupies an existing recess. Measure the curved apron from
// the street and the two wheel guards back from the recessed threshold.
void bandal(World& w,const Drive& d){
    arch(w,d);
    auto at=[&](float x,float z){return d.door+d.u*x+d.out*z;};
    auto set=[&](V p,float h){return P{p,w.ground(p)+h};};
    auto surface=[&](V a,V b,V c,V e,Paint mat,float h,float tx,float ty){
        w.select(a,1);
        w.quad(set(a,h),set(b,h),set(c,h),set(e,h),mat,(a-b).len(),(a-e).len(),tx,ty);
    };
    // Clear band behind the tree and the curbside payment post.
    auto panel=[&](float x0,float x1,float y0,float y1,Paint mat,float h){
        for(float x=x0;x<x1;x+=.58f)for(float y=y0;y<y1;y+=.58f){
            float l=min(x1,x+.58f),b=min(y1,y+.58f);
            surface(d.at(x,y),d.at(l,y),d.at(l,b),d.at(x,b),mat,h,x,y);
        }
    };
    panel(-4.13f,8.97f,.12f,3.71f,{0xa39d95,BrickGrey},.011f);
    panel(-4.13f,8.97f,.13f,.41f,{0x8d8886,Granite},.016f);
    // The white arch is a separate passage further west. Carry the
    // tactile strip across the section of pavement between the two.
    panel(-4.13f,-2.71f,2.11f,2.41f,{0xe6b141,Guide},.038f);
    panel(-2.97f,-2.38f,1.95f,2.56f,{0xe6b141,Tactile},.04f);
    panel(3.18f,8.97f,2.18f,2.48f,{0xe6b141,Guide},.023f);
    panel(2.58f,3.18f,2.05f,2.65f,{0xe6b141,Tactile},.025f);
    // Arc of the grey edging turns into the broad pedestrian sidewalk.
    // Anchor the inner end to the setback and the outer end to the kerb.
    auto edge=[&](float t,float side){
        float spread=t*t*(side<0?.32f:1.18f);
        return side*(d.half+spread);
    };
    constexpr float throat=4.11f;
    for(int j=0;j<10;j++){
        float a=.1f*j,b=.1f*(j+1);
        auto p=[&](float t,float f){
            float x=edge(t,-1)*(1-f)+edge(t,1)*f;
            return at(x,throat+t*(d.distance(x)-throat-.095f));
        };
        for(int i=0;i<16;i++){
            float l=i/16.f,r=(i+1)/16.f;
            Paint mat(i==0||i==15?0x998e86:0x97564a,i==0||i==15?Granite:BrickGrey);
            surface(p(a,l),p(a,r),p(b,r),p(b,l),mat,.027f,l*4.2f,a*4.15f);
        }
    }
    for(float y=-3.355f;y<throat;y+=.51f){
        float end=min(throat,y+.51f);
        for(int i=-4;i<4;i++){
            float x=i*d.half*.25f,r=x+d.half*.25f;
            surface(at(x,y),at(r,y),at(r,end),at(x,end),{0x497652,Groove},.025f,x,y);
        }
    }
    for(float s:{-1.f,1.f})for(int i=0;i<12;i++){
        V p=at(s*(d.half-.096f),.52f+i*.30f);
        w.select(p,1);
        w.box(p,d.out,.30f,.186f,w.ground(p)-.043f,.173f,{i%2?0xe9b137u:0x252728u,Steel});
    }
    for(int i=-7;i<=7;i++){
        V p=at(i*.25f,throat+.04f);
        w.select(p,2);
        w.box(p,d.u,.244f,.215f,w.ground(p)+.017f,.027f,{0x33383c,Grate});
    }
    for(auto v:{V{-1.52f,1.24f},V{2.93f,3.26f}}){
        V p=d.at(v.x,v.z);
        w.select(p,2);
        auto edge=[&](float a){
            V q=p+d.u*(.299f*cosf(a))+d.out*(.299f*sinf(a));
            return set(q,.049f);
        };
        for(int i=0;i<10;i++){
            float a=i*pi/10,b=(i+1)*pi/10;
            w.quad(edge(a),edge(b),edge(-b),edge(-a),{0x4f4945,Steel});
        }
    }
    // Black and yellow portable barricade parked beside the right jamb.
    V centre=at(3.36f,4.295f);
    if(w.clear(centre,.277f)){
        w.select(centre,2);
        float y=w.ground(centre);
        Paint post(0xc99523,Steel),black(0x24252a,Plain);
        for(float sign:{-1.f,1.f}){
            V p=centre+d.u*(sign*.61f);
            w.box(p,d.out,.408f,.134f,y+.018f,.071f,post);
            w.box(p,d.u,.074f,.102f,y+.061f,.694f,post);
        }
        w.box(centre,d.u,1.39f,.084f,y+.51f,.275f,post);
        for(int i=-3;i<=3;i++)
            w.box(centre+d.u*(i*.20f)+d.out*.046f,d.u,.083f,.012f,y+.552f,.177f,black);
        w.block(centre-d.u*.66f,centre+d.u*.66f,.085f);
    }
    for(float x=-4.03f;x<4.4f;x+=2.06f)w.marking(d.at(x,-.31f),d.at(x+1.f,-.31f),.127f,district::amber);
}
}
