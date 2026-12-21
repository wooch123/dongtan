#include "jiseong.hpp"
#include "street_grade.hpp"
#include "streets.hpp"
#include "parking_sign.hpp"
#include "station_drive.hpp"
#include "bank_cycle.hpp"

namespace village::mobility::jiseong {
namespace {
constexpr float start=12,end=150;
constexpr float wide=8.76f,narrow=6.33f;
constexpr float mouth=8.04f;
constexpr float breaks[]={start,18,27,78,97,140,end};
// Stations along the rounded return into the north arm, ending at
// the straight portion of the dropped kerb. Also used by the road mask.
constexpr V corner[]={{9.9f,10.24f},{10.03f,9.50f},{10.43f,8.80f},
                      {11.1f,8.27f},{11.75f,8.07f},{start,mouth}};
// Continue along the mapped west kerb of the station, up to the side
// street. Use the two tangents of C1592 on either side of the kink.
struct WestWalk {
    const Street& st;
    V joint{},last{};
    WestWalk(const World& w,const Street& street):st(street){
        for(V p:w.find(1592).pts){
            float s=st.along(p);
            if(s<9||s>12)continue;
            V n=st.at(s,1)-st.at(s);
            float z=dot(p-st.at(s),n)/dot(n,n);
            if(z>18&&z<22)joint={s,z};
            if(z>47&&z<49)last={s,z};
        }
    }
    bool valid()const{return joint.z>0&&last.z>joint.z;}
    float kerb(float z)const{
        V a=z<joint.z?corner[0]:joint,b=z<joint.z?joint:last;
        return a.x+(b.x-a.x)*(z-a.z)/(b.z-a.z);
    }
    V at(float z,float offset)const{
        // At a mitred bend, a unit station increment is not a metre.
        V u=(st.at(1,z)-st.at(0,z)).unit();
        return st.at(kerb(z),z)+u*offset;
    }
    void pave(World& w)const;
};
}
Street::Street(const World& w){
    auto& main=w.find(1018).pts;
    auto& east=w.find(1344).pts;
    for(int i=0;i<4;i++){
        V a=main[i],b=i<3?main[i+1]:east[1];
        part[i]=district::line(a,b);
        join[i+1]=join[i]+(b-a).len();
    }
}
V Street::at(float s,float offset)const{
    // The sides of the two sections meet on the same mitre, even with
    // the asymmetric widening in front of the fire service.
    auto normal=[&](int j){
        V u=part[max(0,j-1)].u,v=part[min(3,j)].u;
        return (u+v).left()*(1/(1+dot(u,v)));
    };
    int i=0;
    while(i<3&&s>join[i+1])++i;
    float k=(s-join[i])/(join[i+1]-join[i]);
    return part[i].at(s-join[i])+(normal(i)*(1-k)+normal(i+1)*k)*offset;
}
float Street::along(V p)const{
    int i=0;
    while(i<3&&dot(p-part[i+1].p,part[i].u+part[i+1].u)>0)++i;
    float s=join[i]+dot(p-part[i].p,part[i].u);
    // Correct the small longitudinal shift at the section joints.
    float d=cross(part[i].u,p-part[i].p);
    return s+dot(p-at(s,d),part[i].u);
}
float Street::width(float s)const{
    if(s<27)return mouth+(wide-mouth)*clamp((s-18)/9,0.f,1.f);
    if(s<97)return wide+(narrow-wide)*clamp((s-78)/19,0.f,1.f);
    return narrow+(5-narrow)*clamp((s-140)/10,0.f,1.f);
}
float Street::lip(V p)const{
    float s=along(p);
    float run=fabsf(s-crossingCenter)-crossingWidth*.5f;
    if(run<1.45f&&min((p-edge(s)).len(),(p-at(s,-5)).len())<.38f)
        return .008f+.114f*clamp((run-.47f)/.98f,0.f,1.f);
    if(s<start||s>end||(p-edge(s)).len()>.38f)return .122f;
    for(auto c:entries){
        float d=fabsf(s-c.center)-c.half;
        if(d<1.14f)return .008f+.114f*clamp((d-.28f)/.86f,0.f,1.f);
    }
    return .122f;
}
void gradeStreet(World& w){
    if(!w.localBuildings)return;
    Street st(w);
    // The raw grid drops up to 19% across the paved entries. Keep the
    // direction of drainage and share one profile from road to threshold.
    const V mid=st.at(77,8);
    // Anchor near the east end where the Hanbit road crosses. The ground
    // at this tie-in must agree with the already graded Platinum frontage.
    const float datum=w.ground(st.at(136,8));
    auto fade=[](float t){
        t=clamp(t,0.f,1.f);
        return t*t*(3.f-2.f*t);
    };
    // Spread the western transition past the fire station. Fading the
    // adjustment inside its apron would steepen the approach to 17%.
    gradeLand(w,mid,200,[&](V p,float& h){
        float s=st.along(p);
        V origin=st.at(s),normal=st.at(s,1)-origin;
        float d=dot(p-origin,normal)/dot(normal,normal);
        // Return to the untouched grid before either parallel shop street
        // or the Hanbit crossing, including a full triangle of separation.
        float weight=fade((s+100.f)/127.f)*fade((154.f-s)/44.f)*
                     fade((d+55.f)/48.f)*fade((54.f-d)/25.f);
        if(weight<=0)return;
        // Ease the adjustment into the hill behind the storefronts.
        float target=datum-.032f*(s-136.f)-.018f*(d-8.f);
        float delta=target-h,t=clamp(fabsf(delta)-5.5f,0.f,1.f);
        float shift=min(fabsf(delta),5.5f)+t*(1.f-.5f*t);
        h+=.93f*weight*copysignf(shift,delta);
    });
    // Catch the runoff before the shop walk. The road falls toward the
    // channel and the five bays rise from it toward a common sill.
    const auto& fire=entries[0];
    V trough=st.edge(fire.center,fireChannel);
    const float low=w.ground(st.edge(fire.center,4.24f));
    gradeLand(w,trough,48,[&](V p,float& h){
        float s=st.along(p);
        V n=st.at(s,1)-st.at(s);
        float d=dot(p-st.at(s),n)/dot(n,n)-wide;
        float blend=fade((s-21.f)/7.f)*fade((57.f-s)/8.f)*
                    fade((d+15.f)/15.f)*fade((37.f-d)/16.f);
        if(blend<=0)return;
        float depth=d-fireChannel;
        float slope=.034f-.012f*fade(depth/15.f);
        float y=low-slope*(s-fire.center)+max(-.026f*depth,.013f*depth);
        h+=blend*(y-h);
    });
    // The raw grid climbs to a crest behind the station and drops
    // sharply at the side street. Ease into the lower northern block.
    WestWalk west(w,st);
    if(!west.valid())return;
    float origin=w.ground(west.at(12,1.5f)),tie=w.ground(west.at(86,3.8f));
    // Start descending earlier to leave a flatter turning area at the
    // rear drive. The 8 m between the two grade breaks includes both
    // transitions. Keep the same height at the level northern exit.
    auto ramp=[](float x,float length){
        float t=clamp(x,0.f,length);
        return .5f*t*t/length+max(0.f,x-length);
    };
    constexpr float turn=-.042f;
    float fall=(tie-origin+.041f*17-turn*8)/48;
    gradeLand(w,west.at(56,0),110,[&](V p,float& h){
        float s=st.along(p);
        V n=st.at(s,1)-st.at(s);
        float z=dot(p-st.at(s),n)/dot(n,n);
        float d=s-west.kerb(z);
        // Narrow the blend before the west zebra of JungSimsangga 2-gil.
        float north=fade((z-53)/27);
        float east=fade((15-10*north-d)/(10-7*north));
        // Carry the profile past both kerbs. Blending in the oncoming
        // lanes left a steep transverse ridge beside the divider.
        float road=fade((-d-.3f)/4.5f);
        float south=fade((z-9+14*road)/(10+8*road));
        float weight=south*fade((148-z)/52)*fade((d+68)/43)*east;
        if(weight<=0)return;
        float y=origin-.041f*(z-12)+(fall+.041f)*ramp(z-21,16)-fall*ramp(z-78,14);
        y+=(turn-fall)*(ramp(z-49,4)-ramp(z-57,4));
        y+=.018f*(fabsf(d)-1.5f)*(1-north);
        y+=.013f*max(0.f,-d-5);
        h+=weight*(y-h);
    });
}
void fit(World& w){
    if(!w.localBuildings)return;
    Street st(w);
    auto f=std::find_if(w.data.begin(),w.data.end(),[](const auto& road){return road.id==1592&&road.type=='C';});
    if(f==w.data.end())return;
    auto& curb=f->pts;
    // Include the old short radius but keep the northbound tangent
    // and the south side of the street in their mapped positions.
    auto curbPoint=[&](V p){
        float s=st.along(p);
        return (s>=start&&s<=end&&(p-st.at(s,5)).len()<.4f)||
               (s>9.5f&&s<start&&(p-st.at(s,5.7f)).len()<1.4f);
    };
    auto first=std::find_if(curb.begin(),curb.end(),curbPoint);
    if(first==curb.end())return;
    auto last=std::find_if_not(first,curb.end(),curbPoint);
    vector<float> stations(std::begin(breaks),std::end(breaks));
    for(int i=1;i<=2;i++)stations.push_back(st.join[i]);
    std::sort(stations.begin(),stations.end());
    vector<V> edge;
    for(V v:corner)if(v.x<start)edge.push_back(st.at(v.x,v.z));
    for(float s:stations)edge.push_back(st.edge(s));
    auto at=curb.erase(first,last);
    curb.insert(at,edge.begin(),edge.end());
    if(RearDrive::available(w))RearDrive(w).fit(w,st,curb);

    constexpr float scale=maskN/1280.f;
    auto px=[](float v){return clamp(int((v+640)*(maskN/1280.f)),0,maskN-1);};
    V a=st.at(corner[0].x),b=st.at(end);
    for(int j=px(b.z);j<=px(a.z+29);j++)for(int i=px(a.x-2);i<=px(b.x+11);i++){
        V p={(i+.5f)/scale-640,(j+.5f)/scale-640};
        float s=st.along(p);
        if(s<corner[0].x||s>end)continue;
        V v=st.at(s,1)-st.at(s);
        float z=dot(p-st.at(s),v)/dot(v,v);
        // Reserve the complete paved approach before the world seeds
        // vegetation. The fire engines cross a much deeper forecourt.
        float back=st.width(s)+4.99f;
        for(auto c:entries)if(fabsf(s-c.center)<c.half+.42f)back=max(back,c.back);
        if(s>=24.5f&&s<28)back=max(back,18.8f);
        if(s>=48.5f&&s<50.5f)back=entries[0].back;
        if(z<4.4f||z>back)continue;
        auto& mask=w.mask[j*maskN+i];
        float d=st.width(s)-z;
        if(s<start){
            for(size_t k=1;k<std::size(corner);++k){
                V l=corner[k-1],r=corner[k];
                if(s>r.x)continue;
                d=l.z+(s-l.x)*(r.z-l.z)/(r.x-l.x)-z;
                break;
            }
        }
        mask.asphalt=uint8_t(255*clamp(.5f+scale*d,0.f,1.f));
        mask.path=d<.2f?255:0;
    }
}
namespace {
using district::amber;
using district::ivory;
// The darker wearing course stops at the left jamb of Geumjeong.
// Follow the outside lane line through the western taper, keeping the
// gutter separate. Neither strip changes the traffic or walkway mask.
constexpr float sealEnd=73.f;
void outerLane(World& w,const Street& st){
    for(float s=start;s<sealEnd;s+=.5f){
        auto at=[&](float x,float t){
            float z=st.width(x)*2/3;
            V p=st.at(x,z+(st.width(x)-.32f-z)*t);
            return P{p,w.ground(p)+.009f};
        };
        w.select(st.edge(s,-1.5f),1);
        for(int j=0;j<6;j++){
            float a=j/6.f,b=(j+1)/6.f;
            w.quad(at(s,a),at(s+.5f,a),at(s+.5f,b),at(s,b),
                   {0x414149,Granite},.5f,.44f,s,j*.44f);
        }
        auto edge=[&](float x,float d){
            V p=st.edge(x,d);
            return P{p,w.ground(p)+.012f};
        };
        unsigned tone=int(s*2)%5==0?0x918b82:0xa9a399;
        w.quad(edge(s,-.32f),edge(s+.5f,-.32f),edge(s+.5f,-.09f),edge(s,-.09f),
               {tone,Granite},.5f,.23f,s,0);
    }
}
void carriageway(World& w,const Street& st){
    outerLane(w,st);
    auto line=[&](float a,float b,float z,float other,float size,uint32_t color,float gap=0){
        w.marking(st.at(a,z),st.at(b,other),size,color,gap);
    };
    // The outside through lane continues. The left-turn pocket ends at
    // the pedestrian crossing and tapers out towards the bus stop.
    constexpr float clear=crossingCenter+crossingWidth*.5f+.38f;
    constexpr float stop=clear+1.3f;
    district::surface(w,st.at(stop,.26f),st.edge(stop,-.57f),.39f,ivory,.031f);
    for(float s:{-1.f,1.f}){
        line(clear,st.join[1],s*.14f,s*.14f,.112f,amber);
        line(st.join[1],115,s*.14f,s*.14f,.112f,amber);
        line(115,119,s*.14f,.36f+s*.73f,.112f,amber);
        line(119,st.join[2],.36f+s*.73f,.36f+s*.73f,.112f,amber);
        line(st.join[2],147,.36f+s*.73f,.36f+s*.73f,.112f,amber);
        line(147,end,.36f+s*.73f,s*.14f,.112f,amber);
    }
    for(float s=115;s<=117.5f;s+=1.17f)
        line(s,s+1.02f,-.096f,.26f+(s-115)*.18f,.118f,amber);
    for(auto [a,b]:{std::pair{clear,st.join[1]},std::pair{st.join[1],st.join[2]},std::pair{st.join[2],end}}){
        line(a,b,-2.45f,-2.45f,.13f,ivory,5.86f);
        if(b<=st.join[1])line(a,70.06f,-4.69f,-4.69f,.11f,amber);
        line(max(a,84.f),b,-4.69f,-4.69f,.11f,amber);
    }
    for(float z:{2.92f,5.84f}){
        line(stop+.19f,27,z*st.width(stop+.19f)/wide,z,.126f,ivory);
        line(27,77,z,z,.126f,ivory,5.76f);
    }
    line(77,94,2.92f,.36f,.125f,ivory,5.76f);
    line(77,st.join[1],5.84f,3.91f,.125f,ivory,5.76f);
    line(st.join[1],97,3.91f,3.15f,.125f,ivory,5.76f);
    line(97,118,3.15f,3.61f,.125f,ivory,5.76f);
    line(118,st.join[2],3.61f,3.61f,.125f,ivory,5.76f);
    line(st.join[2],end,3.61f,2.55f,.125f,ivory,5.76f);
    for(float s:{24.f,65.f})for(int i=0;i<2;i++)
        arrow(w,st.at(s,1.48f+2.89f*i),-st.part[0].u,i==0?-1:0,i!=0,.81f);
    arrow(w,st.edge(54,-1.54f),-st.part[0].u,1,true,.72f);
    for(float z:{1.66f,4.57f})for(float sign:{-1.f,1.f})for(float t:{-1.f,1.f})
        line(106,106+t*1.69f,z+sign*.57f,z,.136f,ivory);
    // West of the World Plaza crossing the divider opens into a narrow
    // service island. No divider across the fire station exit.
    district::railing(w,st.at(65),st.at(st.join[1]));
    district::railing(w,st.at(st.join[1]),st.at(118,-.09f));
    for(int j=0;j<28;j++){
        float s=118.5f+j;
        V p=st.at(s,.36f),u=(st.at(s+.5f)-st.at(s-.5f)).unit();
        w.select(p,1);
        float y=w.ground(p);
        w.box(p,u,1.01f,1.17f,y-.027f,.164f,{0xaaaba4,Granite});
        w.box(p,u,1.01f,.91f,y+.127f,.026f,{0x877457});
    }
    w.block(st.at(118.57f,.36f),st.at(145.43f,.36f),.555f);
    district::railing(w,st.at(118,-.09f),st.at(146,-.09f));
    for(float s:{122.96f,126.18f,133.31f,140.27f,143.32f}){
        V p=st.at(s,.496f),u=(st.at(s+.5f)-st.at(s-.5f)).unit();
        w.select(p,1);
        float y=w.ground(p);
        w.box(p,u,1.63f,.69f,y+.13f,1.16f,{0xa69c8a,Metal});
        w.box(p,u,1.72f,.73f,y+1.29f,.049f,{0xc2bcab,Metal});
        for(int j=0;j<4;j++)
            w.box(p+u.left()*.351f,u,1.44f,.018f,y+.3f+j*.051f,.023f,{0x464949,Steel});
        w.box(p+u.left()*.354f,u,.025f,.018f,y+.19f,1.06f,{0x575852,Steel});
    }
    // The next block has a narrow hatched buffer and a low open rail.
    for(float side:{-1.f,1.f}){
        line(172,226,side*.44f,side*.44f,.102f,amber);
        line(172,226,side*2.59f,side*2.59f,.124f,ivory,5.86f);
        line(172,226,side*4.68f,side*4.68f,.115f,amber);
    }
    for(float s=172;s<225;s+=2.18f)
        line(s,s+.86f,-.36f,.36f,.128f,amber);
    district::railing(w,st.at(175),st.at(224));
}
void drain(World& w,const Street& st,float s,float half,float z,float width){
    for(float x=s-half;x<s+half-.01f;x+=.48f){
        float stop=min(s+half,x+.48f);
        auto at=[&](float t,float d,float y){
            V p=st.at(t,z+d*width);
            return P{p,w.ground(p)+y};
        };
        w.select(st.at(x,z),1);
        w.quad(at(x,0,.029f),at(stop,0,.029f),at(stop,1,.029f),at(x,1,.029f),{0x494743,Steel});
        w.select(st.at(x,z),2);
        for(int j=0;j<6;j++){
            float a=x+j*(stop-x)/6,b=a+(stop-x)*.06f;
            w.quad(at(a,0,.033f),at(b,0,.033f),at(b,1,.033f),at(a,1,.033f),{0x8d8980,Steel});
        }
    }
}
void fireLettering(World& w,const Street& st,float a){
    // The glyphs read vertically for a westbound driver.
    V u=st.part[0].u;
    int index=0;
    for(auto c:std::wstring_view(L"소방차출동로")){
        V p=st.edge(a+.95f+index++*3.25f,1.85f);
        w.select(p,1);
        parking_sign::Letter{w,p,u.left(),.032f,1.38f,{0xf6ca56,RoadPaint},u*1.69f}.glyph(c);
    }
    index=0;
    for(auto c:std::wstring_view(L"주정차금지")){
        V p=st.edge(a+2.4f+index++*3.19f,-.934f);
        w.select(p,1);
        parking_sign::Letter{w,p,u.left(),.032f,1.24f,{0xf5c33b,RoadPaint},u*2.10f}.glyph(c);
    }
}
// The three south-facing approaches on Jiseong-ro have different
// finishes, although the continuous public walk crosses all three.
struct Forecourt {
    World& w;
    const Street& st;
    Approach c;
    P at(float x,float d,float lift)const{
        V p=st.edge(c.center+x,d);
        return {p,w.ground(p)+lift};
    }
    void tile(float l,float r,float a,float b,float h,Paint paint){
        w.select(at(l,a,h).flat(),1);
        w.quad(at(l,a,h),at(r,a,h),at(r,b,h),at(l,b,h),paint,r-l,b-a,l,a);
    }
    void cover(float x,float d,float size){
        auto lid=[&](float radius,float h,Paint paint){
            auto pt=[&](float u,float v){return at(x+radius*u,d+radius*v,h);};
            w.select(pt(0,0).flat(),1);
            w.quad(pt(-1,-1),pt(1,-1),pt(1,1),pt(-1,1),paint,2,2,-1,-1);
        };
        lid(size,.032f,{0x524642,Cover});
        lid(size-.032f,.035f,{0x806253,Cover});
    }
    void inlet(float x){
        // Recessed grate in the gutter, on the asphalt side of the lip.
        tile(x-.272f,x+.272f,-.424f,-.112f,.029f,{0x676460,Steel});
        for(int i=-4;i<=4;++i){
            float t=x+i*.056f;
            tile(t-.019f,t+.019f,-.405f,-.13f,.032f,{0x282a2b,Metal});
        }
        for(float z:{-.323f,-.234f})
            tile(x-.256f,x+.256f,z,z+.015f,.035f,{0x625d59,Steel});
    }
    void fireExit(){
        float a=c.center-c.half;
        float end=c.back-st.width(c.center);
        // Rounded ends of the footway. The returns turn in behind the
        // signal posts and stop short of the tactile warning blocks.
        for(float side:{-1.f,1.f}){
            for(int j=0;j<8;j++){
                auto corner=[&](int i,float r,float y){
                    float angle=(side>0?i:8-i)*pi/16.f;
                    return at(side*(c.half+.91f-r*sinf(angle)),.86f-r*cosf(angle),y);
                };
                w.select(corner(j,.68f,0).flat(),1);
                w.quad(corner(j,.60f,.025f),corner(j+1,.60f,.025f),
                       corner(j+1,.77f,.025f),corner(j,.77f,.025f),{0xa29e98,Granite});
            }
            for(float d=.86f;d<3.43f;d+=.47f){
                float x=side*(c.half+.225f);
                tile(x-.085f,x+.085f,d,min(3.43f,d+.466f),.025f,{0x9d9995,Granite});
            }
            float pad=side*(c.half+.64f);
            tile(pad-.25f,pad+.25f,1.27f,2.96f,.028f,{0xe9b643,Tactile});
        }
        // Keep the white boundary on the graded asphalt. Short strips
        // follow the valley at the long drain instead of bridging it.
        for(float side:{-1.f,1.f}){
            float x=side*(c.half-.14f);
            for(float d=.32f;d<end;d+=.58f)
                tile(x-.06f,x+.06f,d,min(end,d+.58f),.024f,{ivory,RoadPaint});
        }
        for(int k=0;k<13;k++){
            float x=-9.68f+k*1.55f;
            tile(x,x+.7f,.31f,.46f,.024f,{0xe6e3dc,RoadPaint});
        }
        for(int k=-20;k<20;k++)
            tile(.505f*k,.505f*(k+1),3.14f,3.26f,.024f,{ivory,RoadPaint});
        drain(w,st,c.center-.22f,c.half-.69f,wide+fireChannel-.17f,.34f);
        // Removable sections, dark joints and the wider western catchpit.
        for(int i=0;i<20;i++){
            float x=-9.83f+i*.96f;
            tile(x,x+.029f,3.38f,3.72f,.037f,{0x343235,Metal});
        }
        tile(-10.39f,-9.83f,3.2f,3.81f,.033f,{0x524b48,Steel});
        for(int j=0;j<8;j++){
            float x=-10.36f+j*.064f;
            tile(x,x+.041f,3.24f,3.77f,.036f,{0x26272a,Metal});
        }
        // Square access frame beyond the drain, with its adjacent round lid.
        tile(1.41f,2.29f,5.42f,6.30f,.022f,{0x655a53,Steel});
        tile(1.46f,2.24f,5.47f,6.25f,.025f,{0x756961,Steel});
        cover(1.85f,5.86f,.33f);
        cover(3.65f,6.74f,.27f);
        cover(2.86f,.99f,.282f);
        cover(-6.43f,-1.98f,.307f);
        cover(8.3f,-1.86f,.297f);
        // Narrow grate across the concrete gutter, just east of the lid.
        tile(3.41f,3.88f,-.317f,-.102f,.022f,{0x585451,Steel});
        for(int j=0;j<7;j++){
            float t=3.434f+j*.064f;
            tile(t,t+.035f,-.303f,-.109f,.025f,{0x2c2928,Metal});
        }
        // Faded pairs on the older bitumen. The outside pair has a
        // darker rectangular repair between the wheel tracks.
        for(float station:fireLanes){
            float x=station-c.center;
            for(float side:{-1.f,1.f}){
                float mark=x+side*1.39f;
                for(int j=0;j<10;j++){
                    float d=end-4.7f+.47f*j;
                    bool worn=(j+int(station)*3+int(side))%7==0;
                    tile(mark-.064f,mark+.064f,d,d+.47f,.026f,
                         {worn?0xb6a062u:0xd8b550u,RoadPaint});
                }
            }
        }
        fireLettering(w,st,a);
    }
    void build(){
        bool clinic=c.building==79,brown=c.building==77;
        float stop=c.back-st.width(c.center)-.045f;
        int cols=brown?17:clinic?20:10;
        int rows=brown?21:clinic?16:19;
        float cell=2*c.half/cols,depth=(stop-.119f)/rows;
        for(int j=0;j<rows;j++)for(int i=0;i<cols;i++){
            float l=-c.half+cell*i,d=.119f+depth*j;
            unsigned h=(i*8609u+j*7907u)*2654435761u;
            h=(h^(h>>12))*2246822519u;
            if(brown&&j<rows-4){
                // Pairs of long clay blocks turn a quarter turn on the
                // approach. The bricks at the sill are noticeably paler.
                bool turn=(i+j)%2;
                for(int k=0;k<2;k++){
                    float x=l+(turn?0:cell*.5f*k),z=d+(turn?depth*.5f*k:0);
                    unsigned shade=h>>(k*8);
                    // The August view shows a dark staggered repair
                    // towards the door, between the two worn wheel paths.
                    bool wheel=fabsf(fabsf(l+.5f*cell)-.86f)<.31f;
                    bool mend=j>5+int((shade>>6)%4)&&j<15&&i>0&&i<16;
                    unsigned tone=shade%13<2?0x735047u:shade%13<4?0x886250u:0x97856du;
                    if(mend&&shade%9<(wheel?3u:6u))tone=shade%2?0x534744:0x604e47;
                    else if(wheel)tone+=0x0a0a09;
                    if(j>=rows-6&&i>=3&&i<=11)tone=0xb4aaa4u;
                    tile(x+.003f,x+(turn?cell:cell*.5f)-.003f,z+.003f,z+(turn?depth*.5f:depth)-.003f,
                         .021f,{tone+((shade>>4)%12)*0x010101u,Granite});
                }
            }else{
                unsigned stone=clinic?0xbab9b6u:brown?0xa59f99u:0xb7ada2u;
                if((h>>24)<35)stone-=0x101010u;
                tile(l+.003f,l+cell-.003f,d+.003f,d+depth-.003f,.021f,
                     {stone+((h>>7)%16)*0x010101u,Granite});
            }
        }
        // Short granite returns at both ends of the dropped kerb.
        for(float side:{-1.f,1.f})for(int k=0;k<8;k++){
            auto pt=[&](int j,float r){
                float a=pi*j/16.f;
                return at(side*(c.half+.68f-r*sinf(a)),.80f-r*cosf(a),.024f);
            };
            w.select(pt(k,.67f).flat(),1);
            w.quad(pt(k,.57f),pt(k+1,.57f),pt(k+1,.69f),pt(k,.69f),{0x8d8d8d,Granite});
        }
        if(clinic){
            // The ochre stripe fades before the building, beyond the
            // through path. The two tactile stems point to the windows.
            tile(-.074f,.074f,.18f,3.94f,.027f,{0xc8964f,RoadPaint});
            inlet(1.86f);
            cover(c.half+2.15f,3.02f,.294f);
            cover(c.half+4.34f,1.24f,.324f);
            cover(c.half+5.44f,-1.56f,.312f);
        }else if(brown){
            // Grey sill, worn grout and a salmon strip at the lobby.
            // Keep the grated channel, guide and both access covers exposed.
            for(int j=0;j<16;j++){
                float x=-c.half+2*c.half*j/16.f;
                tile(x+.002f,x+2*c.half/16-.002f,.12f,.227f,.025f,
                     {j%5?0x75716cu:0x888077u,Granite});
                tile(x+.003f,x+2*c.half/16-.003f,stop-1.19f,stop-1.12f,.025f,{0x48423e,Stone});
            }
            for(int j=0;j<6;j++)for(int k=0;k<5;k++){
                float x=c.half+.085f+.286f*j,z=stop-2.41f+.205f*k;
                tile(x,x+.28f,z,z+.199f,.022f,
                     {(j+2*k)%7?0xa3665au:0xac7365u,Granite});
            }
            cover(-c.half-1.38f,3.22f,.314f);
            cover(-c.half-1.65f,1.09f,.302f);
        }else{
            inlet(3.26f);
            cover(1.71f,3.13f,.297f);
            cover(2.91f,3.44f,.288f);
            tile(-c.half-.74f,-c.half-.14f,.31f,.72f,.032f,{0x585653,Steel});
            for(int k=0;k<9;k++){
                float x=-c.half-.718f+.063f*k;
                tile(x,x+.039f,.333f,.696f,.035f,{0x313033,Metal});
            }
        }
    }
};
constexpr float elbow=mouth+3.52f;
void WestWalk::pave(World& w)const{
    if(!valid())return;
    // The through guide turns north on the inside of the two landings.
    // Keep each course short enough to follow the actual terrain facets.
    auto course=[&](float z,float end,float l,float r,float u,float v,float lift,Paint paint,bool soil=false){
        int n=max(1,int(ceilf(max(r-l,v-u)/.58f)));
        auto vertex=[&](float x,float depth){
            V p=st.at(x,depth);
            return P{p,w.ground(p)+lift};
        };
        for(int j=0;j<n;++j){
            float a=l+(r-l)*j/n,b=l+(r-l)*(j+1)/n;
            float c=u+(v-u)*j/n,d=u+(v-u)*(j+1)/n;
            w.select(st.at(a,z),1);
            if(b-a<.001f){
                w.tri(vertex(a,z),vertex(d,end),vertex(c,end),paint);
                continue;
            }
            Paint color=paint;
            if(soil){
                // Patches of exposed aggregate and darker soil at
                // the wall. Keep the world's tree random stream intact.
                int k=int(7*a+3*z)+int(5*sinf(z*1.16f+a*.69f));
                if(j==n-1)color={0x5f554b,Granite};
                else if(j)color={k%9<3?0x6a634b:k%7<4?0x776958u:0x706352u,Granite};
            }
            w.quad(vertex(a,z),vertex(b,z),vertex(d,end),vertex(c,end),color,
                   b-a,end-z,a,z);
        }
    };
    auto ribbon=[&](float z,float end,float a,float b,float lift,Paint paint){
        course(z,end,kerb(z)+a,kerb(z)+b,kerb(end)+a,kerb(end)+b,lift,paint);
    };
    // Fan the last few paving courses into the curved kerb.
    for(size_t k=1;k<std::size(corner);++k){
        V a=corner[k],b=corner[k-1];
        course(a.z,b.z,min(start,a.x+.1f),start,b.x+.1f,start,.013f,{0xa8a6a3,BrickGrey});
    }
    const auto& wall=w.find(86).pts;
    auto soilEnd=[&](float z){
        float right=24.5f;
        V p=st.at(0,z),u=st.at(1,z)-p;
        for(size_t k=0;k<wall.size();k++){
            V a=wall[k],d=wall[(k+1)%wall.size()]-a;
            float den=cross(d,u);
            if(fabsf(den)<.0001f)continue;
            float t=cross(p-a,u)/den;
            if(t>=0&&t<=1)right=min(right,st.along(a+d*t));
        }
        return right;
    };
    auto back=[&](float z){return kerb(z)+3.01f+2.92f*clamp((16.f-z)/(16.f-elbow),0.f,1.f);};
    auto granite=[](int j){
        constexpr unsigned tone[]={0x857562,0x807060,0x877661,0x806e5e,0x8a7b67};
        return Paint{tone[j%5],Granite};
    };
    float stop=last.z-.5f;
    for(float z=corner[0].z;z<stop;){
        float end=min(z+.46f,stop);
        if(z<elbow)end=min(end,elbow);
        if(z<joint.z)end=min(end,joint.z);
        ribbon(z,end,-.31f,-.10f,.012f,{0x88867f,Granite});
        ribbon(z,end,.098f,.30f,.014f,{0x8e8e89,Granite});
        if(z<elbow){
            course(z,end,kerb(z)+.30f,start,kerb(end)+.30f,start,.013f,{0xaba9a5,BrickGrey});
        }else{
            int j=int(z*2.18f);
            course(z,end,kerb(z)+.30f,back(z),kerb(end)+.30f,back(end),.013f,
                   {j%13==3?0x93989cu:0xa1a6aau,BrickGrey});
            // Bare earth behind the paving follows the chamfered wall.
            float a=soilEnd(z),b=soilEnd(end);
            course(z,end,back(z),back(z)+.13f,back(end),back(end)+.13f,.014f,{0xa5967d,Granite});
            course(z,end,back(z)+.13f,a,back(end)+.13f,b,.012f,granite(j),true);
            // Scuffed tile corners and scattered leaf litter along
            // the dirt seam. Leave tactile paving and the kerb clear.
            w.select(st.at(back(z),z),2);
            for(int i=0;i<7;i++){
                float t=(i+.5f)/7.f;
                float s=back(z)*(1-t)+back(end)*t+.145f+.24f*sinf(j*61.f+i*27.f);
                float y=z+(end-z)*t;
                auto leaf=[&](float x,float d){
                    V p=st.at(s+x,y+d);
                    return P{p,w.ground(p)+.022f};
                };
                float r=.008f+.003f*((j+i*7)%6);
                w.tri(leaf(-r,-r),leaf(2*r,0),leaf(0,r),{(i+j)%2?0x887249u:0x514c36u,Granite});
            }
            if(j%4!=1){
                float x=.52f+((j*7)%9)*.21f;
                ribbon(z,end,x,x+.22f,.021f,{j%3?0xbfc1bdu:0x777f84u,BrickGrey});
            }
        }
        z=end;
    }
    for(float z=mouth+2.25f;z<stop;z+=.48f){
        float end=min(stop,z+.48f);
        float width=.15f;
        auto pt=[&](float t,float x){
            V p=at(t,2.10f+x);
            return P{p,w.ground(p)+.026f};
        };
        w.select(at(z,2.10f),1);
        w.quad(pt(z,width),pt(end,width),pt(end,-width),pt(z,-width),
               {0xe6b641,Guide},end-z,2*width,z,0);
    }
    // Drop inlet on the far side of the north crossing. The second
    // yellow stripe stops beside the cabinet, short of the paired covers.
    ribbon(12.68f,13.41f,-.41f,-.112f,.026f,{0x464640,Steel});
    for(int i=0;i<11;i++){
        float z=12.7f+i*.064f;
        ribbon(z,z+.035f,-.385f,-.134f,.030f,{0x282829,Metal});
    }
    for(float z=13.83f;z<19.8f;z+=.5f)
        district::surface(w,at(z,-.606f),at(min(z+.5f,19.8f),-.606f),.112f,amber,.03f);
    Forecourt details{w,st,{0,0,0,0}};
    auto lid=[&](float z,float d,float r){
        float x=kerb(z)+d;
        details.cover(x,z-st.width(x),r);
    };
    lid(22.25f,2.39f,.233f);
    lid(23.22f,1.51f,.248f);
    lid(32.63f,1.35f,.21f);
    details.cover(13.79f,2.83f,.32f);
    details.cover(10.37f,-.66f,.292f);
    details.cover(11.60f,-.93f,.264f);
    details.cover(12.96f,-2.28f,.30f);
}
void pavement(World& w,const Street& st){
    WestWalk west(w,st);
    west.pave(w);
    if(RearDrive::available(w)&&west.valid()){
        float tie=west.last.z-.5f;
        RearDrive rear(w);
        rear.paint(w,west.at(tie,1.95f),west.at(tie,2.25f));
        if(BankCycle::fits(w,rear))BankCycle(w,rear).draw(w);
    }
    for(float s=start;s<end;s+=.5f){
        const float mid=s+.25f;
        const Approach* drive=nullptr;
        bool border=false;
        for(auto& c:entries){
            float d=fabsf(mid-c.center)-c.half;
            if(d<=0)drive=&c;
            if(d>0&&d<.66f)border=true;
        }
        bool fire=drive&&drive->building==86;
        auto slab=[&](float left,float right,float y,Paint mat,
                      float l0=0,float l1=0,float r0=.5f,float r1=.5f){
            auto v=[&](float x,float d){
                V p=st.edge(x,d);
                return P{p,w.ground(p)+y};
            };
            w.select(st.edge(mid,(left+right)*.5f),1);
            w.quad(v(s+l0,left),v(s+r0,left),v(s+r1,right),v(s+l1,right),
                   mat,r0-l0,right-left,s+l0,left);
        };
        slab(.095f,.325f,.014f,{0x99948a,Granite});
        float back=drive?drive->back-st.width(mid):min(14.13f-st.width(mid),7.29f);
        if(west.valid()&&mid<24.5f)back=elbow-st.width(mid);
        bool lobby=mid>=24.5f&&mid<28;
        bool alley=mid>=48.5f&&mid<50.5f;
        if(lobby)back=18.8f-st.width(mid);
        if(alley)back=entries[0].back-st.width(mid);
        for(float d=.325f;d<back;d+=.65f){
            float next=min(back,d+.65f);
            bool joint=int(s*2)%9==0||fabsf(d-3.58f)<.03f;
            uint32_t paving=joint?0x999489:0xb9b4ae;
            if(d<1.5f&&!drive)paving=0x938c83;
            if(mid<24.5f)paving=joint?0x93989c:0xa1a6aa;
            if(lobby&&d>=3.5f)paving=0xb4b1af;
            if(alley&&d>=3.5f)paving=0x817e7d;
            if(drive&&drive->building==77)paving=joint?0x987158:0xb4917a;
            if(fire){
                paving=d>3.5f?0x716d70:0x878383;
                // The June view shows two uneven dark strips and a
                // short cross patch at the long channel. Split the paving
                // itself so there is no overlay between the yellow guides.
                if(d>4.15f&&s>=45&&s<46.5f){
                    unsigned row=unsigned(d*41.f);
                    unsigned seed=(row+unsigned(2*s)*17u)*2654435761u;
                    const Paint dark((seed>>25)%3?0x454247:0x4d494b,Granite);
                    const Paint edge((seed>>21)%3?0x585557:0x625e60,Granite);
                    auto join=[](float depth){
                        return .077f+.135f*(.5f+.5f*sinf(2.87f*depth))
                              +.047f*(.5f+.5f*sinf(8.12f*depth+.72f));
                    };
                    float a=join(d),b=join(next);
                    if(s==45.f){
                        slab(d,next,.013f,edge,0,0,a,b);
                        slab(d,next,.013f,dark,a,b);
                    }else if(s==45.5f){
                        slab(d,next,.013f,dark,0,0,.47f-a,.47f-b);
                        slab(d,next,.013f,d<6.f?edge:Paint(paving,Granite),.47f-a,.47f-b);
                    }else{
                        slab(d,next,.013f,dark,0,0,.21f+a,.21f+b);
                        slab(d,next,.013f,edge,.21f+a,.21f+b);
                    }
                    continue;
                }
                if(d>=3.5f&&d<4.15f&&s>=44&&s<47.5f)paving=0x504e51;
            }
            // Use the matte aggregate on the apron. Chipped paint belongs
            // only on the lettering, outer lines and short bay guides.
            bool aggregate=fire||(alley&&d>=3.5f);
            slab(d,next,.013f,{paving,aggregate?Granite:BrickGrey});
        }
        if(drive)continue;
        if(border&&(lobby||alley))continue; // pads set back from the returns above
        bool crossingTurn=s==14.5f||s==start;
        slab(1.95f,2.25f,.026f,{0xe6b641,border||crossingTurn?Tactile:Guide});
        if(border){
            bool shop=(mid>57&&mid<80)||(mid>120&&mid<128);
            if(shop)slab(2.25f,2.96f,.026f,{0xe9b643,Tactile});
            slab(shop?1.27f:.74f,1.95f,.026f,{0xe9b643,Tactile});
        }
    }
    // Keep the northern pad entirely on the landing. A standard pad
    // centred on that arm would straddle the round kerb at its south end.
    Forecourt turn{w,st,{0,0,0,0}};
    for(int i=0;i<4;i++){
        float d=1.2f+.6f*i;
        turn.tile(10.31f,10.91f,d,d+.6f,.027f,{0xe7b24b,Tactile});
    }
    turn.tile(10.91f,start,1.95f,2.25f,.026f,{0xe6b641,Guide});
    turn.tile(14.6f,14.9f,.88f,1.95f,.027f,{0xe6b641,Guide});
    turn.inlet(16.64f);
    // Double no-parking stripes stop short of the drain and return
    // around the corner on the opposite side of the opening.
    for(float d:{-.45f,-.64f}){
        for(float s=18;s<27.5f;s+=.5f)
            district::surface(w,st.edge(s,d),st.edge(s+.5f,d),.118f,amber,.031f);
        V prev=st.at(corner[0].x+d,corner[0].z);
        for(size_t j=1;j<std::size(corner);++j){
            V v=corner[j];
            V t=j+1<std::size(corner)?(corner[j+1]-corner[j-1]).unit():V{1,0};
            v=v+t.left()*d;
            V q=st.at(v.x,v.z);
            district::surface(w,prev,q,.118f,amber,.031f);
            prev=q;
        }
    }
    for(float s=sealEnd;s<end;s+=.5f){
        // Leave the small inlet at Samhyeon between dashes.
        if(s>=127&&s<128)continue;
        bool red=s>=79&&s<94;
        bool dashed=(s>57&&s<79)||(s>93&&s<100)||(s>120&&s<130);
        if(!dashed||int(s*2)%4<2)
            w.marking(st.edge(s,-.31f),st.edge(s+.5f,-.31f),red?.158f:.114f,red?0xcd4230:amber);
    }
    Forecourt{w,st,entries[0]}.fireExit();
    for(auto c:entries)if(c.building!=86){
        // Leave the shared walk flush. The drain is on the building side.
        drain(w,st,c.center,c.half-.27f,c.back-.55f,.19f);
        if(c.building)Forecourt{w,st,c}.build();
    }
    // Closely spaced black balusters in front of the pharmacy, open
    // at the pedestrian passage. Follow the bend along the actual kerb.
    for(auto [a,b]:{std::pair{79.53f,93.68f},std::pair{99.52f,121.06f}}){
        int n=int(ceilf((b-a)/2.4f));
        for(int i=0;i<n;i++){
            V p=st.edge(a+(b-a)*i/n,.49f),q=st.edge(a+(b-a)*(i+1)/n,.49f);
            w.select(p,1);
            V u=(q-p).unit();
            float length=(q-p).len();
            Paint frame{0x332f2e,Steel};
            for(float height:{.16f,.914f})w.pole({p,w.ground(p)+height},{q,w.ground(q)+height},.034f,frame,5);
            w.block(p,q,.049f);
            w.select(p,2);
            for(int j=0;j<=12;j++){
                if(i&&j==0)continue;
                V v=p+u*(length*j/12);
                bool post=j==0||j==12;
                w.box(v,u,post?.082f:.025f,.046f,w.ground(v)+(post?0:.16f),post?.96f:.76f,frame);
            }
        }
    }
}
}
void paint(World& w){
    if(!w.localBuildings)return;
    Street st(w);
    carriageway(w,st);
    pavement(w,st);
}
}
