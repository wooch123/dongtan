#include "nojak.hpp"
#include "streets.hpp"

namespace village::mobility::nojak {
Section::Section(const World& w){
    // Follow the actual bus stop kerb including its small lateral bend.
    auto& road=w.find(1318).pts;
    auto first=district::line(road.back(),road[1]);
    const auto& border=w.find(1582).pts;
    V target=first.at(6.72f,5.45f);
    auto i=std::min_element(border.begin(),border.end(),[&](V a,V b){
        return (a-target).len()<(b-target).len();
    });
    if(i==border.end()||(*i-target).len()>.28f)return;
    for(;i!=border.end();++i){
        float s=points.empty()?0:lengths.back()+(*i-points.back()).len();
        lengths.push_back(s);
        points.push_back(*i);
        if(s>=186)break;
    }
}
V Section::at(float s,float offset)const{
    size_t i=1;
    while(i+1<lengths.size()&&lengths[i]<s)++i;
    auto normal=[&](size_t j){
        V u=j>0?(points[j]-points[j-1]).unit():(points[1]-points[0]).unit();
        if(j+1==points.size())return u.left();
        V v=(points[j+1]-points[j]).unit();
        return (u+v).left()*(1.f/(1+dot(u,v)));
    };
    float t=(s-lengths[i-1])/(lengths[i]-lengths[i-1]);
    return (points[i-1]+normal(i-1)*offset)*(1-t)+(points[i]+normal(i)*offset)*t;
}
namespace {
constexpr float start=3,finish=178;
float bulge(float s,float a,float b){
    return clamp(1+min(s-a,b-s)/8.f,0.f,1.f);
}
float apron(float s){
    // The recessed fronts at the pharmacy and at the two hotels
    // have different setbacks from the through footway.
    float back=5.56f+1.42f*bulge(s,54,173)+3.78f*bulge(s,68,92)+1.98f*bulge(s,101,163);
    if(s>52&&s<58)back=max(back,10.88f);
    return back;
}
constexpr float beds[]={14.3f,24.6f,34.2f,46.5f,61.6f,70.4f,80.32f,
                        90.3f,103.f,117.8f,130.1f,142.65f,164.6f};
constexpr float racks[]={95.83f,109.5f};
constexpr float symbols[]={30.73f,66.2f,114.82f,139.28f};
constexpr float gap[]={54.81f,77.76f,96.96f,122.8f,158.81f};
}
float Section::track(float s)const{
    // Avoid both the rack ends and riders waiting at the shelters.
    return 2.61f+.63f*bulge(s,92,114)+.89f*bulge(s,152,finish);
}
float Section::foot(float s)const{return track(s)+1.99f;}
void prepare(World& w){
    if(!w.localBuildings)return;
    Section street(w);
    if(!street.complete())return;
    for(float s=start;s<finish;s+=1.f){
        float back=apron(s+.5f);
        w.roadMask(street.at(s,.26f),street.at(s,back),.69f,3,.25f);
    }
}
void cycles(World& w){
    if(!w.localBuildings)return;
    Section r(w);
    if(!r.complete())return;
    constexpr Paint green{0x317761,Metal},alloy{0x939fa1,Steel};
    for(float centre:racks){
        // Green U-shaped hoops sit in the edge strip, front wheels to
        // the kerb. Keep the handlebars clear of the cycle track.
        V p=r.at(centre,.39f),u=(r.at(centre+1)-r.at(centre-1)).unit();
        w.select(p,1);
        float y=w.ground(p);
        w.box(p,u,4.73f,.093f,y+.65f,.106f,green);
        w.block(r.at(centre-2.34f,.39f),r.at(centre+2.34f,.39f),.067f);
        for(float d:{-2.3f,0.f,2.3f}){
            V v=r.at(centre+d,.39f);
            w.box(v,u,.087f,.095f,w.ground(v),.73f,green);
        }
        for(int i=0;i<7;i++){
            float s=centre+(i-3)*.671f;
            V a=r.at(s,.39f),v=(r.at(s,1)-r.at(s)).unit();
            for(float side:{-1.f,1.f}){
                V q=a+u*(side*.058f);
                float t=w.ground(q);
                w.pole({q,t+.62f},{q+v*.365f,t+.123f},.021f,green,6);
                w.pole({q+v*.365f,t+.123f},{q+v*.441f,t+.097f},.023f,alloy,6);
                w.pole({q+v*.441f,t+.097f},{q+v*.697f,t+.097f},.023f,alloy,6);
            }
            w.block(a,a+v*.696f,.08f);
            if(centre==racks[0]?(i==0||i==2||i==5):(i==1||i==4))
                w.vehicle(r.at(s,1.24f),v,6,1.77f,.62f,1.11f,i%2?0x7bbfe9:0xacaeb7);
        }
    }
}
namespace {
void cycleMark(World& w,const Section& r,float s){
    float offset=r.track(s);
    V p=r.at(s,offset),u=(r.at(s+1)-r.at(s-1)).unit(),v=u.left();
    w.select(p,1);
    auto stroke=[&](V a,V b){
        V normal=(b-a).unit().left()*.023f;
        auto pt=[&](V x){
            V q=p+u*x.x+v*x.z;
            return P{q,w.ground(q)+.047f};
        };
        w.quad(pt(a-normal),pt(b-normal),pt(b+normal),pt(a+normal),{0xe5dfd2,RoadPaint});
    };
    for(float d:{-.36f,.36f}){
        V c{d,-.102f};
        for(int i=0;i<16;i++)stroke(c+dir(i*pi/8)*.207f,c+dir((i+1)*pi/8)*.207f);
    }
    V rear{-.36f,-.102f},pedal{.01f,-.102f},seat{-.143f,.211f},front{.36f,-.102f};
    stroke(rear,pedal);stroke(rear,seat);stroke(pedal,seat);
    stroke({-.214f,.236f},{-.054f,.236f});stroke(seat,{.239f,.211f});
    stroke(pedal,{.239f,.211f});stroke(front,{.197f,.329f});
    stroke({.197f,.329f},{.344f,.329f});
}
void paving(World& w,const Section& r){
    for(float s=start;s<finish;s+=.5f){
        float m=s+.25f;
        w.select(r.at(m,3.1f),1);
        auto strip=[&](float a,float b,float y,Paint mat,bool relative=false){
            auto pt=[&](float x,float z){
                V p=r.at(x,z+(relative?r.track(x):0));
                return P{p,w.ground(p)+y};
            };
            w.quad(pt(s,a),pt(s+.5f,a),pt(s+.5f,b),pt(s,b),mat,.5f,b-a,s,a);
        };
        float stop=apron(m);
        // Stop each row of tiles at the cycle track rather than laying
        // a second sheet beneath it on the sloping corner.
        auto tiles=[&](bool outer,int count){
            auto pt=[&](float x,int k){
                float a=outer?.105f:r.track(x)+.99f;
                float b=outer?r.track(x)-.99f:stop;
                V q=r.at(x,a+(b-a)*k/count);
                return P{q,w.ground(q)+.029f};
            };
            float width=(outer?r.track(m)-1.095f:stop-r.track(m)-.99f)/count;
            for(int i=0;i<count;i++){
                uint32_t shade=outer?0xaa9580:i<3?0xa9a098:int(s*2)%12==1?0x8f8b80:0xb2ada1;
                w.quad(pt(s,i),pt(s+.5f,i),pt(s+.5f,i+1),pt(s,i+1),
                       {shade,BrickGrey},.5f,width,s,i*width);
            }
        };
        tiles(true,4);
        tiles(false,9);
        strip(.113f,.247f,.036f,{0x9c958b,Granite});
        // The faded red strip passes behind both bus stops. Granite joints
        // separate it from the yellow slabs at the building side.
        for(float side:{-1.f,1.f})
            strip(.936f*side-.056f,.936f*side+.056f,.034f,{0x968a7d,Granite},true);
        bool patch=(s>=83.5f&&s<85)||(s>=119&&s<120.5f);
        // Interpolate on the short side of each paving stone. Near
        // the lobby the ground bends twice across the track width.
        for(int j=0;j<4;j++)
            strip(-.88f+j*.44f,-.88f+(j+1)*.44f,.034f,
                  {patch?0x734f50u:s<54?0x985e5au:0x8f6262u,Plain},true);
        // Keep a flush walk to the crossing and the boarding areas.
        bool junction=false;
        for(float x:gap)junction|=fabsf(x-m)<.45f;
        if((s>=18.5f&&s<19.5f)||(s>=153&&s<154)||(s>=161&&s<162)){
            if(s>20)strip(.39f,.99f,.045f,{0xe7ad39,Tactile});
            strip(.99f,r.foot(m)-.16f,.045f,{0xd39d34,Guide});
        }
        if(s<19||s>148||junction){
            strip(1.855f,2.155f,.045f,{0xdaa941,junction?Tactile:Guide},true);
        }
    }
    for(float s:symbols)cycleMark(w,r,s);
    // The square tree surrounds are part of the paving. No trunks
    // are placed here; the street tree inventory belongs to Places.
    for(float s:beds){
        V p=r.at(s,.901f);
        V u=(r.at(s+.4f)-r.at(s-.4f)).unit(),v=u.left();
        w.select(p,2);
        auto panel=[&](float x,float z,float a,float b,float y,Paint mat){
            auto pt=[&](float i,float j){
                V q=p+u*i+v*j;
                return P{q,w.ground(q)+y};
            };
            w.quad(pt(x,z),pt(a,z),pt(a,b),pt(x,b),mat,a-x,b-z);
        };
        panel(-.68f,-.59f,.68f,.59f,.036f,{0xbeafa1,Granite});
        panel(-.58f,-.49f,.58f,.49f,.039f,{0x544c3b,Stone});
        for(int i=-5;i<=5;i++){
            float x=i*.104f;
            float z=abs(i)<=2?.22f:0;
            for(float side:{-1.f,1.f}){
                float a=side<0?-.48f:z,b=side<0?-z:.48f;
                panel(x-.023f,a,x+.023f,b,.046f,{0x424442,Steel});
            }
        }
    }
    // Protect the outer edge in front of Platinum. Low undulating
    // silver bars, black posts and green post caps are visible from the bus.
    for(auto [a,b]:{std::pair{5.8f,15.14f},std::pair{23.39f,42.6f},std::pair{43.52f,47.52f},
                    std::pair{162.99f,166.82f}}){
        int count=int(roundf((b-a)/1.98f));
        for(int j=0;j<=count;j++){
            float s=a+(b-a)*j/count;
            V p=r.at(s,.204f);
            float h=w.ground(p);
            w.select(p,1);
            w.pole({p,h},{p,h+.858f},.055f,{0x2a292c,Steel},7);
            w.pole({p,h+.812f},{p,h+.872f},.059f,{0x8fc848,Metal},7);
            if(!j)continue;
            float last=s-(b-a)/count;
            w.block(r.at(last,.204f),p,.058f);
            auto q=[&](float t,float level){
                V x=r.at(last+(s-last)*t,.204f);
                return P{x,w.ground(x)+level+.059f*sinf(t*2*pi)};
            };
            for(float height:{.233f,.486f,.716f})
                for(int k=0;k<6;k++)w.pole(q(k/6.f,height),q((k+1)/6.f,height),.019f,{0x999ea3,Steel},5);
        }
    }
}
void markings(World& w,const Section& r){
    for(float s:{46.93f,78.33f})for(int lane=0;lane<3;lane++){
        V p=r.at(s,-1.94f-3.45f*lane);
        V u=(r.at(s-1)-r.at(s+1)).unit();
        if(lane<2)arrow(w,p,u,0,true,.91f);
        else{
            auto at=[&](float d,float z){return p+u*d+u.left()*z;};
            w.marking(at(-2,-.48f),at(1.78f,-.48f),.16f,district::ivory);
            for(int j=0;j<12;j++){
                auto arc=[&](int k){return at(1.78f+.48f*sinf(k*pi/12),-.48f*cosf(k*pi/12));};
                w.marking(arc(j),arc(j+1),.18f,district::ivory);
            }
            w.marking(at(1.78f,.48f),at(-1.45f,.48f),.18f,district::ivory);
            for(float side:{-1.f,1.f})
                w.marking(at(-1.54f,.48f),at(-.59f,.48f+side*.34f),.176f,district::ivory);
        }
    }
    for(int lane=0;lane<3;lane++){
        float s=64.7f,z=-1.94f-3.45f*lane;
        for(float sign:{-1.f,1.f})for(float end:{-1.f,1.f})
            w.marking(r.at(s,z+.61f*sign),r.at(s+end*1.76f,z),.137f,district::ivory);
    }
    for(float s:{144.9f,174.f}){
        w.marking(r.at(s,-.58f),r.at(s,-3.21f),.114f,district::ivory);
        w.marking(r.at(s,-3.21f),r.at(s+(s<150?3.2f:-3.2f),-3.21f),.113f,district::ivory);
    }
    // Traffic islands and the flexible separator stop well before
    // the two-stage crossing south of the row of shops.
    auto centre=[&](float s){
        float offset=11.91f-.54f*clamp((s-125)/53.f,0.f,1.f);
        return r.at(s,-offset);
    };
    for(float s=26;s<102;s+=4)district::railing(w,centre(s),centre(s+4));
    for(int i=0;i<43;i++){
        float s=102.5f+i;
        V p=centre(s),u=(centre(s+.5f)-centre(s-.5f)).unit();
        w.select(p,1);
        float y=w.ground(p);
        w.box(p,u,1.03f,1.24f,y-.046f,.179f,{0xb6ad9f,Granite});
        w.box(p,u,1.03f,.994f,y+.123f,.032f,{0x70634d,Stone});
        if(i<10||i>26){
            for(float offset:{-.265f,.265f})
                w.oval({p+u*offset,y+.425f},.425f,.35f+.025f*(i%3),.45f,{i%3?0x496534u:0x435832u,Sprig},7,4);
        }
        w.block(centre(s-.5f),centre(s+.5f),.605f);
    }
    for(float s=146;s<177;s+=2.5f){
        V p=centre(s);float y=w.ground(p);
        w.select(p,1);
        w.pole({p,y},{p,y+.789f},.054f,{0xd76435,CarPaint},6);
        for(float h:{.49f,.63f})w.pole({p,y+h},{p,y+h+.069f},.056f,{district::ivory},6);
        w.marking(r.at(s-.59f,-11.09f),r.at(s+.46f,-12.08f),.144f,district::amber);
        w.block(p,p,.054f);
    }
}
}
void surface(World& w){
    if(!w.localBuildings)return;
    Section r(w);
    if(!r.complete())return;
    paving(w,r);
    markings(w,r);
}
}
