#include "daeun.hpp"
#include "autos.hpp"
#include "estate.hpp"
#include "streets.hpp"

namespace village::mobility::daeun {
namespace {
// Retain the outside edge of the block. Replace its narrow inner T before
// both curbs() and the minimap read the street layer. Leave the file intact.
void outline(World& w){
    for(auto& f:w.data)if(f.type=='C'&&f.id==1594){
        vector<V> path;
        for(V p:f.pts){
            V q=local(p);
            // Recess the service-road curb behind the perpendicular row.
            if(w.localBuildings&&q.x>13&&q.x<14&&q.z>-19.1f&&q.z<-18.6f){
                for(V edge:{at(14.44f,streetEnd-.25f),at(streetBack+.1f,streetEnd-.25f),
                            at(streetBack-.15f,streetEnd),at(streetBack-.15f,streetStart+1.34f),
                            at(streetBack+.12f,streetStart+1.61f),at(13.34f,streetStart+1.61f)})
                    path.push_back(edge);
                continue;
            }
            if(q.x>10||fabsf(q.z)>40||(q.x<-11&&fabsf(q.z-gate)>6.7f))path.push_back(p);
        }
        if(path.empty())return;
        auto corner=[&](float side){
            V stripe=at(-back,gate+side*4.67f);
            V center=at(-9.58f,gate+side*6.7f);
            auto axis=[&](int j){
                float t=pi*j/18;
                return -east*sinf(t)-north*(side*cosf(t));
            };
            for(int i=0;i<=9;i++){
                path.push_back(center+axis(side>0?9-i:i)*1.8f);
                V paint=center+axis(i)*2.03f;
                w.marking(stripe,paint,.116f,0xefae2e);
                stripe=paint;
            }
        };
        corner(1);
        const float x=back+.11f;
        for(V p:{at(-x,gate+4.9f),at(-x,39.12f),at(x,39.12f),
                 at(x,-39.79f),at(-x,-39.79f),at(-x,gate-4.9f)})path.push_back(p);
        corner(-1);
        path.push_back(path.front());
        f.pts=std::move(path);
        return;
    }
}
}
// Replace the narrow service-road surface with the full area of the lot.
// Keep the sidewalk outside it and the original layer's gravel and shadows.
void pave(World& w){
    outline(w);
    constexpr float scale=maskN/1280.f;
    auto pixel=[](float x){return int((x+640)*(maskN/1280.f));};
    for(int j=pixel(-148);j<=pixel(-62);++j)for(int i=pixel(-5);i<=pixel(32);++i){
        V p=local({(i+.5f)/scale-640,(j+.5f)/scale-640});
        const float d=min(back+.17f-fabsf(p.x),39.4f-fabsf(p.z+.34f));
        const float bend=clamp(-p.x-9.58f,0.f,1.8f);
        const float approach=min(min(p.x+12.3f,-p.x),6.7f-sqrtf(max(0.f,3.24f-bend*bend))-fabsf(p.z-gate));
        float surface=max(d,approach);
        if(w.localBuildings){
            float row=min(min(p.x-streetBack+.15f,streetBack+streetDepth+.12f-p.x),min(streetStart+1.61f-p.z,p.z-streetEnd+.25f));
            surface=max(surface,row);
        }
        const float coverage=clamp(.5f+surface*scale,0.f,1.f);
        auto& m=w.mask[j*maskN+i];
        m.asphalt=max(m.asphalt,uint8_t(255*coverage));
        // Continue the tiled pedestrian route up to the drive aisle.
        if(fabsf(p.x)>front&&fabsf(p.x)<back+.3f&&fabsf(p.z-walk)<1.63f){
            m.asphalt=0;m.path=255;
        }
    }
}

namespace {
constexpr Paint steel{0x9ea6a9,Steel},ink{0x34353a,Metal},yellow{0xf6b532,CarPaint};
void rail(World& w,float z,float length){
    V p=at(-back-.24f,z);
    w.select(p,1);
    float y=w.ground(p);
    V d=north*(length*.5f);
    for(float s:{-1.f,1.f}){
        V a=p+d*s;
        w.pole({a,w.ground(a)},{a,y+.47f},.043f,ink,8);
        w.box(a,north,.145f,.15f,w.ground(a),.04f,steel);
        w.pole({a,y+.415f},{a,y+.495f},.045f,yellow,8);
        V prev=a;
        for(int i=1;i<=4;++i){
            float t=pi*i/8;
            V end=a-north*(s*.17f*(1-cosf(t)));
            w.pole({prev,y+.47f+.17f*sinf(t-pi/8)},{end,y+.47f+.17f*sinf(t)},.043f,steel,7);
            prev=end;
        }
    }
    d=d-north*.17f;
    w.pole({p-d,y+.64f},{p+d,y+.64f},.043f,steel,8);
    for(float s:{-1.f,1.f})w.pole({p+north*(s*.26f),y+.64f},{p+north*(s*.37f),y+.64f},.044f,yellow,8);
    d=d+north*.17f;
    w.block(p-d,p+d,.05f);
}
void bollard(World& w,float x,float z){
    V p=at(x,z);float y=w.ground(p);
    w.select(p,1);
    w.pole({p,y},{p,y+.82f},.085f,{0x243758,Metal},9);
    for(float h:{.06f,.57f,.71f})w.pole({p,y+h},{p,y+h+(h<.1f?.29f:.053f)},.087f,yellow,9);
    w.box(p,east,.12f,.12f,y+.82f,.01f,steel);
    w.block(p,p,.085f);
}
// Follow the public pedestrian link from the dropped curb towards Nojak-ro.
// Keep the path through the posts open, then split around both tree beds.
void eastPassage(World& w){
    if(!w.localBuildings)return;
    auto path=passage(w);
    for(float z:{-2.76f,-.92f,.92f,2.76f})bollard(w,20.68f,walk+z);
    int count=int(path.length/.67f);
    float pitch=path.length/count;
    for(int i=0;i<count;i++){
        w.select(path.at(i*pitch,0),1);
        for(int j=-5;j<5;j++){
            auto corner=[&](int dx,int dz){
                V p=path.at((i+dx)*pitch-.011f*dx,(j+dz)*.612f-.009f*dz);
                return P{p,w.ground(p)+.017f};
            };
            uint32_t color=i%9==0?0xd2cfc8u:(i%9==1?0x999a9bu:((i+j*3)%4?0xb5b5b4u:0xb0afadu));
            w.quad(corner(0,0),corner(1,0),corner(1,1),corner(0,1),{color,Granite},pitch,.612f);
        }
    }
    auto saved=w.rng;
    V u=path.u,v=u.left();
    for(float x:trees){
        V center=path.at(x,0);
        w.select(center,1);
        for(float s:{-1.f,1.f}){
            V p=center+v*(s*.88f),q=center+u*(s*1.13f);
            w.box(p,u,2.36f,.118f,w.ground(p)-.034f,.158f,{0x8e8d85,Granite});
            w.box(q,v,1.64f,.118f,w.ground(q)-.034f,.158f,{0x8e8d85,Granite});
            w.landscaping(p-v*(s*.23f)-u*.85f,p-v*(s*.23f)+u*.85f,.2f,.37f,false);
        }
        w.box(center,u,2.16f,1.64f,w.ground(center)-.038f,.115f,{0x655744,Stone});
        w.tree(center,5.46f,false);
        w.block(center-u*.34f,center+u*.34f,.92f);
    }
    w.rng=saved;
}
void stripes(World& w,float x0,float x1){
    for(float x=x0+.45f;x<x1-.15f;x+=.83f)
        w.marking(at(x,walk-1.52f),at(x,walk+1.52f),.405f,0xe3e0d5);
}
void bays(World& w){
    // Stable occupancy, with the transfer spaces clear. Do not consume the
    // world RNG or renumber parked cars in the existing shopping district.
    int id=0;
    for(const auto& row:rows){
        V facing=east*float(-row.side);
        for(int i=0;i<=row.count;++i){
            float z=row.start+i*row.pitch;
            V edge=at(row.side*front,z);
            w.marking(edge,at(row.side*back,z),.101f);
            if(i)w.marking(edge,edge-north*.34f,.113f);
            if(i<row.count)w.marking(edge,edge+north*.34f,.113f);
            if(i==row.count)break;
            ++id;
            z+=row.pitch*.5f;
            V p=at(row.side*(front+back)*.5f,z);
            if(row.accessible){
                // Point the wheelchair symbol towards the back of the stall.
                p=p-north*.58f;
                accessible(w,p,north,-facing,row.pitch-.09f);
            }
            for(float s:{-1.f,1.f})wheelStop(w,p-facing*1.77f+north*(s*.735f),north);
            if(row.side<0)rail(w,local(p).z,row.accessible?1.78f:1.57f);
            if(row.accessible||id%7==4||id%9==7||id==1)continue;
            int model=(id*7+id/4+id/11)%6;
            if(id%6==0)model=2;
            V axis=(facing+north*(.006f*((id*7)%9-4))).unit();
            if(id%8==3)axis=-axis;
            V center=p+facing*(.03f*(id%4))+north*(.024f*(id%5-2));
            if(model==2&&id%3!=1){
                auto car=cars[model];
                w.vehicle(center,axis,model,car.length,car.width,car.height,0x414956);
            }else parkCar(w,center,axis,model);
        }
        w.marking(at(row.side*back,row.start),at(row.side*back,row.start+row.pitch*row.count),.094f);
    }
}
// The short public row faces the service road. It sits outside the
// controlled surface lot and does not add spaces to the ticket counter.
void streetStalls(World& w){
    constexpr float x0=streetBack,x1=x0+streetDepth;
    auto line=[&](float x,float z,float r,float t){w.marking(at(x,z),at(r,t),.098f,0xece9df);};
    for(int i=0;i<=streetCount;i++){
        float z=streetStart-i*streetPitch;
        line(x0,z,x1-.29f,z);
        for(int side:{-1,1}){
            if((side>0&&i==0)||(side<0&&i==streetCount))continue;
            line(x1-.29f,z,x1,z+.16f*side);
            line(x1,z+.16f*side,x1,z+.36f*side);
        }
        if(i==streetCount)break;
        V p=streetBay(i);
        for(float side:{-1.f,1.f})wheelStop(w,p-east*1.85f+north*(.72f*side),north);
        // Delivery van in bay 1 is built with the other box trucks.
        if(i==1||i==2||i==3)continue;
        int model=i==0?2:i==4?1:0;
        auto body=cars[model];
        w.vehicle(p+north*(i%2?.048f:-.034f),(east+north*(i%2?.013f:-.019f)).unit(),
                  model,body.length,body.width,body.height,i==0?0x20242c:0xe6e6e5);
    }
    line(x0,streetEnd,x0,streetStart+1.34f);
    line(x0,streetStart+1.34f,x1,streetStart+1.34f);
    line(x1,streetStart+1.34f,x1,streetStart);
    for(int i=0;i<4;i++)line(x0+i*streetDepth*.25f,streetStart,x0+(i+1)*streetDepth*.25f,streetStart+1.34f);
    // Flexible red markers at the two ends of the crossing.
    for(float z:{streetStart+1.34f,walk+2.06f}){
        V p=at(x1+.015f,z);
        w.select(p,1);
        Paint red(0xd4522a,CarPaint);
        float y=w.ground(p);
        w.pole({p,y},{p,y+.057f},.146f,red,9);
        w.pole({p,y+.057f},{p,y+.72f},.057f,red,9);
        for(float h:{.42f,.52f,.62f})w.pole({p,y+h},{p,y+h+.049f},.06f,{0xefeadd,Metal},9);
        w.block(p,p,.057f);
    }
}
void walks(World& w){
    // The plaza path continues through the lot to the crossing by the kiosk.
    stripes(w,-19.94f,-11.62f);
    stripes(w,13.38f,19.66f);
    for(float x:{-11.14f,-8.08f,8.74f,12.97f}){
        for(float dz:{-1.29f,1.29f})bollard(w,x,walk+dz);
    }
    auto saved=w.rng;
    for(float s:{-1.f,1.f}){
        V a=at(-7.48f,walk+s*1.45f),b=at(-3.66f,walk+s*1.45f);
        w.landscaping(a,b,.41f,.62f,true);
        w.block(a,b,.22f);
    }
    for(float z:{-32.f,-23.f,-8.f,8.9f,20.3f,31.8f}){
        V p=at(-10.43f,z);
        if(!w.validSpawn(p))continue;
        w.select(p,1);
        w.box(p,east,1.12f,1.18f,w.ground(p)-.013f,.025f,{0x786453,Grate});
        w.tree(p,6.43f+.73f*w.rand(),false);
    }
    w.rng=saved;
}
}
void furnish(World& w){
    bays(w);
    walks(w);
    eastPassage(w);
    if(w.localBuildings)streetStalls(w);
    control(w);
    // Short paired dashes leave the junction and the footway unobstructed.
    for(float x:{-1.74f,1.74f}){
        for(float z:{-37.f,-33.f,-29.f,-22.f,-18.f,11.f,15.f,19.f,22.f,28.f,32.f,36.f})
            w.marking(at(x,z-.82f),at(x,z+.82f),.097f,0xeee9da);
    }
    for(float side:{-1.f,1.f}){
        V v=north*side;
        arrow(w,at(side*1.46f,side*25),v,0,true,.66f);
        arrow(w,at(-side*1.46f,side*8.25f),-v,0,true,.66f);
    }
    w.marking(at(-1.74f,-5.73f),at(-1.74f,4.9f),.083f,0xf0eee2,2.44f);
}
}
