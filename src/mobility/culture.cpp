#include "culture.hpp"
#include "frontage.hpp"

namespace village::mobility::culture {
namespace {
// Geosan and Dongjin occupy more of the west side than the old road
// mask allowed. The first and last kerb points remain the map's own.
constexpr Section profile[]={
    {5.2f,-4.39f,4.43f},{16,-4.44f,4.26f},{25,-4.16f,4.12f},
    {31,-3.69f,4.11f},{38,-2.59f,4.25f},{46,-2.12f,4.58f},
    {62,-1.65f,4.98f},{76,-1.33f,5.32f},{82,-1.19f,5.48f},
    {84,-1.27f,5.42f},{88,-2.40f,4.79f},{90.5f,-3.69f,4.27f}
};
}
Street::Street(const World& w){
    const auto& pts=w.find(1069).pts;
    axis=district::line(pts[4],pts.back());
    length=along(pts.back());
}
Section Street::section(float s)const{
    auto a=profile[0];
    for(auto b:profile){
        if(s<=b.s){
            if(s<=a.s)return a;
            float t=(s-a.s)/(b.s-a.s);
            return {s,a.west+(b.west-a.west)*t,a.east+(b.east-a.east)*t};
        }
        a=b;
    }
    return a;
}

void Street::lanes(vector<V>& route,float sign)const{
    // Motor pool paths start at the southern junction and point north.
    auto it=route.erase(route.begin()+1);
    vector<V> points;
    for(auto k:profile)points.push_back(at(k.s,k.track(sign)));
    route.insert(it,points.rbegin(),points.rend());
}

void align(World& w){
    if(!w.localBuildings)return;
    Street road(w);
    for(auto& f:w.data){
        // Replace only the long straight sections between the two
        // corner returns. Keep the end vertices for adjoining streets.
        auto& path=f.pts;
        if(f.type=='C'&&(f.id==1590||f.id==1595)){
            bool east=f.id==1590;
            auto i=std::find_if(path.begin(),path.end(),[&](V p){
                return fabsf(road.along(p)-47.8f)<.3f&&
                       fabsf(road.across(p)-(east?3.95f:-4.74f))<.3f;
            });
            if(i==path.end())continue;
            vector<V> detail;
            for(auto k:profile)if(k.s>6&&(k.s<90||!east))detail.push_back(road.at(k.s,east?k.east:k.west));
            if(!east)std::reverse(detail.begin(),detail.end());
            path.insert(path.erase(i),detail.begin(),detail.end());
        }else if(f.type=='F'&&(f.id==1468||f.id==1453)&&path.size()>1){
            bool east=f.id==1453;
            auto i=east?path.begin():path.end()-2;
            float start=road.along(*i),end=road.along(*(i+1));
            vector<V> detail;
            for(auto k:profile)if(k.s>min(start,end)+1&&k.s<max(start,end)-1)
                detail.push_back(road.at(k.s,east?k.east+1.74f:k.west-1.48f));
            if(east)std::reverse(detail.begin(),detail.end());
            else path.back()=road.at(end,-5.78f);
            path.insert(i+1,detail.begin(),detail.end());
        }else if(f.type=='R'&&f.id==1069){
            vector<V> centre;
            for(auto k:profile)centre.push_back(road.at(k.s,k.middle()));
            path.insert(path.erase(path.begin()+5),centre.begin(),centre.end());
        }
    }
    constexpr float scale=maskN/1280.f;
    auto texel=[](float a){return clamp(int((a+640)*scale),0,maskN-1);};
    V a=road.axis.p,b=road.at(road.length,0);
    for(int j=texel(b.z);j<=texel(a.z);++j)for(int i=texel(a.x-10);i<=texel(b.x+10);++i){
        V p{(i+.5f)/scale-640,(j+.5f)/scale-640};
        float s=road.along(p),x=road.across(p);
        if(s<profile[0].s||s>profile[std::size(profile)-1].s||fabsf(x)>9.5f)continue;
        auto k=road.section(s);
        float inside=min(x-k.west,k.east-x);
        auto& m=w.mask[j*maskN+i];
        if(inside>-4.3f){
            m.asphalt=uint8_t(255*clamp(.5f+scale*inside,0.f,1.f));
            if(inside<.38f)m.path=255;
        }
    }
}

// The yellow curb line breaks at garage approaches. Both of the Blue
// crossings on the opposite side are projected onto the new road edge.
void paving(World& w){
    if(!w.localBuildings)return;
    Street road(w);
    auto drives=frontage::locate(w);
    auto landing=[&](V p){
        for(auto& d:drives){
            float x=dot(p-d.door,d.u);
            if(d.style==frontage::Style::Blue&&fabsf(x-frontage::blueSide)<3.74f)x=frontage::blueSide;
            else if(fabsf(x)>d.half+.5f)continue;
            if((p-d.at(x,0)).len()<4.12f)return true;
        }
        return false;
    };
    // One yellow centre line on this two-way street. Set out the
    // narrow grey walk, outer gutter and yellow guidance tiles from
    // the same kerb that the collision and accessibility probes use.
    for(float s=9.5f;s<90;s+=.5f){
        auto a=road.section(s),b=road.section(s+.5f);
        w.marking(road.at(s,a.middle()),road.at(s+.5f,b.middle()),.143f,district::amber);
        V p=road.at(s,a.west),q=road.at(s+.5f,b.west);
        V n=road.axis.u.left();
        if(!landing((p+q)*.5f)){
            w.marking(p+n*.36f,q+n*.36f,.111f,district::amber);
            auto strip=[&](float l,float r,Paint mat,float h){
                auto v=[&](V o,float x){V v=o-n*x;return P{v,w.ground(v)+h};};
                w.select(p,1);
                w.quad(v(p,l),v(q,l),v(q,r),v(p,r),mat,.5f,r-l,s,l);
            };
            float back=2.28f+.44f*clamp((s-31)*.145f,0.f,1.f);
            strip(.118f,.41f,{0x9a9185,Granite},.012f);
            strip(.41f,back,{0x9b9793,BrickGrey},.011f);
            strip(back-.38f,back-.08f,{0xe8bc50,Guide},.022f);
        }
        V e=road.at(s,a.east),f=road.at(s+.5f,b.east);
        if(!landing((e+f)*.5f))w.marking(e-n*.36f,f-n*.36f,.111f,district::amber);
    }
    // Two covers and a warning diamond ahead of the southern junction.
    auto nearEdge=[&](float s,float offset){return road.at(s,road.section(s).west+offset);};
    for(float s:{75.35f,76.4f}){
        V p=nearEdge(s,s<76?.76f:.62f);
        w.select(p,1);
        float y=w.ground(p);
        w.pole({p,y-.019f},{p,y+.020f},.317f,{0x635e59,Cover},18);
    }
    for(float s:{46.7f,52.2f}){
        V p=nearEdge(s,.236f);
        w.select(p,1);
        w.box(p,road.axis.u,.63f,.269f,w.ground(p)-.009f,.047f,{0x514d47,Grate});
    }
    V mid=nearEdge(68.6f,1.64f);
    for(float x:{-1.f,1.f})for(float y:{-1.f,1.f})
        w.marking(mid+road.axis.u*(1.74f*x),mid+road.axis.u.left()*(.57f*y),.13f,district::ivory);
}
}
