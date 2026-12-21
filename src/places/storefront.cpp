#include "storefront.hpp"
#if __has_include("../shop_light.hpp")
#include "../shop_light.hpp"
#endif
#include "trim.hpp"

namespace village::places {
namespace {
constexpr Paint iron(0x292f31,Steel),aluminium(0xadb1ad,Steel),bronze(0xbc9462,Steel);

// A shallow brass cup emblem fills the return of the cafe fascia without
// repeating a stretched wordmark or reserving a new atlas entry.
void cupEmblem(World& w,V p,V u,float y){
    constexpr Paint brass(0xd5b47e,Steel);
    auto point=[&](float x,float h){return P(p+u*x,y+h);};
    for(int i=0;i<24;i++){
        auto circle=[&](int k){return point(.425f*cosf(k*pi/12),.425f*sinf(k*pi/12));};
        w.pole(circle(i),circle(i+1),.018f,brass,5);
    }
    w.quad(point(-.146f,-.17f),point(.106f,-.17f),point(.152f,.04f),point(-.19f,.04f),brass);
    w.pole(point(-.216f,-.208f),point(.206f,-.208f),.017f,brass,5);
    for(int i=0;i<8;i++){
        auto handle=[&](int k){return point(.13f+.105f*sinf(k*pi/8),-.05f+.077f*cosf(k*pi/8));};
        w.pole(handle(i),handle(i+1),.017f,brass,5);
    }
    for(float x:{-.092f,.043f}){
        w.pole(point(x,.102f),point(x+.044f,.172f),.015f,brass,5);
        w.pole(point(x+.044f,.172f),point(x,.259f),.015f,brass,5);
    }
}

void awning(World& w,V p,V u,float width,float y,bool market,bool teal=false){
    V v=-u.left(),front=p+v*1.55f,back=p+v*.23f;
    Paint cloth(teal?0x216661u:market?0x215248u:0x762c29u,Cloth);
    Paint seam(teal?0x267772u:market?0x2f6759u:0x923f35u,Cloth);
    int panels=max(3,int(width/.68f));
    for(int i=0;i<panels;i++){
        V a=u*(width*(float(i)/panels-.5f)),b=a+u*(width/panels);
        Paint fabric=i%2?seam:cloth;
        w.quad({front+a,y+2.66f},{front+b,y+2.66f},{back+b,y+3.1f},{back+a,y+3.1f},fabric);
        w.quad({front+a,y+2.43f},{front+b,y+2.43f},{front+b,y+2.66f},{front+a,y+2.66f},fabric);
    }
    w.box(front-v*.02f,u,width,.043f,y+2.45f,.024f,{0xe7dfc4,Cloth});
    w.box(back,u,width,.16f,y+3.02f,.091f,iron);
    for(float s:{-1.f,1.f}){
        V edge=u*(s*width*.5f);
        w.tri({back+edge,y+3.1f},{back+edge,y+2.66f},{front+edge,y+2.66f},cloth);
        w.pole({back+edge,y+2.39f},{front+edge,y+2.66f},.026f,iron,6);
        w.pole({back+edge,y+3.1f},{front+edge,y+2.66f},.022f,aluminium,6);
    }
}
}

// Street-level detailing for the two surveyed blocks. The stone, awning and
// timber treatments on anonymous windows do not encode unit numbers.
void arcade(World& w,const Front& f,V q,V u,float floor,int art,unsigned variant,bool stone){
    const V v=-u.left();
    const float span=f.right-f.left,mid=(f.left+f.right)*.5f;
    const bool cafe=art==1,market=art==0;
    const Paint metal=cafe?bronze:market?aluminium:iron;
    const Paint glow(market?0xc9fafau:0xffd698u,Illuminated);
    const Paint timber(0x94623f,Wood);
    auto at=[&](float x,float out){return q+u*x+v*out;};
    auto bar=[&](float x,float out,float width,float depth,float y,float height,Paint m){
        w.box(at(x,out),u,width,depth,floor+y,height,m);
    };
    w.select(q,1);
    // Thin granite courses stay flush with the pier. Its sconce and the
    // overhead rain cover leave the footway unobstructed.
    float pier=f.left-.16f;
    bar(pier,.207f,.302f,.155f,-.11f,3.23f,{stone?0xb07960u:0xbab5aau,Granite});
    bar(pier,.23f,.31f,.124f,-.07f,.34f,iron);
    bar(pier,.283f,.124f,.073f,2.03f,.42f,metal);
    bar(pier,.323f,.092f,.019f,2.09f,.30f,glow);
    for(int i=1;i<5;++i)
        bar(pier,.286f,.30f,.009f,.62f*i,.012f,{0x635d58,Stone});

    if(art<0&&span>3.6f){
        // Translucent roller shade, divided timber transom or louvred vent.
        if(variant%3==0){
            bar(mid,.239f,span-.11f,.061f,2.72f,.302f,{0xb4a891,Cloth});
            bar(mid,.247f,span-.10f,.07f,2.70f,.028f,aluminium);
        }else if(variant%3==1){
            float width=span*.64f;
            bar(mid,.306f,width,.077f,3.54f,.47f,{0x232b30,Grate});
            for(int j=0;j<4;++j)bar(mid,.373f,width,.089f,3.55f+j*.128f,.028f,aluminium);
        }else{
            int n=int(span/.38f);
            for(int j=1;j<n;++j)bar(f.left+span*j/n,.244f,.043f,.081f,2.66f,.38f,timber);
            bar(mid,.251f,span,.078f,2.64f,.06f,timber);
        }
        bar(mid,.304f,span,.065f,4.38f,.054f,metal);
    }

    if(art<0&&span>4.1f&&variant%3==2){
        awning(w,at(mid,0),u,span-.12f,floor,false,!stone);
    }else if(span>2.5f){
        float depth=cafe?.51f:market?.46f:variant%3?.81f:1.26f;
        float reach=.23f+depth;
        bar(mid,.23f+depth*.5f,span-.07f,depth,2.982f,.129f,iron);
        bar(mid,reach,span-.045f,.045f,2.99f,.102f,metal);
        bar(mid,reach-.027f,span-.04f,.10f,3.093f,.037f,iron);
        if(art<0)for(float side:{-1.f,1.f}){
            float x=mid+side*(span*.5f-.27f);
            w.pole({at(x,.31f),floor+4.16f},{at(x,reach-.09f),floor+3.10f},.015f,aluminium,5);
            bar(x,.297f,.09f,.078f,4.08f,.14f,metal);
        }
        w.select(q,2);
        if(cafe||(!market&&stone)){
            for(int i=0;i<5;++i)
                bar(mid,.28f+depth*(i+.5f)/6,span-.12f,depth*.124f,2.956f,.028f,timber);
        }
        int lamps=max(2,int(roundf(span/1.35f)));
        for(int i=0;i<lamps;++i){
            float x=f.left+span*(i+.5f)/lamps;
            bar(x,reach-.154f,.165f,.155f,2.94f,.044f,iron);
            bar(x,reach-.154f,.124f,.108f,2.933f,.009f,glow);
        }
    }
    if(!f.width)return;
    w.select(q,2);
    for(float side:{-1.f,1.f}){
        float x=f.jamb(side);
        bar(x,.244f,.032f,.018f,.014f,f.head-.11f,metal);
        // Bright edge to the reveal and a gasket on the inner door jamb.
        bar(x-side*.054f,.073f,.021f,.074f,.095f,f.head-.193f,iron);
        bar(x,.247f,.083f,.028f,.008f,.21f,metal);
    }
    // Flush drain in the mat and a metal nosing immediately outside the leaf.
    bar(f.centre,.885f,f.width+.108f,.054f,.004f,.008f,metal);
    bar(f.centre,.187f,f.width-.03f,.057f,.045f,.006f,metal);
    if(art<0)return;
    // Frosted sightline marks on fixed panes, clear of the sliding leaves.
    auto marks=[&](float left,float right){
        int n=int((right-left)/.175f);
        for(int i=1;i<n;++i)
            w.face(at(left+(right-left)*i/n,.175f),u,.074f,floor+1.13f,.041f,
                   {market?0xb5e3e4u:0xcbb890u,Plain});
    };
    marks(f.left,f.jamb(-1));
    marks(f.jamb(1),f.right);
}

void hangingSign(World& w,V anchor,V u,float y,unsigned sign,bool tall){
    V v=-u.left();
    float width=tall?1.51f:1.07f,height=tall?.74f:.56f;
    V body=anchor+v*(.49f+width*.5f);
    w.box(body,v,width,.168f,y,height,iron);
    for(float s:{-1.f,1.f})
        w.face(body+u*(s*.088f),-v*s,width-.055f,y+.03f,height-.06f,{sign,Sign});
    for(float h:{y+.086f,y+height-.12f}){
        w.box(anchor+v*.27f,v,.59f,.061f,h,.057f,iron);
        w.box(anchor+v*.18f,v,.11f,.153f,h-.061f,.18f,aluminium);
    }
    if(!tall)w.pole({anchor+v*.3f,y+height+.21f},{body,y+height},.019f,iron,5);
}

void storefront(World& w,const Front& f,V q,V u,float floor,int shop,unsigned room,
                uint32_t trim,bool poster,unsigned advert,bool canopy,bool arch,DisplayCase display,Sides sides){
    V v=-u.left();
    bool cafe=shop==1||shop==22||shop==42,convenience=shop==0||shop==21;
    Paint frame=cafe?Paint(0x3a3028,Steel):iron,handle=cafe?bronze:aluminium;
    Paint stripe(convenience?shop==0?0x2393a2u:0x745489u:shop==3?0xac3037u:trim,Steel);
    float span=f.right-f.left,mid=(f.left+f.right)*.5f;
    auto at=[&](float x,float out){return q+u*x+v*out;};
    auto bar=[&](float x,float out,float width,float depth,float base,float height,Paint paint){
        w.box(at(x,out),u,width,depth,floor+base,height,paint);
    };
    auto inset=[&](float x,float out,float width,float depth,float base,float height,Paint paint,
                   Fit fit=Fit::Backed){
        mounted(w,at(x,out),u,width,depth,floor+base,height,paint,fit);
    };
    // The same panoramic room continues across the recessed door. Crop its UVs
    // instead of repeating the image for every pane or adding a second glass layer.
    unsigned leftRoom=room;
    if(sides==Sides::ShadeLeft){
#if __has_include("../shop_light.hpp")
        leftRoom|=shopDaylightShade;
#endif
        sides=Sides::Room;
    }
    auto glass=[&](float l,float r,float out){
        V a=at(l,out),b=at(r,out);
        w.quad({a,floor},{b,floor},{b,floor+3.14f},{a,floor+3.14f},
               {l==f.left?leftRoom:room,Shop},(r-l)/span,1,(l-f.left)/span);
    };
    w.select(q);
    if(f.width){
        if(sides==Sides::Room)glass(f.left,f.jamb(-1),.165f);
        glass(f.jamb(-1),f.jamb(1),leafOffset);
        if(sides==Sides::Room)glass(f.jamb(1),f.right,.165f);
    }else glass(f.left,f.right,.165f);
    // World::house already registered the full glass and pier collision line.
    bar(mid,.118f,span+.09f,.202f,3.04f,.09f,frame);
    if(sides==Sides::Room)inset(mid,.105f,span,.211f,f.head,.078f,frame,Fit::BetweenPosts);
    if(convenience){
        inset(mid,.112f,span,.204f,f.head+.078f,.51f,frame,Fit::BetweenPosts);
        bar(mid,.218f,span,.017f,2.72f,.186f,{shop==0?0x2394a7u:0x745489u,Illuminated});
    }
    for(float x:{f.left,f.right})inset(x,.11f,.087f,.232f,-.08f,3.2f,frame);
    // The display rests on the plinth, so keep the two at the same distance.
    w.select(q,display.width?0:1);
    auto window=[&](float l,float r){
        int count=max(1,int(roundf((r-l)/(cafe?1.38f:1.62f))));
        float pitch=(r-l)/count;
        bar((l+r)*.5f,display.width?.109f:.11f,r-l,.22f,-.085f,cafe?.55f:.26f,cafe?Paint(0x7a5036,Wood):frame);
        if(display.width)w.select(q,1);
        for(int i=1;i<count;i++){
            const float x=l+pitch*i;
            const bool onCase=display.width>0&&fabsf(x-mid)+.026f<=display.width*.5f;
            const float bottom=onCase?display.top:.12f;
            inset(x,.169f,.052f,.078f,bottom,onCase?3.09f-bottom:2.97f,frame,Fit::BetweenRails);
        }
        w.select(q,2);
        if(cafe)bar((l+r)*.5f,.201f,r-l,.07f,.445f,.036f,bronze);
        if(convenience||shop==3){
            bar((l+r)*.5f,.181f,r-l,.014f,.82f,.062f,stripe);
            bar((l+r)*.5f,.181f,r-l,.014f,.907f,.016f,aluminium);
        }
        if(cafe&&r-l>1.25f){
            // Small pendant fixtures sit in the reveal below the transom.
            for(int i=0;i<count;i++){
                V c=at(l+pitch*(i+.5f),.236f);
                w.pole({c,floor+2.51f},{c,floor+2.21f},.009f,iron,4);
                w.pole({c,floor+2.24f},{c,floor+2.095f},.046f,bronze,8,2.75f);
                w.oval({c,floor+2.092f},.082f,.047f,.082f,{0xcf9c60,Illuminated},7,3);
            }
        }
        if(pitch>.86f&&poster){
            float x=l+pitch*.5f;
            bar(x,.192f,.676f,.052f,.55f,1.29f,frame);
            w.face(at(x,.224f),u,.616f,floor+.585f,1.22f,{advert,Poster});
            poster=false;
        }
        if(shop==2&&pitch>1.19f){
            float x=r-pitch*.5f;
            bar(x,.193f,1.12f,.114f,.69f,.15f,{0xdbd7cf,Panels});
            for(int i=-2;i<=2;i++){
                float pos=x+.201f*i;
                bar(pos,.205f,.101f,.039f,.84f,.18f,frame);
                bar(pos,.226f,.087f,.012f,.852f,.15f,{i%2?0x4489a6u:0xa66f54u,Illuminated});
            }
        }
        w.select(q,1);
    };
    if(f.width){
        if(sides==Sides::Room){
            window(f.left,f.jamb(-1));
            window(f.jamb(1),f.right);
        }
        for(float s:{-1.f,1.f})inset(f.jamb(s),.123f,.095f,.231f,-.035f,3.13f,frame);
        inset(f.centre,.12f,f.width,.237f,f.head-.096f,.154f,frame);
        bar(f.centre,.118f,f.width,.235f,-.045f,.091f,handle);
        inset(f.centre,.057f,f.width,.058f,.044f,.079f,frame,Fit::BetweenPosts);
        bool pair=f.width>1.4f;
        if(pair)inset(f.centre,.058f,.047f,.062f,.076f,f.head-.13f,frame,Fit::BetweenRails);
        if(!arch)bar(f.centre,.52f,f.width+.13f,.79f,-.022f,.027f,{cafe?0x393432u:0x45484au,Grate});
        w.select(q,2);
        bar(f.centre,.044f,f.width-.11f,.009f,1.12f,.060f,f.automatic?Paint(0xd2dbcd,Plain):stripe);
        bar(f.centre,.045f,f.width-.11f,.009f,1.205f,.023f,aluminium);
        if(f.automatic){
            bar(f.centre,.225f,.276f,.11f,f.head-.066f,.092f,iron);
            bar(f.centre,.284f,.112f,.011f,f.head-.043f,.023f,{0x72ae96,Illuminated});
            for(float s:{-1.f,1.f}){
                V tip=at(f.centre+s*f.width*.295f,.061f);
                V tail=tip-u*(s*.065f);
                bar(f.centre+s*f.width*.236f,.053f,.215f,.011f,1.045f,.21f,stripe);
                w.tri({tail,floor+1.08f},{tail,floor+1.197f},{tip,floor+1.14f},{0xe4e7dc,Plain});
            }
        }else{
            for(float s:{-1.f,1.f}){
                if(!pair&&s<0)continue;
                float x=f.centre+(pair?s*.103f:.39f);
                for(float h:{.85f,1.394f})bar(x,.106f,.041f,.132f,h,.032f,handle);
                w.pole({at(x,.171f),floor+.77f},{at(x,.171f),floor+1.51f},.023f,handle,7);
                bar(f.centre+(pair?s*.63f:-.28f),.081f,.27f,.077f,f.head-.173f,.074f,handle);
            }
        }
    }else{
        window(f.left,f.right);
        if(shop==1&&span<4){
            w.select(q,2);
            cupEmblem(w,at(mid,.423f),u,floor+3.79f);
        }
    }
    w.select(q,1);
    if(canopy)awning(w,at(mid,0),u,span,floor,shop==3);
}
}
