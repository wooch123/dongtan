#include "trim.hpp"
namespace village {
void World::car(V p,V u,uint32_t color,bool van){
    select(p,1);
    int model=van?(color==0x393a42?4:2):color==0x444850?1:color==0xf4f3ed?3:
        (color&255)<105?1:(color&255)>231?5:0;
    const float heights[]={1.47f,1.48f,1.78f,1.46f,1.72f,1.76f};
    vehicle(p,u,model,4.61f,2.f,heights[model],color);
}
void World::vehicle(V p,V u,int model,float length,float width,float height,uint32_t color,bool moving){
    auto previous=active;
    if(!moving){
        // Give each parked model its own bounds instead of submitting the
        // entire 64 m block when only a small part of it is in view.
        active=&batches[500000+parkedCount++];
        active->center=p;active->detail=1;active->parked=true;
    }
    // Body assets have separate cross-car, height, and longitudinal axes, in unit bounds.
    struct Point {P pos,n;V uv;};
    struct Body {vector<Point> vertices;vector<uint32_t> idx;};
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
    }
    u=u.unit();V v=u.left();
    float y=moving?0.f:ground(p);
    uint32_t start=(uint32_t)active->vert.size();
    for(const auto& src:body.vertices){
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
    mobility::trim(*this,p,u,model,length,y,moving?301+model:parkedCount);
    if(moving)return;
    mobility::seatOnGround(*this,start,p,u,model<6?1.4f:length*.31f,model<6?.78f:.08f);
    active=previous;
    if(model>=6){
        float w=width*.36f;
        V edge=u*(length*.383f);
        block(p-edge,p+edge,w);
        roadMask(p-edge,p+edge,w,2,w+.48f);
        return;
    }
    solid(p,u,4.53f,1.91f);
    roadMask(p-u*1.45f,p+u*1.45f,.92f,2,1.17f);
    for(float a:{-1.37f,1.37f})for(float b:{-.82f,.82f})
        roadMask(p+u*a+v*b,p+u*a+v*b,.2f,2,.62f);
}
}
