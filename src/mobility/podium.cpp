#include "estate.hpp"

namespace village::mobility {
namespace {
bool inside(V p,const Feature& f){
    bool in=false;
    V a=f.pts.back();
    for(V b:f.pts){
        if((a.z>p.z)!=(b.z>p.z)&&p.x<a.x+(b.x-a.x)*(p.z-a.z)/(b.z-a.z))in=!in;
        a=b;
    }
    return in;
}
// Reject even narrow re-entrant corners by clipping the actual perimeter
// against a padded oriented rectangle. Checking only four corners is unsafe.
bool supported(const Feature& f,const Pad& pad){
    if(!inside(pad.p,f))return false;
    auto local=[&](V p){return V{dot(p-pad.p,pad.u),cross(pad.u,p-pad.p)};};
    V a=local(f.pts.back());
    for(V pt:f.pts){
        V b=local(pt);float lo=0,hi=1;
        auto clip=[&](float x,float dx,float half){
            if(fabsf(dx)<.0001f)return fabsf(x)<=half;
            float l=(-half-x)/dx,r=(half-x)/dx;
            lo=max(lo,min(l,r));hi=min(hi,max(l,r));
            return hi>=lo;
        };
        if(clip(a.x,b.x-a.x,pad.width*.5f+1.21f)&&clip(a.z,b.z-a.z,pad.depth*.5f+1.21f))return false;
        a=b;
    }
    return true;
}
}
vector<Pad> towerPads(const Feature& f){
    V u{1,0},a=f.pts.back();
    float longest=0;
    for(V b:f.pts){
        if((b-a).len()>longest){longest=(b-a).len();u=(b-a).unit();}
        a=b;
    }
    if(u.x<0)u=-u;
    V v=u.left();
    float l=1e6f,r=-l,b=l,t=r;
    for(V p:f.pts){
        l=min(l,dot(u,p));r=max(r,dot(u,p));b=min(b,dot(v,p));t=max(t,dot(v,p));
    }
    bool twin=f.id==15||f.id==43||f.id==58;
    vector<Pad> pads;
    for(int j=0;j<1+int(twin);j++){
        float target=l+(r-l)*(twin?(j?.735f:.265f):.5f);
        float width=f.id==1?34.f:f.id==4?33.f:twin?23.f:26.f;
        float depth=twin?(j?19.f:24.f):f.id==4?14.f:15.f;
        Pad best{};float score=-1e9f;
        for(float x=l+4;x<r-3;x+=1.25f)for(float z=b+3;z<t-3;z+=1.25f){
            for(int k=0;k<12;k++){
                float w=width*(1-.049f*k),d=depth*(1-.058f*k);
                if(!pads.empty()&&fabsf(dot(pads[0].p,u)-x)<(pads[0].width+w)*.5f+6)continue;
                float value=w*d-1.4f*fabsf(x-target)-fabsf(z-(b+t)*.5f);
                if(value<=score)break;
                Pad p{u*x+v*z,u,w,d,(f.id==15&&j)?min(f.levels,29):f.levels};
                if(!supported(f,p))continue;
                best=p;score=value;break;
            }
        }
        if(best.width>0)pads.push_back(best);
    }
    return pads;
}
}
