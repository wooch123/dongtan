#include "market.hpp"

namespace village::mobility::market {
Lane::Lane(const World& w):active(w.localBuildings){
    auto& line=w.find(1081).pts;
    base=district::line(line[line.size()-2],line.back());
    passage=along(w.find(1449).pts.back());
    exitStation=along(line.back())-13.92f;
}
float Lane::lip(V p)const{
    if(!active)return .122f;
    auto zebra=along(p)>west?exit():walk();
    V diff=p-zebra.r.p;
    if(fabsf(fabsf(dot(diff,base.u.left()))-zebra.half)>.6f)return .122f;
    return .008f+.114f*clamp((fabsf(dot(diff,base.u))-zebra.width*.5f-.41f)/1.06f,0.f,1.f);
}
bool Lane::blocks(V p,float reach)const{
    return active&&fabsf(along(p)-passage)<walk().width*.5f+reach+1.45f&&
           fabsf(dot(p-center(passage),base.u.left()))<half+1;
}

// Refit the two long kerbs together. Work in road station and signed
// transverse distance, leaving the existing corner arcs untouched.
void adjust(World& w){
    if(!w.localBuildings)return;
    Lane lane(w);
    struct Edge {
        vector<V>* line=nullptr;
        size_t index=0;
        float start=0,end=0;
        float offset(float x)const{
            float outer=copysignf(Lane::half,start);
            return start+(outer-start)*clamp((x-Lane::east)/17,0.f,1.f)
                   +(end-outer)*clamp((x-121)/(Lane::west-121),0.f,1.f)-Lane::shift(x);
        }
    };
    Edge edges[2];
    for(auto& f:w.data)if(f.type=='C'&&(f.id==1597||f.id==1596)){
        int n=f.id==1597?0:1;
        for(size_t j=1;j<f.pts.size();++j){
            V a=f.pts[j-1],b=f.pts[j];
            float l=lane.along(a),r=lane.along(b);
            if(min(l,r)>Lane::east||max(l,r)<Lane::west)continue;
            auto measure=[&](float x){return dot(a+(b-a)*((x-l)/(r-l))-lane.base.p,lane.base.u.left());};
            float from=measure(Lane::east),to=measure(Lane::west);
            if(fabsf(from-(n?3.3f:-3.3f))>.7f||fabsf(to-from)>.7f)continue;
            edges[n]={&f.pts,j,from,to};
            break;
        }
    }
    if(!edges[0].line||!edges[1].line)return;
    constexpr float knots[]={Lane::east,27,70,92,121,Lane::west};
    for(auto& e:edges){
        auto& path=*e.line;
        vector<V> detail;
        for(float x:knots)detail.push_back(lane.base.at(x,e.offset(x)));
        if(lane.along(path[e.index])<Lane::east)std::reverse(detail.begin(),detail.end());
        path.insert(path.begin()+e.index,detail.begin(),detail.end());
    }
    // The old south edge was asphalt without paving underneath. Reclaim
    // this strip as footway, including the gap between adjacent drives.
    constexpr float scale=maskN/1280.f;
    auto pixel=[](float p){return clamp(int((p+640)*(maskN/1280.f)),0,maskN-1);};
    V a=lane.base.at(Lane::east),b=lane.base.at(Lane::west);
    for(int j=pixel(min(a.z,b.z)-7);j<=pixel(max(a.z,b.z)+7);j++)
        for(int i=pixel(min(a.x,b.x)-7);i<=pixel(max(a.x,b.x)+7);i++){
            V q={(i+.5f)/scale-640,(j+.5f)/scale-640};
            float x=lane.along(q),s=dot(q-lane.base.p,lane.base.u.left());
            if(x<Lane::east||x>Lane::west||fabsf(s)>6.6f)continue;
            float inside=min(s-edges[0].offset(x),edges[1].offset(x)-s);
            auto& pixel=w.mask[j*maskN+i];
            if(inside<.32f&&inside>-3.6f)pixel.path=255;
            pixel.asphalt=uint8_t(255*clamp(.5f+scale*inside,0.f,1.f));
        }
}

namespace {
// Last crossing before Dongtan Banseok-ro. The stop bar spans the
// one-way street. Two posts on the corner protect the tactile paving.
void corner(World& w,const Lane& lane){
    auto z=lane.exit();
    auto r=z.r;
    for(int k=-4;k<=4;k++)
        w.marking(r.at(-z.width*.5f,k*.7f),r.at(z.width*.5f,k*.7f),.344f,district::ivory);
    w.marking(r.at(-3.2f,-3.05f),r.at(-3.2f,3.05f),.34f,district::ivory);
    for(float s:{-1.f,1.f}){
        for(int i=-3;i<3;i++){
            V p=r.at((i+.5f)*.6f,s*(z.half+.56f));
            auto pt=[&](float x,float y){
                V q=p+r.u*x+r.u.left()*y;
                return P{q,w.ground(q)+.023f};
            };
            w.select(p,1);
            w.quad(pt(-.3f,.3f),pt(.3f,.3f),pt(.3f,-.3f),pt(-.3f,-.3f),{0xe2b348,Tactile},.6f,.6f);
        }
        for(float x:{-2.14f,2.12f}){
            V p=r.at(x,s*(z.half+.84f));
            if(w.pixel(p).asphalt||!w.clear(p,.39f))continue;
            float y=w.ground(p);
            w.select(p,1);
            w.pole({p,y},{p,y+.72f},.068f,{0x262729,Steel},8);
            w.pole({p,y+.66f},{p,y+.708f},.071f,{0xccc7b4,Metal},8);
            w.block(p,p,.07f);
        }
    }
}

// The yellow box by Enterprime carries the white pavement legend
// 여성안심. Draw the four syllables facing westbound drivers.
void safetyMark(World& w,Axis r){
    auto at=[&](float x,float y){return r.at(y,-x);};
    auto stroke=[&](float x,float y,float a,float b){
        w.marking(at(x,y),at(a,b),.054f,district::ivory);
    };
    auto ring=[&](float x,float y,float rx,float ry){
        for(int i=0;i<14;i++){
            V a=dir(2*pi*i/14),b=dir(2*pi*(i+1)/14);
            stroke(x+rx*a.x,y+ry*a.z,x+rx*b.x,y+ry*b.z);
        }
    };
    for(float s:{1.f,-1.f}){
        w.marking(at(-1.22f,s*1.04f),at(1.22f,s*1.04f),.074f,district::amber);
        w.marking(at(s*1.22f,-1.04f),at(s*1.22f,1.04f),.074f,district::amber);
    }
    ring(-.945f,0,.115f,.67f);
    stroke(-.655f,-.73f,-.655f,.73f);
    for(float y:{-.31f,.31f})stroke(-.816f,y,-.655f,y);
    stroke(-.36f,.73f,-.50f,.01f);stroke(-.38f,.58f,-.244f,.03f);
    stroke(-.102f,.74f,-.102f,-.022f);stroke(-.262f,.39f,-.102f,.39f);
    ring(-.28f,-.42f,.173f,.27f);
    ring(.192f,.35f,.117f,.35f);
    stroke(.426f,.74f,.426f,-.29f);stroke(.426f,.27f,.535f,.27f);
    stroke(.132f,-.208f,.132f,-.68f);stroke(.132f,-.68f,.451f,-.68f);
    stroke(.757f,.73f,.62f,.017f);stroke(.72f,.57f,.892f,.027f);
    stroke(1.032f,.74f,1.032f,.01f);
    for(float x:{.672f,1.028f})stroke(x,-.151f,x,-.684f);
    for(float y:{-.151f,-.684f})stroke(.672f,y,1.028f,y);
}
}

// A grey and cream tiled passage with a yellow guidance strip. Flexible
// bollards guard its two outside edges, leaving the middle unobstructed.
void landings(World& w,const Lane& lane){
    corner(w,lane);
    safetyMark(w,lane.at(126.6f));
    auto r=lane.walk().r;
    for(float side:{-1.f,1.f}){
        auto at=[&](float x,float z){return r.at(x,side*(lane.half+z));};
        auto tile=[&](float x,float z,float width,float depth,Paint paint,float h){
            auto pt=[&](float a,float b){
                V p=at(x+width*a,z+side*depth*b);
                return P{p,w.ground(p)+h};
            };
            w.select(at(x,z),1);
            w.quad(pt(-.5f,-.5f),pt(.5f,-.5f),pt(.5f,.5f),pt(-.5f,.5f),paint,width,depth);
        };
        for(int i=-5;i<=5;i++){
            for(int j=0;j<16;j++){
                bool accent=j%4==0||(j%4==2&&i%2==0);
                tile(i*.68f,.47f+.665f*j,.68f,.665f,{accent?0x8c8884u:0xc4bbadu,Granite},.018f);
            }
            tile(i*.68f,1.64f,.68f,.31f,{0xe7b54d,Guide},.029f);
        }
        for(int j=0;j<15;j++){
            float z=2.1f+.59f*j;
            tile(0,z,.31f,.59f,{0xe4b248,Guide},.025f);
        }
        for(float x:{-2.42f,2.42f}){
            V p=at(x,.65f);
            if(!w.clear(p,.41f))continue;
            w.select(p,1);
            float y=w.ground(p);
            w.pole({p,y},{p,y+.82f},.074f,{0x343639,Metal},8);
            for(float h:{.58f,.68f})w.pole({p,y+h},{p,y+h+.04f},.076f,{0xe1b147,Metal},8);
            w.block(p,p,.075f);
        }
    }
}
}
