#include "storefront.hpp"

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

void awning(World& w,V p,V u,float width,float y,bool market){
    V v=-u.left(),front=p+v*1.55f,back=p+v*.23f;
    Paint cloth(market?0x215248u:0x762c29u,Cloth),seam(market?0x2f6759u:0x923f35u,Cloth);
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
                uint32_t trim,bool poster,unsigned advert,bool canopy,bool arch){
    V v=-u.left();
    bool cafe=shop==1||shop==22||shop==42,convenience=shop==0||shop==21;
    Paint frame=cafe?Paint(0x3a3028,Steel):iron,handle=cafe?bronze:aluminium;
    Paint stripe(convenience?shop==0?0x2393a2u:0x745489u:shop==3?0xac3037u:trim,Steel);
    float span=f.right-f.left,mid=(f.left+f.right)*.5f;
    auto at=[&](float x,float out){return q+u*x+v*out;};
    auto bar=[&](float x,float out,float width,float depth,float base,float height,Paint paint){
        w.box(at(x,out),u,width,depth,floor+base,height,paint);
    };
    // The same panoramic room continues across the recessed door. Crop its UVs
    // instead of repeating the image for every pane or adding a second glass layer.
    auto glass=[&](float l,float r,float out){
        V a=at(l,out),b=at(r,out);
        w.quad({a,floor},{b,floor},{b,floor+3.14f},{a,floor+3.14f},
               {room,Shop},(r-l)/span,1,(l-f.left)/span);
    };
    w.select(q);
    if(f.width){
        glass(f.left,f.jamb(-1),.165f);
        glass(f.jamb(-1),f.jamb(1),leafOffset);
        glass(f.jamb(1),f.right,.165f);
    }else glass(f.left,f.right,.165f);
    // World::house already registered the full glass and pier collision line.
    bar(mid,.118f,span+.09f,.202f,3.04f,.09f,frame);
    bar(mid,.105f,span,.211f,f.head,.078f,frame);
    if(convenience){
        bar(mid,.112f,span,.204f,f.head+.078f,.51f,frame);
        bar(mid,.218f,span,.017f,2.72f,.186f,{shop==0?0x2394a7u:0x745489u,Illuminated});
    }
    for(float x:{f.left,f.right})bar(x,.11f,.087f,.232f,-.08f,3.2f,frame);
    w.select(q,1);
    auto window=[&](float l,float r){
        int count=max(1,int(roundf((r-l)/(cafe?1.38f:1.62f))));
        float pitch=(r-l)/count;
        bar((l+r)*.5f,.11f,r-l,.22f,-.085f,cafe?.55f:.26f,cafe?Paint(0x7a5036,Wood):frame);
        for(int i=1;i<count;i++)bar(l+pitch*i,.169f,.052f,.078f,.12f,2.97f,frame);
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
        window(f.left,f.jamb(-1));
        window(f.jamb(1),f.right);
        for(float s:{-1.f,1.f})bar(f.jamb(s),.123f,.095f,.231f,-.035f,3.13f,frame);
        bar(f.centre,.12f,f.width,.237f,f.head-.096f,.154f,frame);
        bar(f.centre,.118f,f.width,.235f,-.045f,.091f,handle);
        bar(f.centre,.057f,f.width,.058f,.044f,.079f,frame);
        bool pair=f.width>1.4f;
        if(pair)bar(f.centre,.058f,.047f,.062f,.076f,f.head-.13f,frame);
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
