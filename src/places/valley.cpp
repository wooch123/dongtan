#include "south.hpp"
#include "trim.hpp"

namespace village::places {
namespace {
constexpr Paint steel(0x707a80,Steel),edge(0x30363a,Steel),gold(0xffce87,Illuminated);
}

// Closed architectural recess, not a road or a navigation target. The black
// end wall, returns and ceiling stay in the base mesh even at distance.
void valleyPortal(World& w,V q,V u,float bay,float bottom,float top,float opening,float offset){
    q=q+u*offset;
    V v=-u.left();
    const float y=w.ground(q)+.036f,head=y+3.18f;
    constexpr float depth=3.28f,lip=.195f,thickness=.23f,reveal=thickness-lip;
    const float half=opening*.5f;
    constexpr Paint yellow(0xe6bd40,Panels),shadow(0x252831,Grate),stripe(0xf2e5ce,Steel);
    V rear=q-v*depth,front=q+v*lip,delta=u*half;
    w.face(rear,u,opening+.02f,bottom,head-bottom,shadow);
    float slab=y+.068f;
    w.quad({front-delta,slab},{front+delta,slab},{rear+delta,slab},{rear-delta,slab},{0x5b5d60,Plain});
    // The lintel and jambs already own the first 230 mm of the opening.
    V frame=front-v*(thickness*.5f),joint=frame-v*(thickness*.5f);
    w.quad({rear-delta,head},{rear+delta,head},{joint+delta,head},{joint-delta,head},{0x383c40,Panels});
    w.face(front,u,opening,bottom,slab-bottom,edge);
    w.box(frame-u*offset,u,bay,thickness,head,top-head,yellow);
    for(float s:{-1.f,1.f}){
        float wing=(bay-opening)*.5f-s*offset;
        V jamb=frame+u*(s*(half+wing*.5f));
        w.box(jamb,u,wing,thickness,bottom,head-bottom,yellow);
        V side=q+delta*s;
        // Successively darker returns carry the opening into the wall.
        for(int i=0;i<3;++i){
            float d=(depth-reveal)/3;
            V p=side-v*(reveal+(i+.5f)*d);
            w.face(p,v*s,d,bottom,head-bottom,{i==0?0xd8aa31u:i==1?0x9a7524u:0x584727u,Panels});
        }
        w.box(side-u*(s*.063f)-v*1.56f,v,3.36f,.143f,y,.17f,edge);
    }
    // A fixed striped bar just inside the mouth makes the closed state
    // legible. Nothing here changes the street mask, parking or collisions.
    V beam=q-v*.51f;
    w.box(beam+u*(half-.24f),u,.32f,.399f,y,1.23f,{0xe4a22b,Steel});
    w.box(beam+u*(half-.24f),u,.34f,.411f,y+1.16f,.119f,edge);
    // The reversed extrusion leaves the street face open. Fill it with
    // adjoining red and white strips, all in the same batch as the bar.
    constexpr Paint white(0xc4bcb1,Illuminated),red(0xb52e1b,Illuminated);
    V bar=beam+v*.242f;
    mounted(w,bar,-u,opening-.27f,.079f,y+.91f,.125f,white);
    V centre=bar+v*.0395f,end=u*(half-.135f),lo=centre-end,hi=lo;
    auto segment=[&](V a,V b,Paint color){
        w.quad({lo,y+.91f},{a,y+.91f},{b,y+1.035f},{hi,y+1.035f},color);
        lo=a;hi=b;
    };
    for(int i=-3;i<=3;++i){
        V a=centre+u*(i*.56f-.135f),b=a+u*.061f;
        segment(a,b,white);
        segment(a+u*.22f,b+u*.22f,red);
    }
    segment(centre+end,centre+end,white);
    for(float s:{-1.f,1.f}){
        V post=front+u*(s*(half+.073f))+v*.022f;
        V a=post-u*.0715f,b=post+u*.0715f;
        float left=y,right=y;
        auto stripeTo=[&](float l,float r,Paint color){
            w.quad({a,left},{b,right},{b,r},{a,l},color);
            left=l;right=r;
        };
        for(int i=0;i<7;++i){
            float h=y+.127f+i*.31f;
            stripeTo(h-.043f*s,h+.043f*s,edge);
            stripeTo(h+.142f-.043f*s,h+.142f+.043f*s,yellow);
        }
        stripeTo(y+2.33f,y+2.33f,edge);
    }
    w.select(q,1);
    for(float s:{-1.f,1.f}){
        V inside=q+u*(s*(half-.015f))-v*1.58f;
        w.face(inside,v*s,3.25f,y+.29f,.117f,edge);
        w.face(inside,v*s,3.25f,y+1.29f,.081f,stripe);
    }
    for(float d:{.29f,1.53f,2.88f}){
        V rail=q-v*d;
        w.box(rail,u,opening,.132f,head-.12f,.121f,edge);
        w.box(rail,u,opening*.47f,.11f,head-.134f,.02f,stripe);
    }
    w.box(q+v*.061f,u,opening,.196f,slab+.002f,.015f,{0x272e32,Grate});
}

// A shallow display against the fixed glass. The front rail stays inside
// the existing 0.219 m glazing collision envelope.
void valleyTank(World& w,V q,V u,DisplayCase tank,float floor){
    V v=-u.left();
    const float width=tank.width,pitch=width/3;
    constexpr float base=.175f,lower=.397f,rail=.066f,panel=.194f;
    const float upper=tank.top-rail;
    constexpr Paint rim(0x547881,Steel);
    w.select(q);
    mounted(w,q+v*(panel-.05f),u,width,.10f,floor+base,lower-base,{0x174872,Panels},Fit::BetweenRails);
    for(float h:{lower,upper})
        w.box(q+v*.166f,u,width+.045f,.105f,floor+h,rail,steel);
    for(int i=0;i<3;++i){
        V mid=q+u*(pitch*(i-1))+v*.211f;
        V l=mid-u*(pitch*.5f),r=mid+u*(pitch*.5f);
        // Two crops of the unused edges of the sashimi header. The directory
        // below it is untouched. No transparent render pass or water plane.
        w.quad({l,floor+.455f},{r,floor+.455f},{r,floor+1.08f},{l,floor+1.08f},
               {Fish,Sign},151/896.f,56/256.f,(i==1?728:17)/896.f,195/256.f);
    }
    // Keep the posts between the rails, including both seams in the print.
    for(int i=0;i<=3;++i)
        mounted(w,q+u*(pitch*(i-1.5f))+v*.188f,u,.039f,.06f,
                floor+lower+rail,upper-lower-rail,rim,Fit::BetweenRails);
    w.select(q,1);
    for(float s:{-1.f,1.f}){
        V at=q+u*(s*(width*.5f-.38f));
        // Five solid louvres clear both the plinth and lower rail.
        for(int j=0;j<5;++j)
            mounted(w,at+v*(panel+.010f),u,.46f,.020f,floor+.195f+j*.041f,.018f,edge);
        V elbow=at+v*.191f;
        w.pole({elbow,floor+1.14f},{elbow,floor+1.33f},.022f,steel,6);
        w.pole({elbow,floor+1.33f},{elbow+u*(s*.189f),floor+1.33f},.022f,steel,6);
    }
}

// The recorded areas describe levels, not a plan. Inset only when all the
// homothetic rings fit inside the existing footprint (checked in upperWalls).
float valleyScale(int floor){
    const float area=floor>=9?910.f:floor==8?1073.7f:floor>=6?1238.3f:1426.5f;
    return sqrtf(area/1426.5f);
}

void valleyStep(World& w,V a,V b,float y,bool top){
    V p=(a+b)*.5f,u=(b-a).unit(),v=-u.left();
    float span=(b-a).len();
    if(span<.5f)return;
    w.select(p);
    w.box(p,u,span+.06f,.31f,y-.34f,.68f,{0x686c67,Granite});
    w.box(p+v*.02f,u,span+.08f,.374f,y+.321f,.074f,{0xb0b2a8,Steel});
    if(top)return;
    w.select(p,1);
    w.box(p,u,span,.066f,y+1.05f,.055f,edge);
    w.box(p,u,span,.034f,y+.725f,.038f,steel);
    int n=max(1,int(ceilf(span/1.85f)));
    for(int j=0;j<=n;++j)
        w.box(a+u*(j*span/n),u,.058f,.062f,y+.39f,.704f,edge);
}

// Only detail the existing walkable directory frontage. The photo documents
// shop fittings, but cannot locate unit 111 on a specific wall.
void valleyWindow(World& w,const Front& f,V q,V u,float floor,int bay){
    V v=-u.left();
    float span=f.right-f.left,mid=(f.left+f.right)*.5f;
    if(span<4.f)return;
    auto at=[&](float x,float d){return q+u*x+v*d;};
    w.select(q,1);
    // No supporting post on the footway. The scissor arms fold against
    // the wall and all solid hardware stays above the door head.
    Paint valance(bay%2?0x9a3429u:0x37514eu,Cloth);
    Paint cloth(bay%2?0xb44130u:0x45605bu,Cloth);
    V back=at(mid,.32f),lip=at(mid,1.17f),side=u*(span*.49f);
    w.box(back,u,span,.21f,floor+3.13f,.184f,edge);
    w.quad({lip-side,floor+2.884f},{lip+side,floor+2.884f},
           {back+side,floor+3.234f},{back-side,floor+3.234f},cloth);
    w.box(lip,u,span*.98f,.047f,floor+2.707f,.178f,valance);
    w.box(lip+v*.026f,u,span*.98f,.026f,floor+2.723f,.017f,{0xe0c59d,Cloth});
    for(float s:{-1.f,1.f}){
        V pivot=back+side*(s*.946f),arm=pivot+v*.38f-u*(s*.28f);
        w.pole({pivot,floor+2.91f},{arm,floor+2.853f},.026f,steel,5);
        w.pole({arm,floor+2.853f},{pivot+v*.82f,floor+2.835f},.023f,steel,5);
    }
    // Ribbed extractor and a short return elbow above the fixed window.
    float x=f.centre>0?f.left+.34f:f.right-.34f;
    float dir=f.centre>0?1.f:-1.f;
    V neck=at(x,.417f);
    w.box(neck+u*(dir*.54f),u,1.28f,.157f,floor+3.754f,.48f,{0x343e41,Grate});
    w.pole({neck,floor+3.303f},{neck,floor+3.873f},.123f,steel,9);
    w.pole({neck,floor+3.873f},{neck+u*(dir*.207f),floor+4.031f},.123f,steel,9);
    w.pole({neck+u*(dir*.207f),floor+4.031f},{neck+u*(dir*.63f),floor+4.031f},.123f,steel,9);
    w.select(q,2);
    for(int j=0;j<7;++j){
        float y=floor+3.344f+j*.077f;
        w.pole({neck,y},{neck,y+.019f},.129f,{0x9faaa9,Steel},8);
    }
    for(int j=0;j<5;++j){
        V at=back+u*(span*(j-2)*.17f)+v*.197f;
        w.pole({at,floor+3.11f},{at,floor+2.955f},.019f,edge,5);
        w.pole({at,floor+2.96f},{at,floor+2.86f},.045f,edge,7,2.63f);
        w.oval({at,floor+2.852f},.073f,.053f,.073f,gold,6,3);
    }
    // Reeded kick plates and sightline dots stop at the two door jambs.
    auto pane=[&](float l,float r){
        int count=int((r-l)/.142f);
        if(count<3)return;
        V p=at((l+r)*.5f,.189f);
        w.box(p,u,r-l-.06f,.039f,floor+.142f,.369f,{0x734f33,Wood});
        for(int i=1;i<count;++i){
            V at=p+u*((r-l)*(float(i)/count-.5f));
            w.face(at+v*.024f,u,.018f,floor+.151f,.348f,edge);
            if(i%2)w.face(at+v*.002f,u,.078f,floor+1.085f,.043f,{0xced4cb,Plain});
        }
    };
    pane(f.left,f.jamb(-1));
    pane(f.jamb(1),f.right);
}
}
