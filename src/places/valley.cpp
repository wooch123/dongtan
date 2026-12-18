#include "south.hpp"

namespace village::places {
namespace {
constexpr Paint steel(0x707a80,Steel),edge(0x30363a,Steel),gold(0xffce87,Illuminated);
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
