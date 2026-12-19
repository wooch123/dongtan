#include "market.hpp"

namespace village::mobility::market {
Lane::Lane(const World& w):active(w.localBuildings){
    auto& line=w.find(1081).pts;
    base=district::line(line[line.size()-2],line.back());
    passage=along(w.find(1449).pts.back());
}
float Lane::lip(V p)const{
    if(!active)return .122f;
    auto zebra=walk();
    V diff=p-zebra.r.p;
    if(fabsf(fabsf(dot(diff,base.u.left()))-half)>.6f)return .122f;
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

// A grey and cream tiled passage with a yellow guidance strip. Flexible
// bollards guard its two outside edges, leaving the middle unobstructed.
void landings(World& w,const Lane& lane){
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
