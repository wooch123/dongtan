#include "whitearch.hpp"
#include "parking_meter.hpp"
#include "parking_sign.hpp"

namespace village::mobility::whitearch {
Passage::Passage(const World& w){
    if(!w.localBuildings)return;
    auto& left=w.find(27).pts;
    auto& east=w.find(25).pts;
    if(left.size()!=4||east.size()!=9)return;
    origin=(left[0]+east[3])*.5f;
    north=((left[1]+east[2])*.5f-origin).unit();
    right=-north.left();
    half=offset(east[3]);
    if(half<1.23f||half>1.47f)half=0;
}
float Passage::lip(V p)const{
    float x=offset(p);
    if(!half||fabsf(along(p)-edge(x))>.44f)return .122f;
    float a=clamp((fabsf(x)-2.11f)/.69f,0.f,1.f);
    return .008f+.114f*a*a*(3-2*a);
}
float Passage::lid(const World& w)const{
    return w.ground(at(0,roofStart))+clearHeight;
}
namespace {
void grade(World& w,const Passage& r){
    auto ground=[&](int x,int z)->float&{return w.terrain[(320+z/2)*641+320+x/2];};
    V mid=r.at(0,8);
    float start=w.ground(r.at(0,-.78f));
    auto margin=[&](V p){
        float d=r.along(p);
        return min(min((d+2.86f)/3.01f,(19.81f-d)/3.09f),(5.82f-fabsf(r.offset(p)))/1.97f);
    };
    // The crossfall levels out at the apron. No survey exists for
    // the interior, so end the ramp before the rear shop return.
    int x0=int(mid.x/2)*2,z0=int(mid.z/2)*2;
    for(int z=z0-18;z<=z0+18;z+=2)for(int x=x0-18;x<=x0+18;x+=2){
        V p{float(x),float(z)};
        float t=clamp(margin(p),0.f,1.f);
        if(t<=0)continue;
        float d=clamp(r.along(p),0.f,14.6f);
        float run=d<2.2f?d*d/4.4f:d<12.4f?d-1.1f:12.4f-(14.6f-d)*(14.6f-d)/4.4f;
        float target=start-.145f*run;
        float& h=ground(x,z);
        h+=(target-h)*t*t*(3-2*t);
    }
    for(auto& [key,b]:w.batches){
        if(b.detail||(b.center-mid).len()>80)continue;
        for(auto& a:b.vert){
            if((a.color>>24)!=Ground||margin(a.p.flat())< -1.08f)continue;
            int x=int(a.p.x),z=int(a.p.z);
            a.p.y=ground(x,z);
            a.n=P{ground(x-2,z)-ground(x+2,z),4,ground(x,z-2)-ground(x,z+2)}.unit();
        }
    }
}
}
void fit(World& w){
    Passage r(w);
    if(!r.half)return;
    grade(w,r);
    constexpr float scale=maskN/1280.f;
    auto px=[](float p){return clamp(int((p+640)*(maskN/1280.f)),0,maskN-1);};
    V c=r.at(0,6);
    for(int j=px(c.z-19);j<=px(c.z+19);j++)for(int i=px(c.x-27);i<=px(c.x+23);i++){
        V p{(i+.5f)/scale-640,(j+.5f)/scale-640};
        float x=r.offset(p),d=r.along(p);
        if(x< -21.46f||x>6.98f||d<r.edge(x)-.13f||d>endWall+.11f)continue;
        float width=r.mouth(d);
        float gap=width-fabsf(x);
        if(d>0&&gap<-.11f)continue;
        auto& m=w.mask[j*maskN+i];
        m.asphalt=uint8_t(255*clamp(.5f+gap*scale,0.f,1.f));
        m.path=gap<.08f?255:0;
    }
}

namespace {
constexpr Paint white{0xe6e3d8,Steel},slate{0x77736f,Granite},sand{0xbdb5a7,Panels},
                black{0x242427,Steel},yellow{0xeab736,RoadPaint},gray{0x928f89,BrickGrey};
void paving(World& w,const Passage& r){
    // Flare from a straight masonry opening to the dropped section in
    // the kerb. Use the same side line on the two pavement materials.
    auto pt=[&](float x,float d,float h){
        V p=r.at(x,d);
        return P{p,w.ground(p)+h};
    };
    auto band=[&](float a,float b,float c,float d,float h,Paint m){
        w.select(r.at(a,c),1);
        w.quad(pt(a,c,h),pt(b,c,h),pt(b,d,h),pt(a,d,h),m,b-a,d-c,a,c);
    };
    for(int i=-48;i<15;++i){
        float x=i*.446f;
        for(int j=0;j<10;j++){
            float t=float(j)/10;
            auto tile=[&](float k,float s){
                return pt(k,r.edge(k)*(1-s)+.116f,.021f);
            };
            w.select(r.at(x,-2),1);
            w.quad(tile(x,t),tile(x+.446f,t),tile(x+.446f,t+.1f),tile(x,t+.1f),
                   j==0?slate:gray,.446f,.4f,x,-4+j*.4f);
        }
    }
    for(int i=-57;i<0;++i){
        float d=i*.066f;
        float strip=d-r.edge(0);
        if(strip<.135f)continue;
        float a=r.mouth(d),b=r.mouth(d+.066f);
        auto q=[&](float x,float s){return pt(x,s,.033f);};
        w.select(r.at(0,d),1);
        w.quad(q(-a,d),q(a,d),q(b,d+.066f),q(-b,d+.066f),
               {0x995449,BrickGrey},2*a,.066f,-a,d);
        for(float side:{-1.f,1.f}){
            float x=a*side,z=b*side;
            w.quad(q(x,d),q(x+.15f*side,d),q(z+.15f*side,d+.066f),q(z,d+.066f),
                   {0xd5cec3,Granite},.15f,.066f,x,d);
        }
    }
    // The yellow strip runs parallel to the shop fronts and breaks at
    // the ramp. Tree pits and meters are in the outer furnishing strip.
    for(int i=-45;i<14;i++){
        float a=i*.475f,b=a+.475f;
        if(a< -2.16f||a>1.98f)band(a,b,-1.839f,-1.539f,.039f,{0xe1ab37,Guide});
    }
    for(float side:{-1.f,1.f}){
        float x=side*2.061f;
        band(x-.307f,x+.307f,-2.149f,-1.229f,.049f,{0xeab543,Tactile});
    }
    for(float x:{-18.89f,-9.68f}){
        float s=x< -11?-2.75f:-2.97f;
        band(x-.62f,x+.62f,s-.612f,s+.612f,.038f,{0x635c51,Grate});
    }
    for(float x:{-13.1f,-6.18f})parkingMeter(w,r.at(x,r.edge(x)+.679f),r.right,-r.north);
    for(float x:{-1.83f,1.83f}){
        float d=r.edge(x)-.39f;
        band(x-.243f,x+.243f,d-.214f,d+.214f,.018f,{0x544f4b,Grate});
    }
}
void warning(World& w,const Passage& r){
    // Two visible vertical faces of the exit warning at the eastern pier.
    V p=r.at(1.446f,-.409f);
    float y=w.ground(p);
    w.select(p,1);
    w.box(p,r.right,.268f,.275f,y,.625f,slate);
    w.box(p,r.right,.242f,.242f,y+.612f,.889f,{0x242534,Metal});
    w.box(p,r.right,.265f,.261f,y+1.499f,.05f,white);
    w.pole({p,y+1.545f},{p,y+1.643f},.079f,{0xa43125,Bulb},9);
    w.oval({p,y+1.637f},.078f,.047f,.078f,{0xd13c2b,Bulb},9,4);
    for(V side:{r.right,-r.north}){
        V a=p-side.left()*.126f;
        int k=0;
        for(wchar_t c:std::wstring_view(L"출차주의")){
            parking_sign::Letter{w,a,side,y+1.461f-k*.211f,.167f,white}.glyph(c);
            ++k;
        }
    }
    w.block(p,p,.15f);
}

void canopy(World& w,const Passage& r){
    float base=w.ground(r.at(0,0));
    auto bow=[&](int i,float d){
        float t=(i-8)/8.f;
        return P{r.at(t*(r.side(d)-.078f),d),base+2.938f-.418f*t*t};
    };
    // Pale curved shell, raised cross ribs and square posts on the two
    // retaining walls. The horizontal lid belongs to the dark section.
    constexpr int frames=4;
    for(int j=0;j<=frames;j++){
        float d=roofStart*j/frames;
        float k=roofStart*(j+1)/frames;
        w.select(r.at(0,d));
        for(int i=0;i<16;i++){
            P a=bow(i,d),b=bow(i+1,d);
            if(j<frames)w.quad(a,b,bow(i+1,k),bow(i,k),{0xe7dcc4,Cladding});
            w.select(a.flat(),1);
            w.pole(a,b,.035f,white,5);
            if(j<frames&&i%4==0)w.pole(a,bow(i,k),.023f,white,5);
            w.select(a.flat());
        }
        for(int i:{0,16}){
            P p=bow(i,d);
            w.box(p.flat(),r.right,.081f,.086f,base+1.628f,p.y-base-1.616f,white);
            if(j<frames)w.pole(p,bow(i,k),.056f,white,6);
        }
    }
    V center=r.at(0,(roofStart+endWall)*.5f);
    float h=r.lid(w);
    w.select(center);
    w.box(center,r.right,3.12f,endWall-roofStart+.13f,h,.265f,{0x524d48,Panels});
    w.box(r.at(0,roofStart),r.right,2.859f,.334f,h,.968f,sand);
    // A pale notice hangs below the roof. Its wording and conditions
    // aren't legible from the street, so leave the text unspecified.
    w.box(r.at(0,roofStart-.181f),r.right,2.03f,.024f,h+.059f,.423f,{0xd9d5bc,Cloth});
    V end=r.at(0,endWall);
    float b=w.ground(end)-.18f;
    w.box(end,r.right,3.12f,.22f,b,h-b+.1f,{0x201f22,Panels});
    w.block(r.at(-r.side(endWall),endWall),r.at(r.side(endWall),endWall),.11f);
}
void lining(World& w,const Passage& r){
    float level=w.ground(r.at(0,0))+1.637f;
    for(float s:{-1.f,1.f}){
        V prev=r.at(s*(r.side(0)-.085f),0);
        for(int i=0;i<28;++i){
            float d=i*endWall/28,k=(i+1)*endWall/28;
            V p=r.at(s*(r.side(k)-.085f),k);
            V v=(p-prev).unit(),q=(p+prev)*.5f;
            float surface=w.ground(q),bottom=surface-.122f;
            bool open=d<roofStart;
            w.select(q);
            w.box(q,v,(p-prev).len()+.008f,.132f,bottom,level-bottom,open?sand:Paint{0x645d56,Panels});
            w.select(q,1);
            if(open){
                w.box(q,v,(p-prev).len()+.005f,.169f,level,.087f,slate);
                if(!(i%3))w.box(prev,v,.014f,.138f,bottom,level-bottom,slate);
            }
            w.box(q,v,(p-prev).len()+.007f,.202f,bottom,.261f,i%2?yellow:black);
            w.block(prev,p,.101f);
            prev=p;
        }
    }
    for(int i=0;i<89;i++){
        float d=i*.174f;
        w.select(r.at(0,d));
        auto point=[&](float x,float t){
            V p=r.at(x,t);return P{p,w.ground(p)+.025f};
        };
        float k=min(endWall,d+.174f);
        float a=r.side(d)-.162f,b=r.side(k)-.162f;
        w.quad(point(-a,d),point(a,d),point(b,k),point(-b,k),
               {d<1.1f?0x9c9590u:d<roofStart?0x77726cu:0x504d48u,Groove},a*2,k-d,-a,d);
    }
    V drain=r.at(0,.26f);
    w.box(drain,r.right,2.16f,.167f,w.ground(drain)+.021f,.017f,{0x363433,Grate});
}
}
void pave(World& w){
    Passage r(w);
    if(!r.half)return;
    paving(w,r);
    lining(w,r);
    canopy(w,r);
    warning(w,r);
}
}
