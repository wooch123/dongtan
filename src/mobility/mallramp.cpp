#include "mallramp.hpp"
#include "streets.hpp"
#include "parking_sign.hpp"

namespace village::mobility::mallramp {
// Positive z points to the two outbound lanes, negative to the
// inbound ramp. The cross street is slightly skew to the driveway.
float curb(float z){return 8.095f-.0462f*z;}
float track(float z){
    float t=clamp((fabsf(z)-18)/(z>0?20.f:34.f),0.f,1.f);
    float next=z< -53.65f?19.56f+(z+53.65f)*.177f:16.57f-.05584f*z;
    return (curb(z)+6.43f)*(1-t)+next*t;
}
float lip(const Mouth& e,V p){
    float s=e.into(p),z=e.west(p);
    if(fabsf(fabsf(z)-half)>1.1f)return .122f;
    float t=clamp((fabsf(s-curb(z)-4.67f)-3.26f)/1.22f,0.f,1.f);
    return .008f+.114f*t*t*(3-2*t);
}
float roof(const World& w,const Mouth& e){
    return w.ground(e.at(entrance))+3.72f;
}
void descend(World& w,district::Axis road,float start,float length,float edge){
    // The original 2 m terrain already descends slightly. Continue
    // the grade under the sign beam and level out at the far end.
    // Blend into the surroundings behind the end walls and on both
    // sides of the cut. Keep the service road at its original grade.
    auto ground=[&](int x,int z)->float&{return w.terrain[(320+z/2)*641+320+x/2];};
    V mid=road.at(start+length*.5f+3.5f);
    int x0=int(mid.x/2)*2,z0=int(mid.z/2)*2;
    float crest=w.ground(road.at(start));
    auto margin=[&](V p){
        float s=dot(p-road.p,road.u),z=fabsf(cross(road.u,p-road.p));
        return min(min((s-start+4.2f)/6.42f,(start+length+8.43f-s)/5.42f),(edge-z)/(edge-7.91f));
    };
    for(int z=z0-24;z<=z0+24;z+=2)for(int x=x0-24;x<=x0+24;x+=2){
        V p{float(x),float(z)};
        float t=clamp(margin(p),0.f,1.f);
        if(t<=0)continue;
        float s=dot(p-road.p,road.u)-start;
        // Ease away from the level apron; the lowest portion remains
        // behind the walls. No extra basement or car park is assumed.
        float d=clamp(s,0.f,length);
        float run=d<3?d*d/6:d<length-3?d-1.5f:length-3-(length-d)*(length-d)/6;
        float floor=crest-.146f*run;
        ground(x,z)+=(floor-ground(x,z))*t*t*(3-2*t);
    }
    for(auto& [key,b]:w.batches){
        if(b.detail||(b.center-mid).len()>86)continue;
        for(auto& a:b.vert){
            if((a.color>>24)!=Ground||margin(a.p.flat())<-.68f)continue;
            int x=int(a.p.x),z=int(a.p.z);
            a.p.y=ground(x,z);
            a.n=P{ground(x-2,z)-ground(x+2,z),4,ground(x,z-2)-ground(x,z+2)}.unit();
        }
    }
}
namespace {
// The road and the mall wall diverge. Span the as-built gap from the
// inside of the cycle track to the glass, leaving the ramp return clear.
void forecourt(World& w,const Mouth& e){
    const auto& f=w.find(69);
    if(f.name!="98"||f.pts.size()!=13)return;
    V a=f.pts[7],b=f.pts[8];
    float start=-e.west(a),end=-e.west(b);
    if(start<6||start>10||end<55||end>67)return;
    auto wall=[&](float r){return e.into(a)+(r-start)*(e.into(b)-e.into(a))/(end-start);};
    auto inner=[&](float r){return track(-r)+2.014f;};
    float left=start+6.9f,right=end-.48f;
    // Cover the far mesh as well. Never overwrite the road surface
    // or extend the parking cut in the collision geometry.
    constexpr float scale=maskN/1280.f;
    auto px=[](float v){return clamp(int((v+640)*scale),0,maskN-1);};
    V mid=e.at(33,-(left+right)*.5f);
    for(int j=px(mid.z-34);j<=px(mid.z+34);++j)for(int i=px(mid.x-34);i<=px(mid.x+34);++i){
        V p{(i+.5f)/scale-640,(j+.5f)/scale-640};
        float r=-e.west(p),s=e.into(p);
        if(r<left-.1f||r>right+.1f||s<inner(r)-1.2f||s>wall(r)+.17f)continue;
        auto& pixel=w.mask[j*maskN+i];
        if(pixel.asphalt<128)pixel.path=255;
    }
    // Align courses to the storefront. Cut the last stone of each
    // column to the bend of the cycle track instead of stretching it.
    int columns=int(ceilf((right-left)/.86f));
    float pitch=(right-left)/columns;
    for(int i=0;i<columns;++i){
        float x=left+i*pitch+.004f,y=x+pitch-.008f;
        int rows=int((min(wall(x)-inner(x),wall(y)-inner(y))+.39f)/.642f);
        for(int k=0;k<rows;++k){
            float near=.023f+.642f*k,far=near+.634f;
            auto point=[&](float r,float d){
                auto p=e.at(k+1==rows&&d>near?inner(r):wall(r)-d,-r);
                return P{p,w.ground(p)+.019f};
            };
            unsigned seed=(i*1087u+k*3527u)*2654435761u;
            seed=(seed^(seed>>13))*2246822519u;
            unsigned stone=(seed>>24)<24?0x858582u:(seed>>24)<94?0xb3afa7u:0xbdbcb7u;
            if(i==0||i==columns-1||!k)stone=0x8e8b84u;
            stone+=((seed>>12)&15u)*0x010101u;
            w.select(point(x,near).flat(),1);
            w.quad(point(x,near),point(y,near),point(y,far),point(x,far),
                   {stone,Granite},pitch,.642f,x,near);
        }
    }
    // Existing landscape trees retain their original collision radii.
    // Recessed, segmented iron surrounds follow the same walking plane.
    for(const auto& b:w.barriers){
        V center=b.a;
        float r=-e.west(center),s=e.into(center);
        if((b.a-b.b).len()>.001f||b.r<.11f||b.r>.36f||r<left||r>right||
           s<inner(r)+.8f||s>wall(r)-.8f)continue;
        w.select(center,1);
        auto slab=[&](float x,float z,float X,float Z,float h,Paint mat){
            auto pt=[&](float i,float j){
                V p=center+e.north*i+e.north.left()*j;
                return P{p,w.ground(p)+h};
            };
            w.quad(pt(x,z),pt(x,Z),pt(X,Z),pt(X,z),mat,Z-z,X-x,z,x);
        };
        slab(-.84f,-.84f,.84f,.84f,.028f,{0x777167,Granite});
        slab(-.77f,-.77f,.77f,.77f,.032f,{0x453c32,Plain});
        for(int i=-2;i<2;++i)for(int j=-2;j<2;++j){
            if((i==-1||i==0)&&(j==-1||j==0))continue;
            float x=i*.38f,z=j*.38f;
            slab(x,z,x+.37f,z+.37f,.036f,{0x555350,Grate});
        }
    }
}
}
void fit(World& w){
    if(!w.localBuildings)return;
    Mouth e(w);
    for(auto& f:w.data)if(f.type=='C'&&f.id==1599){
        auto anchor=[&](float s,float z){
            return std::find_if(f.pts.begin(),f.pts.end(),[&](V p){return (p-e.at(s,z)).len()<.23f;});
        };
        auto a=anchor(7.91f,3.8f),b=anchor(8.29f,-3.79f);
        if(a>=b||b==f.pts.end())return;
        auto corner=[&](float sign){
            float base=curb((half+1.8f)*sign);
            return vector<V>{e.at(base,(half+1.8f)*sign),e.at(base+.13f,(half+1.04f)*sign),
                e.at(base+.55f,(half+.41f)*sign),e.at(base+1.08f,(half+.113f)*sign),
                e.at(base+1.78f,half*sign),e.at(18.35f,half*sign),e.at(rear,half*sign)};
        };
        auto west=corner(1),east=corner(-1);
        west.insert(west.end(),east.rbegin(),east.rend());
        auto it=f.pts.erase(a,b+1);
        f.pts.insert(it,west.begin(),west.end());
        break;
    }
    descend(w,{e.origin,e.north},18,25,11.81f);
    constexpr float scale=maskN/1280.f;
    auto px=[](float v){return clamp(int((v+640)*(maskN/1280.f)),0,maskN-1);};
    V p=e.origin;
    for(int j=px(p.z+2);j<=px(p.z+53);j++)for(int i=px(p.x-47);i<=px(p.x+73);i++){
        V x={(i+.5f)/scale-640,(j+.5f)/scale-640};
        float s=e.into(x),z=e.west(x),d=s-curb(z);
        if(d<-.042f||z>39||z< -68)continue;
        auto& m=w.mask[j*maskN+i];
        if(fabsf(z)<13.91f&&s<47.12f){
            float width=half+1.7f*powf(clamp(1-d/1.69f,0.f,1.f),2.6f);
            float a=min(width-fabsf(z),rear-s);
            m.asphalt=uint8_t(255*clamp(.5f+scale*a,0.f,1.f));
            m.path=a<.22f?255:0;
        }else if(d<10.2f)m.path=255;
    }
}
namespace {
using namespace parking_sign;
constexpr Paint granite{0xa7a19b,Granite},stone{0xdcd9cf,Cladding},steel{0x878889,Steel},
                dark{0x3f3839,Metal},yellow{0xe9aa33,Metal},ivory{0xf6f4ed};
}
void lettering(World& w,V mid,V right,float top,float size,std::wstring_view name,Paint ink){
    for(size_t j=0;j<name.size();j++){
        V p=mid+right*((float(j)-.5f*(name.size()-1))*size*1.15f);
        if(name[j]!=L' ')parking_sign::Letter{w,p,right,top,size,ink}.glyph(name[j]);
    }
}
void parkingPost(World& w,V p,V n,std::wstring_view block){
    V right=-n.left();
    float y=w.ground(p);
    w.select(p,1);
    w.solid(p,n,.583f,1.04f);
    w.box(p,n,.583f,1.04f,y-.068f,.294f,steel);
    w.box(p,n,.5f,.992f,y+.22f,3.84f,{0xdddedd,Plain});
    V face=p-n*.258f;
    lettering(w,face,right,y+3.81f,.74f,L"P",dark);
    lettering(w,face,right,y+2.83f,.146f,L"타임테라스",dark);
    lettering(w,face,right,y+2.61f,.218f,L"주차장",dark);
    w.box(face,n,.021f,.59f,y+1.31f,.756f,dark);
    lettering(w,face-n*.014f,right,y+1.98f,.415f,block,ivory);
    lettering(w,face-n*.014f,right,y+1.521f,.087f,L"BLOCK",ivory);
}
namespace {
void sign(World& w,const Mouth& e){
    V n=e.north;
    parkingPost(w,e.at(post),n,L"B");
    // Two yellow equipment covers and the long back edge of the divider.
    for(float x:{19.16f,21.92f}){
        V q=e.at(x);
        float h=w.ground(q);
        w.select(q,1);
        w.box(q,n,1.38f,.938f,h,.77f,yellow);
        w.box(q,n,1.43f,1.023f,h+.74f,.082f,{0xeaba4f,Metal});
        w.oval({q,h+.78f},.681f,.186f,.49f,yellow,10,5);
    }
    w.block(e.at(17.61f),e.at(rear),.536f);
    for(int i=0;i<36;i++){
        V q=e.at(18.1f+i*.746f);
        float h=w.ground(q);
        w.select(q,1);
        w.box(q,n,.748f,1.032f,h-.096f,.253f,{i%2?0x453d35u:0xe6aa37u,Metal});
    }
}
void enclosure(World& w,const Mouth& e){
    V n=e.north,right=-n.left();
    float ceiling=roof(w,e);
    for(float side:{-1.f,1.f}){
        float z=side*(half+.417f);
        V a=e.at(20.47f,z),b=e.at(rear,z);
        w.block(a,b,.386f);
        for(int i=0;i<26;i++){
            float s=20.85f+i*.95f;
            V p=e.at(s,z);
            w.select(p);
            float low=w.ground(p)-.15f;
            float high=s<entrance?ceiling-(side<0?.11f:.24f):ceiling+.87f;
            w.box(p,n,.951f,.756f,low,high-low,stone);
            w.select(p,1);
            for(int level=0;level<7;level++){
                float h=ceiling-.74f-.91f*level;
                if(h<low)break;
                w.box(p+right*(side*.381f),n,.95f,.021f,h,.026f,{0x666360,Metal});
            }
            w.box(p+right*(side*.382f),n,.018f,.02f,low,high-low,steel);
            if(side<0&&s<entrance){
                V q=p+right*(side*.44f);
                w.box(q,n,.912f,.139f,ceiling-2.77f,2.42f,{0x504f50,Metal});
                for(int j=0;j<18;j++)
                    w.box(q+right*(side*.079f),n,.892f,.044f,ceiling-2.71f+j*.128f,.033f,steel);
            }
            if(i%5==2){
                V q=p+right*(side*.47f);
                w.box(q,n,.31f,.145f,low+1.15f,.17f,dark);
                w.box(q+right*(side*.082f),n,.231f,.026f,low+1.19f,.089f,{0xfff4d9,Lantern});
            }
        }
    }
    V a=e.at(entrance,7.44f),b=e.at(entrance,-7.44f);
    V c=e.at(rear,-7.44f),d=e.at(rear,7.44f);
    w.select(e.at(31));
    w.box(e.at((entrance+rear)*.5f),n,rear-entrance,14.88f,ceiling,.84f,stone);
    w.quad({a,ceiling},{b,ceiling},{c,ceiling},{d,ceiling},{0xbdb4a7,Stone});
    for(float s=27.5f;s<rear;s+=3.11f){
        V p=e.at(s);
        w.select(p,1);
        w.box(p,n,.4f,13.8f,ceiling-.207f,.21f,granite);
        w.quad({p-n*.2f-right*6.9f,ceiling-.207f},{p-n*.2f+right*6.9f,ceiling-.207f},
               {p+n*.2f+right*6.9f,ceiling-.207f},{p+n*.2f-right*6.9f,ceiling-.207f},granite);
    }
    // The parking lintel projects forward from the enclosed cut.
    // A short off-white fascia returns over both vents.
    V hood=e.at(entrance-2.47f);
    w.select(hood);
    w.box(hood,n,5.1f,14.9f,ceiling+.82f,.91f,{0xd8d6ce,Cladding});
    w.quad({hood-n*2.55f-right*7.45f,ceiling+.82f},{hood-n*2.55f+right*7.45f,ceiling+.82f},
           {hood+n*2.55f+right*7.45f,ceiling+.82f},{hood+n*2.55f-right*7.45f,ceiling+.82f},granite);
    for(float side:{-1.f,1.f}){
        V q=hood+right*(side*6.99f);
        w.box(q,n,5.08f,.79f,ceiling-.31f,1.16f,stone);
    }
    V mid=e.at(entrance-.044f);
    w.box(mid,n,.107f,13.24f,ceiling-.071f,.887f,dark);
    V face=mid-n*.063f;
    lettering(w,face-right*3.21f,right,ceiling+.57f,.362f,L"진입금지 OUT",ivory);
    lettering(w,face+right*2.37f,right,ceiling+.54f,.307f,L"B BLOCK 입구",ivory);
    lettering(w,face+right*5.64f,right,ceiling+.54f,.336f,L"IN",ivory);
    for(float z:{1.06f,5.32f}){
        Letter disk{w,face-right*z,right,ceiling+.63f,.488f,{0xc94939}};
        disk.ring(5,5,4.6f,4.6f);disk.line(1.73f,8.27f,8.27f,1.73f);
    }
    Letter down{w,face+right*6.21f,right,ceiling+.58f,.398f,ivory};
    down.line(5,0,5,9);down.line(1,5,5,9);down.line(9,5,5,9);
    // The street imagery stops near the bottom of the ramp. End the
    // model at this boundary; there is no surveyed underground loop.
    V end=e.at(rear);
    w.select(end);
    float bottom=w.ground(end)-.29f;
    w.box(end,n,.32f,13.84f,bottom,ceiling-bottom,{0x3c3a37,Cladding});
    // A single lightbox is visible through the IN half in the
    // 2025 image. Keep it clear of the adjacent pair of exit lanes.
    float panelY=bottom+1.2f;
    V panel=end+right*3.46f-n*.24f;
    w.box(panel,n,.192f,5.1f,panelY,2.84f,dark);
    w.box(panel-n*.1f,n,.036f,4.91f,panelY+.084f,2.68f,{0xe2e6ed,Lantern});
    lettering(w,panel-n*.125f,right,panelY+1.64f,.393f,L"HOMEPLUS",{0x922f36});
    w.block(e.at(rear,half+.31f),e.at(rear,-half-.31f),.161f);
}
void crossing(World& w,const Mouth& e){
    V u=e.north,v=u.left();
    for(int i=-7;i<=7;i++){
        float z=i*.861f;
        w.marking(e.at(curb(z)+.96f,z),e.at(curb(z)+4.86f,z),.439f,0xf5f3e9);
    }
    for(float offset:{5.39f,6.32f})w.marking(e.at(curb(6.38f)+offset,6.38f),
        e.at(curb(-6.38f)+offset,-6.38f),.129f,0xf5f3e9,offset<6?2.08f:0.f);
    // Diagonal stone bands across the cycle transition and a transverse drain.
    for(int k=0;k<29;k++){
        float z=(k-14)*.442f;
        V p=e.at(14.98f,z),q=e.at(16.16f,z+.38f);
        district::surface(w,p,q,.481f,k%2?0x8a8986:0x696868,.027f);
    }
    for(float z=-6;z<=6;z+=.75f){
        V p=e.at(16.27f,z);
        w.select(p,1);
        w.box(p,u,.175f,.75f,w.ground(p)+.009f,.014f,{0x4b4946,Grate});
    }
    w.marking(e.at(16.48f,.76f),e.at(16.48f,6.47f),.27f,district::ivory);
    for(float side:{1.f,-1.f}){
        w.marking(e.at(16.46f,.749f*side),e.at(rear-.16f,.749f*side),.126f,0xe5b739);
        float z=side*(half+.52f);
        for(int i=0;i<11;i++){
            V p=e.at(curb(z)+1.56f+.3f*i,z);
            w.select(p,1);
            w.box(p,u,.294f,.581f,w.ground(p)+.026f,.028f,{0xe7b746,Tactile});
        }
    }
    w.marking(e.at(16.54f,3.59f),e.at(rear-.35f,3.59f),.123f,district::ivory,3.4f);
    for(float side:{-1.f,1.f}){
        float z=3.59f+side*1.47f;
        auto line=[&](float a,float b,float c,float d,float size=.217f){
            w.marking(e.at(a,z+b*side),e.at(c,z+d*side),size,0xf8f6ee);
        };
        line(21.02f,0,18.72f,0);line(18.8f,0,18.12f,.79f);
        line(18.12f,.83f,18.84f,.73f);line(18.12f,.83f,18.09f,.12f);
    }
}
void paths(World& w,const Mouth& e){
    for(float sign:{-1.f,1.f})for(float r=half+.11f;r<(sign<0?67:38);r+=.5f){
        auto strip=[&](float a,float b,float y,Paint mat,auto offset){
            auto at=[&](float d,float z){
                V p=e.at(offset(z)+d,z);
                return P{p,w.ground(p)+y};
            };
            float s=sign*r,t=sign*(r+.5f);
            w.select(e.at(offset(s)+a,s),1);
            w.quad(at(a,s),at(b,s),at(b,t),at(a,t),mat,b-a,.5f,a,r);
        };
        float first=r<7?1.15f:r<7.5f?.47f:r<8?.23f:.101f;
        float depth=track(sign*r)-curb(sign*r)+2.06f;
        for(float d=first;d<depth;d+=.561f){
            bool band=int(2*r)%11==0||fabsf(d-2.35f)<.04f;
            uint32_t rgb=band?0x888685:sign>0?0xa59b90:0xb1a89e;
            strip(d,min(depth,d+.561f),.024f,{rgb,BrickGrey},curb);
        }
        for(int j=0;j<4;j++)strip(-.91f+.455f*j,-.455f+.455f*j,.037f,{0x975450},track);
        for(float side:{-1.f,1.f}){
            float a=side*.972f;
            strip(a-.061f,a+.061f,.036f,{0xbab3a5,Granite},track);
        }
    }
}
}
void paint(World& w){
    if(!w.localBuildings)return;
    Mouth e(w);
    forecourt(w,e);
    paths(w,e);
    crossing(w,e);
    sign(w,e);
    enclosure(w,e);
}
}
