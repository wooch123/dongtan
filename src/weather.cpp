#include "draw.hpp"

namespace village {
// A local snow surface at 32 texels per metre follows the observer. It is
// shifted on an integer texel grid, so old steps do not swim when the camera moves.
void Renderer::imprints(const World& w,const Player& pl,float time){
    if(pl.weather!=2){lastSnow=-1;return;}
    constexpr int side=traceSize, density=32;
    constexpr float span=float(side)/density;
    if(!trackTexture){
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width=desc.Height=side;
        desc.ArraySize=desc.MipLevels=desc.SampleDesc.Count=1;
        desc.Format=DXGI_FORMAT_R8_UNORM;
        desc.BindFlags=D3D11_BIND_SHADER_RESOURCE;
        if(FAILED(device->CreateTexture2D(&desc,nullptr,&trackTexture))||
           FAILED(device->CreateShaderResourceView(trackTexture.Get(),nullptr,&trackMap)))throw std::runtime_error("Snow surface allocation failed");
        powder.resize(size_t(side)*side);
    }
    V p=pl.p;
    bool restart=lastSnow<0||time<lastSnow||time-lastSnow>.9f||(p-snowAt).len()>span*.58f;
    bool dirty=restart;
    if(restart){
        std::fill(powder.begin(),powder.end(),0);
        snowAt=p;strideAt=pl.stride;fillTime=time;
    }else if((p-snowAt).len()>7.5f){
        int dx=lroundf((p.x-snowAt.x)*density),dz=lroundf((p.z-snowAt.z)*density);
        vector<unsigned char> moved(powder.size());
        for(int z=max(0,-dz);z<side-max(dz,0);z++)
            memcpy(&moved[z*side+max(0,-dx)],&powder[(z+dz)*side+max(0,dx)],side-abs(dx));
        powder.swap(moved);snowAt=snowAt+V{float(dx)/density,float(dz)/density};dirty=true;
    }
    frame.traceArea={snowAt.x,snowAt.z,1.f/span,1.f/side};
    if(time-fillTime>.45f){
        for(auto& pressure:powder)pressure=pressure>4?pressure-4:0;
        fillTime=time;dirty=true;
    }
    if(pl.stride<strideAt)strideAt=pl.stride;
    float stride=pl.speed>2.15f?4.62f:3.96f;
    if(pl.stride-strideAt>=stride){
        V dir=pl.velocity.unit();if(dir.len()<.6f)dir=pl.forward();
        sideStep=!sideStep;
        steps.push_back({p+dir*.093f+dir.left()*(sideStep?.107f:-.107f),dir,1});
        strideAt=pl.stride;
    }
    auto stamp=[&](V q,V u,bool tyre,float strength){
        V at=(q-snowAt)*float(density)+V{side*.5f,side*.5f};
        int x0=int(at.x),z0=int(at.z);
        if(x0<9||z0<9||x0>=side-9||z0>=side-9)return;
        for(int z=z0-8;z<=z0+8;z++)for(int x=x0-8;x<=x0+8;x++){
            V delta=V{x+.5f-at.x,z+.5f-at.z}*(1.f/density);
            float a=dot(u,delta),r=fabsf(cross(u,delta));
            float pressure;
            if(tyre){
                float alpha=clamp((.138f-r)*45,0.f,1.f)*clamp((.21f-fabsf(a))*18,0.f,1.f);
                float tread=(fabsf(r-.055f)<.012f?.69f:1);
                pressure=tread*alpha;
            }else{
                float round=max(0.f,fabsf(a)-.084f);
                float radius=a>0?.065f:.05f;
                pressure=clamp((radius-sqrtf(round*round+r*r))*59,0.f,1.f);
                if(fabsf(a+.034f)<.014f)pressure*=.45f;
                if(fabsf(a-.064f)<.011f)pressure*=.82f;
            }
            auto& value=powder[z*side+x];
            value=max(value,(unsigned char)(pressure*strength*255));
        }
        dirty=true;
    };
    if(lastSnow!=time||restart){
        for(auto& heel:steps)stamp(heel.p,heel.u,false,heel.weight);
        if(w.live)for(auto& car:w.fleet){
            if(car.hidden||(car.center()-p).len()>27)continue;
            V u=car.reversing()?-car.forward():car.forward();
            for(float side:{1.f,-1.f}){
                V q=car.center()+u.left()*(side*.729f);
                float amount=restart?min(8.f,car.travel):min(.93f,car.speed*max(0.f,time-lastSnow));
                for(float t=0;t<=amount+.178f;t+=.185f)
                    stamp(q+u*(1.43f-t),u,true,.91f);
                stamp(q-u*1.43f,u,true,.93f);
            }
        }
    }
    lastSnow=time;
    if(dirty){
        ID3D11ShaderResourceView* clear=nullptr;
        ctx->PSSetShaderResources(28,1,&clear);
        ctx->UpdateSubresource(trackTexture.Get(),0,nullptr,powder.data(),side,0);
    }
    ctx->PSSetShaderResources(28,1,trackMap.GetAddressOf());
}
}
