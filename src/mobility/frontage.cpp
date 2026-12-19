#include "frontage.hpp"

namespace village::mobility::frontage {
namespace {
struct Opening { int id,edge,curb; float fraction,width; Style style=Style::Lane; };
// Dongtan Munhwa Center-ro, looking from the road towards the shops.
// Measure both portals separately to preserve their different setbacks.
constexpr Opening observed[]={
    {53,0,1595,.875f,5.4f,Style::Avenue},
    {50,0,1595,.10f,5.5f,Style::Avenue},
    // One-way lane. The north-facing edges run from east to west.
    {41,2,1595,.89f,5.6f},
    {47,2,1595,.12f,5.6f},
    {34,0,1596,.87f,3.5f},
    {32,0,1596,.13f,3.5f},
    {39,0,1596,.72f,4.35f},
    {14,3,1590,.16f,5.6f,Style::Hotel},
    {24,3,1590,.89f,3.7f,Style::Icon}
};
// Low modular black-and-yellow threshold, across the driveway only.
// The public road and the pedestrian strip remain at grade.
void speedPlate(World& w,const Drive& d){
    int count=max(4,int(2*d.half/.45f));
    float width=(2*d.half-.28f)/count;
    constexpr float relief[]={0,.022f,.033f,.033f,.022f,0};
    for(int i=0;i<count;i++){
        float x=width*(i-count*.5f);
        auto surface=[&](float dx,int k){
            V p=d.door+d.u*(x+dx)+d.out*(3.05f-.164f*k);
            return P{p,w.ground(p)+.021f+relief[k]};
        };
        w.select(d.door+d.u*x,1);
        for(int k=0;k<5;k++){
            Paint m((i%2==0&&k>0&&k<4)?0xe1b636:0x272726,Groove);
            w.quad(surface(0,k),surface(width-.004f,k),surface(width-.004f,k+1),surface(0,k+1),m,width,.164f);
        }
    }
}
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
        Drive d{s.id,p,u,out,.5f*s.width,24,lo,hi,s.style,{}};
        // A curb may turn towards a ramp before running parallel to
        // the facade again. Preserve the bends across the full width.
        auto project=[&](V a){return V{dot(a-p,u),dot(a-p,out)};};
        for(size_t i=1;i<curb->pts.size();++i){
            V l=project(curb->pts[i-1]),r=project(curb->pts[i]);
            if(l.x>r.x)std::swap(l,r);
            if(r.x<lo-2||l.x>hi+2||r.x-l.x<.001f)continue;
            if(max(l.z,r.z)<2.6f||min(l.z,r.z)>24)continue;
            d.segments.push_back({l,r});
        }
        d.depth=d.distance(0);
        if(d.depth<24)sites.push_back(std::move(d));
    }
    return sites;
}

float Drive::distance(float x)const{
    float result=24.f;
    for(auto [a,b]:segments){
        if(x<a.x-.0001f||x>b.x+.0001f)continue;
        float z=a.z+(b.z-a.z)*((x-a.x)/(b.x-a.x));
        if(z>=2.6f)result=min(result,z);
    }
    return result<24?result:depth;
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
    if(fabsf(x)>half+1.66f)return .122f;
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
            if(d.style==Style::Icon){
                // The walk continues right against the shop windows.
                // The parking entry occupies the last bay at the bend.
                auto strip=[&](float a,float b,uint32_t color){
                    int count=int(ceilf((r-l)/.72f));
                    for(int i=0;i<count;i++){
                        float x=l+(r-l)*i/count,x1=l+(r-l)*(i+1)/count;
                        auto p=[&](float t,float s){
                            V v=d.door+d.u*t+d.out*s;
                            return P{v,w.ground(v)+.016f};
                        };
                        w.select(d.door+d.u*x,1);
                        w.quad(p(x,a),p(x,b),p(x1,b),p(x1,a),{color,Granite},b-a,x1-x);
                    }
                };
                strip(.13f,1.18f,0xafa9a4);
                strip(1.18f,1.43f,0x77746f);
                panel(l,r,.095f,.42f,{0x777773,Granite},.014f);
                continue;
            }
            if(d.style==Style::Hotel){
                // The hotel service alley has a narrow stepped frontage.
                panel(l,r,.105f,.43f,{0x857e77,Granite},.014f);
                panel(l,r,.43f,1.31f,{0xafa398,BrickGrey},.014f);
                continue;
            }
            if(d.style==Style::Lane){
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
                uint32_t color=d.style==Style::Icon?0x676768:d.id==41?0x926e64:d.id==47?0x655853:
                               d.style!=Style::Avenue?0xb8ac9e:0xab8b78;
                w.quad(pt(a,l,.017f),pt(a,r,.017f),pt(b,r,.017f),pt(b,l,.017f),
                       {color,d.style==Style::Icon?Granite:BrickGrey},d.half*.2f,d.depth/n,l*d.half,a*d.depth);
            }
            for(float sign:{-1.f,1.f}){
                float l=sign>0?.956f:-1.f,r=sign>0?1.f:-.956f;
                w.quad(pt(a,l,.021f),pt(a,r,.021f),pt(b,r,.021f),pt(b,l,.021f),{0x786c60,Granite});
            }
        }
        if(d.style==Style::Hotel)speedPlate(w,d);
        if(d.style==Style::Icon){
            // Yellow guide along the outside of the right turn, utility
            // cover on the access lane. Keep the centre and drain clear.
            w.marking(d.at(d.half+.34f,.33f),d.door+d.u*(d.half+.34f)+d.out*1.4f,.118f,0xe1b040);
            V lid=d.door-d.u*.31f+d.out*3.3f;
            w.select(lid,1);
            float y=w.ground(lid);
            w.pole({lid,y-.03f},{lid,y+.024f},.352f,{0x46403f,Metal},16);
            w.pole({lid,y+.024f},{lid,y+.028f},.302f,{0x594f47,Grate},16);
        }
        if(d.style==Style::Lane){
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
