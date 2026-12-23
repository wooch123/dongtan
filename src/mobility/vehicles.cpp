#include "autos.hpp"
#include "cab_wheels.hpp"
#include "cab_panels.hpp"
#include "cab_glass.hpp"
#include "cab_front.hpp"
#include "trim.hpp"
#include "sections.hpp"
namespace village {
namespace {
struct Point {P pos,n;V uv;};
struct Strip {P a,b,c,d;Paint finish;bool parkedOnly,replaceOnSaloon=false,front=false;};
using mobility::CabLivery;
struct Body {
    vector<Point> vertices,doorSkin;
    vector<uint32_t> idx;
    vector<Strip> trim,cab,placard,tail,panels;
};

// The scan includes shallow, uneven handles. Refit only the small patches
// under the replacement grips, retaining the untouched source for traffic.
void smoothCabDoors(Body& body){
    constexpr auto car=mobility::cars[0];
    body.doorSkin=body.vertices;
    for(auto& v:body.doorSkin){
        float z=v.pos.z*car.length,y=v.pos.y*car.height-.86f;
        if(fabsf(v.pos.x)<.38f)continue;
        float dist=min(fabsf(z+.955f),fabsf(z+.012f));
        float blend=clamp(min((.187f-dist)/.058f,(.092f-fabsf(y))/.03f),0.f,1.f);
        if(!blend)continue;
        float side=v.pos.x>0?1.f:-1.f;
        float skin=.813f-y*(.18f+.88f*y);
        v.pos.x+=blend*(side*skin/car.width-v.pos.x);
        P normal{side,.18f+1.76f*y,0};
        v.n=(v.n*(1-blend)+normal*blend).unit();
    }
}

// A flat rear projection breaks into thin spikes at the saloon's shoulder.
// Trace the panel radially from inside the boot instead, once for both cab
// liveries. The strips below use metres until the final conversion to the
// source model's axes, so the entire assembly follows the tyre plane.
void saloonTail(Body& body){
    constexpr auto spec=mobility::cars[0];
    struct Triangle {P a,b,c;float low,high;};
    vector<Triangle> panels;
    for(size_t i=0;i<body.idx.size();i+=3){
        auto point=[&](int k){
            P p=body.vertices[body.idx[i+k]].pos;
            return P{p.x*spec.width,p.y*spec.height,p.z*spec.length+1.59f};
        };
        P a=point(0),b=point(1),c=point(2);
        float lo=min({a.y,b.y,c.y}),hi=max({a.y,b.y,c.y});
        if(hi>.29f&&lo<1.04f&&min({a.z,b.z,c.z})<0)panels.push_back({a,b,c,lo,hi});
    }
    auto skin=[&](float degrees,float h,float lift){
        V ray{sinf(degrees*rad),-cosf(degrees*rad)};
        float best=0;
        for(const auto& f:panels){
            if(h<f.low||h>f.high)continue;
            auto project=[&](P p){return V{cross(ray,p.flat()),p.y-h};};
            V a=project(f.a),b=project(f.b),c=project(f.c);
            float l=cross(b,c),m=cross(c,a),n=cross(a,b),sum=l+m+n;
            if(fabsf(sum)<1.e-10f||l/sum<0||m/sum<0||n/sum<0)continue;
            best=max(best,dot(ray,(f.a*l+f.b*m+f.c*n).flat())/sum);
        }
        if(best<.6f)throw std::runtime_error("Missing taxi tail surface");
        V p=ray*(best+lift);
        return P{p.x/spec.width,h/spec.height,(p.z-1.59f)/spec.length};
    };
    constexpr Paint gasket{0x311f29,CarPaint},seam{0x59575b,CarPaint};
    constexpr Paint ruby{0x791323,CarPaint},reflector{0xbb1b2b,CarPaint};
    auto panel=[&](float side,P a,P b,P c,P d,Paint mat){
        if(side>0)body.tail.push_back({a,b,c,d,mat,true});
        else body.tail.push_back({b,a,d,c,mat,true});
    };
    for(float side:{-1.f,1.f}){
        // A smoked surround, clear reversing strip, two red chambers
        // and the vertical joint where the tailgate meets the wing.
        constexpr float edge[]={0,.035f,.185f,.265f,.533f,.803f,.958f,1};
        P prev[std::size(edge)];
        for(int i=0;i<=36;++i){
            float angle=23.f+1.5f*i;
            float tip=clamp((angle-56.f)/21.f,0.f,1.f);
            float inner=clamp((31.f-angle)/8.f,0.f,1.f);
            float low=.737f+.149f*tip*tip+.092f*inner;
            float high=.885f+.057f*(angle-23.f)/54.f-.019f*tip*tip;
            P row[std::size(edge)];
            for(int j=0;j<int(std::size(edge));++j){
                float t=edge[j];
                row[j]=skin(side*angle,low+(high-low)*t,.0065f+.005f*sinf(t*pi));
                if(!i||!j)continue;
                Paint mat=ruby;
                if(j==1||j==7||i==1||i==36||i==11)mat=gasket;
                else if(j==2&&i<17)mat={i%3?0x9d9a94u:0xcdcbc4u,Steel};
                else if(j==3||i==19)mat={0x521323,CarPaint};
                else if(j==4&&i>15)mat={0x9e1924,CarPaint};
                else if(j==5)mat=i%4?reflector:Paint{0x961122,CarPaint};
                else if(j==6&&i>17)mat={0xd54747,CarPaint};
                panel(side,prev[j-1],row[j-1],row[j],prev[j],mat);
            }
            std::copy(std::begin(row),std::end(row),std::begin(prev));
        }
        // Return the shut line under the lamp to the sill of the boot.
        P a,b;
        for(int i=0;i<=30;++i){
            float s=i/30.f,angle=side*s*38.f;
            float bend=clamp((s-.78f)/.22f,0.f,1.f);
            float h=.675f+.007f*s+.056f*bend*bend;
            P c=skin(angle,h,.004f),d=skin(angle,h+.0045f,.004f);
            if(i)panel(side,a,c,d,b,seam);
            a=c;b=d;
        }
        for(int i=0;i<=8;++i){
            float h=.354f+.0175f*i,angle=54.f-.48f*i;
            float width=i==8||i==0?1.18f:2.08f;
            P c=skin(side*angle,h,.007f),d=skin(side*(angle+width),h,.007f);
            if(i)panel(side,a,b,d,c,i==1||i==8?gasket:reflector);
            a=c;b=d;
        }
    }
    // An unbranded recessed oval and the small dark release below it.
    for(int i=-7;i<7;++i){
        auto edge=[&](int j,float side,float inner){
            float t=j*pi/16;
            float angle=5.4f*sinf(t);
            float h=.846f+side*.026f*cosf(t)*inner;
            return skin(angle,h,inner==1?.006f:.009f);
        };
        for(float s:{-1.f,1.f})
            panel(s,edge(i,s,.73f),edge(i+1,s,.73f),edge(i+1,s,1),edge(i,s,1),
                  {s>0?0xd7dbdcu:0x969da3u,Steel});
        panel(1,edge(i,-1,.73f),edge(i+1,-1,.73f),edge(i+1,1,.73f),edge(i,1,.73f),
              {0x47545f,Steel});
        float a=.23f*i,b=.23f*(i+1);
        panel(1,skin(a,.774f,.004f),skin(b,.774f,.004f),skin(b,.783f,.004f),skin(a,.783f,.004f),
              {0x2e343a,CarPaint});
    }
}

// The compact mesh has a raised circular scan artefact on one side of
// the bonnet. Mirror the clean side's fitted panel, UVs and tangents in a
// feathered patch. Keep the source asset and the wheel topology intact.
void repairBonnet(Body& body){
    for(auto& vertex:body.vertices){
        auto& p=vertex.pos;
        float x=-p.x*mobility::cars[3].width,t=p.z*mobility::cars[3].length-1.5f;
        float edge=max(fabsf(x-.201f)/.257f,fabsf(t-.046f)/.313f);
        if(edge>=1||p.y<.57f)continue;
        float blend=clamp((1-edge)*4.5f,0.f,1.f);
        float y=1.0064f-x*(.0153f+.0995f*x)-t*(.1145f+.174f*t+.158f*t*t+.094f*x+.128f*x*x);
        P normal={-.0153f-.199f*x-t*(.094f+.256f*x),1,.1145f+.348f*t+.474f*t*t+.094f*x+.128f*x*x};
        p.y+=(y/mobility::cars[3].height-p.y)*blend;
        vertex.n=(vertex.n*(1-blend)+normal*blend).unit();
    }
    // Split UVs at the patch edge. A partly mirrored triangle would
    // interpolate right through the old dark patch in the atlas.
    vector<uint32_t> copy(body.vertices.size());
    for(size_t i=0;i<body.idx.size();i+=3){
        bool inside=false;
        for(int j=0;j<3;j++){
            P p=body.vertices[body.idx[i+j]].pos;
            if(p.y>.57f&&fabsf(p.x*1.82f+.201f)<.246f&&fabsf(p.z*4.42f-1.546f)<.307f)inside=true;
        }
        if(!inside)continue;
        for(int j=0;j<3;j++){
            auto& index=body.idx[i+j];
            if(!copy[index]){
                Point mirror=body.vertices[index];
                mirror.uv={.637f-mirror.pos.x*.12f,.193f+(mirror.pos.z-.35f)*.337f};
                copy[index]=uint32_t(body.vertices.size());
                body.vertices.push_back(mirror);
            }
            index=copy[index];
        }
    }
}

// Cast orthographic samples against the actual body panels, once per model.
// Store fitted quads in unit space so they follow both scale and suspension.
void detail(Body& body,int model,CabLivery livery=CabLivery::None){
    bool taxi=livery!=CabLivery::None;
    bool advert=livery==CabLivery::Green;
    auto& strips=advert?body.placard:taxi?body.cab:body.trim;
    const auto& source=taxi&&model==0?body.doorSkin:body.vertices;
    float height=mobility::cars[model].height;
    bool tall=model==2||model>=4;
    constexpr Paint chrome(0xaeb6b9,Steel),black(0x23262a,CarPaint),red(0xbd241c,CarPaint);
    auto project=[&](bool side,float sign,float x,float y,float offset){
        V hit{x/(side?4.69f:1.92f),y/height};
        auto xy=[&](P p){return V{side?p.z:p.x,p.y};};
        auto depth=[&](P p){return sign*(side?p.x:p.z);};
        float best=0;
        const auto& ids=body.idx;
        for(size_t k=0;k<ids.size();k+=3){
            P a=source[ids[k]].pos,b=source[ids[k+1]].pos,c=source[ids[k+2]].pos;
            if(hit.z<min(a.y,min(b.y,c.y))||hit.z>max(a.y,max(b.y,c.y)))continue;
            V ab=xy(b)-xy(a),ac=xy(c)-xy(a),aq=hit-xy(a);
            float det=cross(ab,ac);
            if(fabsf(det)<1e-9f)continue;
            float t=cross(aq,ac)/det,r=cross(ab,aq)/det;
            if(t>=0&&r>=0&&t+r<=1)best=max(best,depth(a+(b-a)*t+(c-a)*r));
        }
        float d=sign*(best+offset/(side?1.92f:4.69f));
        return side?P{d,hit.z,hit.x}:P{hit.x,hit.z,d};
    };
    if(taxi&&model==0&&body.panels.empty()){
        auto skin=[&](float sign,V p,float offset){
            return project(true,sign,p.x*(4.69f/mobility::cars[0].length),p.z,
                           offset*(1.92f/mobility::cars[0].width));
        };
        auto rear=[&](V p,float offset){
            return project(false,-1,p.x*(1.92f/mobility::cars[0].width),p.z,
                           offset*(4.69f/mobility::cars[0].length));
        };
        auto append=[&](P a,P b,P c,P d,Paint m){
            body.panels.push_back({a,b,c,d,m,true});
        };
        mobility::cabPanels(skin,append);
        mobility::cabGlass(skin,rear,append);
    }
    auto ribbon=[&](bool side,float sign,float x0,float x1,float y,float rise,
                    float h,float offset,Paint mat,int steps,bool parkedOnly=false,bool handle=false){
        P a,b;
        for(int i=0;i<=steps;i++){
            float t=i/float(steps),x=x0+(x1-x0)*t,base=y+rise*t;
            P c=project(side,sign,x,base,offset),d=project(side,sign,x,base+h,offset);
            if(i&&min(min(fabsf(side?a.x:a.z),fabsf(side?b.x:b.z)),
                      min(fabsf(side?c.x:c.z),fabsf(side?d.x:d.z)))>.34f
                    &&(a-c).len()<.13f&&(b-d).len()<.13f){
                bool flip=(x1>x0)==(sign>0);
                bool replaced=handle||(!side&&sign<0);
                if(flip!=side)strips.push_back({c,a,b,d,mat,parkedOnly,replaced,!side&&sign>0});
                else strips.push_back({a,c,d,b,mat,parkedOnly,replaced,!side&&sign>0});
            }
            a=c;b=d;
        }
    };
    if(taxi){
        // Project the taxi markings onto the door skin before grounding.
        // Only the silver saloon next to the shelter has a visible
        // left-side placard. Use colour blocks, no real ad or fleet ID.
        float h=tall?.812f:.72f;
        for(float side:{-1.f,1.f}){
            auto badge=[&](float start,float length,float y,float size,Paint paint){
                ribbon(true,side,start,start+length,h+y,0,size,.006f,paint,3);
            };
            for(float z:{.284f,.457f}){
                badge(z,.061f,0,.065f,{0x977b55,CarPaint});
                badge(z+.021f,.011f,-.016f,.016f,{0x54452e,CarPaint});
            }
            badge(.247f,.313f,-.123f,.027f,{0xb39c72,CarPaint});
            badge(.275f,.266f,-.157f,.012f,{0x73695a,CarPaint});
        }
        if(advert){
            for(int j=0;j<5;++j)
                ribbon(true,1,-.829f,-.184f,.439f+j*.071f,0,.071f,.006f,
                       {j?0xf5f6f8u:0x49875eu,CarPaint},9);
            for(int j=0;j<2;++j)
                ribbon(true,1,-.596f,-.25f,.619f+j*.083f,0,.042f,.012f,
                       {j?0xb9464au:0x44566eu,CarPaint},6);
            for(float dir:{-1.f,1.f})
                ribbon(true,1,-.788f,-.68f,.608f+(dir>0?.0255f:-.0255f),dir*.059f,.051f,.012f,{0xc0363c,CarPaint},4);
            ribbon(true,1,-.94f,-.876f,.55f,.034f,.074f,.009f,{0x486998,CarPaint},3);
        }
        return;
    }
    for(float s:{-1.f,1.f}){
        // Leave the central lens open on moving cars for the in-shader
        // brake and headlight intensities. Trim the edges in both modes.
        float y=tall?.796f:.646f,tail=tall?.94f:.81f;
        ribbon(false,1,s*.412f,s*.773f,y+.042f,.043f,.016f,.011f,{0xd9ecfe,Steel},10);
        ribbon(false,1,s*.459f,s*.758f,y-.052f,.038f,.012f,.01f,chrome,9);
        ribbon(false,1,s*.737f,s*.788f,y+.033f,.015f,.033f,.014f,{0xe59938,CarPaint},3);
        ribbon(false,-1,s*.355f,s*.801f,tail-.056f,.031f,.113f,.008f,{0x78131b,CarPaint},12,true);
        ribbon(false,-1,s*.36f,s*.79f,tail+.035f,.03f,.026f,.014f,red,12);
        ribbon(false,-1,s*.444f,s*.79f,tail-.038f,.03f,.019f,.014f,{0xe43726,CarPaint},10);
        ribbon(false,-1,s*.395f,s*.535f,tail-.013f,.011f,.024f,.017f,chrome,5,true);
        ribbon(false,-1,s*.598f,s*.79f,tall?.406f:.341f,.018f,.03f,.01f,red,6);
        for(float x:{-.997f,.135f}){
            float h=tall?.976f:.855f;
            ribbon(true,s,x-.05f,x+.142f,h,.002f,.041f,.009f,black,5,false,true);
            ribbon(true,s,x-.042f,x+.133f,h+.016f,.002f,.026f,.018f,chrome,5,false,true);
        }
        ribbon(true,s,-.89f,.943f,tall?.327f:.254f,-.008f,.024f,.009f,chrome,14);
    }
    for(int j=0;j<3;j++)ribbon(false,1,-.31f,.31f,(tall?.329f:.252f)+.034f*j,0,.012f,.011f,black,14);
    ribbon(false,-1,-.382f,.382f,(tall?.934f:.804f),0,.016f,.011f,chrome,16);
}
}
void World::car(V p,V u,uint32_t color,bool van){
    select(p,1);
    int model=van?(color==0x393a42?4:2):color==0x444850?1:color==0xf4f3ed?3:
        (color&255)<105?1:(color&255)>231?5:0;
    auto a=mobility::cars[model];
    vehicle(p,u,model,a.length,a.width,a.height,color);
}
static void bodyMesh(World& world,V p,V u,int model,float length,float width,float height,
                     uint32_t color,bool moving,float y,int seed,CabLivery livery=CabLivery::None){
    bool taxi=livery!=CabLivery::None;
    auto active=world.active;
    // Body assets have separate cross-car, height, and longitudinal axes, in unit bounds.
    static std::array<Body,12> cars;
    auto& body=cars[model];
    if(body.idx.empty()){
        std::ifstream in("assets/body"+std::to_string(model)+".bin",std::ios::binary);
        uint32_t count=0,indices=0;
        in.read((char*)&count,4);in.read((char*)&indices,4);
        if(!in||count>100000||indices>300000||!indices)throw std::runtime_error("Missing vehicle mesh");
        body.vertices.resize(count);body.idx.resize(indices);
        in.read((char*)body.vertices.data(),count*sizeof(Point));
        in.read((char*)body.idx.data(),indices*4);
        if(!in||*std::max_element(body.idx.begin(),body.idx.end())>=count)throw std::runtime_error("Invalid mesh");
        if(model==3)repairBonnet(body);
        if(model<6)detail(body,model);
    }
    u=u.unit();V v=u.left();
    uint32_t start=(uint32_t)active->vert.size();
    bool saloon=taxi&&model==0;
    if(saloon&&body.doorSkin.empty())smoothCabDoors(body);
    for(const auto& src:saloon?body.doorSkin:body.vertices){
        float x=src.pos.x*width,z=src.pos.z*length;
        P at={p+v*x+u*z,y+height*src.pos.y};
        P n=P{v*src.n.x+u*src.n.z,src.n.y}.unit();
        active->vert.push_back({at,n,src.uv,Paint{color,48+model}.code()});
    }
    for(auto i:body.idx)active->idx.push_back(start+i);
    if(moving){
        std::ifstream mask("assets/wheel"+std::to_string(model)+".bin",std::ios::binary);
        vector<uint8_t> axle(body.vertices.size());
        if(!mask.read((char*)axle.data(),axle.size()))throw std::runtime_error("Missing wheel indices");
        for(size_t j=0;j<axle.size();j++)active->vert[start+j].color=(active->vert[start+j].color&0xffffff00u)|axle[j];
    }
    // Append hardware after reading the wheel mask. Non-wheel vertex colors
    // must have a low byte above 2 for the instanced vehicle shader.
    auto place=[&](P a){return P{p+v*(width*a.x)+u*(length*a.z),y+height*a.y};};
    auto fit=[&](const Strip& r){world.quad(place(r.a),place(r.b),place(r.c),place(r.d),r.finish);};
    bool compact=taxi&&model==3&&!moving;
    for(const auto& r:body.trim)
        if(!(moving&&r.parkedOnly)&&!(saloon&&r.replaceOnSaloon)&&!(compact&&r.front))fit(r);
    if(compact)mobility::compactCabFront(world,body,p,u,y);
    if(saloon){
        if(body.tail.empty())saloonTail(body);
        for(const auto& r:body.tail)fit(r);
        mobility::cabWheels(world,p,u,y,seed);
    }
    mobility::trim(world,p,u,model,length,y,seed,taxi);
    if(taxi){
        auto& decals=livery==CabLivery::Green?body.placard:body.cab;
        if(decals.empty())detail(body,model,livery);
        for(const auto& r:decals)fit(r);
        if(saloon)for(const auto& r:body.panels)fit(r);
        // Both the sign and its rubber foot tilt with the body. Measure
        // the crown before fitting the chassis to the four tyre samples.
        float top=y;
        for(auto& vertex:body.vertices)
            if(fabsf(vertex.pos.x)<.18f&&fabsf(vertex.pos.z)<.16f)
                top=max(top,y+vertex.pos.y*height);
        V roof=p-u*.12f;
        world.box(roof,u,.21f,.435f,top-.039f,.056f,{0x282c32,Steel});
        world.box(roof,u,.177f,.402f,top+.017f,.121f,{0xeff4f0,CarPaint});
        for(float side:{-1.f,1.f}){
            world.box(roof+v*(side*.214f),u,.177f,.026f,top+.017f,.12f,
                      {livery==CabLivery::Green?0x368779u:livery==CabLivery::White?0xe0e7edu:0xf0b333u,CarPaint});
            world.box(roof+v*(side*.189f),u,.18f,.018f,top+.018f,.116f,{0xcbd6cc,CarPaint});
            V axis=v*side;
            auto stroke=[&](float x,float h,float width,float size){
                world.face(roof+u*(side*.092f)+axis*x,axis,width,top+h,size,{0x243a55,CarPaint});
            };
            stroke(-.108f,.102f,.056f,.012f);
            stroke(-.108f,.039f,.013f,.067f);
            for(float sign:{-1.f,1.f})stroke(-.034f+sign*.018f,.039f,.012f,.068f);
            for(float h:{.069f,.102f})stroke(-.034f,h,.045f,.012f);
            for(int j=-2;j<=2;++j)for(float sign:{-1.f,1.f})
                stroke(.039f+sign*.009f*j,.07f+.014f*j,.014f,.016f);
            stroke(.098f,.039f,.014f,.075f);
        }
    }
}
void mobility::levels::indoorCar(World& w,V p,V u,float y,int id){
    int model=id%5;
    auto a=mobility::cars[model];
    constexpr uint32_t colors[]={0xe3e6e1,0x28343c,0x53585e,0xb6c3ca,0x87312c,0xf8f7f1};
    bodyMesh(w,p,u,model,a.length,a.width,a.height,colors[id%6],false,y,900+id);
}
using mobility::ParkingTrim;
// The rigid axle fit leaves a small residual on the sloping taxi stand.
// Shape the bottom of each loaded tread once, after the chassis has tilted.
static void seatCabTreads(World& w,size_t start,V p,V u,int model){
    const auto car=mobility::cars[model];
    auto& vertices=w.active->vert;
    struct Sample {size_t index;int wheel;float gap;};
    vector<Sample> tread;
    float low[]={1,1,1,1};
    for(size_t i=start;i<vertices.size();++i){
        const auto& v=vertices[i];
        if(int(v.color>>24)!=48+model)continue;
        V d=v.p.flat()-p;
        float x=dot(d,u.left()),z=dot(d,u);
        float axle=(z>0?car.front:-car.rear)*car.length/4.69f;
        if(fabsf(x)<.45f||fabsf(z-axle)>.30f)continue;
        float gap=v.p.y-w.ground(v.p.flat());
        if(gap>=.035f)continue;
        int wheel=(z>0?2:0)+(x>0);
        low[wheel]=min(low[wheel],gap);
        tread.push_back({i,wheel,gap});
    }
    for(auto [i,wheel,gap]:tread){
        // Round the transition out of a flat contact patch over 4 mm.
        // Blend back to the original sidewall by 35 mm above the road.
        float rise=max(0.f,gap-low[wheel]-.006f);
        float pressed=rise<.004f?rise*rise/.008f:rise-.002f;
        float t=clamp((rise-.004f)/max(.001f,.025f-low[wheel]),0.f,1.f);
        vertices[i].p.y+=(pressed-gap-.0002f)*(1-t*t*(3-2*t));
    }
}
static void stationaryVehicle(World& world,V p,V u,int model,float length,float width,float height,
                              uint32_t color,ParkingTrim trim,CabLivery livery=CabLivery::None){
    auto previous=world.active;
    // Give each surface model its own bounds for visibility and tyre sampling.
    auto active=world.active=&world.batches[500000+world.parkedCount++];
    active->center=p;active->detail=1;active->parked=true;
    u=u.unit();
    V v=u.left();
    uint32_t start=(uint32_t)active->vert.size();
    float y=world.ground(p)+(trim==ParkingTrim::CivicBike?.016f:0.f);
    bodyMesh(world,p,u,model,length,width,height,color,false,y,world.parkedCount,livery);
    if(trim==ParkingTrim::Courier||trim==ParkingTrim::BlackCourier||
       trim==ParkingTrim::CivicBike||trim==ParkingTrim::RedCourier)
        mobility::courierTrim(world,start,p,u,y,trim);
    if(model<6){
        auto a=mobility::cars[model];
        float k=length/4.69f;
        mobility::seatOnGround(world,start,p,u,(a.front+a.rear)*.5f*k,
                               a.track*width/1.92f,(a.front-a.rear)*.5f*k);
        if(trim==ParkingTrim::Taxi)seatCabTreads(world,start,p,u,model);
    }else mobility::seatOnGround(world,start,p,u,length*.31f,.08f);
    world.active=previous;
    if(model>=6){
        float w=width*.36f;
        V edge=u*(length*.383f);
        world.block(p-edge,p+edge,w);
        world.roadMask(p-edge,p+edge,w,2,w+.48f);
        return;
    }
    world.solid(p,u,length-.08f,width-.08f);
    V end=u*((length-width)*.5f);
    world.roadMask(p-end,p+end,width*.48f,2,1.17f);
    auto spec=mobility::cars[model];
    for(float a:{-spec.rear*length/4.69f,spec.front*length/4.69f})for(float b:{-width*.425f,width*.425f})
        world.roadMask(p+u*a+v*b,p+u*a+v*b,.2f,2,.62f);
}
void World::vehicle(V p,V u,int model,float length,float width,float height,uint32_t color,bool moving){
    if(moving)bodyMesh(*this,p,u.unit(),model,length,width,height,color,true,0.f,301+model);
    else stationaryVehicle(*this,p,u,model,length,width,height,color,ParkingTrim::Standard);
}
void mobility::parkTaxi(World& w,V p,V u,int model,uint32_t color,CabLivery livery){
    auto a=cars[model];
    stationaryVehicle(w,p,u,model,a.length,a.width,a.height,color,ParkingTrim::Taxi,livery);
}
void mobility::parkCourier(World& w,V p,V u,bool blackCase){
    stationaryVehicle(w,p,u,8,2.f,.81f,1.39f,0xffffff,
                      blackCase?ParkingTrim::BlackCourier:ParkingTrim::Courier);
}
// The visible rear of the scooter is beyond the walk limit. Do not
// add a parked slot, renumber later vehicles or stamp the traffic mask.
void mobility::plazaScooter(World& w,V p,V u){
    if(p.len()<=radius+1.5f)return;
    auto previous=w.active;
    w.select(p,1);
    size_t start=w.active->vert.size();
    float y=w.ground(p)+.018f;
    u=u.unit();
    bodyMesh(w,p,u,8,2.f,.81f,1.39f,0xffffff,false,y,74);
    courierTrim(w,start,p,u,y,ParkingTrim::PlazaScooter);
    seatOnGround(w,start,p,u,.69f,.073f,.056f);
    w.active=previous;
}
void mobility::parkRedCourier(World& w,V p,V u){
    stationaryVehicle(w,p,u,8,2.f,.81f,1.39f,0xffffff,ParkingTrim::RedCourier);
}
void mobility::parkCivicBike(World& w,V p,V u){
    stationaryVehicle(w,p,u,8,2.f,.81f,1.39f,0xffffff,ParkingTrim::CivicBike);
}
}
