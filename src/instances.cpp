#include "draw.hpp"
#include "mobility/crowd.hpp"
#include <cstring>
namespace village {
void Renderer::companions(const World& w,V camera,int pass,const XMFLOAT4* planes){
    const bool shadowPass=pass==1||pass==2||pass==4||pass==5;
    // When the existing adaptive controller has already reached 70%,
    // use the resident lower-detail meshes sooner. Keep draw distances,
    // traffic, visibility tests and the immutable sun maps unchanged.
    bool reducedView=reducedGeometry()&&pass!=2&&pass!=4;
    float treeFull=reducedView?24.f:economy?37.f:72.f;
    float treeCoarse=reducedView?43.f:economy?65.f:108.f;
    float carCoarse=reducedView?24.f:economy?34.f:67.f;
    // CPU culling runs per tree, but draw calls are batched per species and LOD.
    constexpr int maxModels=44;
    std::array<vector<Pose>,maxModels> queue;
    auto inside=[&](P p,float radius){
        for(int k=0;k<6;k++){
            auto a=planes[k];
            if(p.x*a.x+p.y*a.y+p.z*a.z+a.w < -radius*sqrtf(a.x*a.x+a.y*a.y+a.z*a.z))return false;
        }
        return true;
    };
    if(pass!=5)for(auto& plant:w.grove){
        auto& pose=plant.pose;
        float d=(pose.p.flat()-camera).len();
        if(!shadowPass&&d>(pass==3?145.f:327.f))continue;
        if(!inside(pose.p+pose.y*.51f,.75f*pose.y.y))continue;
        bool full=(pass==0||pass==1)&&d<treeFull;
        bool distant=!full&&d>treeCoarse;
        queue[plant.index+(full?0:1)+(distant?16:0)].push_back(pose);
    }
    if(pass==5||(!shadowPass&&frame.pass.x!=1.f)){
        using mobility::Portal;
        w.crowd->garage.render(w,camera,queue.data());
        const auto& gate=*w.crowd->gate.portal;
        for(const auto* arm:{&gate.in,&gate.out}){
            if((arm->base-camera).len()>140)continue;
            auto m=arm->pose(w.live);
            if(inside(m.p+m.x*1.5f,1.7f))queue[Portal::model].push_back(m);
            if(inside(arm->indicator.p,.4f)){
                int symbol=!w.live||arm->angle>=.999f?Portal::go:Portal::stop;
                queue[symbol].push_back(arm->indicator);
            }
        }
        if(w.live)for(auto& c:w.fleet){
            if(c.hidden||(c.center()-camera).len()>(pass?106.f:economy?131.f:192.f))continue;
            bool distant=(c.center()-camera).len()>carCoarse;
            if(!inside(c.pose.p+P{0,.81f,0},3.16f))continue;
            const auto& shop=w.crowd->aisle.shopper;
            if(shop.id==c.id&&shop.pose.angle>.001f&&!distant){
                // Use the same basis in the colour, reflection and depth passes.
                // Rotate about the actual front hinge in the car's banked frame.
                int cabin=mobility::cabinMesh(c.model);
                queue[cabin].push_back(c.pose);
                Pose m=c.pose;
                float co=cosf(shop.pose.angle),si=sinf(shop.pose.angle);
                m.x=c.pose.x*co-c.pose.z*si;
                m.z=c.pose.x*si+c.pose.z*co;
                m.p=m.p+(c.pose.x-m.x)*mobility::hinge.x+(c.pose.z-m.z)*mobility::hinge.z;
                queue[cabin+1].push_back(m);
            }else queue[4+c.model+(distant?16:0)].push_back(c.pose);
        }
    }
    size_t count=0;
    for(auto& v:queue)count+=v.size();
    if(!count)return;
    if(count>maxInstances)throw std::runtime_error("Instance buffer overflow");
    D3D11_MAPPED_SUBRESOURCE dst{};
    if(FAILED(ctx->Map(transforms.Get(),0,D3D11_MAP_WRITE_DISCARD,0,&dst)))
        throw std::runtime_error("Cannot stream scene transforms");
    auto cursor=static_cast<Pose*>(dst.pData);
    for(auto& v:queue)if(!v.empty()){
        memcpy(cursor,v.data(),v.size()*sizeof(Pose));cursor+=v.size();
    }
    ctx->Unmap(transforms.Get(),0);
    UINT stride=sizeof(Pose),offset=0,first=0;
    ctx->IASetVertexBuffers(1,1,transforms.GetAddressOf(),&stride,&offset);
    ctx->IASetInputLayout(instances.Get());
    ctx->VSSetShader(shadowPass?instanceShadow.Get():instanceVS.Get(),nullptr,0);
    for(int i=0;i<maxModels;i++)if(!queue[i].empty()){
        int model=i>=32?i:i%16;
        const auto& mesh=w.batches.at(templatesBase+model);
        if(!shadowPass)bindMaterial(model<4?Plants:Objects,pass==0);
        bool reduced=i>=16&&i<32&&mesh.coarseCount;
        UINT indices=reduced?mesh.coarseCount:mesh.count;
        if(!pass)work.instanceTriangles+=indices/3*UINT(queue[i].size());
        geometry.draw(ctx.Get(),indices,reduced?mesh.coarseFirst:mesh.first,UINT(queue[i].size()),first);
        first+=UINT(queue[i].size());
    }
    ctx->IASetInputLayout(layout.Get());
    ctx->VSSetShader(shadowPass?shadow.Get():vs.Get(),nullptr,0);
}
}
