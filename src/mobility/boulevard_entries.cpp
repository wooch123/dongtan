#include "frontage.hpp"
#include "parking_sign.hpp"
#include "parking_meter.hpp"
#include "boulevard.hpp"
#include "market.hpp"

namespace village::mobility::frontage {
namespace {
void drop(World& w,const Drive& d){
    bool orange=d.id==26,pair=d.id==11||d.id==19;
    auto width=[&](float y){return d.half+.677f*powf(clamp(1-y/4.31f,0.f,1.f),2);};
    auto point=[&](float x,float y,float h){
        V p=d.at(x,y);return P{p,w.ground(p)+h};
    };
    float end=d.depth-.122f;
    Paint tile(orange?0x814439:d.id==11?0xb69b8c:d.id==19?0x747472:0x86847f,
               orange||d.id==19?BrickGrey:Granite);
    for(int i=0;i<15;++i){
        float a=.112f+(end-.112f)*i/15,b=.112f+(end-.112f)*(i+1)/15;
        for(int j=-6;j<6;j++){
            float l=j/6.f,r=(j+1)/6.f;
            auto q=[&](float t,float y){return point(t*width(y),y,.037f);};
            w.select(d.at(l*width(a),a),1);
            w.quad(q(l,a),q(r,a),q(r,b),q(l,b),tile,d.half/3,b-a,l*d.half,a);
        }
        for(float side:{-1.f,1.f}){
            float l=side*width(a),r=side*width(b);
            auto q=[&](float x,float y){return point(x,y,.039f);};
            w.quad(q(l,a),q(l+side*.127f,a),q(r+side*.127f,b),q(r,b),
                   {0x8b8984,Granite},.127f,b-a,l,a);
        }
    }
    if(!pair)w.marking(d.at(-d.half,-.39f),d.at(d.half,-.39f),.104f,0xd3ad55,1.44f);
    for(int j=0;j<11;j++){
        V p=d.door+d.u*(.297f*(j-5))+d.out*.525f;
        w.select(p,1);
        w.box(p,d.u,.292f,.164f,w.ground(p)+.031f,.019f,{0x403d37,Grate});
    }
}

void terrace(World& w,const Drive& d){
    const bool sky=d.id==26,geo=d.id==5,west=d.id==19;
    V u=d.u,v=d.out;
    auto at=[&](float x,float z){return d.door+u*x+v*z;};
    float y=w.ground(d.door);
    Paint slate(0x2c2b2f,Steel),ivory(0xede8dc,Metal),plum(0x892538,Metal);
    float roof=geo?2.91f:3.23f;
    w.select(d.door,1);
    // Use the existing shell reveal behind the wall collision line. The
    // only fixed hardware in the foreground is on either side of the bay.
    for(float side:{-1.f,1.f}){
        for(int j=0;j<9;++j){
            V q=at((d.half-.128f)*side,.038f-.378f*j);
            w.box(q,v,.382f,.193f,y-.066f,.225f,{j%2?0xf2bd37u:0x29282bu,Steel});
        }
    }
    // The arms sit inside the buildings, behind the outer walking limit.
    // Neither this plate nor its shadow extends over the sidewalk.
    float length=d.half*2-.61f;
    float z=sky?-2.49f:geo?-2.27f:west?-1.43f:-2.13f;
    V post=at(-d.half+.308f,z);
    w.box(post,u,.36f,.37f,y-.197f,1.27f,slate);
    w.box(post,u,.36f,.42f,y+1.016f,.194f,ivory);
    for(int i=0;i<10;++i)
        w.box(post+u*(length*(i+.5f)/10),u,length/10+.002f,.084f,y+.876f,.097f,
              i%2?plum:ivory);
    // Colour and site-specific parking information, separate from the
    // shop directory. Lettering is limited to the readable parts.
    if(west){
        V p=at(-d.half-.37f,.302f);
        w.box(p,u,.597f,.075f,y+.94f,2.45f,plum);
        w.box(p+v*.043f,u,.511f,.018f,y+1.175f,1.64f,ivory);
        parking_sign::Letter{w,p+v*.055f,u,y+3.316f,.414f,ivory}.glyph(L'P');
        int i=0;
        for(wchar_t c:std::wstring_view(L"천년프라자"))
            parking_sign::Letter{w,p+v*.068f,u,y+2.734f-.299f*i++,.26f,plum}.glyph(c);
        for(float x:{-2.33f,-1.17f}){
            V p=d.at(x,1.31f);
            w.pole({p,w.ground(p)+.028f},{p,w.ground(p)+.051f},.216f,{0x493f39,Cover},16);
        }
    }else if(!sky&&!geo){
        V q=at(0,-1.98f);
        w.box(q,u,2.39f,.086f,y+2.134f,.552f,slate);
        int i=0;
        for(wchar_t c:std::wstring_view(L"지하주차장"))
            parking_sign::Letter{w,q+u*((i++-2)*.423f)+v*.053f,u,y+2.569f,.341f,ivory}.glyph(c);
    }else if(geo){
        V q=at(0,.286f);
        w.box(q,u,1.92f,.095f,y+roof,.56f,{0x232f61,Metal});
        parking_sign::Letter{w,q+v*.065f,u,y+roof+.484f,.414f,ivory}.glyph(L'P');
    }else{
        // Narrow orange return beside the recessed metal shutter.
        V q=at(d.half+1.649f,.262f);
        w.box(q,u,2.973f,.078f,y,2.39f,{0x999ca2,Panels});
        for(int i=0;i<12;++i)w.box(q+v*.05f,u,2.96f,.02f,y+.181f+i*.191f,.015f,{0x737983});
        w.box(q+v*.419f,u,3.18f,.986f,y+2.44f,.112f,{0xa64c2e,Cloth});
        w.box(q+v*.901f,u,3.18f,.07f,y+2.286f,.198f,{0x994422,Cloth});
    }
}

void corner(World& w,const Drive& d){
    // Keep the tangent clear all the way round the west corner.
    // The last grille is next to a short black line of bollards.
    const auto& f=w.find(d.id).pts;
    V a=f[2],b=f[3],u=(b-a).unit(),v=-u.left();
    auto at=[&](float x,float t){return a+u*x+v*t;};
    for(int j=0;j<19;++j){
        float x=j*.435f;
        auto point=[&](float x,float y){
            V p=at(x,y);return P{p,w.ground(p)+.025f};
        };
        w.select(at(x,2),1);
        for(float y=.36f;y<3.24f;y+=.52f)
            w.quad(point(x,y),point(x+.435f,y),point(x+.435f,y+.52f),point(x,y+.52f),
                   {0x998f88,BrickGrey},.435f,.52f,x,y);
    }
    for(float x:{.42f,2.19f,3.94f,5.7f,7.46f}){
        V p=at(x,4.68f);
        if(!w.clear(p,.48f)||!w.pixel(p).path||w.pixel(p).asphalt>127)continue;
        float y=w.ground(p);
        Paint dark(0x282a2c,Steel);
        w.select(p,1);
        w.pole({p,y},{p,y+.734f},.065f,dark,8);
        w.oval({p,y+.724f},.067f,.043f,.067f,dark,8,4);
        w.pole({p,y+.612f},{p,y+.666f},.068f,{0xefd68b,Steel},8);
        w.block(p,p,.068f);
    }
    for(int j=0;j<2;j++){
        V p=at(3.14f+j*1.18f,5.45f);
        if(!w.clear(p,.84f)||w.pixel(p).asphalt||!w.pixel(p).path)continue;
        w.select(p,1);
        float y=w.ground(p);
        w.box(p,u,1.18f,.693f,y,.113f,{0x878679,Granite});
        for(int i=0;i<5;++i){
            V q=p+u*((i-2)*.217f)+v*(i%2?.061f:-.061f);
            w.oval({q,y+.35f},.393f,.316f+.063f*(i%3),.369f,
                   {i%2?0x415732u:0x3f6229u,Leaf},7,4);
        }
        w.block(p-u*.434f,p+u*.434f,.31f);
    }
}
void marketWalk(World& w){
    // The tree row follows the adjusted public kerb, which turns
    // slightly in front of number 34. Keep the gap at Wonyoung.
    market::Lane lane(w);
    auto at=[&](float s,float t){
        return lane.center(s)-lane.base.u.left()*(market::Lane::half+t);
    };
    V face=w.find(13).pts[0];
    float begin=lane.along(face);
    for(int j=0;j<60;++j){
        float a=begin+j*.432f,b=a+.432f;
        w.select(at(a,2),1);
        auto band=[&](float l,float r,float h,Paint paint){
            auto point=[&](float s,float t){
                V p=at(s,t);return P{p,w.ground(p)+h};
            };
            w.quad(point(a,l),point(a,r),point(b,r),point(b,l),paint,r-l,b-a,l,a);
        };
        for(float y=.12f;y<4.36f;y+=.53f){
            if(y<1.69f&&(fabsf(a-69)<.838f||fabsf(a-78.2f)<.838f||fabsf(a-87.4f)<.838f))continue;
            band(y,y+.53f,.022f,{y<.4f?0x87827du:0xaea397u,BrickGrey});
        }
        band(2.267f,2.567f,.036f,{0xe4b748,Guide});
    }
    for(float s:{67.36f,76.22f,85.48f}){
        V p=at(s,.68f);
        parkingMeter(w,p,-lane.at(s).u,lane.at(s).u.left());
    }
}
}
void boulevardMouth(World& w,const Drive& d){
    drop(w,d);
    terrace(w,d);
    if(d.id==26){
        corner(w,d);
        marketWalk(w);
    }
}
}
