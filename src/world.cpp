#include "buildings.hpp"
#include "places/places.hpp"
#include "mobility/crowd.hpp"
#include <filesystem>

namespace village {
World::World():crowd(std::make_unique<mobility::Crowd>()){}
World::~World()=default;
float World::ground(V p)const {
    float fx=clamp(320+p.x*.5f,0.f,639.999f),fz=clamp(320+p.z*.5f,0.f,639.999f);
    int x=int(fx),z=int(fz); fx-=x;fz-=z;
    const float* h=terrain.data()+641*z+x;
    if(fx+fz<1)return h[0]+fx*(h[1]-h[0])+fz*(h[641]-h[0]);
    return h[642]+(1-fx)*(h[641]-h[642])+(1-fz)*(h[1]-h[642]);
}
const Feature& World::find(int id)const {
    for(auto& f:data)if(f.id==id)return f;
    throw std::runtime_error("Missing map feature");
}
float World::lineDistance(V p,const Feature& f)const {
    float d=1e6;
    for(size_t i=1;i<f.pts.size();i++)d=min(d,(p-nearest(p,f.pts[i-1],f.pts[i])).len());
    return d;
}
float World::foot(V p)const {return ground(p);}
static int bin(float x){return clamp(int((x+640)/16),0,79);}
void World::block(V a,V b,float r){
    float s=r+1.5f;
    for(int y=bin(min(a.z,b.z)-s);y<=bin(max(a.z,b.z)+s);++y)
        for(int x=bin(min(a.x,b.x)-s);x<=bin(max(a.x,b.x)+s);++x)
            grid[y*bins+x].push_back(int(barriers.size()));
    barriers.push_back({a,b,r});
}
void World::solid(V p,V u,float w,float d){
    interiors.push_back({p,u,w*.5f,d*.5f});
    V a=u*(w*.5f),b=u.left()*(d*.5f);
    for(float s:{-1.f,1.f}){
        block(p+a*s-b,p+a*s+b);block(p+b*s-a,p+b*s+a);
    }
}
bool World::validSpawn(V p)const {
    if(!clear(p,.29f)||p.len()>radius)return false;
    V check=p;
    if(live&&crowd->gate.portal->road.length>0&&crowd->gate.portal->push(check))return false;
    for(auto& f:interiors)if(fabsf(dot(p-f.p,f.u))<f.w&&fabsf(cross(p-f.p,f.u))<f.d)return false;
    for(auto& f:data)if(f.type=='B'){
        bool inside=false;V a=f.pts.back();
        for(V b:f.pts){
            if((a.z>p.z)!=(b.z>p.z)&&p.x<a.x+(b.x-a.x)*(p.z-a.z)/(b.z-a.z))inside=!inside;
            a=b;
        }
        if(inside)return false;
    }
    return true;
}
bool World::clear(V p,float r)const {
    for(int i:grid[bin(p.z)*bins+bin(p.x)]){
        auto b=barriers[i];
        if((p-nearest(p,b.a,b.b)).len()<r+b.r)return false;
    }
    return true;
}
V World::step(V p,V delta)const {
    V q=p+delta;
    bool clipped=false;
    for(int k=0;k<8;k++){
        bool hit=live&&crowd->gate.portal->push(q);
        if(live&&crowd->aisle.shopper.push(q))hit=true;
        for(int i:grid[bin(q.z)*bins+bin(q.x)]){
            auto b=barriers[i];V v=q-nearest(q,b.a,b.b);
            float l=v.len(),limit=.29f+b.r;
            // At the far edge of the map, rounding a contact back to
            // world space can leave it just inside the next spawn test.
            // Keep a tenth of a millimetre on the walkable side.
            if(l<limit){q=q+v*((limit+.0001f-l)/max(l,.0001f));hit=true;}
        }
        for(int id:nearCars){
            const auto& c=fleet[id];
            V u=c.forward()*1.44f,delta=q-nearest(q,c.center()-u,c.center()+u);
            float d=delta.len();
            if(d<1.27f&&d>.0001f){q=q+delta*((1.27f-d)/d);hit=true;}
            // Include the swinging corners beyond the rounded bumper.
            V edge=c.fromBody(q);
            float distance=edge.len();
            if(distance<.30f&&distance>.0001f){q=q+edge*((.30f-distance)/distance);hit=true;}
        }
        // The circular limit can project a walker back into the end
        // of a rail. Recheck that contact even if the first pass was free.
        if(q.len()>radius){
            q=q.unit()*(radius-.0001f);
            clipped=hit=true;
        }
        if(!hit)break;
        // A round obstacle can push the walker back into the adjacent
        // wall. Allow more passes only for unresolved static contacts
        // or for the circular map boundary.
        if(k>=3&&!clipped&&clear(q,.29f))break;
    }

    for(int id:nearCars)if(fleet[id].fromBody(q).len()<.29f)return p;
    V check=q;
    if(live&&crowd->gate.portal->push(check)&&(q-check).len()>.001f)return p;
    const auto& visitor=crowd->aisle.shopper;
    if(live&&visitor.id>=0&&visitor.pose.separation(q)<-.00001f)return p;
    return clear(q,.29f)&&q.len()<=radius?q:p;
}
void World::load(){
    std::ifstream hills("assets/hills.dat",std::ios::binary);
    terrain.resize(641*641);distanceHills.resize(401*401);
    hills.read((char*)terrain.data(),terrain.size()*4);
    hills.read((char*)distanceHills.data(),distanceHills.size()*4);
    if(!hills)throw std::runtime_error("Cannot load assets/hills.dat");
    // The local file can also contain older road records. Always use
    // the shared road layer so both PCs see the same mobility edits.
    auto loadLayer=[&](const char* path,bool buildings){
        std::ifstream in(path);
        if(!in)throw std::runtime_error(std::string("Cannot read ")+path);
        size_t before=data.size();
        Feature f;
        while(in>>f.type){
            in>>f.id;
            if(f.type=='B')in>>f.levels>>f.use;
            if(f.type=='R')in>>f.width>>f.name;
            int n=0;in>>n;
            if(!in||n<(f.type=='B'?3:1)||n>10000)throw std::runtime_error("Invalid map feature");
            f.pts.resize(n);
            for(auto& v:f.pts)in>>v.x>>v.z;
            if(!in)throw std::runtime_error("Truncated map");
            if((f.type=='B')==buildings)data.push_back(std::move(f));
            f=Feature{};
        }
        if(data.size()==before)throw std::runtime_error(std::string("Empty map layer in ")+path);
    };
    localBuildings=std::filesystem::exists("assets/dongtan.map");
    if(localBuildings)loadLayer("assets/dongtan.map",true);
    loadLayer("assets/streets.map",false);
}
void World::select(V p,int level){
    int key=level*10000+int(floorf(p.x/64))+100*int(floorf(p.z/64));
    if(level<0)key=level*10000;
    active=&batches[key];active->detail=level;
    active->center={floorf(p.x/64)*64+32,floorf(p.z/64)*64+32};
}
void World::quad(P a,P b,P c,P d,Paint m,float du,float dv,float u0,float v0){
    P n=cross(b-a,d-a).unit();
    auto& q=*active;auto i=(uint32_t)q.vert.size();uint32_t col=m.code();
    if(!du)du=(b-a).len();if(!dv)dv=(d-a).len();
    // Centre only entry treads. Tree pits and vents retain their grate UVs.
    if(m.kind==Tread)u0-=du*.5f;
    q.vert.insert(q.vert.end(),{{a,n,{u0,v0},col},{b,n,{du+u0,v0},col},{c,n,{du+u0,dv+v0},col},{d,n,{u0,dv+v0},col}});
    // On slender timber uprights the grain follows the post. Keep the
    // narrow cross section inside one board of the existing timber map.
    if(m.kind==Wood&&du<.18f&&dv>du*3&&fabsf(d.y-a.y)>.9f*dv){
        float start=a.x*.31f+a.z*.47f;
        for(auto j=i;j<i+4;++j){
            V& uv=q.vert[j].uv;
            uv={start+uv.z,.135f+du*.5f-uv.x};
        }
    }
    q.idx.insert(q.idx.end(),{i,i+1,i+2,i,i+2,i+3});
}
void World::tri(P a,P b,P c,Paint m){
    P n=cross(b-a,c-a).unit();
    auto& q=*active;auto i=(uint32_t)q.vert.size();uint32_t col=m.code();
    q.vert.insert(q.vert.end(),{{a,n,{0,0},col},{b,n,{(b-a).len(),0},col},{c,n,{0,(c-a).len()},col}});
    q.idx.insert(q.idx.end(),{i,i+1,i+2});
}
void World::box(V p,V u,float w,float d,float y,float h,Paint m){
    V a=u*(w*.5f),b=u.left()*(d*.5f);
    V e[]={p-a-b,p+a-b,p+a+b,p-a+b};
    for(int i=0;i<4;i++){
        V x=e[i],z=e[(i+1)%4];quad({x,y},{z,y},{z,y+h},{x,y+h},m);
    }
    quad({e[0],y+h},{e[1],y+h},{e[2],y+h},{e[3],y+h},m);
    quad({e[3],y},{e[2],y},{e[1],y},{e[0],y},m);
}
void World::pole(P a,P b,float r,Paint m,int sides,float taper){
    P axis=(b-a).unit();
    P u=cross(axis,fabsf(axis.y)>.85f?P{0,0,1}:P{0,1,0}).unit()*r,v=cross(axis,u);
    P prev=u;
    for(int i=1;i<=sides;i++){
        float t=i*(2*pi/sides);P s=u*cosf(t)+v*sinf(t);
        quad(a+prev,a+s,b+s*taper,b+prev*taper,m,0,0,(i-1)*(s-prev).len());prev=s;
    }
}
void World::oval(P p,float w,float h,float d,Paint m,int sides,int rings){
    auto& q=*active;uint32_t start=(uint32_t)q.vert.size();
    for(int i=0;i<=rings;i++){
        float s=pi*(float(i)/rings-.5f);
        for(int j=0;j<sides;j++){
            float t=j*(2*pi/sides);P a={cosf(t)*cosf(s),sinf(s),sinf(t)*cosf(s)};
            float k=m.kind==Leaf?rand(.84f,1.16f):1;
            q.vert.push_back({p+P{a.x*w,a.y*h,a.z*d}*k,a,{t,s},m.code()});
            if(i==rings)continue;
            uint32_t x=start+i*sides+j,z=start+i*sides+(j+1)%sides;
            q.idx.insert(q.idx.end(),{x,x+sides,z,z,x+sides,z+sides});
        }
    }
}
void World::face(V p,V u,float w,float y,float h,Paint m){
    V a=p-u*(w*.5f),b=p+u*(w*.5f);
    quad({a,y},{b,y},{b,y+h},{a,y+h},m,m.kind>=Sign?1.f:0.f,m.kind>=Sign?1.f:0.f);
}
void World::roadMask(V a,V b,float r,int ch,float fade){
    constexpr float scale=maskN/1280.f;
    float e=r+fade;auto ix=[](float x){return clamp(int((x+640)*scale),0,maskN-1);};
    int x0=ix(min(a.x,b.x)-e),x1=ix(max(a.x,b.x)+e),z0=ix(min(a.z,b.z)-e),z1=ix(max(a.z,b.z)+e);
    for(int z=z0;z<=z1;z++)for(int x=x0;x<=x1;x++){
        V p={(x+.5f)/scale-640,(z+.5f)/scale-640};
        float d=(p-nearest(p,a,b)).len();
        auto& v=reinterpret_cast<uint8_t*>(&mask[z*maskN+x])[ch];
        v=max(v,(uint8_t)(255*clamp(.5f+(r-d)/fade,0.f,1.f)));
    }
}
Pixel World::pixel(V p)const {
    return mask[clamp(int((p.z+640)*(maskN/1280.f)),0,maskN-1)*maskN+clamp(int((p.x+640)*(maskN/1280.f)),0,maskN-1)];
}
void World::land(){
    auto patch=[&](int x,int z,int n,int stride,int size,const vector<float>& h){
        auto& b=*active;uint32_t start=(uint32_t)b.vert.size();
        auto get=[&](int a,int y){return h[clamp(y,0,size-1)*size+clamp(a,0,size-1)];};
        for(int j=z;j<=z+n;j++)for(int i=x;i<=x+n;i++){
            V p={float((i-size/2)*stride),float((j-size/2)*stride)};
            P norm=P{get(i-1,j)-get(i+1,j),float(2*stride),get(i,j-1)-get(i,j+1)}.unit();
            b.vert.push_back({{p,get(i,j)},norm,p,Paint{0xffffff,Ground}.code()});
            if(i==x+n||j==z+n||(size==401&&i>=180&&i<220&&j>=180&&j<220))continue;
            uint32_t q=start+(j-z)*(n+1)+i-x;
            b.idx.insert(b.idx.end(),{q,q+n+1,q+1,q+1,q+n+1,q+n+2});
        }
    };
    // Partition the 12.8 km backdrop for frustum culling. Grid coordinates
    // and boundary normals stay identical, including the seam with the city.
    for(int z=0;z<400;z+=40)for(int x=0;x<400;x+=40){
        active=&batches[-20000-z*10-x/40];active->detail=-1;
        active->center={32.f*(x-180),32.f*(z-180)};
        patch(x,z,40,32,401,distanceHills);
    }
    for(int z=0;z<640;z+=32)for(int x=0;x<640;x+=32){
        select({x*2.f-608,z*2.f-608});patch(x,z,32,2,641,terrain);
    }
    // Seal the transition between the 2 m village and 32 m distant grid.
    select({},-1);
    for(int k=0;k<4;k++)for(int j=-640;j<640;j+=32){
        V u=dir(k*pi/2),v=u.left()*640,a=v+u*float(j),b=a+u*32;
        for(int s=0;s<32;s+=2){
            V x=a+u*float(s),y=x+u*2;
            float y0=ground(a),dh=(ground(b)-y0)/32;
            quad({x,ground(x)},{y,ground(y)},{y,y0+dh*(s+2)},{x,y0+dh*s},{0x526048});
        }
    }
}
void World::build(){
    load();mask.resize(maskN*maskN);
    std::ifstream in("assets/district.bin",std::ios::binary);
    vector<unsigned char> map(mask.size());
    if(!in.read((char*)map.data(),map.size()))throw std::runtime_error("Invalid street mask");
    for(size_t i=0;i<map.size();++i){mask[i].asphalt=map[i]==2?255:0;mask[i].path=map[i]==1?255:0;}
    places::prepareBuildings(*this);
    land();roads();
    for(const auto& f:data)if(f.type=='B'){
        if(buildings::role(f)==buildings::Role::Apartment)apartment(f);
        else house(f);
    }
    // Preserve generation order. Collision checks and the seeded RNG use prior placements.
    utilities();parkedVehicles();streetFurniture();entranceParking();entranceObjects();
    streetTrees();median();landscape();sidewalks();cameras();speedLimits();
    crowns();motorPool();terraces();parkland();
    auto entries=places::pilotDoors(*this);
    auto south=places::southDoors(*this);
    entries.insert(entries.end(),south.begin(),south.end());
    crowd->plan(*this,entries);
    for(auto& [key,b]:batches)for(auto& v:b.vert){
        P p=v.p;b.lo={min(b.lo.x,p.x),min(b.lo.y,p.y),min(b.lo.z,p.z)};
        b.hi={max(b.hi.x,p.x),max(b.hi.y,p.y),max(b.hi.z,p.z)};
    }
}
}
