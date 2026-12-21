#include "estate.hpp"
#include "platinum.hpp"
#include "../places/storefront.hpp"

namespace village {
namespace {
constexpr Paint basalt(0x575953,Granite),trim(0x363e41,Steel),limestone(0xc6c0b4,Granite),
                copper(0x947459,Steel),glazing(0x384950,Glass);
// Across the avenue only the ends and the projecting balcony strips
// are readable. Use the mapped footprints and level counts. The
// building numbers painted in Street View aren't confidently matched.
void avenueRibs(World& w,V mid,V u,float width,float base,float top,int floors,bool end){
    V v=-u.left();
    const Paint cement{0xf0f0ea,Panels},blue{0x587387,Cladding},shade{0x8c999c,Panels};
    auto band=[&](float x,float depth,float along,float thick,float y,float h,Paint material){
        w.box(mid+u*x+v*depth,u,along,thick,y,h,material);
    };
    if(end){
        // The gable has a blue recessed vertical stripe between a
        // white return and the thin column of service windows.
        float half=width*.5f;
        band(0,.137f,width-.15f,.217f,base,top-base,cement);
        band(-half+.87f,.267f,.88f,.116f,base,top-base+.21f,blue);
        for(int i=1;i<floors;++i){
            float y=base+(i-1)*2.91f;
            band(.71f,.273f,.79f,.092f,y+1.02f,.96f,glazing);
            band(.71f,.347f,.92f,.216f,y+.957f,.105f,shade);
        }
        return;
    }
    int spans=max(2,int(roundf(width/4.7f)));
    float bay=(width-.73f)/spans;
    for(int j=0;j<=spans;++j){
        float x=(j-spans*.5f)*bay;
        band(x,.209f,.39f,.489f,base,top-base+.69f,cement);
        band(x+.168f,.458f,.065f,.043f,base,top-base+.29f,shade);
        if(j==spans)continue;
        if(!(j%2))band(x+.44f,.187f,.432f,.316f,base,top-base,blue);
        for(int i=1;i<=floors;++i){
            float y=base+(i-1)*2.91f;
            band(x+bay*.5f,.248f,bay-.39f,.632f,y-.107f,.183f,cement);
        }
    }
}
// Four tall residential towers above the west shopping district. The
// rectangular roof is suspended inside an open, pointed steel frame.
void roofFrame(World& w,V p,float top){
    constexpr Paint white{0xe3e9ec,Plain},silver{0xb1bcc4,Steel},under{0x657788,Steel};
    V u=V{.955f,.297f}.unit(),v=u.left();
    w.box(p,u,15.2f,14.1f,top,6.95f,{0x8da0a8,Cladding});
    for(float s:{-1.f,1.f}){
        w.box(p+v*(s*7.f),u,15.5f,.37f,top+1,4.82f,under);
        for(int i=-4;i<=4;i++)
            w.box(p+v*(s*7.2f)+u*(i*1.72f),u,.34f,.48f,top+.92f,5.02f,silver);
    }
    w.box(p,u,22.6f,22.6f,top+6.9f,.96f,under);
    w.box(p,u,23.15f,23.15f,top+7.82f,.31f,white);
    w.box(p,u,22.5f,22.5f,top+8.13f,.12f,{0x929e9d,Plain});
    for(float s:{-1.f,1.f}){
        w.box(p+u*(1.43f*s),v,5.45f,.74f,top+8.25f,.039f,white);
        w.box(p+v*(s*11.43f),u,22.96f,.31f,top+8.11f,.32f,silver);
        w.box(p+u*(s*11.43f),v,22.96f,.31f,top+8.11f,.32f,silver);
    }
    w.box(p,u,2.96f,.74f,top+8.25f,.039f,white);
    for(int i=0;i<32;i++)
        w.pole({p+dir(i*pi/16)*6.11f,top+8.27f},{p+dir((i+1)*pi/16)*6.11f,top+8.27f},.184f,white,5);
    for(int k=0;k<4;k++){
        V a=u,b=v;
        auto arch=[&](float t,float h){
            return P{p+a*(t*16.4f)+b*(13.9f+2.5f*t*t),top+5+h-6.9f*t*t};
        };
        for(int i=-8;i<8;i++){
            float t=i*.125f,j=t+.125f;
            w.pole(arch(t,11.2f),arch(j,11.2f),.57f,white,7);
            w.pole(arch(t,9.17f),arch(j,9.17f),.33f,silver,6);
            w.pole(arch(t,i%2?9.17f:11.2f),arch(j,i%2?11.2f:9.17f),.179f,white,5);
            if(i%4==0)w.pole(arch(t,9.17f),{p+a*t*10.4f+b*10.46f,top+.1f},.58f,silver,6);
        }
        u=b;v=-a;
    }
}
uint32_t accent(int id){
    constexpr uint32_t blends[]={0x657578,0x757269,0x866958,0x506974};
    return blends[(id/4)%4];
}
// Wayfinding numbers for the simulated estate, not surveyed addresses.
void address(World& w,V p,V u,float y,float size,int id){
    constexpr unsigned segments[]={63,6,91,79,102,109,125,7,127,111};
    int value=100+id%900;
    for(int k=1;k>=-1;k--,value/=10){
        auto stroke=[&](int bit,float x,float h,float width,float height){
            if(segments[value%10]&(1<<bit))
                w.face(p+u*((.76f*k+x)*size),u,width*size,y+h*size,height*size,{0xf3ebd9,CarPaint});
        };
        stroke(0,0,.908f,.47f,.092f);
        stroke(1,.235f,.516f,.092f,.438f);stroke(2,.235f,.047f,.092f,.431f);
        stroke(3,0,0,.47f,.092f);
        stroke(4,-.235f,.047f,.092f,.431f);stroke(5,-.235f,.516f,.092f,.438f);
        stroke(6,0,.453f,.47f,.092f);
    }
}
void lobby(World& w,V p,V u,int id){
    V v=-u.left();
    float y=w.ground(p);
    auto at=[&](float x,float d){return p+u*x+v*d;};
    w.select(p,1);
    // Deep reveals and a sheltered side light either side of the sliding pair.
    w.box(at(0,.1f),u,5.95f,.32f,y-.28f,3.83f,basalt);
    w.box(at(0,.312f),u,4.38f,.11f,y+.048f,2.72f,glazing);
    for(float s:{-1.f,1.f}){
        V q=at(2.62f*s,.432f);
        w.box(q,u,.82f,1.016f,y-.22f,3.55f,limestone);
        w.solid(q,u,.82f,1.016f);
        w.box(at(2.62f*s,.94f),u,.85f,.06f,y+.19f,2.92f,basalt);
        w.box(at(2.62f*s,.984f),u,.073f,.027f,y+.61f,2.1f,{0xffdda7,Illuminated});
        for(float x:{.028f,1.146f,2.126f})w.box(at(x*s,.4f),u,.055f,.091f,y+.04f,2.75f,trim);
        w.box(at(1.62f*s,.443f),u,.92f,.023f,y+.946f,.086f,{0xb9c4bf,Steel});
        w.box(at(.136f*s,.47f),u,.032f,.055f,y+.83f,.62f,copper);
        w.box(at(1.26f*s,.951f),u,1.37f,.06f,y+2.984f,.039f,{0xffedce,Illuminated});
    }
    for(float h:{.043f,2.28f,2.714f})w.box(at(0,.419f),u,4.316f,.11f,y+h,.073f,trim);
    w.box(at(0,1.28f),u,6.44f,2.76f,y+3.026f,.278f,{accent(id),Panels});
    w.box(at(0,1.28f),u,6.54f,2.82f,y+3.276f,.079f,copper);
    w.box(at(0,2.663f),u,5.31f,.037f,y+3.08f,.041f,{0xfce9c4,Illuminated});
    w.box(at(0,.411f),u,4.36f,.036f,y+.005f,.039f,limestone);
    w.block(at(-2.2f,.417f),at(2.2f,.417f),.055f);
    w.roadMask(p,at(0,3),2.39f,3,.21f);
    w.roadMask(p,at(0,1),1.57f,2,2.28f);
    w.box(at(0,2.707f),u,1.476f,.085f,y+2.906f,.538f,trim);
    address(w,at(0,2.755f),u,y+2.982f,.38f,id);
    w.light({at(0,1.98f),y+2.91f},6,4.6f,{1,.82f,.63f});
    w.select(p,2);
    w.box(at(1.824f,.504f),u,.264f,.13f,y+1.17f,.464f,trim);
    w.box(at(1.824f,.576f),u,.189f,.019f,y+1.42f,.131f,{0x648ba5,Illuminated});
    for(int i=0;i<3;i++)for(int j=0;j<4;j++)
        w.box(at(1.824f+(i-1)*.053f,.58f),u,.032f,.014f,y+1.22f+j*.042f,.025f,limestone);
    for(int i=0;i<10;i++)w.box(at(0,.56f+i*.074f),u,2.2f,.059f,y+.01f,.008f,trim);
}
void spine(World& w,V p,V u,float y,float top,int floors,int id){
    V v=-u.left();
    float h=top-y;
    Paint wall(accent(id),Panels);
    w.select(p);
    w.box(p+v*.392f,u,5.98f,.86f,y,h+.81f,wall);
    w.box(p+v*.866f,u,2.47f,.14f,y+.18f,h-.27f,{0x434c50,Cladding});
    for(float s:{1.f,-1.f}){
        w.box(p+v*.902f+u*(2.77f*s),u,.36f,.36f,y,h+1.2f,limestone);
        w.box(p+v*.974f+u*(1.02f*s),u,.118f,.263f,y,h+.22f,copper);
    }
    w.box(p+v*.529f,u,6.53f,1.32f,top+.72f,.246f,limestone);
    if(floors>=9){
        w.box(p+v*1.074f,u,3.16f,.14f,top-2.53f,2.36f,trim);
        address(w,p+v*1.158f,u,top-2.f,1.29f,id);
    }
    w.select(p,1);
    for(int i=1;i<floors;i++){
        float floor=y+(i-1)*h/(floors-1);
        if(floors>=9&&floor+2.25f>top-2.53f)continue;
        w.box(p+v*.976f,u,1.74f,.087f,floor+.29f,1.91f,glazing);
        w.box(p+v*1.02f,u,.054f,.077f,floor+.28f,1.921f,trim);
        w.box(p+v*1.05f,u,1.88f,.159f,floor+.239f,.081f,limestone);
        if(i%5==0)w.box(p+v*.855f,u,5.36f,.23f,floor+2.23f,.198f,limestone);
    }
}
}
namespace mobility {
// Pick a street-facing edge. Reject narrow sawtooth corners and paths that
// immediately run into another wing of the same block.
Lobby lobbySite(const World& w,const Feature& f){
    Lobby best{};
    float score=-1e6f;
    if(f.levels<5)return best;
    for(size_t k=0;k<f.pts.size();k++){
        V a=f.pts[k],b=f.pts[(k+1)%f.pts.size()];
        float length=(b-a).len();
        if(length<9.64f)continue;
        V u=(b-a).unit(),v=-u.left();
        for(float ratio:{.5f,.291f,.709f}){
            if(min(ratio,1-ratio)*length<3.9f)continue;
            V p=a+(b-a)*ratio;
            if(p.len()>486)continue;
            float distance=42;
            for(float d=1;d<=42;d+=1)if(w.pixel(p+v*d).asphalt>150){distance=d;break;}
            if(distance<=4)continue;
            float rank=min(46.f,length)-distance*.61f-(ratio==.5f?0.f:6.f);
            if(rank<=score)continue;
            float reach=min(distance-1,29.f);
            bool ok=true;
            for(float d=2;d<=reach&&ok;d+=1.5f)
                for(float x:{0.f,-1.15f,1.15f})
                    if(!w.validSpawn(p+v*d+u*x)){if(d<6)ok=false;reach=d-1.5f;break;}
            if(ok){score=rank;best={p,u,reach,int(k)};}
        }
    }
    return best;
}
}

void World::apartment(const Feature& f){
    int id=f.id;
    auto& pts=f.pts; V c={}; float bottom=1e5f,y=0;
    for(auto p:pts){c=c+p;float t=ground(p);y+=t;bottom=min(bottom,t);}
    c=c*(1.f/pts.size());y/=pts.size();
    const bool meta=id==90||id==100||id==122||id==159;
    const bool platinum=localBuildings&&id==70&&pts.size()==4;
    const auto entry=platinum?mobility::Lobby{}:mobility::lobbySite(*this,f);
    const int floors=max(1,f.levels);
    const float first=3.65f,top=y+first+(floors-1)*2.91f;
    uint32_t color=choose({0xe5e1d8,0xf5f3ef,0xd2d4cd,0xdee0db});
    if(meta)color=0xc6d0d3;
    if(platinum)mobility::platinum::build(*this,f,y,bottom-1.3f);
    for(size_t k=0;k<pts.size();k++){
        V a=pts[k],b=pts[(k+1)%pts.size()],u=(b-a).unit(),p=(a+b)*.5f,v=-u.left();
        float w=(a-b).len();if(w<.02f)continue;
        select(p);block(a,b,.065f);roadMask(a,b,.25f,2,1.62f);
        float base=bottom-1.3f;
        if(!platinum)face(p,u,w,base,y+first-base,{color,Panels});
        tri({a,top},{b,top},{c,top},{0x888a86,Granite});
        int podium=platinum?4:1;
        float start=y+first+(podium-1)*2.91f;
        if(floors>podium)wallSkin(id,p,u,w,top-start,start,floors-podium,Tower,color);
        if(localBuildings&&pts.size()==16&&floors>15&&
           ((id==228&&(k==9||k==10))||(id==272&&(k==0||k==15))))
            avenueRibs(*this,p,u,w,start,top,floors,(id==228?k==10:k==15));
        if(w>3){
            box(p,u,w,.31f,top-.28f,.66f,{0x9c9f9c,Steel});
            if(meta){
                for(int j=0;j<3;j++)box(p,u,w,1.5f,top-8-j*2.91f,.5f,{0xeaf0ef,Plain});
                if(w>7.f){
                    for(float sign:{-1.f,1.f}){
                        V rib=p+u*(sign*(w*.5f-1.1f))+v*.43f;
                        box(rib,u,.96f,1.02f,y+first,top-y-first,{0xe6edee,Plain});
                    }
                }
            }
            if(floors>12){
                float rib=platinum?start:y;
                box(a,u,.47f,.57f,rib,top-rib+.58f,{0xc8cbcd,Panels});
            }
        }
        if(id==45&&w>7&&(v.x>.4f||v.z>.4f))wallPanel(p,u,5.5f,max(y+.24f,top-12),3,26);
        if(platinum)continue;
        if(entry.edge==int(k)){
            for(float s:{-1.f,1.f}){
                float run=(entry.p-(s<0?a:b)).len()-3.13f;
                if(run>1.6f)wallSkin(id,entry.p+u*(s*(3.13f+run*.5f))+v*.02f,u,run-.22f,2.7f,y+.54f,1,Tower,0xadb0b2);
            }
            roadMask(entry.p,entry.p+v*entry.reach,1.31f,3,.36f);
            lobby(*this,entry.p,u,id);
            if(!meta)spine(*this,entry.p,u,y+first,top,floors,id);
        }else if(w>5)wallSkin(id,p+v*.02f,u,w-.42f,2.7f,y+.54f,1,Tower,0xadb0b2);
    }
    select(c);
    if(!meta)places::roofPlant(*this,f,c,top);
    else roofFrame(*this,c,top);
}

void World::apartmentTowers(const Feature& f,const buildings::Podium& podium){
    for(auto pad:mobility::towerPads(f)){
        int levels=pad.levels;
        if(levels<=podium.floors)continue;
        select(pad.p);
        box(pad.p,pad.u,pad.width+.83f,pad.depth+.83f,podium.top-.12f,.34f,basalt);
        tower(f.id,podium,pad.p,pad.u,pad.width,pad.depth,levels,Tower);
        float h=(levels-podium.floors)*2.99f,base=podium.top+.06f;
        V v=pad.u.left();
        for(float side:{-1.f,1.f}){
            V end=pad.p+pad.u*(side*pad.width*.5f);
            if(pad.depth>8)spine(*this,end,v*side,base,base+h,levels-podium.floors+1,f.id);
        }
    }
}
}
