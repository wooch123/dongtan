#include "streets.hpp"
#include "frontage.hpp"
#include "market.hpp"
#include "autos.hpp"
#include "northshops.hpp"
#include "street_grade.hpp"
#include "parking_meter.hpp"
#include "station_corner.hpp"
#include "tower_walk.hpp"
#include "tower_bin.hpp"
#include "civic_gate.hpp"
#include "rank_cycle.hpp"
#include "plaza_booth.hpp"
#include "north_boarding.hpp"
#include "north_verge.hpp"
#include "rank_return.hpp"

namespace village::mobility::northshops {
namespace {
constexpr Section shape[]={
    {13,0,3.30f},{18,0,3.30f},{33,-1.58f,3.80f},{46,-1.25f,3.80f},
    {74,.48f,3.80f},{93,.98f,3.80f},{126,1.58f,3.80f},
    {139,2.04f,3.80f},{147,1.59f,3.62f},{154,0,3.30f}
};
}
Section Lane::section(float s)const{
    auto a=shape[0];
    for(size_t i=1;i<std::size(shape);i++){
        auto b=shape[i];
        if(s<=b.s){
            float t=clamp((s-a.s)/(b.s-a.s),0.f,1.f);
            return {s,a.centre+t*(b.centre-a.centre),a.half+t*(b.half-a.half)};
        }
        a=b;
    }
    return {s,a.centre,a.half};
}
// The elevation grid dips between both rows of shops. Preserve the
// direction of that dip, but reduce its amplitude across the whole
// street so that the doorways, kerbs and traffic share one profile.
void gradeStreet(World& w){
    if(!w.localBuildings)return;
    Lane lane(w);
    const float datum=.5f*(w.ground(lane.center(crossings[0].station))+
                            w.ground(lane.center(crossings[1].station)));
    const float centre=.5f*(shape[0].s+shape[std::size(shape)-1].s);
    V mid=lane.center(centre);
    auto fade=[](float t){
        t=clamp(t,0.f,1.f);
        return t*t*(3.f-2.f*t);
    };
    // The service passage and Park View have surveyed thresholds at
    // opposite grades. Keep their crossfalls while easing the hill.
    struct Drainage {Cut cut;float slope;};
    vector<Drainage> drains;
    for(auto c:lane.cuts)if(c.id==103||c.id==94){
        float rise=w.ground(lane.kerb(c.s,c.side,c.depth))-w.ground(lane.kerb(c.s,c.side));
        drains.push_back({c,rise/c.depth});
    }
    gradeLand(w,mid,204,[&](V p,float& h){
        float s=lane.along(p),d=lane.across(p)-lane.section(s).centre;
        // Reach past both end crossings before fading the correction.
        // Starting this blend at the driveways steepens the west zebra.
        float weight=fade((166.f-fabsf(s-centre))/92.f)*fade((74.f-fabsf(d))/62.f);
        if(weight<=0)return;
        // Limit corrections outside the shopfronts. The quadratic
        // shoulder matches both the central slope and the flat cap.
        float delta=datum-h,t=clamp(fabsf(delta)-5.f,0.f,1.f);
        float magnitude=min(fabsf(delta),5.f)+t*(1.f-.5f*t);
        float correction=copysignf(magnitude,delta);
        for(auto [c,slope]:drains){
            float z=d*c.side-lane.section(s).half;
            float blend=fade((c.half+12.f-fabsf(s-c.s))/10.f)*
                        fade((z+7.f)/5.f)*fade((c.depth+12.f-z)/10.f);
            correction+=blend*slope*z;
        }
        h+=.76f*weight*correction;
    });
}
void fit(World& w){
    if(!w.localBuildings)return;
    Lane lane(w);
    constexpr float start=shape[0].s,end=shape[std::size(shape)-1].s;
    for(auto& f:w.data)if(f.type=='C'&&(f.id==1585||f.id==1592)){
        float side=f.id==1585?1.f:-1.f;
        for(size_t i=1;i<f.pts.size();i++){
            V p=f.pts[i-1],q=f.pts[i];
            if(min(lane.along(p),lane.along(q))>start||max(lane.along(p),lane.along(q))<end||
               fabsf(lane.across(p)-side*3.3f)>.35f||fabsf(lane.across(q)-side*3.3f)>.35f)continue;
            vector<V> pts;
            if(side>0){
                // Replace the small polygonal corner before inserting
                // the fitted straight. Keep the northbound tangent.
                if(lane.along(p)>lane.along(q))break;
                auto prev=i;
                while(prev>0&&lane.across(f.pts[prev-1])<3.30f+Lane::radiusWest&&
                      lane.along(f.pts[prev-1])>9.f)--prev;
                f.pts.erase(f.pts.begin()+prev,f.pts.begin()+i);
                i=prev;
                for(int j=24;j>0;--j)pts.push_back(lane.turn(j*1.57079633f/24));
            }
            for(auto k:shape)if(side<0||k.s>=Lane::tangent)pts.push_back(lane.kerb(k.s,side));
            if(lane.along(p)>lane.along(q))std::reverse(pts.begin(),pts.end());
            f.pts.insert(f.pts.begin()+i,pts.begin(),pts.end());
            break;
        }
    }
    // Retain plaza and ramp surfaces beyond the two narrow strips of
    // reclaimed roadway. Don't write into the adjoining intersections.
    constexpr float scale=maskN/1280.f;
    auto px=[](float v){return clamp(int((v+640)*(maskN/1280.f)),0,maskN-1);};
    V a=lane.base.at(start),b=lane.base.at(end);
    for(int j=px(b.z-8);j<=px(a.z+17);j++)for(int i=px(a.x-8);i<=px(b.x+8);i++){
        V p={(i+.5f)/scale-640,(j+.5f)/scale-640};
        float s=lane.along(p);
        float z=lane.across(p)-3.30f;
        bool bend=s>=Lane::tangent-Lane::radiusWest-.3f&&s<Lane::tangent&&z>-.4f&&z<Lane::radiusWest;
        if(!bend&&(s<start-.65f||s>end+1.91f))continue;
        auto k=lane.section(s);
        float distance=k.half-fabsf(lane.across(p)-k.centre);
        if(bend)distance=(p-lane.turn(0,Lane::radiusWest)).len()-Lane::radiusWest;
        if(distance< -3.95f)continue;
        auto& mask=w.mask[j*maskN+i];
        mask.asphalt=uint8_t(255*clamp(.5f+scale*distance,0.f,1.f));
        if(distance<.3f)mask.path=255;
        else if(bend)mask.path=0;
    }
}
float lip(const Lane& lane,V p){
    float s=lane.along(p);
    auto k=lane.section(s);
    float side=lane.across(p)>k.centre?1.f:-1.f;
    if((p-lane.kerb(s,side)).len()>.48f)return .122f;
    // The two tapers overlap on the narrow island at Parkview. Taking
    // the first match produced a step where that taper ran out.
    float h=.122f;
    for(auto c:lane.cuts)if(c.contains(s,side,1.19f)){
        float d=fabsf(s-c.s)-c.half;
        h=min(h,.008f+.114f*clamp((d-.24f)/.95f,0.f,1.f));
    }
    for(auto c:crossings){
        float gap=fabsf(s-c.station)-c.half;
        if(gap<1.58f)h=min(h,.008f+.114f*clamp((gap-.45f)/1.13f,0.f,1.f));
    }
    return h;
}
namespace {
// Locate the first facade on a ray from the kerb. In gaps, keep
// paving through the pedestrian passages but stop before the next row.
float depth(const World& w,const Lane& lane,float s,float side){
    V origin=lane.kerb(s,side),v=lane.base.u.left()*side;
    float back=side>0?10.92f:10.46f;
    if(s>145)back=min(back,4.33f);
    for(int id:{78,80,85,93,92,94,103,108,116}){
        auto& pts=w.find(id).pts;
        V prev=pts.back();
        for(V q:pts){
            float a=lane.along(prev),b=lane.along(q);
            if(s>=min(a,b)&&s<=max(a,b)&&fabsf(b-a)>.001f){
                V p=prev+(q-prev)*((s-a)/(b-a));
                float t=dot(p-origin,v);
                if(t>0.f)back=min(back,t+.045f);
            }
            prev=q;
        }
    }
    return back;
}
// Blue pay-and-display post and a short wraparound guard at the end
// of each group of bays. The clear pedestrian throughway is behind it.
void meter(World& w,const Lane& lane,float s,float side){
    V u=lane.frame(s).u;
    parkingMeter(w,lane.kerb(s,side,.65f),u,u.left()*(-side));
}
// World::pole builds only the sides. Close the exposed end faces of the
// reader and anchors with the same angular origin as their tubes.
void meterCap(World& w,P p,P normal,float radius,Paint paint,int sides){
    P x=cross(normal,fabsf(normal.y)>.85f?P{0,0,1}:P{0,1,0}).unit()*radius;
    P y=cross(normal,x),last=x;
    for(int i=1;i<=sides;++i){
        float t=i*(2*pi/sides);
        P next=x*cosf(t)+y*sinf(t);
        w.tri(p,p+last,p+next,paint);
        last=next;
    }
}
// The City Plus and tower posts have a guard in front of the cabinet.
// Its legs are on the pavement, clear of the gutter and the bay stripe.
void frontGuardMeter(World& w,const Lane& lane,float s,float curbSide){
    V u=lane.frame(s).u*curbSide,v=-u.left(),p=lane.kerb(s,curbSide,.65f);
    float h=w.ground(p);
    w.select(p,1);
    constexpr Paint enamel{0x2852b6,Plain},black{0x1d2024,Metal},stripe{0xe6ae35,Metal};
    w.box(p,u,.342f,.35f,h-.024f,.086f,{0x7d8081,Steel});
    w.box(p,u,.261f,.261f,h+.062f,1.282f,enamel);
    w.box(p,u,.283f,.282f,h+1.344f,.025f,{0x63778e,Metal});
    for(float sign:{-1.f,1.f}){
        w.box(p+v*(sign*.132f),u,.201f,.006f,h+.206f,.122f,{0xd2d0c8,Plain});
        w.box(p+v*(sign*.132f),u,.187f,.006f,h+.395f,.088f,{0xbbc7cf,Plain});
    }
    // Pale fascia, dark round reader and a recessed horizontal slot.
    w.box(p+v*.138f,u,.211f,.022f,h+.508f,.754f,{0xc1c6c6,Steel});
    w.pole({p+v*.148f,h+1.057f},{p+v*.162f,h+1.057f},.086f,{0x777e83,Metal},14);
    meterCap(w,{p+v*.162f,h+1.057f},{v,0},.086f,{0x777e83,Steel},14);
    w.pole({p+v*.161f,h+1.057f},{p+v*.168f,h+1.057f},.078f,black,14);
    meterCap(w,{p+v*.168f,h+1.057f},{v,0},.078f,{0x181f29,Plain},14);
    w.box(p+v*.155f,u,.156f,.014f,h+.816f,.053f,{0x566171,Steel});
    w.box(p+v*.163f,u,.119f,.005f,h+.835f,.017f,black);
    w.box(p+v*.152f,u,.137f,.009f,h+.604f,.092f,{0x5a7a9e,Metal});
    w.box(p+v*.152f,u,.113f,.009f,h+1.195f,.025f,{0xb75343,Metal});
    w.block(p-u*.06f,p+u*.06f,.157f);
    V q=p+v*.314f;
    auto point=[&](float x,float y){return P{q+u*x,h+y};};
    for(float side:{-1.f,1.f}){
        float x=.237f*side;
        w.pole(point(x,-.018f),point(x,.036f),.067f,black,9);
        w.pole(point(x,.03f),point(x,.571f),.035f,black,9);
        w.pole(point(x,.255f),point(x,.468f),.037f,stripe,9);
        auto bend=[&](int i){
            return point(side*(.152f+.085f*cosf(i*pi/8)),.57f+.085f*sinf(i*pi/8));
        };
        for(int i=0;i<4;++i)w.pole(bend(i),bend(i+1),.036f,black,9);
    }
    w.pole(point(-.152f,.655f),point(.152f,.655f),.036f,stripe,9);
    w.block(q-u*.237f,q+u*.237f,.052f);
}
// One short rubber block at the end of the south bay. Two round
// reflectors face the lane. The adjacent garage has no matching block.
void towerWheelStop(World& w,const Lane& lane){
    V p=lane.kerb(towerStop,-1,-.209f),u=lane.frame(towerStop).u,v=u.left();
    w.select(p,1);
    auto pt=[&](float x,float d,float h){
        V q=p+u*x+v*d;
        return P{q,w.ground(q)+h};
    };
    // The pale repair under this stop has a ragged asphalt edge. Keep
    // the thin patch below the bay paint and clear of the tactile route.
    auto band=[&](float a,float b,float l,float r,float m,float n,float h,Paint mat){
        w.quad(pt(a,l,h),pt(b,r,h),pt(b,n,h),pt(a,m,h),mat,b-a,m-l,a,l);
    };
    constexpr float rim[]={.16f,.18f,.24f,.238f,.215f,.204f,.207f,.219f,.212f,
                           .227f,.268f,.261f,.192f,.183f,.216f,.222f,.17f};
    for(int i=0;i<16;i++){
        float a=-1.21f+.15f*i,b=a+.15f;
        band(a,b,-.171f,-.171f,rim[i],rim[i+1],.009f,{0x9d9893,Granite});
        band(a,b,-.171f,-.171f,-.14f,-.14f,.012f,{0x655d56,Stone});
        band(a,b,rim[i]-.017f,rim[i+1]-.017f,rim[i],rim[i+1],.012f,{0x787471,Stone});
        if(i>=5&&i<=11)continue;
        float offset=-.086f+.047f*(i*11%5);
        band(a+.011f,b-.019f,offset,offset+.014f,offset+.028f,offset+.022f,
             .013f,{i%3?0x888581u:0xbab1a6u,Granite});
    }
    constexpr Paint rubber{0x242630,Plain};
    for(float side:{-1.f,1.f}){
        w.quad(pt(-.442f,.091f*side,.004f),pt(.442f,.091f*side,.004f),
               pt(.391f,.044f*side,.124f),pt(-.391f,.044f*side,.124f),rubber);
        w.quad(pt(.442f*side,.091f,.004f),pt(.442f*side,-.091f,.004f),
               pt(.391f*side,-.044f,.124f),pt(.391f*side,.044f,.124f),rubber);
        P normal=P{v,.392f}.unit();
        P face=pt(.269f*side,.0675f,.064f)+normal*.004f;
        meterCap(w,face,normal,.045f,{0xe9af26,CarPaint},12);
    }
    w.quad(pt(-.391f,-.044f,.124f),pt(.391f,-.044f,.124f),
           pt(.391f,.044f,.124f),pt(-.391f,.044f,.124f),rubber);
}
// The middle and far meters have a second, taller rail on three sides.
// Its rear tube runs along the footway. The ends turn towards the road.
void cityFence(World& w,const Lane& lane,float s){
    frontGuardMeter(w,lane,s,1);
    V u=lane.frame(s).u,p=lane.kerb(s,1,.65f),v=u.left();
    float h=w.ground(p);
    constexpr Paint steel{0xaaa7a4,Steel},foot{0x787167,Metal};
    constexpr float half=.661f,front=-.156f,rear=.356f;
    auto rail=[&](V a,V b,int gaps){
        for(float y:{.154f,1.145f})w.pole({a,h+y},{b,h+y},y<1?.016f:.026f,steel,9);
        for(int j=1;j<gaps;++j){
            V x=a+(b-a)*(float(j)/gaps);
            w.pole({x,h+.154f},{x,h+1.145f},.012f,steel,6);
        }
        w.block(a,b,.034f);
    };
    for(float side:{-1.f,1.f}){
        V a=p+u*(side*half);
        for(float d:{front,rear}){
            V b=a+v*d;
            float y=w.ground(b);
            w.pole({b,y+.029f},{b,h+1.145f},.027f,steel,9);
            w.pole({b,y-.017f},{b,y+.053f},.064f,foot,10);
            meterCap(w,{b,y+.053f},{0,1,0},.064f,foot,10);
            w.pole({b,y+.052f},{b,y+.075f},.036f,{0x8f7762,Metal},8,.72f);
            w.oval({b,h+1.145f},.029f,.029f,.029f,steel,8,4);
        }
        rail(a+v*front,a+v*rear,3);
    }
    rail(p+v*rear-u*half,p+v*rear+u*half,9);
    w.select(p,2);
    for(float side:{-1.f,1.f})for(float d:{front,rear}){
        V a=p+u*(side*half)+v*d;
        float y=w.ground(a);
        for(float dx:{-.046f,.046f}){
            V b=a+u*dx;
            w.pole({b,y+.052f},{b,y+.064f},.009f,steel,6);
            meterCap(w,{b,y+.064f},{0,1,0},.009f,steel,6);
        }
    }
}
// The tall rail wraps the shop side. Leave the striped guard facing traffic.
void guardedMeter(World& w,const Lane& lane,float s,float side){
    V u=lane.frame(s).u,v=u.left()*side,p=lane.kerb(s,side,.65f);
    if(!w.clear(p,.61f)||w.pixel(p).asphalt>127)return;
    meter(w,lane,s,side);
    const float h=w.ground(p);
    w.select(p,1);
    Paint rail{0x999ea3,Steel};
    auto panel=[&](V a,V b){
        for(float y:{.19f,1.12f})w.pole({a,h+y},{b,h+y},.023f,rail,7);
        for(int i=0;i<5;i++){
            V q=a+(b-a)*(i*.2f);
            w.pole({q,i?h+.19f:w.ground(q)},{q,h+1.12f},i?.011f:.024f,rail,6);
        }
        w.block(a,b,.035f);
    };
    V a=p-u*.46f,b=p+u*.46f;
    // End the side returns at the cabinet face. Extending the rail
    // towards the tyre traps a pedestrian between two contact normals.
    constexpr float front=.146f;
    panel(a-v*front,a+v*.36f);
    panel(a+v*.36f,b+v*.36f);
    panel(b+v*.36f,b-v*front);
    w.pole({b-v*front,h},{b-v*front,h+1.12f},.024f,rail,6);
}
void delineator(World& w,const Lane& lane,float s,float side,bool bent=false){
    V p=lane.kerb(s,side,-1.45f);
    V u=lane.frame(s).u;
    V tip=p+u*(bent?.58f:s>61?.081f:-.024f);
    float h=w.ground(p),top=w.ground(tip)+(bent?.054f:.756f);
    w.select(p,1);
    Paint orange{bent?0xb74b35u:0xdb4a26u,Metal};
    // Close the moulded rubber foot and tie it into the stem.
    w.pole({p,h+.002f},{p,h+.027f},.13f,orange,10);
    w.pole({p,h+.027f},{p,h+.063f},.13f,orange,10,.35f);
    for(int i=0;i<3;i++){
        V q=p+dir(i*2*pi/3)*.102f;
        w.box(q,u,.019f,.019f,h+.032f,.014f,{0x734b39,Steel});
    }
    auto point=[&](float t){return P{p+(tip-p)*t,h+.06f+(top-h-.06f)*t};};
    w.pole(point(0),point(1),.046f,orange,8);
    for(float t:{.65f,.85f})w.pole(point(t),point(t+.08f),.049f,{0xc8c8b6,Metal},8);
    if(!bent)w.block(p,tip,.075f);
}
void leadersParking(World& w,const Lane& lane){
    for(float s:{leadersBay-bayHalf,leadersBay+bayHalf})guardedMeter(w,lane,s,1);
    // One west post has folded flat and no longer obstructs a pedestrian.
    for(float s:{50.04f,51.26f,59.55f,60.81f,62.04f})delineator(w,lane,s,1,s==51.26f);
    // The continuous yellow stripe stops before the dashed ramp edge.
    for(int i=0;i<4;i++){
        float s=leadersBay+bayHalf+.16f+i*.88f;
        w.marking(lane.kerb(s,1,-.31f),lane.kerb(s+.88f,1,-.31f),.111f,district::amber);
    }
}
// South side of JungSimsangga 2-gil. The yellow guide passes behind
// both pairs of bays, over small grey blocks with occasional pale repairs.
void southParking(World& w,const Lane& lane,const Cut& drive){
    const float start=drive.s+southApron;
    if(start>=southEnd)return;
    auto at=[&](float s,float d){return lane.kerb(s,-1,d);};
    auto tile=[&](float a,float b,float l,float r,float h,Paint m){
        auto pt=[&](float x,float z){V p=at(x,z);return P{p,w.ground(p)+h};};
        w.select(at(a,l),1);
        w.quad(pt(a,r),pt(b,r),pt(b,l),pt(a,l),m,b-a,r-l,a,l);
    };
    // Carry the last guide block across the short seam at the apron.
    const int cols=max(1,int(roundf((southEnd-start)/.294f)));
    float pitch=(southEnd-start)/cols;
    for(int i=0;i<cols;i++){
        float a=start+i*pitch,b=a+pitch;
        for(int j=0;j<12;j++){
            float d=.184f+j*.295f;
            unsigned k=(i*4231u+j*1777u+71u)*2654435761u;
            k^=k>>17;
            unsigned tone=k%24==2?0x656872u:k%23==5?0xb9b7afu:0x898b92u;
            if(j==0||j==11)tone-=0x0c0c0cu;
            tile(a+.003f,b-.003f,d,d+.289f,.025f,{tone+(k%11)*0x010101u,Granite});
        }
    }
    int units=max(1,int(roundf((southGuideJoint-start)/.6f)));
    auto guide=[&](int j,float side){
        float t=float(j)/units;
        V p=at(start+(southGuideJoint-start)*t,apronInset+(2.06f-apronInset)*t+side*.15f);
        return P{p,w.ground(p)+.036f};
    };
    for(int j=0;j<units;j++){
        w.select(guide(j,1).flat(),1);
        w.quad(guide(j,1),guide(j+1,1),guide(j+1,-1),guide(j,-1),{0xbda054,Guide});
    }
    for(float s:{southPay,southPayEnd}){
        // Worn concrete infill at the feet of the stainless cage.
        tile(s-.56f,s+.56f,.183f,1.124f,.032f,{0x79756b,Granite});
        tile(s-.493f,s+.493f,.222f,1.011f,.034f,{0x9a9484,Stone});
        for(int i=0;i<11;i++){
            float x=s-.45f+.09f*i,d=.215f+.153f*(i*7%6);
            tile(x,x+.042f,d,d+.032f,.037f,{0x625e56,Granite});
        }
        guardedMeter(w,lane,s,-1);
    }
    // The grate lies just beyond the end stripe, beside the sedan.
    float a=southPay+.20f,b=a+.52f;
    for(int j=-4;j<=5;j++){
        float t=a+j*.62f;
        tile(t,t+.615f,-.423f,-.055f,.019f,{j%3?0x8f8b88u:0x999593u,Granite});
    }
    tile(a,b,-.406f,-.067f,.023f,{0x524e48,Steel});
    tile(a+.018f,b-.018f,-.388f,-.085f,.025f,{0x222326,Plain});
    for(int i=1;i<11;i++){
        float x=a+i*.047f;
        tile(x,x+.013f,-.391f,-.081f,.028f,{0x5d605f,Steel});
    }
    for(float d:{-.295f,-.19f})tile(a,b,d,d+.013f,.031f,{0x696862,Steel});
    for(int i=0;i<3;i++){
        float s=southRow-.57f-1.24f*i;
        if(!drive.contains(s,-1,.41f))delineator(w,lane,s,-1);
    }
}
// Black delivery scooter at the low kerb, parallel with the parked
// cars and inside the three flexible posts. Leave the apron clear.
void deliveryScooter(World& w,const Lane& lane){
    V u=lane.frame(deliveryStop).u;
    V p=lane.kerb(deliveryStop,1,deliveryInset);
    for(float t:{-.77f,0.f,.77f}){
        V q=p+u*t;
        if(!w.clear(q,.432f)||w.pixel(q).asphalt<128)return;
    }
    parkCourier(w,p,u);
}
// The public passage between the shops continues behind the two
// landings. Follow the actual path, not an endless perpendicular.
void plaza(World& w,const Lane& lane){
    const auto& path=w.find(1191).pts;
    for(float side:{-1.f,1.f}){
        V v=(path[side>0?1:3]-path[2]).unit();
        float s=crossings[1].station;
        auto origin=lane.kerb(s,side,9.98f);
        auto project=[&](float z){return origin+v*z;};
        auto fill=[&](float x,float z,float width,float length,float h,Paint mat){
            auto at=[&](float dx,float dz){
                V a=project(z+dz)+lane.base.u*(x+dx);
                return P{a,w.ground(a)+h};
            };
            w.select(project(z),1);
            w.quad(at(0,0),at(width,0),at(width,length),at(0,length),mat,width,length,x,z);
        };
        w.roadMask(project(-4.2f),project(22.f),3.82f,3,.23f);
        // North of the crossing, red bands pass between the two
        // buildings. The opposite square is laid in cool grey stone.
        for(int j=0;j<35;j++)for(int i=-12;i<(side>0?17:25);i++){
            uint32_t shade=j%7==1||i%6==0?0x92908e:0xb3b0aa;
            if(side>0&&(i%6==1||j%7==2))shade=0xa97368;
            fill(i*.68f,j*.70f,.68f,.70f,.021f,{shade,Granite});
        }
    }
}
// The two sides of the crossing have different post counts and the
// utility covers sit on the east side of the warning strip.
static void rankLanding(World& w,const TaxiRank& lane){
    auto pt=[&](float t,float x,float h){
        V p=lane.at(t,x);
        return P{p,w.ground(p)+h};
    };
    for(int k=0;k<46;++k){
        float t=35.40f+.30f*k;
        w.select(lane.at(t,1),1);
        auto tile=[&](float a,float b,float h,Paint m){
            float start=m.kind==Tactile||m.kind==Guide?0.f:a;
            w.quad(pt(t,a,h),pt(t+.30f,a,h),pt(t+.30f,b,h),pt(t,b,h),m,.30f,b-a,t,start);
        };
        if(k<37)tile(.113f,1.22f,.015f,{k%4?0x969393u:0x878788u,BrickGrey});
        tile(1.22f,3.84f,.016f,{k%9?0xaaa8a7u:0x9e9c99u,BrickGrey});
        // The transverse course runs through the second gap from
        // the north. Leave an uninterrupted grey band before the plaza.
        if(k<23||k>26)tile(2.35f,2.65f,.033f,{0xd6af4c,Guide});
        else tile(2.05f,2.65f,.033f,{0xd3ac52,Tactile});
        if(k>=9&&k<33)tile(.17f,.77f,.032f,{0xd9b155,Tactile});
        // The shader draws guide ribs along U. Turn the UVs with the
        // path, keeping the upward winding and four complete courses.
        if(k==24||k==25)
            w.quad(pt(t,2.05f,.033f),pt(t,.77f,.033f),pt(t+.30f,.77f,.033f),
                   pt(t+.30f,2.05f,.033f),{0xcda954,Guide},1.20f,.30f);
        if(k==13||k==20||k==29||k==35){
            float d=k==20||k==35?1.86f:1.28f;
            w.quad(pt(t,d,.019f),pt(t+.225f,d,.019f),pt(t+.225f,d+.15f,.019f),
                   pt(t,d+.15f,.019f),{0xc7c1b9,BrickGrey},.225f,.15f,t,d);
        }
        if(k>=5&&k<8){
            tile(-.41f,-.126f,.022f,{0x484440,Steel});
            for(float offset:{.045f,.115f,.185f,.255f}){
                float x=t+offset;
                w.quad(pt(x-.021f,-.368f,.027f),pt(x+.021f,-.368f,.027f),
                       pt(x+.021f,-.152f,.027f),pt(x-.021f,-.152f,.027f),{0x282929,Steel});
            }
        }
    }
    for(int i=0;i<5;++i){
        V p=lane.at(38.44f+1.82f*i,.936f);
        float h=w.ground(p);
        w.select(p,1);
        auto rib=[&](float low,float high,float width,Paint m){
            w.pole({p,h+low},{p,h+high},width,m,8);
        };
        rib(.012f,.052f,.093f,{0x443e39,Steel});
        rib(.052f,.735f,.058f,{0x242325,Steel});
        rib(.735f,.794f,.059f,{0xb3a49a,CarPaint});
        rib(.794f,.886f,.058f,{0x342d2a,Steel});
        V a=p+lane.line.u*.027f,b=p-lane.line.u*.027f;
        for(float side:{-1.f,1.f}){
            V n=lane.line.u.left()*(side*.059f);
            w.quad({a+n,h+.789f},{b+n,h+.789f},{b+n,h+.853f},{a+n,h+.853f},
                   {0xe8b341,CarPaint});
        }
        w.oval({p,h+.886f},.058f,.016f,.058f,{0x4c4540,Steel},8,2);
    }
    // Both covers are on the taxi side of the transverse course.
    for(float t:{38.44f,40.63f}){
        float d=t<40?1.87f:1.61f;
        V c=lane.at(t,d);
        w.select(c,1);
        for(float r:{.372f,.344f}){
            float h=r>.35f?.026f:.031f;
            w.quad(pt(t-r,d-r,h),pt(t+r,d-r,h),pt(t+r,d+r,h),
                   pt(t-r,d+r,h),{r>.35f?0x433833u:0x634f49u,Cover},2,2,-1,-1);
        }
    }
}

// The route between the two small kiosks is paved. Keep the two
// beds outside the through strip and leave the signal footings bare.
static void plazaThroat(World& w,const TaxiRank& rank){
    auto pt=[&](float t,float x,float h){
        V p=rank.at(t,x);return P{p,w.ground(p)+h};
    };
    // The pedestrian shortcut behind the stalls is paved all the way
    // across. Join the path mask to the existing shop-side approaches
    // without changing the solid footprint of either booth or planter.
    for(int i=0;i<9;++i){
        float t=33.42f+2.98f*i;
        float end=i<2?21.50f:i<6?22.26f:18.04f;
        w.roadMask(rank.at(t,6.57f),rank.at(t,end),1.84f,3,.39f);
    }
    for(int i=-5;i<41;++i)for(int j=0;j<30;++j){
        bool returnWalk=i<0||i>=24;
        if(returnWalk&&j<3)continue;
        if(i>=24&&j>=23)continue;
        float a=35.40f+i*.575f,b=a+.575f,x=3.84f+j*.60f,d=x+.60f;
        w.select(rank.at(a,x),1);
        // Red paving between the stalls, cooler grey blocks towards
        // the north shop row. The seams follow the existing courses.
        unsigned tone=(unsigned(i+5)*19997u+unsigned(j)*6731u)*2654435761u;
        unsigned clay=(tone>>29)==0?0xa27b6du:0xa47668u;
        unsigned slate=(tone>>29)==0?0x8a8885u:0x908e89u;
        unsigned shade=(i<0||i>=24||j>=24)?slate:clay;
        shade+=((tone>>18)&7u)*0x010101u;
        if(!returnWalk&&(j==4||j==11))shade=0xa79285u;
        if(!j||j==23||i==-1||i==24)shade=0x978e85u;
        Paint mat{shade,BrickGrey};
        w.quad(pt(a,x,.018f),pt(b,x,.018f),pt(b,d,.018f),pt(a,d,.018f),mat,.575f,.60f,a,x);
    }
    // Separate warning mat seen on the red paving, with a narrow
    // grate set against the north booth. Neither is a collision step.
    w.select(rank.at(42.9f,4.14f),1);
    for(int i=0;i<4;++i){
        float a=42.30f+.30f*i,b=a+.30f;
        float d=i==1||i==2?4.74f:4.44f;
        w.quad(pt(a,3.84f,.034f),pt(b,3.84f,.034f),pt(b,d,.034f),pt(a,d,.034f),
               {0xd8b256,Tactile},.30f,d-3.84f,a,0);
    }
    w.quad(pt(43.64f,3.91f,.029f),pt(44.22f,3.91f,.029f),
           pt(44.22f,4.25f,.029f),pt(43.64f,4.25f,.029f),{0x484746,Grate});
    plazaScooter(w,rank.at(45.16f,8.04f),rank.line.u-rank.line.u.left()*.32f);
    // Grass emerges from the joints around the southern signal foot
    // and the planted edges. Leave the kerb drain and guidance row bare.
    w.select(rank.at(37.42f,.45f),1);
    for(int i=0;i<14;++i){
        float angle=.35f+i*.239f;
        V base=rank.at(37.42f+.208f*cosf(angle),.45f-.19f*sinf(angle));
        float height=.107f+.077f*sinf(2.4f*i);
        for(int j=0;j<3;++j){
            V side=dir(i*2.4f+j)*.071f;
            P tip{base+side.left()*.54f,w.ground(base)+height+.038f};
            w.quad({base-side,w.ground(base)+.013f},{base+side,w.ground(base)+.013f},
                   tip+P{side,0},tip-P{side,0},{j==1?0x556a35u:0x789341u,Sprig},1,1);
        }
    }
    for(int i:{0,1}){
        float t=i?47.82f:36.78f;
        V p=rank.at(t,4.76f),u=rank.line.u;
        w.select(p,1);
        float y=w.ground(p);
        // Only the southern box is inside the walkable map.
        if(!i)w.solid(p,u,2.56f,1.65f);
        w.box(p,u,2.55f,1.64f,y-.16f,.63f,{0x836651,Granite});
        w.box(p,u,2.62f,1.71f,y+.47f,.092f,{0xbfaa99,Granite});
        w.box(p,u,2.38f,1.47f,y+.562f,.028f,{0x614c37,Granite});
        for(int j=0;j<23;++j){
            V base=rank.at(t+.098f*(j-11),4.153f+.044f*sinf(j*1.7f));
            for(int k=0;k<6;++k){
                V out=dir(2.4f*k+j*.385f);
                V across=out.left()*.071f;
                float z=.225f+.081f*cosf(i+j*2.f+k*.61f);
                P foot{base,y+.578f},tip{base+out*.202f,y+.578f+z};
                w.quad(foot-P{across,0},foot+P{across,0},tip+P{across,0},tip-P{across,0},
                       {(j+k)%3?0x416733u:0x759048u,Sprig},1,1);
            }
        }
        for(float s:{-1.f,1.f})for(int j=0;j<5;++j){
            V a=rank.at(t+.463f*(j-2),4.76f+s*.293f);
            P crown{a,y+.843f+.056f*sinf(j*1.33f+i+s)};
            w.oval(crown,.362f,.372f,.369f,{j%2?0x3c5f2du:0x4b692fu,Plain},9,5);
            for(int k=0;k<11;++k){
                V out=dir(2.4f*k+j+.22f*s);
                P tip=crown+P{out*(k<7?.26f:.147f),k<7?.06f:.265f};
                V v=out.left()*.227f;
                w.quad(tip-P{v,.22f},tip+P{v,-.22f},tip+P{v,.213f},tip-P{v,-.213f},
                       {k%2?0x739a45u:0x6d853cu,Sprig},1,1);
            }
        }
    }
}

// The far kerb turns with the next map link. Leave its bus stop, the
// pedestrian crossing, and the upper signal heads clear. The first two
// trees stand in front of the bank of signs, the others beyond the bay.
static void busVerge(World& w,const TaxiRank& rank){
    auto& path=w.find(1407).pts;
    if(path.size()<3)return;
    district::Axis road=district::line(path[1],path[2]);
    rankReturn(w,rank,road);
    northBoarding(w,road);
    northVerge(w,road);
    auto plant=[&](int id,V p,float h,float breadth,int species){
        V u=dir(2.39996f*id+.7f);
        Pose m;
        m.p={p,w.ground(p)-.044f};
        m.x={u*breadth,0};m.z={u.left()*(breadth*.94f),0};m.y={0,h,0};
        m.shade=.811f+.042f*(id%4);m.tint=.94f+.022f*(id%3);
        w.grove.push_back({m,species});
    };
    int id=0;
    for(float z:{5.85f,12.05f,27.5f,34.80f,42.15f,49.84f}){
        V p=road.at(z,-10.81f);
        w.select(p,1);
        if(z<13)for(float side:{-1.f,1.f}){
            V a=p+road.u*(side*.36f);
            w.box(a,road.u,.718f,1.21f,w.ground(a)-.033f,.072f,{0x564c40,Granite});
            V rail=p-road.u.left()*(side*.623f);
            w.box(rail,road.u,1.52f,.055f,w.ground(rail)-.039f,.102f,{0x817d72,Granite});
        }
        plant(id,p,9.57f+.45f*(id%3),id==0?7.62f:8.29f+.6f*(id%2),id%3==1?2:0);
        ++id;
    }
    // Taller shapes behind the trunks fill the visible slope on the
    // opposite side. End before the low commercial frontage.
    for(int i=0;i<5;++i){
        V p=rank.at(75.6f+i*5.69f,-26.21f+.25f*sinf(static_cast<float>(i)));
        plant(id++,p,9.7f+.71f*(i%3),8.8f+.73f*(i%2),i%3?0:2);
    }
}

// West of the crossing the rack sits in the grey strip between the
// kerb and the continuous guidance line. The camera can see past the
// walk radius, so these parked vehicles don't create extra blockers.
static void civicCycles(World& w,const CivicGate& side){
    const Paint rack{0x397957,Steel},rail{0x779080,Steel},rim{0xb5b8b1,Steel};
    const Paint rubber{0x22242b},stem{0x36373d,Metal},blue{0x235590,CarPaint};
    auto at=[&](float t,float x,float h){
        auto p=side.at(t,x);
        return P{p,w.ground(p)+.016f+h};
    };
    for(int i=0;i<=3;i++){
        float t=53.17f+i*1.58f;
        w.select(side.at(t,.35f),1);
        w.box(side.at(t,.28f),side.edge.u,.154f,.206f,at(t,.28f,.001f).y,.033f,rail);
        w.pole(at(t,.28f,.026f),at(t,.28f,.83f),.039f,rack,7);
        if(i){
            w.pole(at(t-1.58f,.28f,.77f),at(t,.28f,.77f),.058f,rack,7);
            w.pole(at(t-1.58f,.28f,.70f),at(t,.28f,.70f),.022f,rail,5);
        }
    }
    // Leave two loops empty and turn the blue hires away from the rack.
    for(int i=-2;i<6;i++){
        float t=i<0?52.01f+.81f*(i+2):53.336f+.79f*i;
        w.select(side.at(t,1),1);
        if(i>=0)for(float a:{-.105f,.105f}){
            w.pole(at(t+a+.301f,.28f,.70f),at(t+a+.227f,.56f,.033f),.017f,rail,5);
            w.pole(at(t+a+.227f,.56f,.033f),at(t+a+.174f,.76f,.033f),.017f,rail,5);
        }
        if(i>=0){
            w.pole(at(t+.069f,.76f,.033f),at(t+.279f,.76f,.033f),.017f,rail,5);
            for(float a:{-.105f,.105f})
                w.pole(at(t+a+.174f,.76f,.004f),at(t+a+.174f,.76f,.034f),.031f,rail,5);
        }
        if(i==1||i==3)continue;
        V u=(side.edge.u*(i<0?.41f:.263f)-side.edge.u.left()).unit();
        const V front=side.at(t,1.42f);
        constexpr float base=.90f,r=.259f;
        float ground=w.ground(front)+.016f;
        float slope=(w.ground(front+u*base)+.016f-ground)/base;
        auto p=[&](float x,float d,float h){return P{front+u*x+u.left()*d,ground+slope*x+h};};
        Paint enamel=i<0?blue:Paint(i%2?0xc4c5bc:0x518475,CarPaint);
        for(float x:{0.f,base}){
            parkedWheel(w,p,x,r,stem,rim);
            for(int k=0;k<8;++k){
                float a=(k+.13f*i)*pi/4;
                w.pole(p(x,k%2?.038f:-.038f,r),p(x+.213f*sinf(a),0,r+.213f*cosf(a)),
                       .004f,{0x879395,Steel},3);
            }
        }
        for(float s:{-1.f,1.f}){
            w.pole(p(.547f,s*.072f,.29f),p(.547f+s*.065f,s*.074f,.29f+s*.107f),.013f,rim,5);
            w.pole(p(.547f+s*.065f,s*.074f,.29f+s*.107f),p(.547f+s*.065f,s*.142f,.29f+s*.107f),.021f,rubber,5);
            w.pole(p(0,s*.046f,r),p(.103f,0,.599f),.019f,stem,6);
            w.pole(p(base,s*.048f,r),p(.547f,0,.29f),.016f,enamel,5);
            w.pole(p(base,s*.048f,r),p(.606f,0,.711f),.014f,stem,5);
            w.pole(p(.142f,0,.94f),p(.18f,s*.245f,.992f),.017f,rim,5);
            w.pole(p(.169f,s*.155f,.973f),p(.18f,s*.249f,.994f),.023f,rubber,6);
        }
        w.pole(p(.103f,0,.58f),p(.142f,0,.95f),.031f,stem,6);
        w.pole(p(.113f,0,.665f),p(.547f,0,.29f),i<0?.06f:.037f,enamel,6);
        w.pole(p(.547f,0,.29f),p(.633f,0,.797f),.029f,enamel,6);
        w.oval(p(.63f,0,.803f),.11f,.044f,.113f,rubber,6,3);
        w.pole(p(.547f,-.068f,.29f),p(.547f,.068f,.29f),.089f,stem,7);
        if(i<0){
            w.box(p(-.013f,0,0).flat(),u,.182f,.30f,ground+.621f,.17f,blue);
            w.box(p(-.013f,0,0).flat(),u,.192f,.312f,ground+.785f,.042f,rubber);
            w.pole(p(.474f,0,.39f),p(.224f,0,.64f),.073f,blue,6);
        }
    }
    // Purple kick scooters at either end. Align both wheels to grade.
    const Paint purple{0x75539b,CarPaint};
    for(float t:{49.53f,58.87f}){
        w.select(side.at(t,1),1);
        auto q=[&](float x,float z,float h){return at(t+x,1.03f+z+.21f*x,h);};
        for(float x:{-.427f,.427f}){
            w.pole(q(x,-.034f,.105f),q(x,.034f,.105f),.105f,rubber,12);
            w.pole(q(x,-.041f,.105f),q(x,.041f,.105f),.062f,rim,8);
        }
        w.pole(q(-.402f,0,.124f),q(.31f,0,.124f),.055f,purple,6);
        w.pole(q(.264f,0,.119f),q(.424f,0,.274f),.041f,purple,5);
        w.pole(q(.428f,0,.11f),q(.313f,0,1.116f),.029f,stem,6);
        w.pole(q(.411f,0,.287f),q(.348f,0,.82f),.035f,purple,6);
        w.pole(q(.313f,-.23f,1.102f),q(.313f,.23f,1.102f),.024f,rubber,6);
        w.pole(q(-.218f,0,.115f),q(-.24f,.093f,.009f),.012f,stem,4);
    }
}

// Continue the existing civic footway on the west side of the crossing.
// The walk limit cuts the street before the trees. Reuse the same two
// canopy meshes as the closer island and leave the collision grid alone.
static void crossingWalk(World& w,const CivicGate& side){
    constexpr float start=21.40f+77*.30f;
    auto point=[&](float t,float x,float y){
        V p=side.at(t,x);
        return P{p,w.ground(p)+y};
    };
    for(int j=0;j<98;++j){
        float a=start+j*.30f,b=start+(j+1)*.30f;
        w.select(side.at(a,2),1);
        auto strip=[&](float x,float z,float h,Paint paint){
            w.quad(point(a,x,h),point(a,z,h),point(b,z,h),point(b,x,h),paint,z-x,.30f,x,a);
        };
        for(int i=0;i<3;++i){
            float x=.12f+i;
            strip(x,x+1,.016f,{(j+7*i)%11?0x989694u:0x868382u,BrickGrey});
        }
        strip(3.12f,3.26f,.019f,{0xa29890,Granite});
        strip(3.26f,side.cycleEdge,.018f,{j%12?0xb15e55u:0xa05d52u,Granite});
        strip(side.cycleEdge,side.cycleEdge+.026f,.016f,{0x76625c,Granite});
        strip(side.cycleEdge+.026f,side.step,.016f,{0x96918b,Granite});
        float x=side.guide;
        w.quad(point(a,x+.15f,.031f),point(b,x+.15f,.031f),point(b,x-.15f,.031f),
               point(a,x-.15f,.031f),{0xd9b04a,Guide},.30f,.30f);
        strip(side.step,side.step+.215f,.034f,{0x897f73,Granite});
        strip(side.step+.215f,side.step+1.80f,.018f,{0x695b43,Granite});
    }
    // Opposite half of the crossing and its dropped kerb. Two tactile
    // courses sit in front of the bollards and clear of the cycle strip.
    for(int i=0;i<11;++i){
        float x=-.76f-.805f*i;
        district::surface(w,side.at(37.87f,x),side.at(41.82f,x),.435f,0xe6e2d6,.025f);
        district::surface(w,side.at(43.07f,x),side.at(46.25f,x),.435f,0xe6e2d6,.025f);
    }
    for(int j=0;j<28;++j){
        float t=37.87f+j*.30f;
        w.select(side.at(t,.54f),1);
        w.quad(point(t,.24f,.035f),point(t,.84f,.035f),point(t+.30f,.84f,.035f),
               point(t+.30f,.24f,.035f),{0xd9b249,Tactile},.60f,.30f);
    }
    for(int j=0;j<6;++j){
        V p=side.at(38.16f+1.56f*j,1.01f);
        float y=w.ground(p);
        w.select(p,1);
        auto band=[&](float low,float top,float r,Paint paint){
            w.pole({p,y+low},{p,y+top},r,paint,8);
        };
        band(.015f,.074f,.124f,{0x393937,Steel});
        band(.074f,.697f,.084f,{0x24272a,Steel});
        band(.697f,.769f,.084f,{0xb4ada3,CarPaint});
        band(.769f,.851f,.084f,{0x303137,Steel});
        w.oval({p,y+.852f},.084f,.018f,.084f,{0x504d48,Steel},8,3);
    }
    const auto saved=w.rng;
    w.rng.seed(148641);
    w.landscaping(side.at(45.6f,6.18f),side.at(55.3f,6.18f),.436f,.944f,true);
    w.landscaping(side.at(56.1f,6.32f),side.at(69.7f,6.32f),.463f,1.132f,true);
    w.rng=saved;
    // A second row fills the green bank behind the shorter street trees.
    // Keep the shelter and the service driveway clear.
    auto plant=[&](int k,float t,float x,float h,float width,int type){
        V p=side.at(t,x),u=dir(2.39996f*k);
        Pose tree;
        tree.p={p,w.ground(p)-.054f};
        tree.x={u*width,0};tree.y={0,h,0};tree.z={u.left()*(width*.92f),0};
        tree.shade=.84f+.037f*(k%4);tree.tint=.93f+.03f*(k%5);
        w.grove.push_back({tree,type});
    };
    for(int j=0;j<6;++j){
        float t=start+2.16f+5.18f*j;
        plant(j,t,6.10f+.23f*sinf(j*2.3f),8.46f+.62f*cosf(j*4.5f),9.34f+.58f*(j%3),j%3?2:0);
    }
    for(int j=0;j<5;++j){
        float t=start+4.79f+5.5f*j;
        plant(j+6,t,11.11f+1.41f*cosf(j*1.14f),12.91f+1.28f*sinf(j*1.84f),11.32f+.86f*(j%2),j%2?2:0);
    }
}

// The fan of paving on the north side stops at the chamfer of the
// clothing shop. Follow the actual wall instead of filling the block.
void northLanding(World& w,const Lane& lane){
    const auto& wall=w.find(116).pts;
    if(wall.size()<5)return;
    auto point=[&](V p,float h){return P{p,w.ground(p)+h};};
    constexpr int sectors=48;
    constexpr float angle=1.57079633f/sectors;
    float limit[sectors+1];
    for(int i=0;i<=sectors;++i){
        V a=lane.turn(i*angle),u=lane.turn(i*angle,1)-a;
        float end=6;
        for(size_t j=1;j<wall.size();++j){
            V v=wall[j]-wall[j-1],p=wall[j-1]-a;
            float den=cross(u,v);
            if(fabsf(den)<.0001f)continue;
            float t=cross(p,v)/den,f=cross(p,u)/den;
            if(t>0&&f>=0&&f<=1)end=min(end,t+.025f);
        }
        limit[i]=end;
    }
    for(int i=0;i<sectors;++i){
        w.select(lane.turn(i*angle),1);
        auto strip=[&](float in,float out,float h,Paint mat){
            auto p=[&](int j,float x){return point(lane.turn(j*angle,x),h);};
            if(in>=max(limit[i],limit[i+1]))return;
            float a=min(limit[i],in),b=min(limit[i+1],in);
            float c=min(limit[i+1],out),d=min(limit[i],out);
            if(a==d)w.tri(p(i,a),p(i+1,b),p(i+1,c),mat);
            else if(b==c)w.tri(p(i,a),p(i+1,b),p(i,d),mat);
            else w.quad(p(i,a),p(i+1,b),p(i+1,c),p(i,d),mat,.28f,out-in,.28f*i,in);
        };
        strip(-.41f,-.098f,.011f,{i%7?0xa29f98u:0x93928au,Granite});
        strip(.10f,.245f,.015f,{0x8d918f,Granite});
        // Stay well off the white bars and end the double yellow
        // before the lowered part of the crossing.
        if(i<2||(i>=23&&i<39))strip(-.56f,-.435f,.023f,{district::amber,RoadPaint});
        if(i>=23&&i<39)strip(-.75f,-.666f,.023f,{i%6?0xc39737u:0xb19755u,RoadPaint});
        for(int j=0;j<20;++j){
            int k=(i+4*j)%12;
            unsigned color=k==2?0xe3e0d6u:k==8?0x828183u:
                           (5*i+3*j)%11==2?0xaba7a7u:0xbcb8b5u;
            strip(.245f+j*.30f,.245f+(j+1)*.30f,.015f,{color,BrickGrey});
        }
    }
    // Continue along the avenue and connect to the wide warning
    // pad, leaving room on the shop side for the outdoor display.
    auto tile=[&](V a,V b,float width,float h,Paint mat,bool atApron=false){
        V v=(b-a).unit().left()*(width*.5f);
        float length=(b-a).len();
        int n=int(ceilf(length/.30f));
        for(int j=0;j<n;++j){
            V p=a+(b-a)*(float(j)/n),q=a+(b-a)*(float(j+1)/n);
            w.select(p,1);
            bool last=atApron&&j+1==n;
            V e=last?lane.base.u.left()*(width*.5f):v;
            float y=last?.035f:h;
            w.quad(point(p-v,h),point(q-e,y),point(q+e,y),point(p+v,h),
                   mat,length/n,width,length*j/n,0);
        }
    };
    TaxiRank rank(lane);
    rank.walk(w,lane);
    WestApron(rank).paint(w);
    CivicGate civic(rank);
    civic.landing(w);
    crossingWalk(w,civic);
    civicCycles(w,civic);
    if(w.localBuildings){
        rankLanding(w,rank);
        plazaThroat(w,rank);
        southPlazaBooth(w,rank);
        busVerge(w,rank);
    }
    auto garage=std::find_if(lane.cuts.begin(),lane.cuts.end(),[](const Cut& c){return c.id==116;});
    if(garage==lane.cuts.end())return;
    V p[]={lane.base.at(12,11.8f),lane.base.at(12,10.10f),
           lane.kerb(crossings[0].station,1,2.83f),lane.kerb(16.72f,1,2.35f),
           lane.kerb(Lane::tangent,1,2.35f),lane.kerb(plazaJoin(*garage),1,plazaInset)};
    for(int j=1;j<6;++j)tile(p[j-1],p[j],.30f,.033f,{0xe4b43c,Guide},j==5);
    for(int j:{1,2,3}){
        V d=lane.base.u*.30f;
        tile(p[j]-d,p[j]+d,.60f,.038f,{0xdeb348,Tactile});
    }
    // The small iron cover lies between the warning row and the
    // eastern post. There is a second, smaller plug in the gutter.
    auto lid=[&](float s,float offset,float r){
        V a=lane.kerb(s,1,offset);
        w.select(a,1);
        auto disc=[&](float size,float h,unsigned rgb){
            V u=lane.base.u*size,v=u.left();
            w.quad(point(a-u-v,h),point(a+u-v,h),point(a+u+v,h),
                   point(a-u+v,h),{rgb,Cover},2,2,-1,-1);
        };
        disc(r,.024f,0x454341);
        disc(r-.018f,.027f,0x655249);
    };
    lid(16.46f,1.32f,.252f);
    lid(16.68f,-.251f,.113f);
    // A short bar follows the flare at the north end of the zebra.
    w.marking(lane.base.at(13.73f,3.48f),lane.base.at(15.44f,3.48f),.314f,district::ivory);
    w.marking(lane.kerb(18,1,-.49f),lane.kerb(19.455f,1,-.31f),.12f,district::amber);
}
// Warning pads sit on the footway, beyond the bevel of the lowered kerb.
void crosswalk(World& w,const Lane& lane,Crossing c){
    float mid=c.station;
    bool plaza=c.half>3;
    float reach=lane.section(mid).half;
    auto p=[&](float s,float offset){return lane.center(mid+s)+lane.base.u.left()*offset;};
    // The two ends have a conventional zebra. In the middle of the
    // street two banks of white bars are set out along the plaza axis.
    if(plaza){
        for(int j=-4;j<=4;j++)for(float direction:{-1.f,1.f}){
            float z=j*.77f;
            w.marking(p(.19f*direction,z),p((c.half-.12f)*direction,z),.374f,district::ivory);
        }
    }else for(int j=-4;j<=4;j++){
        float z=j*.697f;
        w.marking(p(-c.half,z),p(c.half,z),.336f,district::ivory);
    }
    if(mid>20)w.marking(p(-c.half-1.f,-reach+.39f),p(-c.half-1.f,reach-.39f),.30f,district::ivory);
    for(float side:{-1.f,1.f}){
        auto tile=[&](float s,float z,float length,float width,Paint mat){
            auto point=[&](float x,float y){
                V a=lane.kerb(mid+s+x*length,side,z+y*width);
                return P{a,w.ground(a)+.032f};
            };
            w.select(lane.kerb(mid+s,side),1);
            w.quad(point(-.5f,-.5f),point(.5f,-.5f),point(.5f,.5f),point(-.5f,.5f),mat,length,width);
        };
        bool north=side>0&&mid==crossings[0].station;
        // Half-size panels follow the curved curb and put a joint
        // on the centreline where the directional strip meets them.
        int count=plaza?10:north?18:6;
        float step=north?.30f:.60f;
        for(int i=0;i<count;i++)
            tile((i+.5f-count*.5f)*step,.73f,step,.60f,{0xe8b33b,Tactile});
        int rows=plaza?15:3;
        for(int i=0;i<rows;i++)tile(0,1.33f+i*.60f,.30f,.60f,{0xe3ae35,Guide});
        auto bollard=[&](float s,float inset){
            V v=lane.kerb(mid+s,side,inset);
            if(!w.clear(v,.42f))return;
            float h=w.ground(v);
            w.select(v,1);
            if(north){
                // Narrow stems on inset feet, with the reflector
                // facing traffic on the outside of the bend.
                V normal=(lane.kerb(mid+s,side)-lane.turn(0,Lane::radiusWest)).unit();
                w.pole({v,h},{v,h+.044f},.08f,{0x484641,Steel},10);
                w.pole({v,h+.044f},{v,h+.78f},.052f,{0x292a2b,Steel},10);
                w.pole({v,h+.759f},{v,h+.786f},.055f,{0x434345,Steel},10);
                w.box(v+normal*.052f,normal.left(),.029f,.007f,h+.54f,.119f,{0xe7b24c,Metal});
            }else{
                w.pole({v,h},{v,h+.78f},.079f,{0x25282b,Steel},9);
                for(float y:{.53f,.66f})w.pole({v,h+y},{v,h+y+.038f},.081f,{0xe1aa33,Metal},9);
            }
            w.block(v,v,.08f);
        };
        for(float sign:{-1.f,1.f}){
            if(north){
                bollard(sign*1.31f,1.05f);
                bollard(sign*2.8f,.87f);
            }else if(side<0&&mid==crossings[0].station&&jiseong::RearDrive::available(w)){
                bollard(sign*1.28f,1.07f);
                bollard(sign*2.76f,.86f);
            }else bollard(sign*(c.half+.19f),.82f);
        }
    }
}
}
void paint(World& w){
    if(!w.localBuildings)return;
    Lane lane(w);
    float towerStart=0,towerEnd=0;
    const Cut* city=nullptr;
    for(auto& c:lane.cuts)if(c.id==103)city=&c;
    for(auto& c:lane.cuts)if(c.id==93){
        towerStart=lane.along(w.find(93).pts[1]);
        towerEnd=c.s-towerApron;
    }
    for(float side:{-1.f,1.f}){
        for(float s=13;s<156;s+=.5f){
            if(side>0&&s<Lane::tangent)continue;
            auto strip=[&](float left,float right,Paint mat,float h){
                auto vertex=[&](float x,float inset){
                    V p=lane.kerb(x,side,inset);
                    return P{p,w.ground(p)+h};
                };
                w.select(lane.kerb(s,side),1);
                w.quad(vertex(s,left),vertex(s+.5f,left),vertex(s+.5f,right),vertex(s,right),
                       mat,.5f,right-left,s,left);
            };
            strip(.118f,.39f,{0x938f85,Granite},.014f);
            float back=depth(w,lane,s+.25f,side);
            if(side<0&&s+.25f>towerStart&&s+.25f<towerEnd){
                // Cool joints between the replacement blocks and a
                // matching low-detail surface beyond the shop window.
                for(float z=.39f;z<back;z+=.64f)
                    strip(z,min(back,z+.64f),{0x606878,BrickGrey},.012f);
            }else{
                strip(.39f,1.32f,{0x8b8885,BrickGrey},.013f);
                strip(1.32f,2.66f,{0xa5a39e,BrickGrey},.013f);
                strip(2.66f,2.84f,{0x86817b,Granite},.014f);
                for(float z=2.84f;z<back;z+=.64f){
                    bool seam=int(s*2)%10==0;
                    strip(z,min(back,z+.64f),{seam?0x898882u:0xb0aaa3u,BrickGrey},.012f);
                }
            }
            bool drive=std::any_of(lane.cuts.begin(),lane.cuts.end(),[&](const Cut& c){
                return c.contains(s+.25f,side,.44f);
            });
            if(!drive&&s>=(side>0?cityGuideJoint:southGuideJoint)&&s<114&&fabsf(s-crossings[1].station)>.25f)
                strip(1.91f,2.21f,{0xe5b13c,Guide},side>0&&s<86?.035f:.023f);
            bool opening=false;
            for(auto c:crossings)if(fabsf(s+.25f-c.station)<c.half+.57f)opening=true;
            if(!opening&&s>17&&s<151&&!(side>0&&s<19.5f)){
                // The two inlets fall in the gaps of the same dashed
                // yellow line. Do not run a dash under either frame.
                if(side>0&&s>=32&&s<50){
                    if(int(s*2)%4==0){
                        // The dashes run along the asphalt beyond the
                        // poured gutter between the two drain frames.
                        float d=s<48?-.527f:-.31f;
                        w.marking(lane.kerb(s+.75f,side,d),lane.kerb(s+1.75f,side,d),.111f,district::amber);
                    }
                    continue;
                }
                if(side>0&&s+.5f>leadersBay-bayHalf-.06f&&s<deliveryStop+1.9f)continue;
                if(side<0&&s+.5f>southRow-.06f&&s<southEnd+.06f)continue;
                if(side<0&&s+.5f>towerMeter-1.05f&&s<towerMeter+1.32f)continue;
                // The City apron owns the dashed line up to its first
                // metered bay. Keep yellow off the gutter and parking paint.
                if(side>0&&city&&s+.5f>city->s-city->half-1.f&&s<cityMeter(*city)+4*bayHalf+.07f)continue;
                bool breaks=drive||(side>0?(s>43&&s<64)||(s>117&&s<131):s>107&&s<140);
                if(!breaks||int(s*2)%4<2){
                    auto edge=[&](float x){
                        float margin=0;
                        for(const auto& c:lane.cuts)if(c.side==side&&(c.id==78||c.id==80))
                            margin=max(margin,clamp(c.half+2.f-fabsf(c.s-x),0.f,1.f));
                        return lane.kerb(x,side,-.31f-.246f*margin);
                    };
                    w.marking(edge(s),edge(s+.5f),.111f,district::amber);
                }
            }
        }
    }
    plaza(w,lane);
    northLanding(w,lane);
    thresholds(w,lane);
    for(auto c:crossings)crosswalk(w,lane,c);
    if(jiseong::RearDrive::available(w)){
        jiseong::RearDrive rear(w);
        jiseong::BankTurn{rear,lane}.paint(w);
        for(auto& c:lane.cuts)if(c.id==93)TowerWalk(w,lane,c).paint(w);
    }
    for(float s:{19.16f,25.67f,31.87f,107.45f,140.62f})meter(w,lane,s,1);
    if(city){
        frontGuardMeter(w,lane,cityMeter(*city),1);
        for(int k:{2,4})cityFence(w,lane,cityMeter(*city)+k*bayHalf);
    }
    for(float s:{26.335f,106.715f,142.825f})meter(w,lane,s,-1);
    frontGuardMeter(w,lane,towerMeter,-1);
    towerWheelStop(w,lane);
    for(const auto& c:lane.cuts)if(c.id==85)southParking(w,lane,c);
    leadersParking(w,lane);
    // One pair just west of the separate Parkview ramp. The eastern
    // pair is short of the first parking bay outside Suseong. The
    // fallen third post is a movable prop rather than a static barrier.
    for(const auto& c:lane.cuts){
        if(c.id==94)for(float gap:{1.01f,2.43f})
            delineator(w,lane,c.s-c.half-gap,c.side);
        if(c.id==92)for(float gap:{1.441f,2.63f})
            delineator(w,lane,c.s+c.half+gap,c.side);
    }
    for(float s:{40.f,110.f}){
        auto r=lane.frame(s);
        for(float x:{-1.f,1.f})for(float y:{-1.f,1.f})
            w.marking(r.at(1.72f*x),r.at(0,.61f*y),.145f,district::ivory);
    }
    for(float s:{33.f,80.225f,148.f})arrow(w,lane.center(s),lane.frame(s).u,0,true,.81f);
    for(float s:{28.7f,75.825f,143.7f})district::oneWay(w,lane.frame(s));
    for(float s:{22.1f,137.1f})market::safetyMark(w,lane.frame(s));
}

// Keep both crossing sightlines and the ramp approaches open. The
// north row includes the two shops across from the pedestrian square.
void bays(World& w){
    if(!w.localBuildings)return;
    Lane lane(w);
    auto drives=frontage::locate(w);
    auto group=[&](float side,float start,int count,int seed,const int* lineup=nullptr,float half=bayHalf){
        bool join=false;
        for(int i=0;i<count;i++){
            int n=i+seed;
            float s=start+i*2*half;
            V p=lane.kerb(s,side,-1.134f);
            V u=(lane.kerb(s+2.9f,side)-lane.kerb(s-2.9f,side)).unit();
            V at=p+u*(.063f*((n*5)%7-3));
            // On the short bays, sample the actual car centre. At the
            // kerb bend the nominal centre can land on the pavement mask.
            if(lineup&&side<0){
                if(i)at=p;
                p=at;
            }
            bool free=w.clear(p,1.24f);
            for(auto c:lane.cuts)if(c.contains(s,side,3.29f))free=false;
            for(auto& d:drives)if(d.blocksBay(p,3.21f))free=false;
            for(float x:{-2.58f,0.f,2.58f})for(float z:{-.98f,.98f}){
                V q=p+u*x+u.left()*z;
                if(w.pixel(q).asphalt<128||!w.clear(q,.26f))free=false;
            }
            if(!free){join=false;continue;}
            auto end=[&](float d){
                float inset=side<0&&fabsf(d-towerMeter)<.01f?-.535f:-.16f;
                w.marking(lane.kerb(d,side,-2.08f),lane.kerb(d,side,inset),.111f,district::ivory);
            };
            float a=s-half,b=s+half;
            if(!join)end(a);
            end(b);
            for(int j=0;j<4;j++)w.marking(lane.kerb(a+j*half*.5f,side,-2.08f),
                lane.kerb(a+(j+1)*half*.5f,side,-2.08f),.116f,district::ivory);
            join=true;
            if(!lineup&&n%6==4)continue;
            constexpr int types[]={3,1,0,5,0,4,1,2,3,0,4,1,5};
            int model=lineup?lineup[i]:types[n%std::size(types)];
            auto car=cars[model];
            w.vehicle(at,u,model,car.length,car.width,car.height,n%4?0xffffff:0x54606f);
        }
    };
    group(1,22.56f,2,1);
    group(-1,23.23f,3,5);
    group(1,leadersBay,1,3);
    constexpr int cityPair[]={4,5},southCars[]={5,0,1,5};
    for(auto& c:lane.cuts)if(c.id==103)group(1,cityMeter(c)+bayHalf,std::size(cityPair),9,cityPair);
    group(-1,southRow+southHalf,std::size(southCars),13,southCars,southHalf);
    group(1,104.35f,2,18);
    group(-1,103.61f,1,20);
    group(1,137.51f,2,23);
    group(-1,139.72f,1,25);
    TaxiRank rank(lane);
    rank.queue(w);
    RankCycle(w,rank).draw(w);
    CivicGate(rank).parking(w);
    deliveryScooter(w,lane);
    WestApron(rank).parkScooter(w);
}
void civicBike(World& w){
    if(!w.localBuildings)return;
    Lane lane(w);
    TaxiRank rank(lane);
    CivicGate gate(rank);
    V u=gate.edge.u;
    parkCivicBike(w,gate.at(39.29f,6.35f),(-u+u.left()*.17f).unit());
}
}
