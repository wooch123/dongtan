#include "mirae.hpp"
#include "streets.hpp"
#include "parking_meter.hpp"

namespace village::mobility::mirae {
Edge::Edge(const World& w){
    auto& a=w.find(1069).pts;
    u=(a[2]-a[1]).unit();
    corner=a[1]-u.left()*(w.find(1069).width*.5f);
}
Rear::Rear(const World& w):road(w){
    // Intersect the station with the fitted curb. After the west kink
    // the street has already reached its full width.
    auto& curb=w.find(1597).pts;
    for(size_t k=1;k+1<curb.size();k++){
        if((curb[k]-road.base.at(market::Lane::east,-3.3f)).len()>.4f)continue;
        east=curb[k+1];mid=curb[k];west=curb[k-1];
        first=road.along(mid);second=road.along(west);
        return;
    }
    // With no fitted corner, point() falls back to the road profile.
}
V Rear::point(float s,float d)const{
    if(s>=second)return road.base.at(s,-market::Lane::half-market::Lane::shift(s)-d);
    V a=s>first?mid:east,b=s>first?west:mid;
    V p=a+(b-a)*((s-road.along(a))/dot(b-a,road.base.u));
    return p-road.base.u.left()*d;
}
float Edge::guide(float s)const{
    return 2.207f+.43f*clamp((s-28.78f)/6.17f,0.f,1.f);
}
bool Edge::local(V p)const{
    return p.z< -2.04f&&p.z> -32.71f&&fabsf(depth(p))<3.29f;
}
float Edge::lip(V p)const{
    if(!local(p))return .122f;
    float s=-p.z;
    // Drop the inside edges where pedestrians cross the driveway.
    float entry=max(enter-s,s-leave);
    float curve=clamp((entry-.02f)/1.26f,0.f,1.f);
    return .008f+.114f*curve*curve*(3-2*curve);
}
namespace {
float depthAt(float s){
    return 2.86f-.18f*clamp((s-7.f)/5.f,0.f,1.f)+.37f*clamp((s-24.f)/6.f,0.f,1.f);
}
float mouth(float d){
    return 1.44f*powf(clamp(1.f-d/1.82f,0.f,1.f),2.f);
}
}
void fit(World& w){
    if(!w.localBuildings)return;
    Edge edge(w);
    // The old curb went around the entire car park, leaving a 24 m
    // interruption in the sidewalk. Return the curb on each side of
    // the actual drive instead. Do not touch the market's west wall.
    auto f=std::find_if(w.data.begin(),w.data.end(),[](auto& f){return f.id==1597&&f.type=='C';});
    if(f==w.data.end())return;
    auto& a=f->pts;
    auto anchor=[&](float s){
        return std::find_if(a.begin(),a.end(),[&](V p){return (p-edge.at(s)).len()<.44f;});
    };
    auto lo=anchor(32.54f),hi=anchor(5.79f);
    if(lo>=hi||hi==a.end()||hi-lo!=7)return;
    auto at=[&](float s,float d=0.f){return edge.at(s,d);};
    auto tail=lo[3],head=lo[4];
    vector<V> outline={
        at(leave+1.44f),at(leave+.69f,.54f),at(leave+.17f,1.18f),at(leave,1.83f),
        at(leave,depthAt(leave)),at(30.92f,depthAt(30.92f)),tail,head,
        at(6.99f,depthAt(6.99f)),at(enter,depthAt(enter)),
        at(enter,1.83f),at(enter-.17f,1.18f),at(enter-.69f,.54f),at(enter-1.44f)
    };
    auto it=a.erase(lo+1,hi);
    a.insert(it,outline.begin(),outline.end());
    constexpr float scale=maskN/1280.f;
    auto px=[](float x){return clamp(int((x+640)*(maskN/1280.f)),0,maskN-1);};
    for(int j=px(-finish-.48f);j<=px(-start+.25f);j++)
        for(int i=px(edge.corner.x-4);i<=px(edge.corner.x+2);i++){
            V p{(i+.5f)/scale-640,(j+.5f)/scale-640};
            float s=-p.z,d=edge.depth(p);
            if(s<start||s>finish||d<-.38f||d>3.29f)continue;
            float outside=max(enter-s,s-leave)-mouth(d);
            float inner=s>30.92f?3.61f:depthAt(s);
            float inside=min(min(d,inner-d),outside);
            auto& m=w.mask[j*maskN+i];
            m.path=inside>-.17f?255:0;
            m.asphalt=uint8_t(clamp(.5f-inside*scale,0.f,1.f)*255);
        }
}
namespace {
constexpr Paint guide{0xe2ab33,Guide},dots{0xe2b335,Tactile},basalt{0x918d87,Granite},
                square{0x999795,BrickGrey},black{0x2b2a2c,Steel};
void bollard(World& w,V p){
    float h=w.ground(p);
    w.select(p,1);
    w.pole({p,h},{p,h+.075f},.094f,black,9);
    w.pole({p,h+.061f},{p,h+.793f},.067f,black,9);
    for(float y:{.641f,.714f})
        w.pole({p,h+y},{p,h+y+.03f},.069f,{0xcaba78,Steel},9);
    w.oval({p,h+.792f},.066f,.034f,.066f,black,9,4);
    w.block(p,p,.071f);
}
void corner(World& w,const Edge& edge){
    // The tactile lead from the near crosswalk already reaches the
    // sidewalk centre. Take it round the corner without covering it up.
    V corner=edge.at(4.15f,edge.guide(4.15f));
    auto band=[&](V p,V q,float width,float y,Paint mat){
        V n=(q-p).unit().left()*(width*.5f);
        auto at=[&](V v){return P{v,w.ground(v)+y};};
        w.select(p,1);
        w.quad(at(p-n),at(q-n),at(q+n),at(p+n),mat,(q-p).len(),width);
    };
    V start=edge.at(6.32f,edge.guide(6.32f));
    band(corner,corner+edge.u*.3f,.6f,.039f,dots);
    band(corner+edge.u*.3f,start,.3f,.034f,guide);
    V bend=corner+V{-.95f,-1.14f};
    V head=corner+V{-1.86f,-1.88f};
    band(corner+edge.u*.29f,bend,.3f,.036f,guide);
    band(bend,head,.3f,.036f,guide);
    // Join the existing westward lead around the planter and on to
    // the refuge across Metapolis-ro instead of ending at the lamp.
    V bendWest=head+V{-4.414f,0};
    V refuge{-23.46f,-4.67f};
    band(head,bendWest,.30f,.035f,guide);
    band(bendWest,refuge,.30f,.035f,guide);
    band(bendWest-V{.29f,0},bendWest+V{.29f,0},.59f,.039f,dots);
    // The existing east-west guidance slabs are only 12 mm high.
    for(int i=0;i<18;i++){
        float x=-14.196f-i*.518f;
        V a{x,i<2?-2.76f:-1.971f};
        V b{x,-6.84f};
        for(int j=0;j<8;j++){
            band(a+(b-a)*(j*.125f),a+(b-a)*((j+1)*.125f),.518f,.007f,square);
        }
    }
    for(float s:{6.14f,7.83f})bollard(w,edge.at(s,.495f));
    for(float x:{-14.63f,-17.82f,-19.55f,-20.71f})bollard(w,{x,x> -15?-2.68f:-2.29f});
    // Pink edge strip behind the pale kerb. This is a visible strip,
    // not an additional curb or a physical pedestrian barrier.
    V prev=edge.at(6.88f,.247f);
    for(V q:{edge.at(5.86f,.249f),V{-13.72f,-3.21f},V{-13.94f,-2.76f},
             V{-14.41f,-2.24f},V{-15.23f,-2.08f},V{-20.3f,-2.04f}}){
        band(prev,q,.086f,.037f,{0xe98391,RoadPaint});prev=q;
    }
}
void tiles(World& w,const Edge& edge){
    // Use a single profile for the paved area and its texture mask.
    // No ridge is drawn across the vehicle throat.
    for(int i=0;i<104;i++){
        float a=start+i*.46f,b=a+.46f,s=(a+b)*.5f;
        if(enter<s&&s<leave)continue;
        auto point=[&](float x,float d,float h){
            V p=edge.at(x,d);return P{p,w.ground(p)+h};
        };
        auto strip=[&](float d,float k,Paint mat,float h){
            w.select(edge.at(s,d),1);
            w.quad(point(a,d,h),point(b,d,h),point(b,k,h),point(a,k,h),mat,b-a,k-d,a,d);
        };
        float width=s<start+.92f?2.63f:depthAt(s);
        if(s>=31.04f)width=s<45.55f?3.87f:5.19f;
        for(float d=.121f;d<width;d+=.421f){
            float k=min(d+.421f,width);
            if(max(enter-s,s-leave)<mouth((d+k)*.5f))continue;
            if(d<1.47f&&(fabsf(s-10.f)<.876f||fabsf(s-10.f-lot2::secondPit)<.876f))continue;
            strip(d,k,d<.33f||k>width-.04f?basalt:square,.022f);
        }
        if(s>enter-.68f&&s<leave+.68f)continue;
        float g=edge.guide(s);
        strip(g-.149f,g+.149f,guide,.034f);
    }
    for(float s:{enter-.44f,leave+.44f}){
        float d=edge.guide(s);
        V p=edge.at(s,d-.44f);
        w.select(p,1);
        for(int j=0;j<6;j++){
            V q=p+(edge.u.left()*((2.5f-j)*.30f));
            w.box(q,edge.u,.62f,.298f,w.ground(q)+.021f,.016f,dots);
        }
    }
}
void southernWalk(World& w,const Edge& edge){
    // The rear frontage leads into the alley between the shops.
    // The long curb tapers as the parking bays begin.
    Rear walk(w);
    for(int i=0;i<49;i++){
        float x=7.33f+i*.48f;
        V street=walk.point(x,.16f);
        float s=-street.z;
        if(edge.depth(street)<1.38f)continue;
        float depth=s-45.53f;
        w.select(street,1);
        auto panel=[&](float lo,float hi,float h,Paint mat){
            auto at=[&](float x,float d){
                V p=walk.point(x,d);return P{p,w.ground(p)+h};
            };
            w.quad(at(x,lo),at(x+.48f,lo),at(x+.48f,hi),at(x,hi),mat,.48f,hi-lo,x,lo);
        };
        if(x>9.94f&&x<30.22f){
            for(float k=3.83f;k<depth;k+=.55f)
                panel(k,min(k+.55f,depth),.019f,{0xb09581,BrickGrey});
            panel(3.72f,3.83f,.026f,basalt);
        }
        for(int k=0;k<7;k++){
            float t=k*.517f+.18f;
            panel(t,t+.517f,.026f,k==0?basalt:square);
        }
        panel(2.31f,2.61f,.038f,guide);
    }
    auto kerb=[&](float x){return walk.point(x,.774f);};
    for(float x:{11.36f,23.64f,29.46f}){
        V u=(kerb(x+.31f)-kerb(x)).unit();
        parkingMeter(w,kerb(x),u,u.left());
    }
    // Warning pad where the two guidance lines meet.
    V p=walk.point(7.18f,2.46f);
    w.select(p,1);
    w.box(p,walk.road.base.u,.627f,.621f,w.ground(p)+.028f,.016f,dots);
}
}
void pave(World& w){
    if(!w.localBuildings)return;
    Edge edge(w);
    corner(w,edge);
    tiles(w,edge);
    southernWalk(w,edge);
}
}
