#include "streets.hpp"
#include "estate.hpp"

namespace village::mobility::district {
namespace {
// The diagonal north edge follows the existing park walk. This is a
// reconstruction of the visible rows, not the operator's stall inventory.
constexpr float width=60.5f;
float margin(V p){
    V d=p-artsLot.p;
    float x=dot(artsLot.u,d),z=cross(artsLot.u,d);
    return min(min(x,width-x),min(z,(artsEnd(x)-z)*.878f));
}
void terrace(World& w){
    // The low resolution hill otherwise climbs by six metres across the
    // parked cars. Grade just the parking pad, with a planted transition.
    auto y=[&](int x,int z)->float&{return w.terrain[(320+z/2)*641+320+x/2];};
    float datum=w.ground(artsLot.p);
    for(int z=-290;z<=-190;z+=2)for(int x=130;x<=228;x+=2){
        V p{float(x),float(z)};
        float t=clamp(1+(margin(p)+1.5f)/9,0.f,1.f);
        V d=p-artsLot.p;
        float grade=datum+dot(d,artsLot.u)*.018f+cross(artsLot.u,d)*.008f;
        y(x,z)+=(grade-y(x,z))*t*t*(3-2*t);
    }
    for(auto& [key,b]:w.batches){
        if(b.detail||fabsf(b.center.x-179)>88||fabsf(b.center.z+240)>88)continue;
        for(auto& a:b.vert){
            int x=int(a.p.x),z=int(a.p.z);
            if(x<128||x>230||z< -292||z> -188||(a.color>>24)!=Ground)continue;
            a.p.y=y(x,z);
            a.n=P{y(x-2,z)-y(x+2,z),4,y(x,z-2)-y(x,z+2)}.unit();
        }
    }
}
void curb(World& w,V a,V b){
    float len=(b-a).len();
    int n=int(ceilf(len/1.54f));
    for(int i=0;i<n;i++){
        V p=a+(b-a)*((i+.5f)/n);
        w.select(p,1);
        w.box(p,(b-a).unit(),len/n-.008f,.17f,w.ground(p)-.05f,.185f,{0xb8b2a8,Granite});
    }
}
}
void artsPaving(World& w){
    terrace(w);
    constexpr float scale=maskN/1280.f;
    for(int j=int(362*scale);j<441*scale;++j)for(int i=int(780*scale);i<856*scale;++i){
        V p{(i+.5f)/scale-640,(j+.5f)/scale-640};
        float d=margin(p);
        if(d<-.6f)continue;
        auto& m=w.mask[j*maskN+i];
        m.asphalt=max(m.asphalt,uint8_t(255*clamp(.5f+d*scale,0.f,1.f)));
        if(d>0)m.path=0;
    }
    // Paved pedestrian forecourt between the crossing and the walk. Keep
    // the curb along Nojak-ro intact. No direct car entrance is visible.
    w.roadMask({134,-243},{152,-233},5.3f,3,.34f);
    w.roadMask({134,-239},{130,-216},5.1f,3,.34f);
    w.roadMask({134,-243},artsLot.at(-1.2f,17.13f),2.08f,3,.28f);
    w.roadMask(artsLot.at(-1,20),artsLot.at(57,artsEnd(57)+.7f),2.1f,3,.33f);
}
void artsParking(World& w){
    auto at=[](float x,float z){return artsLot.at(x,z);};
    V u=artsLot.u,v=u.left();
    int index=0;
    auto row=[&](V back,V along,V front,int count,float pitch=2.55f,bool transfer=false){
        for(int j=0;j<count;j++){
            V a=back+along*(pitch*j),b=a+along*pitch;
            V p=(a+b)*.5f+front*2.53f;
            ++index;
            if(!w.validSpawn(p)||!w.clear(p,1.07f))continue;
            bool clear=true;
            for(float dx:{-1.07f,0.f,1.07f})for(float dz:{-2.22f,0.f,2.22f}){
                V c=p+along*dx+front*dz;
                if(!w.validSpawn(c)||!w.pixel(c).asphalt)clear=false;
            }
            if(!clear)continue;
            w.marking(a,b,.1f);
            if(j==0)w.marking(a,a+front*5.06f,.099f);
            w.marking(b,b+front*5.06f,.099f);
            for(float s:{-1.f,1.f}){
                V lip=p+front*2.53f+along*(s*pitch*.5f);
                w.marking(lip,lip-along*(s*.39f),.116f);
                wheelStop(w,p-front*1.77f+along*(s*.73f),along);
            }
            if(transfer){accessible(w,p-along*.55f,along,-front,pitch-.08f);continue;}
            if((index*13+index/5)%11>=4)continue;
            V dir=(front+along*(.008f*(index%7-3))).unit();
            parkCar(w,p+front*(.031f*(index%4)),index%5?dir:-dir,(index*5+index/4)%6);
        }
    };
    curb(w,at(0,0),at(width,0));
    curb(w,at(width,0),at(width,artsEnd(width)));
    curb(w,at(0,0),at(0,15.15f));
    curb(w,at(0,19.15f),at(0,artsEnd(0)));
    // Perimeter parking, a continuous transverse aisle, then progressively
    // longer paired banks. The upper aisle connects all four lanes.
    row(at(6.5f,.24f),u,v,20);
    for(int j=0;j<3;j++){
        float x=11.62f+j*16.22f;
        int count=int((artsEnd(x-5.19f)-17.65f)/2.55f);
        for(float s:{-1.f,1.f}){
            int normal=count-(j==1?2:0);
            V back=at(x+s*.125f,11.55f);
            row(back,v,u*s,normal);
            if(j==1)row(back+v*(normal*2.55f),v,u*s,1,3.81f,true);
        }
        curb(w,at(x,11.6f),at(x,11.6f+count*2.55f));
    }
    row(at(width-.36f,11.55f),v,-u,13);
    for(float x:{3.3f,19.74f,35.96f,52.18f}){
        bool reverse=x>22;
        arrow(w,at(x,12.75f),reverse?-v:v,0,true,.55f);
    }
    arrow(w,at(26,8.36f),-u,0,true,.66f);
    // A short striped walk joins the verge at the shallow end of the lot.
    for(int i=0;i<8;i++)w.marking(at(.58f+i*.748f,15.42f),at(.58f+i*.748f,18.85f),.351f);
}
}
