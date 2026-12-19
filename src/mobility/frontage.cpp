#include "frontage.hpp"

namespace village::mobility::frontage {
namespace {
struct Opening { int id,edge,curb; float fraction,width; };
// Dongtan Munhwa Center-ro, looking from the road towards the shops.
// Measure both portals separately to preserve their different setbacks.
constexpr Opening observed[]={
    {53,0,1595,.875f,5.4f},
    {50,0,1595,.10f,5.5f},
    // One-way lane. The north-facing edges run from east to west.
    {41,2,1595,.89f,5.6f},
    {47,2,1595,.12f,5.6f},
    {34,0,1596,.87f,3.5f},
    {32,0,1596,.13f,3.5f},
    {39,0,1596,.72f,4.35f}
};
const Feature* feature(const World& w,char type,int id){
    for(auto& f:w.data)if(f.type==type&&f.id==id)return &f;
    return nullptr;
}
}
vector<Drive> locate(const World& w){
    vector<Drive> sites;
    if(!w.localBuildings)return sites;
    for(auto s:observed){
        auto building=feature(w,'B',s.id),curb=feature(w,'C',s.curb);
        if(!building||!curb||s.edge>=int(building->pts.size()))continue;
        auto& wall=building->pts;
        V a=s.edge?wall[s.edge-1]:wall.back(),b=wall[s.edge];
        V p=a+(b-a)*s.fraction,u=(b-a).unit(),out=-u.left();
        float lo=dot(a-p,u),hi=dot(b-p,u);
        if(min(-lo,hi)<s.width*.5f)continue;
        float dist=24,grade=0;
        for(size_t i=1;i<curb->pts.size();++i){
            V start=curb->pts[i-1],edge=curb->pts[i]-start;
            float along=dot(u,edge);
            if(fabsf(along)<.86f*edge.len()||fabsf(along)<.001f)continue;
            float t=dot(p-start,u)/along;
            if(t<0||t>1)continue;
            float span=dot(start+edge*t-p,out);
            if(span>=2.6f&&span<dist){dist=span;grade=dot(edge,out)/along;}
        }
        if(dist<24)sites.push_back({s.id,p,u,out,.5f*s.width,dist,grade,lo,hi});
    }
    return sites;
}

bool Drive::covers(V p)const{
    float x=dot(p-door,u),inset=distance(x)-dot(p-door,out);
    return x>=lo&&x<=hi&&inset>=0&&inset<5.35f;
}
bool Drive::blocksBay(V p,float reach)const{
    float x=dot(p-door,u),side=dot(p-door,out)-distance(x);
    return side>-.2f&&side<2.5f&&fabsf(x)<half+.62f+reach;
}
float Drive::lip(V p)const{
    float x=dot(p-door,u);
    if(fabsf(distance(x)-dot(p-door,out))>.5f)return .122f;
    return .008f+.114f*clamp((fabsf(x)-half-.55f)/1.1f,0.f,1.f);
}

void pave(World& w,const vector<Drive>& sites){
    for(auto& d:sites){
        // Grey roadside setts, a broad muted brick walking strip and
        // the forecourt beyond. Sweep parallel to the kerb, not the wall.
        auto panel=[&](float l,float r,float outer,float inner,Paint mat,float y){
            int n=max(1,int(ceilf((r-l)/1.14f)));
            for(int i=0;i<n;i++){
                float x0=l+(r-l)*i/n,x1=l+(r-l)*(i+1)/n;
                auto pt=[&](float x,float z){V p=d.at(x,z);return P{p,w.ground(p)+y};};
                w.select(d.at(x0,outer),1);
                w.quad(pt(x0,outer),pt(x1,outer),pt(x1,inner),pt(x0,inner),mat,x1-x0,inner-outer,x0,outer);
            }
        };
        for(float s:{-1.f,1.f}){
            float l=s<0?d.lo:d.half+.48f,r=s<0?-d.half-.48f:d.hi;
            if(l>=r)continue;
            if(d.alley()){
                // Narrow shopfront, without the boulevard cycle strip.
                panel(l,r,.103f,.37f,{0x918981,Granite},.014f);
                panel(l,r,.37f,1.38f,{0xb4a695,BrickGrey},.014f);
                panel(l,r,1.38f,2.41f,{0xb4a695,BrickGrey},.014f);
                panel(l,r,2.41f,2.56f,{0x908074,Granite},.014f);
                continue;
            }
            panel(l,r,.103f,1.32f,{0xaaa69e,Granite},.014f);
            panel(l,r,1.32f,1.48f,{0x756e65,Stone},.014f);
            panel(l,r,1.48f,2.63f,{0xa57d70,BrickGrey},.014f);
            panel(l,r,2.63f,3.78f,{0xa57d70,BrickGrey},.014f);
            panel(l,r,3.78f,3.96f,{0x82746a,Stone},.014f);
            panel(l,r,3.96f,4.57f,{0xc1b3a5,Granite},.014f);
        }
        // Fan out at the kerb. One continuous flush pedestrian crossing
        // over the driveway, with transverse drains at the threshold.
        int n=int(ceilf(d.depth/.88f));
        for(int i=0;i<n;i++){
            float a=float(i)/n,b=float(i+1)/n;
            auto pt=[&](float t,float edge,float z){
                float x=edge*(d.half+.48f*max(0.f,1-3*t));
                V p=d.at(x,.1f+t*(d.distance(x)-.25f));
                return P{p,w.ground(p)+z};
            };
            w.select(d.at(0,d.depth*a),1);
            for(int j=-5;j<5;j++){
                float l=.2f*j,r=l+.2f;
                uint32_t color=d.id==41?0x926e64:d.id==47?0x655853:
                               d.alley()?0xb8ac9e:0xab8b78;
                w.quad(pt(a,l,.017f),pt(a,r,.017f),pt(b,r,.017f),pt(b,l,.017f),
                       {color,BrickGrey},d.half*.2f,d.depth/n,l*d.half,a*d.depth);
            }
            for(float sign:{-1.f,1.f}){
                float l=sign>0?.956f:-1.f,r=sign>0?1.f:-.956f;
                w.quad(pt(a,l,.021f),pt(a,r,.021f),pt(b,r,.021f),pt(b,l,.021f),{0x786c60,Granite});
            }
        }
        if(d.alley()){
            // Broken yellow paint on the carriageway, outside the granite.
            for(float x=-d.half+.1f;x<d.half;x+=1.45f)
                w.marking(d.at(x,-.32f),d.at(min(d.half,x+.82f),-.32f),.118f,0xe7b440);
        }
        for(int j=0;j<8;j++){
            float half=d.half-.19f,step=half*.25f;
            V p=d.door+d.u*(-half+(j+.5f)*step)+d.out*.93f;
            w.select(p,2);
            w.box(p,d.u,step-.012f,.24f,w.ground(p)-.028f,.058f,{0x494640,Grate});
        }
    }
}
}
