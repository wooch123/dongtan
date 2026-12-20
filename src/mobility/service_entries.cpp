#include "frontage.hpp"
#include "parking_sign.hpp"

namespace village::mobility::frontage {
namespace {
struct Apron {
    World& w;
    const Drive& d;
    float y;
    V at(float x,float z)const{return d.door+d.u*x+d.out*z;}
    void plate(float x,float z,float width,float depth,float h,float height,Paint paint)const{
        V p=at(x,z);
        w.select(p,1);
        w.box(p,d.u,width,depth,y+h,height,paint);
    }
    void disk(float x,float z,float r,float h,Paint paint,int faces=24)const{
        V p=at(x,z);
        w.select(p,1);
        w.pole({p,y+h-.016f},{p,y+h},r,paint,faces);
        // World::pole supplies only the rim. Cap the top explicitly.
        V last=p+V{r,0};
        for(int j=1;j<=faces;++j){
            V next=p+dir(-2*pi*j/faces)*r;
            w.tri({p,y+h},{last,y+h},{next,y+h},paint);
            last=next;
        }
    }
    void title(float x,float z,float h,const wchar_t* word,float size,Paint ink,bool vertical=false)const{
        int n=int(wcslen(word));
        for(int i=0;i<n;++i){
            float off=size*1.18f*(i-(n-1)*.5f);
            V p=at(x+(vertical?0:off),z);
            w.select(p,1);
            parking_sign::Letter{w,p,d.u,y+h-(vertical?off:0),size,ink}.glyph(word[i]);
        }
    }
    void pave()const{
        // Retain the fitted eastern curb and its four separate low points.
        // Connect each wall jamb to that polyline, including the narrow
        // crossing where the turntable projects toward the public street.
        Paint finish(d.id==88?0x926a59u:d.id==132?0x778775u:d.id==99?0xb9b5afu:0xa8a49eu,
                     d.id==88||d.id==132?BrickGrey:Granite);
        int strips=int(d.depth/.32f)+1;
        for(int i=0;i<strips;i++)for(int j=-4;j<4;j++){
            auto sample=[&](int a,int b){
                float t=b/float(strips);
                float x=(d.half+.24f*t*t)*a*.25f;
                V p=at(x,.018f+(d.distance(x)-.132f)*t);
                return P{p,w.ground(p)+.034f};
            };
            float dx=d.half*.25f,dz=d.depth/strips;
            w.select(at(j*dx,i*dz),1);
            w.quad(sample(j,i),sample(j+1,i),sample(j+1,i+1),sample(j,i+1),
                   finish,dx,dz,j*dx,i*dz);
        }
    }
    void lip()const{
        // Nothing inside the recess is a second physical portal. The
        // player still stops at the mapped wall.
        for(float s:{-1.f,1.f})for(int j=0;j<10;++j){
            plate(s*(d.half-.151f),.054f-.353f*j,.21f,.352f,-.069f,.238f,
                  {j%2?0x2c2926u:0xe0b442u,Steel});
        }
        for(int i=0;i<12;++i){
            float dx=(2*d.half-.51f)/12;
            plate(dx*(i-5.5f),.317f,dx-.006f,.135f,.026f,.019f,{0x423f40,Grate});
        }
    }
};
void turntable(Apron a){
    // Seat the plate and the adjacent bay on one slab. Its top clears
    // the tessellated terrain even on the high side of the reveal.
    for(float x:{-3.8f,-2.f,0.f,2.f,3.8f})
        for(float z:{-3.27f,-1.6f,0.f})
            a.y=max(a.y,a.w.ground(a.at(x,z)));
    a.y+=.043f;
    // Round plate behind the grey stone pier. The blue bay next to it
    // is level. A descending ramp would cut straight through the plate.
    Paint dark(0x2b2a2e,Steel),blue(0x315976,RoadPaint),white(0xe1e0d8,RoadPaint);
    a.plate(0,-1.46f,7.86f,3.67f,-.49f,.528f,{0x8b8a87,Granite});
    // Join the level slab to the walking surface along the complete
    // edge, including the low corner next to the parking bay.
    for(int j=-8;j<8;++j){
        float x=j*.49125f,r=(j+1)*.49125f;
        auto inner=[&](float t){return P{a.at(t,.375f),a.y+.038f};};
        auto outer=[&](float t){
            V p=a.at(t,1.08f);return P{p,a.w.ground(p)+.036f};
        };
        a.w.select(a.at(x,.67f),1);
        a.w.quad(inner(x),inner(r),outer(r),outer(x),{0x8b8a87,Granite},r-x,.705f,x,.375f);
    }
    a.disk(-1.38f,-1.483f,1.842f,.051f,dark,40);
    a.disk(-1.38f,-1.483f,1.803f,.057f,{0xb66954,Metal},40);
    a.disk(-1.38f,-1.483f,1.761f,.063f,{0x54565b,Steel},40);
    for(int j=0;j<23;++j){
        float x=(j-11)*.148f;
        float span=2*sqrtf(1.75f*1.75f-x*x);
        a.plate(-1.38f+x,-1.483f,.011f,span,.061f,.006f,dark);
    }
    a.plate(.981f,-.14f,.67f,.929f,0,3.51f,{0x3b393e,Granite});
    for(int i=-2;i<=2;++i)a.plate(.981f+i*.077f,.334f,.022f,.017f,.09f,2.774f,{0x757171,Steel});
    a.plate(2.634f,-1.65f,2.54f,3.25f,.038f,.012f,blue);
    for(float x:{1.49f,3.77f})a.plate(x,-1.65f,.088f,3.261f,.05f,.004f,white);
    a.plate(2.634f,-.055f,2.36f,.085f,.05f,.004f,white);
    a.plate(2.634f,-.23f,2.3f,.053f,.511f,.052f,dark);
    for(float x:{1.52f,3.73f})a.plate(x,-.23f,.059f,.059f,.05f,.65f,{0xb6b5ad,Metal});
}
void hotels(const Apron& a){
    Paint dark(0x272828,Steel),white(0xe7e6dd,Metal),yellow(0xe7b832,Steel);
    const auto& d=a.d;
    if(d.id==99){turntable(a);return;}
    a.lip();
    if(d.id==119){
        // The single raised strip at the kerb already belongs to the
        // Hanbit public lot. The louvres are on the building, not the road.
        for(int i=0;i<9;++i)a.plate(0,.251f,6.46f,.086f,2.828f+i*.108f,.072f,dark);
        a.plate(0,.325f,3.614f,.079f,2.957f,.552f,white);
        a.title(0,.375f,3.423f,L"지하주차장",.381f,{0x9b3734,Metal});
        a.plate(-2.86f,-.26f,.46f,.51f,.03f,1.26f,{0x414c59,Metal});
        a.plate(-2.86f,-.26f,.416f,.61f,1.28f,.22f,white);
        return;
    }
    if(d.id==88){
        a.plate(d.half+.186f,.316f,.38f,.094f,1.14f,1.94f,dark);
        a.title(d.half+.186f,.373f,2.27f,L"주차장입구",.265f,white,true);
        a.disk(.841f,.726f,.246f,.049f,{0x463c38,Cover});
        a.plate(-d.half-.136f,.36f,.396f,.087f,2.095f,1.201f,dark);
        a.title(-d.half-.136f,.417f,3.11f,L"P",.321f,white);
        for(int j=0;j<5;j++)a.plate(d.half-.09f,.164f,.15f,.19f,j*.157f,.157f,j%2?yellow:dark);
    }else{
        a.plate(-d.half-.174f,.312f,.449f,.097f,.63f,2.44f,{0xc1a095,Granite});
        a.title(-d.half-.174f,.372f,2.118f,L"주차장",.36f,{0x293451,Metal},true);
        for(float side:{-1.f,1.f})
            a.plate(side*(d.half-.078f),-1.6f,.05f,3.14f,.21f,.58f,yellow);
    }
}
void northernTrim(const Apron& a){
    const Drive& d=a.d;
    bool west=d.style==Style::ParagonIn,exit=d.style==Style::ParagonOut;
    bool gold=d.style==Style::Gold,weaver=d.style==Style::WeaverFront;
    if(!west&&!exit&&!gold&&!weaver)return;
    Paint dark(0x282429,Steel),red(0xa32732,Metal),pale(0xefe9dc,Metal);
    // The building-side arcade and the footpath by the road are
    // separated by the planting strip. Only join them at the driveway.
    for(float side:{-1.f,1.f}){
        float from=d.half+.016f;
        float stop=min(side>0?d.hi:-d.lo,weaver?24.f:17.f);
        if(exit&&side<0)from=5.2f;
        int sections=int(ceilf((stop-from)/.925f));
        for(int j=0;j<sections;++j){
            float x=side*(from+(stop-from)*j/sections);
            float r=side*(from+(stop-from)*(j+1)/sections);
            auto point=[&](float along,float ratio){
                float reach=fabsf(along)-d.half<.9f?3.12f:3.02f;
                float z=ratio*min(reach,d.distance(along)-5.27f);
                V q=a.at(along,z);
                return P{q,a.w.ground(q)+.019f};
            };
            if(min(d.distance(x),d.distance(r))<6.24f)continue;
            a.w.select(a.at(x,1),1);
            for(int k=0;k<6;k++){
                float l=k/6.f,t=(k+1)/6.f;
                Paint tile(k==5?0x757474u:weaver?0xa59d93u:0xa28f81u,
                           k==5?Granite:BrickGrey);
                a.w.quad(point(x,l),point(r,l),point(r,t),point(x,t),
                         tile,fabsf(r-x),.5f,x,k*.5f);
            }
        }
    }
    if(gold){
        a.plate(0,.249f,6.77f,.055f,3.17f,.869f,{0x826557,Granite});
        a.title(0,.309f,3.803f,L"주차장입구",.423f,{0xf1d6aa,Metal});
        return;
    }
    if(weaver){
        a.plate(0,.265f,6.923f,.072f,3.372f,.42f,{0x3b3842,Metal});
        for(int i=-4;i<=4;++i)
            a.plate(i*.752f,.308f,.028f,.027f,3.405f,.366f,{0x555359,Metal});
        return;
    }
    // The arms are behind the collision plane. The two lanes on the
    // west wall have independent housings and both point into the garage.
    int lanes=west?2:1;
    float width=2*d.half/lanes;
    for(int lane=0;lane<lanes;lane++){
        float x=-d.half+width*lane;
        a.plate(x+.242f,-1.549f,.324f,.418f,0,1.14f,dark);
        a.plate(x+.242f,-1.549f,.327f,.432f,1.047f,.124f,red);
        for(int j=0;j<11;j++){
            float dx=(width-.449f)/11;
            a.plate(x+.26f+dx*(j+.5f),-1.38f,dx+.002f,.069f,.943f,.122f,j%2?red:pale);
        }
        if(west){
            a.plate(x+width*.5f,-1.381f,1.294f,.06f,.598f,.346f,pale);
            a.plate(x+width*.5f,-1.333f,1.274f,.041f,.671f,.17f,red);
        }
    }
    if(west){
        a.title(0,.289f,4.175f,L"P",.574f,pale);
        a.title(0,.288f,3.576f,L"Parking",.187f,pale);
    }else{
        a.plate(0,.26f,4.4f,.054f,3.261f,.242f,{0xb8b5ad,Metal});
        a.plate(0,.297f,1.6f,.022f,3.30f,.133f,red);
    }
}
void cultureAccess(const Apron& a){
    const Drive& d=a.d;
    Paint dark(0x2e2c2b,Steel),yellow(0xefbe33,Steel),stone(0x817d78,Granite);
    // Continue the kerb returns into a dark edging strip on both
    // sides. The public walking surface stays level at each mouth.
    for(float side:{-1.f,1.f})for(int j=0;j<14;++j){
        float t=(j+.5f)/14.f;
        float x=side*(d.half+.273f*t*t);
        float len=d.distance(x)-.19f;
        V p=a.at(x,t*len);
        a.plate(x,t*len,.119f,len/14+.012f,a.w.ground(p)-a.y+.031f,.012f,stone);
    }
    if(d.id==35){
        constexpr float letters[]={-1.063f,-.686f,-.321f,.028f,.317f,.638f,1.032f};
        for(int j=0;j<7;++j)
            parking_sign::Letter{a.w,a.at(letters[j],.255f),d.u,a.y+3.786f,.448f,
                                 {0xe4c797,Metal}}.glyph(L"Parking"[j]);
        // The segmented sill is against the wall, not out at the kerb.
        for(int i=-3;i<=3;++i){
            a.plate(i*.497f,.199f,.494f,.466f,.027f,.053f,i%2?dark:yellow);
            if(i%2)a.plate(i*.497f,.203f,.146f,.056f,.079f,.006f,{0xe5e2cb,RoadPaint});
        }
        a.disk(-1.207f,-.51f,.264f,.049f,{0x3f3833,Cover});
        for(float s:{-1.f,1.f}){
            a.plate(s*(d.half-.12f),-1.57f,.137f,3.22f,0,.14f,yellow);
            a.plate(s*(d.half-.074f),-1.71f,.041f,3.183f,.411f,.214f,{0x465a81,Metal});
        }
    }else if(d.id==42){
        a.plate(-d.half-.174f,.315f,.338f,.098f,1.063f,1.55f,{0x483444,Granite});
        a.title(-d.half-.174f,.376f,1.959f,L"주차장",.241f,{0xeee4d6,Metal},true);
        for(float s:{-1.f,1.f}){
            a.plate(s*(d.half-.206f),.025f,.151f,.152f,0,.684f,{0xc3532e,Metal});
            a.plate(s*(d.half-.206f),.025f,.162f,.166f,.461f,.106f,{0xe7ded7,Metal});
        }
    }else{
        a.plate(0,.284f,3.883f,.12f,2.804f,.572f,{0xb9937f,Granite});
        a.title(0,.356f,3.247f,L"지하주차장",.348f,{0x594739,Metal});
        a.plate(0,.269f,3.737f,.094f,3.378f,1.407f,dark);
        for(int j=0;j<14;++j)
            a.plate(0,.334f,3.617f,.111f,3.664f+j*.068f,.035f,{0x635e5b,Steel});
        for(float s:{-1.f,1.f})
            a.plate(s*(d.half-.156f),-1.534f,.21f,3.142f,0,.168f,dark);
    }
}
void bend(const Apron& a){
    // Two different ramps at the bend. Preserve the forecourt in front
    // of the deeply recessed shop and the outer walk at the street.
    bool hotel=a.d.id==132;
    Paint stone(hotel?0xa29f91:0xd2cfc4,Granite),dark(0x353335,Steel);
    a.lip();
    if(!hotel){
        a.plate(0,.301f,4.655f,.196f,2.876f,.722f,stone);
        a.title(0,.413f,3.397f,L"주차장입구",.296f,dark);
        return;
    }
    a.plate(0,.398f,4.736f,.484f,2.706f,1.296f,{0xedece2,Metal});
    a.title(0,.652f,3.315f,L"주차장입구",.404f,{0xa2312d,Metal});
    a.plate(0,.412f,4.753f,.503f,3.999f,.112f,dark);
    // The green panels stop short of the public crossing.
    for(int i=0;i<25;++i){
        float z=.51f+i*.293f;
        V p=a.at(0,z);
        float h=a.w.ground(p)-a.y;
        a.plate(0,z,3.573f,.291f,h+.034f,.015f,{0x7d9e80,Groove});
        for(float s:{-1.f,1.f})a.plate(1.908f*s,z,.162f,.294f,h+.033f,.028f,dark);
    }
    a.plate(0,7.86f,3.93f,.226f,.034f,.023f,{0x34312e,Grate});
    for(int j=0;j<2;++j){
        float x=2.68f,z=4.65f+j*2.2f;
        V p=a.at(x,z);
        if(!a.w.clear(p,.83f))continue;
        float h=a.w.ground(p)-a.y;
        a.plate(x,z,.841f,2.12f,h,.443f,stone);
        a.plate(x,z,.917f,2.193f,h+.443f,.083f,{0xc7bfb1,Granite});
        a.plate(x,z,.685f,1.941f,h+.51f,.03f,{0x594732,Granite});
        for(int i=-2;i<=2;++i){
            V q=p+a.d.out*(i*.342f)+a.d.u*(i%2*.047f);
            a.w.oval({q,a.y+h+.604f},.287f,.234f+(i%2)*.06f,.323f,
                     {i%2?0x415932u:0x486433u,Leaf},7,4);
        }
        a.w.block(p-a.d.out*.702f,p+a.d.out*.702f,.421f);
    }
}
}
void serviceAccess(World& w,const Drive& d){
    Apron a{w,d,w.ground(d.door)};
    if(northSide(d.style)){northernTrim(a);return;}
    a.pave();
    if(d.style==Style::Bend)bend(a);
    else if(d.style==Style::CultureAccess)cultureAccess(a);
    else hotels(a);
}
}
