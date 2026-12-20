#include "frontage.hpp"

namespace village::mobility::frontage {
namespace {
struct Opening { int id,edge,curb; float fraction,width; Style style=Style::Lane; float beyond=0; };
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
    {24,3,1590,.89f,3.7f,Style::Icon},
    {7,5,1590,.105f,3.7f,Style::Anycall},
    {44,9,1590,.38f,6.4f,Style::Blue},
    {6,0,1597,.87f,3.9f},
    {10,3,1596,.87f,3.7f},
    {12,2,1596,.13f,3.7f},
    {20,0,1597,.87f,3.6f},
    {1,4,1590,.5f,7.2f,Style::Paragon},
    {2,0,1586,.16f,6.2f,Style::Star},
    {8,0,1586,.13f,5.8f,Style::Stay},
    // The Miraedo ramp runs between two buildings. Its axis is offset
    // beyond the west end of the wall, not carved through a shop window.
    {17,2,1596,1.f,3.4f,Style::Passage,2.05f},
    {23,2,1596,.86f,3.f,Style::Lift},
    {28,0,1597,.87f,3.5f},
    {30,2,1596,.20f,6.4f,Style::Pharmacy},
    // East-facing vehicle openings. The Triumph pair occupies one of
    // four equal facade bays, with the two outside jambs left in place.
    {4,2,1593,.78f,6.6f,Style::Spes},
    {9,0,1593,.125f,0,Style::Triumph},
    {18,0,1593,.16f,6.8f,Style::STown},
    // Two independent access points at Hyperion. Only the south wall
    // carries an OUT sign. The chained recess beside P stays on foot.
    {15,3,1593,.69f,3.8f,Style::HyperionOut},
    {15,2,1593,.09f,3.8f,Style::HyperionWest},
    {22,2,1593,.84f,7.0f,Style::Gwell},
    {40,1,1586,.14f,7.0f,Style::City},
    {25,6,1596,.50f,4.2f,Style::Bandal},
    {5,2,1597,.12f,3.8f,Style::Boulevard},
    {11,2,1597,.89f,3.8f,Style::Boulevard},
    {19,2,1597,.11f,3.8f,Style::Boulevard},
    {26,2,1597,.14f,3.76f,Style::Boulevard},
    {63,9,1599,.69f,6.2f,Style::Stars},
    {43,6,1593,.088f,6.6f,Style::ParagonIn},
    {43,0,1593,.95f,4.2f,Style::ParagonOut},
    {59,0,1593,.127f,6.6f,Style::Gold},
    {51,2,1586,1.f,5.3f,Style::Magellan,2.95f},
    {58,2,1593,1.f,6.0f,Style::WeaverSide,4.40f},
    {58,1,1593,.22f,6.8f,Style::WeaverFront},
    {82,3,1582,.14f,4.18f,Style::HotelRow},
    {88,2,1582,.84f,4.14f,Style::HotelRow},
    {99,0,1582,.71f,7.94f,Style::HotelRow},
    {119,2,1582,.15f,6.3f,Style::HotelRow},
    {125,2,1585,.87f,4.2f,Style::Bend},
    {132,3,1585,.164f,3.98f,Style::Bend},
    {35,1,1595,.165f,3.78f,Style::CultureAccess},
    {42,1,1595,.108f,3.80f,Style::CultureAccess},
    {48,0,1595,.165f,3.72f,Style::CultureAccess}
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
        V u=(b-a).unit(),out=-u.left();
        V p=a+(b-a)*s.fraction+u*s.beyond;
        float lo=dot(a-p,u),hi=dot(b-p,u);
        if(s.style==Style::Triumph)s.width=(b-a).len()*.25f-.43f;
        if(s.style==Style::Passage){
            auto other=feature(w,'B',23);
            if(!other||other->pts.size()<3||s.beyond<s.width*.5f)continue;
            // Find the opposite wall on the far side of the gap. The
            // adjacent shop starts farther back from the street.
            float farSide=dot(other->pts[1]-p,u);
            if(farSide<s.width*.5f||farSide>3.2f)continue;
            hi=farSide;
        }
        if(s.style==Style::Magellan||s.style==Style::WeaverSide){
            // These ramps sit in the open space between two mapped
            // buildings. Check the facing corner as well as this wall.
            bool south=s.style==Style::Magellan;
            auto opposite=feature(w,'B',south?40:43);
            size_t corner=south?0:5;
            if(!opposite||opposite->pts.size()<=corner)continue;
            hi=dot(opposite->pts[corner]-p,u);
            if(hi>6.f)continue;
        }
        if(min(-lo,hi)<s.width*.5f)continue;
        float limit=s.style==Style::Stars?40.f:24.f;
        Drive d{s.id,p,u,out,.5f*s.width,limit,lo,hi,s.style,{}};
        if(s.style==Style::Stars)lo=hotelExit-6.f;
        if(s.style==Style::Bandal){lo=-4.18f;hi=9.19f;}
        if(s.style==Style::Blue)lo=blueSide-4.6f;
        if(s.style==Style::ParagonOut)hi=11.5f;
        // A curb may turn towards a ramp before running parallel to
        // the facade again. Preserve the bends across the full width.
        auto project=[&](V a){return V{dot(a-p,u),dot(a-p,out)};};
        for(size_t i=1;i<curb->pts.size();++i){
            V l=project(curb->pts[i-1]),r=project(curb->pts[i]);
            if(l.x>r.x)std::swap(l,r);
            if(r.x<lo-2||l.x>hi+2||r.x-l.x<.001f)continue;
            if(max(l.z,r.z)<(s.style==Style::HotelRow?1.4f:2.6f)||min(l.z,r.z)>limit)continue;
            d.segments.push_back({l,r});
        }
        d.depth=d.distance(0);
        if(d.depth<limit)sites.push_back(std::move(d));
    }
    return sites;
}

// The public road centreline ends in a round bend here. The hotel ramp
// and the parallel pedestrian alley both meet its north-east corner.
// Work in metres along and out from the observed side of the building.
void serviceCorner(World& w){
    if(!w.localBuildings)return;
    const Drive* site=nullptr;
    auto drives=locate(w);
    for(auto& d:drives)if(d.style==Style::Anycall)site=&d;
    if(!site)return;
    const auto& d=*site;
    auto at=[&](float x,float z){return d.door+d.u*x+d.out*z;};
    for(auto& feature:w.data)if(feature.type=='C'&&feature.id==1590){
        auto& line=feature.pts;
        auto anchor=[&](V p){
            return std::find_if(line.begin(),line.end(),[&](V q){return (p-q).len()<.48f;});
        };
        auto a=anchor(at(4.36f,17.68f)),b=anchor(at(8.57f,4.04f));
        if(b==line.end()||a>=b)return;
        vector<V> turn={at(4.18f,16.52f),at(3.68f,15.94f),at(2.93f,15.68f),
            at(-4.98f,15.68f),at(-5.58f,15.43f),at(-5.86f,14.77f),
            at(-5.86f,5.16f),at(-5.65f,4.67f),at(-5.05f,4.4f),
            at(6.93f,4.4f),at(7.84f,4.25f)};
        // Rasterise only the added asphalt. Keep the existing roadway,
        // shadows, gravel and footpath masks outside the small crescent.
        vector<V> add{*a};
        add.insert(add.end(),turn.begin(),turn.end());
        for(auto it=b;it!=a;--it)add.push_back(*it);
        float x0=640,x1=-640,z0=640,z1=-640;
        for(V p:add){
            x0=min(x0,p.x);x1=max(x1,p.x);
            z0=min(z0,p.z);z1=max(z1,p.z);
        }
        constexpr float scale=maskN/1280.f;
        auto pixel=[](float x){return clamp(int((x+640)*(maskN/1280.f)),0,maskN-1);};
        for(int j=pixel(z0-.3f);j<=pixel(z1+.3f);++j)for(int i=pixel(x0-.3f);i<=pixel(x1+.3f);++i){
            V p={(i+.5f)/scale-640,(j+.5f)/scale-640};
            bool inside=false;
            float dist=1;
            V prev=add.back();
            for(V q:add){
                if((prev.z>p.z)!=(q.z>p.z)&&p.x<prev.x+(q.x-prev.x)*(p.z-prev.z)/(q.z-prev.z))inside=!inside;
                dist=min(dist,(p-nearest(p,prev,q)).len());
                prev=q;
            }
            auto& m=w.mask[j*maskN+i];
            m.asphalt=max(m.asphalt,uint8_t(255*clamp(.5f+(inside?dist:-dist)*scale,0.f,1.f)));
        }
        auto pos=line.erase(a+1,b);
        line.insert(pos,turn.begin(),turn.end());
        break;
    }
}

// Clip the existing yellow edge marking, including when the projected
// driveway overlaps two consecutive sections of the same road.
void edgeLine(World& w,const vector<Drive>& sites,V a,V b,float width,uint32_t color,
              vector<std::pair<float,float>> cuts){
    auto length=(b-a).len();
    if(length<.001f)return;
    V u=(b-a).unit();
    for(auto& site:sites){
        if(site.style!=Style::Star&&site.style!=Style::Stay&&site.style!=Style::Stars&&
           site.style!=Style::Boulevard&&!northSide(site.style))continue;
        float cosine=dot(u,site.u);
        if(fabsf(cosine)<.96f)continue;
        auto opening=[&](float x,float half){
            V p=site.at(x,0);
            if(fabsf(cross(p-a,u))>1.45f)return;
            float mid=dot(p-a,site.u)/cosine,wing=(half+.39f)/fabsf(cosine);
            if(mid+wing>0&&mid-wing<length)cuts.emplace_back(mid-wing,mid+wing);
        };
        opening(0,site.half);
        if(site.style==Style::Stars)opening(hotelExit,2.84f);
    }
    float d=0;
    std::sort(cuts.begin(),cuts.end());
    for(auto [start,end]:cuts){
        if(start>d)w.marking(a+u*d,a+u*start,width,color);
        d=max(d,end);
    }
    if(d<length)w.marking(a+u*d,b,width,color);
}
float Drive::distance(float x)const{
    float result=style==Style::Stars?40.f:24.f;
    for(auto [a,b]:segments){
        if(x<a.x-.0001f||x>b.x+.0001f)continue;
        float z=a.z+(b.z-a.z)*((x-a.x)/(b.x-a.x));
        if(z>=(style==Style::HotelRow?1.4f:2.6f))result=min(result,z);
    }
    return result<(style==Style::Stars?40.f:24.f)?result:depth;
}
bool Drive::covers(V p)const{
    float x=dot(p-door,u),inset=distance(x)-dot(p-door,out);
    if(style==Style::Stars)return x>=hotelExit-5.6f&&x<=5.1f&&inset>0&&inset<16;
    return x>=lo&&x<=hi&&inset>=0&&inset<5.35f;
}
bool Drive::blocksBay(V p,float reach)const{
    float x=dot(p-door,u),side=dot(p-door,out)-distance(x);
    return side>-.2f&&side<2.5f&&fabsf(x)<half+.62f+reach;
}
float Drive::lip(V p)const{
    float x=dot(p-door,u);
    if(style==Style::Stars&&fabsf(x-hotelExit)<4.5f&&fabsf(distance(x)-dot(p-door,out))<.52f)
        return .008f+.114f*clamp((fabsf(x-hotelExit)-3.35f)/1.08f,0.f,1.f);
    if(style==Style::Anycall&&x>=-5.68f&&x<=-2.66f){
        float z=dot(p-door,out);
        if(fabsf(z-4.4f)<.44f||fabsf(z-15.68f)<.44f)return .008f;
    }
    if(style==Style::Blue&&fabsf(x-blueSide)<4.6f&&fabsf(distance(x)-dot(p-door,out))<.5f)
        return .008f+.114f*clamp((fabsf(x-blueSide)-3.48f)/1.06f,0.f,1.f);
    if(fabsf(x)>half+1.66f)return .122f;
    if(fabsf(distance(x)-dot(p-door,out))>.5f)return .122f;
    return .008f+.114f*clamp((fabsf(x)-half-.55f)/1.1f,0.f,1.f);
}

namespace {
// The Blue garage and the side access into the block have separate
// crossings. The latter stops in the courtyard, away from either facade.
void blueCrossings(World& w,const Drive& d){
    auto stripes=[&](float x){
        for(int k=-3;k<=3;k++){
            float u=x+k*.864f;
            auto p=[&](float a,float b){
                V q=d.at(u+a,b);
                return P{q,w.ground(q)+.034f};
            };
            w.select(d.at(u,2.7f),1);
            w.quad(p(-.206f,.49f),p(.206f,.49f),p(.206f,3.81f),p(-.206f,3.81f),{0xe7e7e1,RoadPaint});
        }
    };
    stripes(0);
    stripes(blueSide);
    for(int i=0;i<32;i++){
        auto point=[&](float dx,float t){
            float x=blueSide+dx;
            V q=d.at(x,.12f+(d.distance(x)+16.8f)*t/32);
            return P{q,w.ground(q)+.018f};
        };
        for(int j=-3;j<3;j++){
            float a=j*1.06f,b=a+1.06f;
            w.select(d.at(blueSide,float(i)*.91f),1);
            w.quad(point(a,float(i)),point(b,float(i)),point(b,float(i+1)),point(a,float(i+1)),
                   {0x696769,Granite},1.06f,.87f,a,float(i)*.87f);
        }
    }
    for(float s:{-1.f,1.f}){
        // A low retaining edge with a metal top rail. The kerbside
        // walking strip remains unobstructed across both drives.
        float x=blueSide+s*3.37f;
        for(int j=0;j<10;j++){
            V p=d.at(x,5.18f+j*2.23f),q=p-d.out*2.23f;
            float a=w.ground(p),b=w.ground(q);
            w.select(p,1);
            w.box((p+q)*.5f,d.out,2.221f,.263f,min(a,b)-.05f,.384f,{0x93918d,Granite});
            w.pole({p,a+.30f},{p,a+.78f},.035f,{0x555551,Metal},7);
            for(float h:{.50f,.78f})w.pole({p,a+h},{q,b+h},.029f,{0x696a68,Steel},7);
            w.block(p,q,.138f);
        }
        V post=d.at(x,4.56f);
        w.select(post,1);
        float y=w.ground(post);
        w.pole({post,y},{post,y+.82f},.069f,{0x22252a,Metal},9);
        for(float h:{.54f,.68f})w.pole({post,y+h},{post,y+h+.064f},.071f,{0xd9bd45,CarPaint},9);
        w.block(post,post,.072f);
        // Red and grey pedestrian bands with a narrow raised guide.
        float lo=s<0?blueSide+3.82f:d.half+.49f,hi=s<0?-d.half-.49f:d.hi;
        for(float x0=lo;x0<hi-.1f;x0+=.30f){
            auto guide=[&](float dx,float dz){
                V q=d.at(min(x0+dx,hi),2.04f+dz);
                return P{q,w.ground(q)+.028f};
            };
            w.select(d.at(x0,2.04f),1);
            Paint mat(0xe4b944,x0-lo<.58f||hi-x0<.6f?Tactile:Guide);
            w.quad(guide(0,0),guide(.296f,0),guide(.296f,.3f),guide(0,.3f),mat,.3f,.3f);
        }
    }
}
void paymentIsland(World&,const Drive&,bool);
// The two hotel driveways have different crossing widths.
// The Paragon zebra already lies on the carriageway at the Anycall bend.
void centerApproach(World& w,const Drive& d){
    const bool inset=d.style==Style::Paragon;
    const bool star=d.style==Style::Star;
    if(!inset){
        const int count=star?7:8;
        float spacing=(d.half*2-.18f)/count;
        for(int i=0;i<count;++i){
            float x=(i+.5f-count*.5f)*spacing;
            auto p=[&](float a,float b){
                V q=d.at(x+a,b);
                return P{q,w.ground(q)+.035f};
            };
            float l=-spacing*.237f,r=-l,outer=star?.68f:.37f,inner=star?3.88f:4.51f;
            w.select(d.at(x,2),1);
            for(float z=outer;z<inner;z+=1.16f){
                float h=min(z+1.16f,inner);
                w.quad(p(l,z),p(r,z),p(r,h),p(l,h),{0xd2d0c8,RoadPaint},r-l,h-z);
            }
        }
    }
    if(!inset&&!star)return;
    paymentIsland(w,d,inset);
}
void paymentIsland(World& w,const Drive& d,bool inset){
    auto at=[&](float x,float z){return d.door+d.u*x+d.out*z;};
    const bool pharmacy=d.style==Style::Pharmacy;
    // Keep booms behind the wall plane and leave the footway in front
    // of the payment island clear. Only OUT has a boom at the pharmacy.
    auto block=[&](float x,float z,float width,float depth,float y,float h,Paint m){
        V p=at(x,z);
        w.select(p,1);
        w.box(p,d.u,width,depth,w.ground(p)+y,h,m);
    };
    Paint yellow(0xd49a2e,CarPaint),steel(0x45474b,Steel);
    block(0,1.44f,.48f,2.36f,.01f,.16f,yellow);
    block(0,1.44f,.41f,2.30f,.17f,.046f,{0xbeb29a,Granite});
    block(0,1.61f,.37f,.51f,.21f,1.04f,pharmacy?yellow:steel);
    block(0,1.88f,.33f,.042f,.25f,.96f,pharmacy?yellow:Paint(0xa9ada9,Metal));
    block(0,1.91f,.26f,.024f,.91f,.21f,{0x161a1d,Glass});
    block(0,1.93f,.055f,.018f,.78f,.038f,{0x3fb688});
    block(0,1.61f,.43f,.6f,1.25f,.068f,steel);
    w.block(at(0,.50f),at(0,2.38f),.24f);
    for(float s:{-1.f,1.f}){
        if(pharmacy&&s>0)continue;
        block(s*.18f,-.29f,.27f,.34f,0,1.02f,steel);
        float section=(d.half-.49f)/8;
        for(int i=0;i<8;i++){
            block(s*(.29f+(i+.5f)*section),-.29f,section,.075f,.89f,.087f,
                  {i==2||i==6?0xb84536u:0xddddcfu,CarPaint});
        }
    }
    if(inset){
        // Single black-yellow hump on the right-hand IN side only.
        for(int j=0;j<6;j++){
            float x=.58f+.459f*j;
            block(x,4.9f,.453f,.47f,.021f,.053f,j%2?steel:yellow);
        }
        for(float s:{-1.f,1.f}){
            float x=s*d.half*.5f,tip=3.68f-s*.81f;
            auto paint=[&](float u,float z,float r,float t,float width){
                V a=at(u,z),b=at(r,t),v=(b-a).unit().left()*(width*.5f);
                auto pt=[&](V p){return P{p,w.ground(p)+.031f};};
                w.select(a,1);
                w.quad(pt(a-v),pt(b-v),pt(b+v),pt(a+v),{0xdeddd8,RoadPaint});
            };
            paint(x,3.68f+s*.69f,x,tip,.148f);
            for(float h:{-.33f,.33f})paint(x,tip,x+h,tip+s*.44f,.132f);
        }
    }
}
// Distinguish the gated slot between buildings from the flush parking
// lift in the next shopfront. Keep both passages level at the footway.
void westApron(World& w,const Drive& d){
    auto at=[&](float x,float z){return d.door+d.u*x+d.out*z;};
    auto panel=[&](float x0,float x1,float z0,float z1,float h,Paint material){
        auto pt=[&](float x,float z){V p=at(x,z);return P{p,w.ground(p)+h};};
        w.select(at(x0,z0),1);
        w.quad(pt(x0,z0),pt(x1,z0),pt(x1,z1),pt(x0,z1),material,x1-x0,z1-z0,x0,z0);
    };
    if(d.style==Style::Passage){
        for(int i=-8;i<6;i++){
            float z=i*.72f;
            for(int j=-2;j<2;j++)
                panel(j*.84f,(j+1)*.84f,z,z+.72f,.022f,{0x959392,Granite});
        }
        panel(-1.65f,1.65f,-.62f,-.46f,.03f,{0x433f3c,Grate});
        V lid=at(.04f,2.24f);
        float y=w.ground(lid);
        w.select(lid,1);
        w.pole({lid,y-.026f},{lid,y+.036f},.34f,{0x534f49,Metal},18);
        w.pole({lid,y+.036f},{lid,y+.041f},.301f,{0x444341,Cover},18);
        return;
    }
    if(d.style!=Style::Lift)return;
    // A round light plate in a brick forecourt, directly in front of
    // the rolling shutter. The image does not establish its operation.
    for(int i=0;i<9;i++)for(int j=-3;j<3;j++){
        float a=i*.71f+.08f;
        panel(j*.87f,(j+1)*.87f,a,a+.71f,.023f,{0x846a60,BrickGrey});
    }
    w.select(at(0,2.79f),1);
    for(int j=0;j<36;j++){
        auto pt=[&](float t,float r){
            V offset=dir(2*pi*t/36)*r,p=at(offset.x,2.79f+offset.z);
            return P{p,w.ground(p)+.035f};
        };
        w.tri(pt(0,0),pt(float(j),2.03f),pt(j+1.f,2.03f),{0xacaaa6,Granite});
        w.quad(pt(float(j),2.03f),pt(float(j),2.10f),pt(j+1.f,2.10f),pt(j+1.f,2.03f),{0x504e4a,Steel});
    }
}
void alleyCrossing(World& w,const Drive& d){
    auto at=[&](float x,float z){return d.door+d.u*x+d.out*z;};
    // The stripes lead into the passage beside the hotel, clear of cars
    // queued at the garage. Do not put posts across the two walking tracks.
    for(int k=0;k<13;k++){
        float z=4.98f+k*.842f;
        w.marking(at(-5.45f,z),at(-3.46f,z),.413f,0xe4e1d7);
    }
    for(float z:{3.28f,16.24f}){
        for(float x:{-5.67f,-3.19f}){
            V p=at(x,z);
            w.select(p,1);
            float y=w.ground(p);
            w.pole({p,y},{p,y+.77f},.078f,{0x222635,Metal},9);
            for(float h:{.47f,.595f,.721f})
                w.pole({p,y+h},{p,y+h+.047f},.08f,{0xdeb935,CarPaint},9);
            w.block(p,p,.078f);
        }
    }
    // Painted arrow and red delineators on the inside of the bend.
    w.marking(at(6.95f,10.2f),at(4.23f,10.2f),.163f,0xdddcd8);
    for(float s:{-1.f,1.f})w.marking(at(4.23f,10.2f),at(4.95f,10.2f+.36f*s),.136f,0xdddcd8);
    for(int i=0;i<4;i++){
        V p=at(4.52f+i*1.15f,7.42f-i*.35f);
        if(!w.clear(p,.43f))continue;
        float y=w.ground(p);
        w.select(p,1);
        w.pole({p,y},{p,y+.055f},.128f,{0xd05032,Metal},9);
        w.pole({p,y},{p,y+.655f},.051f,{0xd05032,Metal},9);
        for(float h:{.41f,.5f,.59f})
            w.pole({p,y+h},{p,y+h+.044f},.054f,{0xd8d8cf,Metal},9);
        w.block(p,p,.052f);
    }
}
}

void pave(World& w,const vector<Drive>& sites){
    for(auto& d:sites){
        if(d.style==Style::HotelRow||d.style==Style::Bend||d.style==Style::CultureAccess){serviceAccess(w,d);continue;}
        if(d.style==Style::Bandal){bandal(w,d);continue;}
        if(d.style==Style::Boulevard){boulevardMouth(w,d);continue;}
        if(d.style==Style::Stars){
            hotelCourt(w,d);
            continue;
        }
        if(northSide(d.style)){
            northApproach(w,d);
            if(d.style==Style::ParagonIn||d.style==Style::ParagonOut||
               d.style==Style::Gold||d.style==Style::WeaverFront)serviceAccess(w,d);
            continue;
        }
        if(d.style==Style::Anycall)alleyCrossing(w,d);
        if(d.style==Style::Blue)blueCrossings(w,d);
        const bool lane=d.style==Style::Lane||d.style==Style::Passage||
                        d.style==Style::Lift||d.style==Style::Pharmacy;
        const bool centre=d.style==Style::Star||d.style==Style::Stay||d.style==Style::Paragon;
        if(centre)centerApproach(w,d);
        if(d.style==Style::Pharmacy)paymentIsland(w,d,false);
        if(d.style==Style::Passage||d.style==Style::Lift)westApron(w,d);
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
            if(d.style==Style::Blue&&s<0)l=blueSide+3.82f;
            if(l>=r)continue;
            if(centre){
                if(d.style==Style::Paragon){
                    panel(l,r,.11f,1.27f,{0x94918c,Granite},.014f);
                }else{
                    panel(l,r,.11f,.39f,{0x807a70,Granite},.014f);
                    panel(l,r,.39f,1.38f,{0x827c76,BrickGrey},.014f);
                    panel(l,r,1.38f,1.55f,{0xa39c91,Granite},.014f);
                    panel(l,r,1.55f,4.2f,{0xb6aea2,BrickGrey},.014f);
                    panel(l,r,4.2f,4.69f,{0x84786e,Granite},.014f);
                }
                continue;
            }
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
            if(d.style==Style::Hotel||d.style==Style::Anycall){
                // The hotel service alley has a narrow stepped frontage.
                panel(l,r,.105f,.43f,{0x857e77,Granite},.014f);
                panel(l,r,.43f,1.31f,{0xafa398,BrickGrey},.014f);
                continue;
            }
            if(lane){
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
                uint32_t color=d.style==Style::Lift?0x846a60:centre?0x706f70:(d.style==Style::Icon||d.style==Style::Anycall||d.style==Style::Blue)?0x676768:d.id==41?0x926e64:d.id==47?0x655853:
                               d.id==20?0xaa7460:d.id==12?0x806b60:d.id==6?0x96938c:
                               d.style!=Style::Avenue?0xb8ac9e:0xab8b78;
                w.quad(pt(a,l,.017f),pt(a,r,.017f),pt(b,r,.017f),pt(b,l,.017f),
                       {color,centre||d.style==Style::Icon||d.style==Style::Blue?Granite:BrickGrey},d.half*.2f,d.depth/n,l*d.half,a*d.depth);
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
        if(lane){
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
