#include "elevations.hpp"
#include "south.hpp"
#include "doors.hpp"
#include "townhall.hpp"
#include "market_lane.hpp"
#include "north_axis.hpp"
#include "suseong.hpp"
#include "plazas.hpp"
#include "ramps.hpp"
#include "hotel_j.hpp"
#if __has_include("../shop_light.hpp")
#include "../shop_light.hpp"
#endif
#include "strike.hpp"
#include "plaza_walk.hpp"
#include "terrace.hpp"
#include "square_edge.hpp"
#include "square.hpp"
#include "landmarks.hpp"
#include "streetwall.hpp"
#include "station.hpp"
#include "tower_edge.hpp"
#include "tower_north.hpp"
#if __has_include("../mobility/platinum.hpp")
#include "platinum_trim.hpp"
#endif
#include "plaza_corner.hpp"
#include "plaza_west.hpp"
#include "trim.hpp"
#include "places.hpp"
#include "../buildings.hpp"

namespace village {
vector<int> places::signSlots(int count,int lobby,const vector<int>& ordered){
    vector<int> slots(count,-1);
    const int available=count-(lobby>=0);
    const int shops=int(ordered.size());
    if(shops>available)return slots; // No hand-picked winner for a conflicting wall.
    for(int i=0;i<shops;++i){
        int j=(2*i+1)*available/(2*shops);
        if(lobby>=0&&j>=lobby)++j;
        slots[j]=ordered[i];
    }
    return slots;
}
namespace {
bool pilot(const Feature& f){return f.name=="92-7"||f.name=="106-1";}
int bayCount(const Feature& f,float width,places::Mouth opening){
    if(opening.modules)return opening.modules;
    auto form=opening.form;
    if(form==places::Reveal::Dream||form==places::Reveal::HOne)return 2;
    if(form==places::Reveal::Jo)return 4;
    // Four ordinary pilot bays are too narrow for the paired entrance.
    if(form==places::Reveal::Star)return 3;
    // Both construction passes need the same piers. Keep the corner glazing
    // intact, use narrower modules on the pilot's long shop windows.
    return max(1,int(width/(pilot(f)&&width>=14.f?5.65f:6.5f)));
}
bool highvillEntry(const Feature& f,int n){
    if(f.name!="106-6"||n!=7)return false;
    const auto* b=places::record(f);
    return b&&b->south;
}
places::Front lobbyLayout(float bay){
    auto front=places::layout(bay,-1,false,0);
    front.left+=1.52f;
    front.centre=(front.left+front.right)*.5f;
    front.width=min(2.32f,front.right-front.left-.48f);
    front.automatic=true;
    return front;
}
bool shopfronts(const Feature& f,V c){
    if(places::record(f)||buildings::role(f)==buildings::Role::Mixed)return true;
    return f.id==3||(f.levels>2&&f.levels<16&&c.x<104&&c.x>-164&&c.z>-270);
}
constexpr float threshold=.56f, approachDepth=1.56f;
bool accessible(const World& w,V centre,V u,float width){
    // Check the full leaf width for a signed entrance. Other storefronts
    // retain the 1.22 m lane. Each sample includes the player's radius.
    float half=max(.32f,width*.5f-.30f);
    int cols=int(ceilf(half/.08f));
    for(int j=0;j<=10;++j)for(int i=-cols;i<=cols;++i)
        if(!w.clear(centre+u*(half*i/cols)-u.left()*(threshold+(approachDepth-threshold)*j/10),.30f))
            return false;
    return true;
}
void positionDoor(const World& w,V q,V u,places::Front& f,bool signedEntry){
    if(!f.width)return;
    for(int i=0;i<=int((f.right-f.left)*5);++i){
        for(float side:{1.f,-1.f}){
            float x=f.centre+i*.20f*side;
            if(x-f.width*.5f<f.left+.174f||x+f.width*.5f>f.right-.174f)continue;
            V centre=q+u*x-u.left()*places::leafOffset;
            if(accessible(w,centre,u,signedEntry?f.width:1.22f)){f.centre=x;return;}
        }
    }
    f.width=0;
}

// Cast letters on the low lintel. OUT is on the left when seen from
// the street. These do not introduce a parking direction into the AI.
void directionLetters(World& w,V p,V u,float y,float width,Paint bronze={0x59462b,Steel},bool blue=false){
    auto stroke=[&](float x,float h,float dx,float dh){
        V d=p+u*x,e=d+u*dx;
        w.quad({d,y+h},{d+u*.058f,y+h},{e+u*.058f,y+h+dh},{e,y+h+dh},bronze);
    };
    auto bar=[&](float x,float h){
        w.face(p+u*(x+.11f),u,.22f,y+h,.055f,bronze);
    };
    float x=-width*.35f;
    for(int j=0;j<2;++j,x+=.29f){
        for(float d:{0.f,.162f})stroke(x+d,.055f,0,j?.27f:.215f);
        bar(x,0);
        if(!j)bar(x,.27f);
    }
    bar(x,.27f);
    stroke(x+.081f,0,0,.27f);
    if(blue)bronze={0x366cb8,Steel};
    x=width*.26f;
    for(float d:{0.f,.13f,.32f})stroke(x+d,0,0,.325f);
    stroke(x+.13f,.325f,.19f,-.325f);
}

// Details confined to the building side of the four facing garages.
// No parked props, pavement, vehicle paths or inferred signal state.
void laneTrim(World& w,places::Mouth m,V front,V back,V u,float y,float head,float top,
              float start,float finish){
    using namespace places;
    const V v=-u.left();
    const float half=m.width*.5f,depth=dot(front-back,v);
    if(m.form==Reveal::Tarae){
        // Black square tiles above light reveals. Behind the right pier
        // the stair rail is visible, but the landing is not accessible.
        for(float h=head+.54f;h<top;h+=.54f)
            w.face(front+u*((start+finish)*.5f)+v*.013f,u,finish-start,h,.023f,{0x605e60});
        for(float x=start+.67f;x<finish;x+=.67f)
            w.face(front+u*x+v*.016f,u,.022f,head,top-head,{0x605e60});
        const V side=front-u*(half+.84f)+v*.025f;
        w.face(side,u,1.48f,y+1.09f,1.34f,{0x292856,Panels});
        plaque(w,side+v*.022f,u,1.39f,y+1.57f,.32f,TaraeWarning);
        const V stair=back+u*(half-.93f)+v*.048f;
        for(int i=0;i<7;++i){
            const V pos=stair-u*(.12f*i);
            w.face(pos,u,.12f,y+1.04f,.16f*i+.17f,{0x888076,Granite});
            if(!(i%2))w.face(pos+v*.028f,u,.032f,y+1.17f+.16f*i,.76f,{0xadb0a9,Steel});
        }
        w.pole({stair+v*.028f,y+1.93f},{stair-u*.72f+v*.028f,y+2.89f},.026f,{0xbcbdb6,Steel},6);
    }else if(m.form==Reveal::Prime){
        // Separate P and blue hotel plate. The nearby Bukchangdong glass
        // and the surveyed pedestrian door on the east are independent.
        V sign=front+u*.44f+v*.049f;
        w.face(sign,u,2.61f,head+.14f,.95f,{0xc9b18b,Steel});
        w.face(sign+v*.018f,u,2.53f,head+.18f,.87f,{0x243657,Panels});
        plaque(w,sign+v*.041f,u,2.44f,head+.4f,.43f,PrimeHotel);
        const V letter=front-u*1.52f+v*.051f;
        for(float h:{.5f,.85f})w.face(letter,u,.4f,head+h,.077f,{0xdcdada,Steel});
        w.face(letter-u*.161f,u,.078f,head+.2f,.65f,{0xdcdada,Steel});
        w.face(letter+u*.161f,u,.078f,head+.57f,.28f,{0xdcdada,Steel});
        w.face(front-v*.049f,u,m.width,head-.16f,.16f,{0x522727,Steel});
    }else if(m.form==Reveal::Gwangjang){
        plaque(w,front+v*.026f,u,m.width-.16f,head+.32f,.56f,GwangjangGarage);
        for(float s:{-1.f,1.f}){
            V panel=front+u*(s*(half+.32f))+v*.026f;
            w.face(panel,u,.49f,y+1.62f,1.14f,{0x25272b,Steel});
            w.face(panel+v*.022f,u,.36f,y+2.48f,.048f,{0xc5b87c,Steel});
        }
        w.face(front+u*(half+.98f)+v*.026f,u,.56f,y+2.79f,top-y-2.88f,{0x9d492d,Cladding});
    }else{
        // The opening next to Emoi shows a no-entry plate, not an IN arrow.
        V board=back+v*.064f;
        w.face(board,u,m.width,y+2.05f,.65f,{0xd6b534,Panels});
        plaque(w,board+v*.027f,u,3.04f,y+2.13f,.48f,WonyoungNotice);
        w.face(front+u*(half+.41f)+v*.027f,u,.44f,y+2.09f,.26f,{0x263f6c,Panels});
    }
    for(float side:{-1.f,1.f}){
        V lining=front+u*(side*(half-.022f))-v*(depth*.5f);
        if(m.form==Reveal::Wonyoung||m.form==Reveal::Tarae){
            for(int i=0;i<3;++i){
                const uint32_t paint[]={0xd3cabe,0xa19889,0x61594f};
                w.face(lining+v*((1-i)*depth/3),v*side,depth/3,y-.4f,head-y+.399f,{paint[i],Panels});
            }
            w.face(lining-u*(side*.02f),v*side,depth,y+.63f,.148f,
                   {m.form==Reveal::Tarae?0xa56228u:0x467d31u,Steel});
        }else{
            int n=12;
            for(int j=0;j<n;++j)
                w.face(lining+v*(depth*((j+.5f)/n-.5f)),v*side,depth/n,y+.055f,.196f,
                       {j%2?0xd6a82cu:0x272628u,Steel});
        }
    }
}

// Scene on the south side of the Paragon podium. The two returns
// enclosing its driveway are not shops, even in the far-detail mesh.
bool paragonReturn(const World& w,const Feature& f,V u,float span){
    return w.localBuildings&&f.name=="106-1"&&fabsf(u.z)>.95f&&span>8.8f&&span<9.2f;
}
void returnFinish(World& w,V p,V u,float width,float y,float top){
    V v=-u.left();
    w.face(p+v*.058f,u,width,y-1.5f,top-y+1.5f,{0x77483d,Granite});
    if(u.z<0){
        // Dark recessed window and the lower stone spandrel.
        w.face(p+v*.08f,u,width-1.32f,y+1.29f,top-y-1.47f,{0x243035,CarPaint});
        for(int j=-1;j<=1;++j)
            w.face(p+u*(j*width*.21f)+v*.104f,u,.065f,y+1.29f,top-y-1.47f,{0x26282b,Steel});
    }else{
        w.face(p+v*.08f,u,width*.54f,y+2.42f,.87f,{0x282a2c,Grate});
        for(float h:{.68f,1.49f,2.29f,3.56f})
            w.face(p+v*.078f,u,width,y+h,.021f,{0x563832});
    }
}
void centreTrim(World& w,places::Mouth m,V front,V u,float y,float head,float top,float bay,float centre){
    using namespace places;
    const V v=-u.left();
    const float half=m.width*.5f;
    if(m.form==Reveal::Paragon){
        w.face(front+v*.025f,u,m.width,head+.015f,.117f,{0xbab4af,Steel});
        plaque(w,front+v*.04f,u,3.36f,head+.27f,.59f,ParagonP);
        w.face(front+v*.022f,u,m.width*.69f,top-.46f,.34f,{0x383633,Grate});
    }else if(m.form==Reveal::Star){
        plaque(w,front+v*.031f,u,m.width-.06f,head+.33f,.65f,StarP);
        // Narrow blue shade below the second floor, aligned with the
        // upper shop window rather than with the vehicle centre.
        V c=front+u*(bay*.5f-centre);
        V d=u*(bay*.5f-.11f),edge=c+v*.47f;
        w.quad({c-d,top+.73f},{edge-d,top+.34f},{edge+d,top+.34f},{c+d,top+.73f},
               {0x253e72,Sunshade});
        w.face(edge,u,bay-.22f,top+.12f,.22f,{0x1e3764,Sunshade});
    }else{
        directionLetters(w,front+v*.029f,u,head+.25f,m.width,{0xdadadd,Steel});
        plaque(w,front+v*.029f,u,2.74f,head+.22f,.42f,StayP);
        w.face(front+v*.024f,u,m.width,head+.015f,.093f,{0xadaead,Steel});
    }
    for(float s:{-1.f,1.f}){
        V side=front+u*(s*(half-.025f));
        for(int i=0;i<3;++i)
            w.face(side-v*((i+.5f)*1.18f),v*s,1.18f,y-.42f,head-y+.42f,
                   {i==0?0x514e49u:i==1?0x3d3d3eu:0x282729u,Panels});
    }
}

void buildReveal(World& w,const Feature& f,places::Mouth m,V a,V u,float span,float bay,
            float bottom,float top){
    using namespace places;
    const bool jeil=m.form==Reveal::Jeil;
    const V v=-u.left(),p=a+u*(span*m.fraction);
    const float y=w.ground(p);
    const bool bella=m.form==Reveal::Bella,icon=m.form==Reveal::Icon;
    const bool jo=m.form==Reveal::Jo,blue=m.form==Reveal::Blue;
    const bool tarae=m.form==Reveal::Tarae,prime=m.form==Reveal::Prime;
    const bool square=m.form==Reveal::Gwangjang,won=m.form==Reveal::Wonyoung;
    const bool paragon=m.form==Reveal::Paragon,star=m.form==Reveal::Star,stay=m.form==Reveal::Stay;
    const bool hansol=m.form==Reveal::Hansol,enter=m.form==Reveal::EnterPrime,hOne=m.form==Reveal::HOne;
    const float rise=m.rise?m.rise:hansol?2.68f:enter?3.74f:hOne?3.12f:paragon?2.92f:star?3.36f:stay?3.58f:tarae?3.29f:prime?3.42f:square?2.71f:won?3.73f:
                     jo?2.73f:blue?3.17f:bella||icon?3.82f:m.form==Reveal::Asia?4.08f:m.form==Reveal::Ginseng?3.32f:
                     m.form==Reveal::WorldPlaza?3.79f:3.07f;
    const float head=min(top-.32f,y+rise);
    const float half=m.width*.5f;
    constexpr float depth=3.35f,lip=.216f;
    const V front=p+v*lip,back=p-v*depth;
    const Paint stone(m.stone?m.stone:hansol?0xaeaaa3:enter?0xa77760:hOne?0xc1b8ae:
                      paragon?0x81574b:star?0x645e5a:stay?0x343336:
                      tarae?0x36363c:prime?0x885d56:square?0x9d706a:won?0xb0a38f:
                      jo?0x22242a:blue?0x383337:bella?0x42454c:icon?0xc9bca8:jeil?0xb68e7eu:m.form==Reveal::Centre?0xc1bdba:
                      m.form==Reveal::Dream?0xa8776b:m.form==Reveal::Ginseng?0x42444e:
                      m.form==Reveal::WorldPlaza?0x835d51:0x77494b,Granite);
    const float start=bay*m.bay-span*m.fraction,finish=start+bay;
    w.select(p);
    // The original outer collision line is retained. The reveal replaces
    // both the shop glazing and its wall, not the road or ramp underneath.
    w.face(back,u,m.width,bottom,head-bottom,{0x1a1b20,Plain});
    w.quad({front-u*half,head},{front+u*half,head},{back+u*half,head},{back-u*half,head},
           {jeil?0x665554u:0xc7b79cu,Panels});
    w.face(front+u*((start+finish)*.5f),u,bay,head,top-head,stone);
    for(float side:{-1.f,1.f}){
        float wing=(side>0?finish:-start)-half;
        V q=front+u*(side*half);
        w.face(q+u*(side*wing*.5f),u,wing,bottom,head-bottom,stone);
        for(int j=0;j<3;++j){
            float d=(lip+depth)/3;
            V sidewall=q-v*((j+.5f)*d);
            // Face normals point into the opening. Keep the light block
            // lining on the west reveal of the taller mouth only.
            constexpr uint32_t lining[]={0xede4d5,0xa29889,0x6d655e};
            constexpr uint32_t shade[]={0x704d4b,0x533d40,0x30282e};
            float split=m.form==Reveal::Asia&&side<0?y+1.64f:bottom;
            if(split>bottom)w.face(sidewall,v*side,d,bottom,split-bottom,{lining[j],BrickGrey});
            w.face(sidewall,v*side,d,split,head-split,{shade[j],Panels});
        }
        for(float h=y+.59f;h<head;h+=.58f)
            w.face(q+u*(side*wing*.5f)+v*.012f,u,wing,h,.026f,{0x4b3837});
    }
    if(m.form==Reveal::Spes||m.form==Reveal::CentralCity)
        directionLetters(w,front+v*.053f,u,head+.28f,m.width,{0xc85450,Steel},true);
    if(m.modules){
        northAxisTrim(w,m,front,u,y,head,top);
    }else if(hansol||enter||hOne){
        westTrim(w,m,front,u,y,head,top,start);
    }else if(paragon||star||stay){
        centreTrim(w,m,front,u,y,head,top,bay,span*m.fraction);
    }else if(tarae||prime||square||won){
        laneTrim(w,m,front,back,u,y,head,top,start,finish);
    }else if(jo){
        // North end of the west wall. The 7080 plate is physically higher,
        // but provides no evidence of the club's floor or entrance.
        w.face(front+v*.021f,u,m.width+.38f,head+.04f,.135f,{0xb4afa5,Steel});
        plaque(w,front+v*.034f,u,3.66f,head+.22f,.43f,JoParking);
        plaque(w,front+v*.047f,u,4.32f,head+.71f,.68f,JoTitle);
        V upper=front-u*.8f;
        mounted(w,upper+v*.09f,u,3.15f,.16f,top+.11f,1.16f,{0x27232b,Panels});
        plaque(w,upper+v*.194f,u,3.08f,top+.31f,.7f,JoDigits);
        float wing=finish-half;
        V wingMid=front+u*(half+wing*.5f);
        w.face(wingMid+v*.025f,u,wing-.05f,y+.12f,top-y-.15f,{0xdad9d2,Panels});
        w.face(wingMid+v*.046f,u,wing-.27f,y+.42f,2.49f,{0x5787a8,Cloth});
    }else if(blue){
        // Only this mixed building's low podium is in the B pass. Leave
        // the exit/entry pair separate from the brass glazing to the south.
        w.face(front+v*.023f,u,m.width+.72f,head+.1f,1.17f,{0x302d2c,Granite});
        directionLetters(w,front+v*.048f,u,head+.36f,m.width,{0xc83d37,Steel},true);
        plaque(w,front+v*.048f,u,3.03f,head+.32f,.6f,BlueParking);
        float glass=finish-half-.88f;
        V pane=front+u*(half+.64f+glass*.5f)+v*.026f;
        w.face(pane,u,glass,y+.12f,3.f,{0x3b4541,CarPaint});
        for(float s:{-1.f,0.f,1.f})
            w.face(pane+u*(s*(glass*.5f-.045f))+v*.024f,u,.083f,y+.12f,3.f,{0xb48d52,Steel});
        for(float h:{.12f,2.59f,3.05f})w.face(pane+v*.043f,u,glass,h+y,.068f,{0xb48d52,Steel});
    }else if(bella||icon){
        // The marker belongs to the garage. It is not an additional lobby.
        float h=min((m.width-.19f)/7.f,top-head-.18f);
        plaque(w,front+v*.024f,u,m.width-.19f,head+.096f,h,bella?BellaTitle:IconTitle);
        const V inside=back+v*.06f;
        if(bella){
            // Low inner lintel, paired services and left/right exit markings.
            w.face(inside,u,m.width,y+2.17f,head-y-2.17f,{0xa79f94,Panels});
            plaque(w,inside+v*.025f,u,3.68f,y+2.86f,.54f,BellaParking);
            w.face(inside+v*.022f,u,m.width,y+2.18f,.49f,{0x767988,Steel});
            directionLetters(w,inside+v*.046f,u,y+2.25f,m.width,{0x8b211c,Steel});
            for(float s:{-1.f,1.f}){
                V line=p+u*(s*(half-.113f));
                for(float h:{2.19f,2.48f})
                    w.pole({line-v*.36f,y+h},{line-v*3.16f,y+h},.061f,{0x757b7d,Steel},7);
                for(float d:{.64f,1.86f,3.f})
                    w.box(line-v*d,v,.051f,.207f,y+2.09f,.50f,{0x4a4647,Steel});
            }
        }else{
            plaque(w,inside,u,3.24f,y+2.36f,.46f,IconParking);
            for(float s:{-1.f,1.f}){
                V post=front+u*(s*(half+.28f));
                for(int j=-3;j<=3;++j)
                    w.face(post+u*(j*.071f)+v*.021f,u,.071f,y+.017f,.72f,
                           {j%2?0x342e28u:0xf0c32bu,Steel});
            }
            // Small green eave on the glass beside the west opening.
            float span=-start-half-1.04f;
            V c=front-u*(half+.66f+span*.5f);
            w.face(c+v*.024f,u,span,y+.22f,2.91f,{0x2a5552,CarPaint});
            V d=u*(span*.5f),lip=c+v*.47f;
            w.quad({c-d,y+3.09f},{lip-d,y+2.85f},{lip+d,y+2.85f},{c+d,y+3.09f},
                   {0x215651,Sunshade});
            w.face(lip,u,span,y+2.74f,.11f,{0x23504c,Sunshade});
        }
    }else if(m.form==Reveal::Centre){
        plaque(w,front+v*.024f,u,3.75f,head+.395f,.47f,CentreTitle);
        for(float s:{-1.f,1.f}){
            V line=front+u*(s*(half-.019f))-v*((lip+depth)*.5f);
            w.face(line,v*s,depth+lip,y+.84f,.128f,{0xe49738,Steel});
            w.face(line,v*s,depth+lip,y+.71f,.13f,{0x282c35,Steel});
        }
    }else if(m.form==Reveal::Ginseng){
        plaque(w,front+v*.026f,u,m.width,head+.09f,.52f,RedPanel);
        w.face(front+v*.018f,u,m.width,head+.63f,.39f,{0xe2ded4,Panels});
        w.face(front+u*(half+.341f)+v*.021f,u,.61f,y+2.48f,.4f,{0x234570,Steel});
        // The dark tiled eave belongs to the window beside the opening.
        float wing=-start-half-.34f;
        V c=front-u*(half+wing*.5f);
        w.face(c+v*.022f,u,wing-.05f,y+.22f,2.21f,{0x233a36,CarPaint});
        V a=c-u*(wing*.5f),b=c+u*(wing*.5f);
        P drop{v*.6f,-.42f};
        P left{a,y+2.93f},right{b,y+2.93f};
        w.quad(left,left+drop,right+drop,right,{0x403b3d,Shingles});
        for(int j=0;j<=10;++j){
            P t=left+(right-left)*(.1f*j);
            w.pole(t,t+drop,.048f,{0x656261,Steel},5);
        }
    }else if(m.form==Reveal::WorldPlaza){
        // Keep the observed gable and grey awning on the narrow glazed
        // return east of the ramp. No second pedestrian door here.
        float wing=finish-half;
        V shop=p+u*(half+wing*.5f);
        w.face(shop+v*.25f,u,wing-.21f,y+.18f,2.88f,{0x392e2b,CarPaint});
        for(int i=-1;i<=1;++i)
            w.face(shop+u*(wing*.21f*i)+v*.273f,u,.068f,y+.18f,2.88f,{0x48393a,Steel});
        squareHeader(w,f,shop,u,wing,y,0,3);
        w.select(p);
        plaque(w,back+v*.023f,u,3.14f,y+2.28f,.46f,Basement);
        w.face(front+u*(-half-.35f)+v*.021f,u,.44f,y+2.f,1.18f,{0xb83672,Cladding});
        w.face(front+u*(-half-.35f)+v*.021f,u,.44f,y+1.18f,.79f,{0x344f76,Cladding});
        w.face(back+v*.021f,u,1.51f,y+2.93f,.44f,{0x46434a,Grate});
    }else if(m.form==Reveal::Dream){
        V c=front-u*(half+.39f);
        w.face(c+v*.018f,u,.53f,y+.54f,2.28f,{0xf6ca42,Steel});
        auto r=labelRect(DreamTitle);
        for(int i=0;i<5;++i){
            float h=y+2.34f-.435f*i;
            V l=c-u*.211f+v*.04f,b=l+u*.422f;
            w.quad({l,h},{b,h},{b,h+.423f},{l,h+.423f},{uint32_t(r.tile),Sign},
                   26/896.f,26/256.f,(r.x+35+32*i)/896.f,1-(r.y+28)/256.f);
        }
        w.face(front+u*((start+finish)*.5f)+v*.024f,u,bay-.1f,head+.03f,.086f,{0x35363d,Steel});
    }else if(jeil){
        float h=min(.52f,top-head-.55f);
        if(h>.1f)plaque(w,front+v*.024f,u,h*7.7f,head+.49f,h,record(f)->title);
        directionLetters(w,front+v*.025f,u,head+.085f,m.width);
    }
}
}
void World::house(const Feature& f){
    const int id=f.id;
    const auto& pts=f.pts;
    V c={};float bottom=1e5f,y=0;
    for(V p:pts){c=c+p;float grade=ground(p);y+=grade;bottom=min(bottom,grade);}
    c=c*(1.f/pts.size());y/=pts.size();
    const bool mixed=buildings::role(f)==buildings::Role::Mixed;
    const bool shops=shopfronts(f,c);
    const auto* blockData=places::record(f);
    const auto portal=blockData&&blockData->south&&(f.name=="107-2"||f.name=="106-6")?
        places::frontage(*this,f):pts.size();
    const auto e=places::elevation(f,shops);
    const float top=y+e.slab(e.base+1);
    auto saved=rng;
    rng.seed(0x91b74a55u^uint32_t(id)*2654435761u);
    uint32_t color=choose({0xcbc9c2,0x726562,0x889596,0xbeb1a7,0x8995a0});
    if(id==1)color=0x9b6553;
    if(id==2)color=0xd4cac2;
    if(id==4)color=0x565e65;
    if(e.hotel)color=0x454247;
    if(e.office)color=0x7a8083;
    if(!shops&&places::plazaVault(*this,f,c,y,bottom)){
        rng=saved;
        return;
    }
    // The open-air return is visual only. The survey footprint drives
    // the shared apron and the original closed collision boundary.
    const auto park=places::parkCorner(*this,f);
    if(park.id){
        Feature shell=f;
        shell.pts=places::parkShell(f,park);
        places::upperWalls(*this,shell,e,c,y,color);
    }else places::upperWalls(*this,f,e,c,y,color);

    for(size_t k=0;k<pts.size();++k){
        V a=pts[k],end=pts[(k+1)%pts.size()],u=(end-a).unit(),p=(a+end)*.5f,v=-u.left();
        float width=(a-end).len();
        if(width<.02f)continue;
        select(p);roadMask(a,end,.25f,2,1.62f);
        if(places::station::matches(*this,f,k)){
            block(a,end,.065f);
            const places::services::Wall side{*this,a,u,ground(p)};
            if(k==7)places::station::dispatch(side,width,top-side.level);
            else places::station::returnWall(side,width,top-side.level);
            continue;
        }
        const auto opening=places::mouth(*this,f,u,width);
        const auto row=places::apronRow(*this,f,u,width);
        const int n=row.id?row.count():bayCount(f,width,opening);
        const float bay=width/n;
        const bool recess=k==portal&&highvillEntry(f,n);
        const Paint stone(color,id==1?BrickGrey:Panels);
        if(recess){
            // Split only the ground-floor wall at the existing common bay.
            // Its directory stays street-side. Keep the upper footprint.
            auto front=lobbyLayout(bay);
            V left=p+u*front.left,right=p+u*front.right;
            for(auto [l,r]:{std::pair{a,left},std::pair{right,end}}){
                face((l+r)*.5f,u,(r-l).len(),bottom-1.3f,y+e.first-bottom+1.3f,stone);
                block(l,r,.065f);
            }
            places::highvillReveal(*this,p,u,front,bottom-1.3f,y+e.first);
        }else if(row.id){
            block(a,end,.065f);
            const float cap=row.soffit(*this,a,u,y+e.first);
            const float l=row.edge(row.garage(),width),r=row.edge(row.garage()+1,width);
            if(l>0)face(a+u*(l*.5f),u,l,bottom-1.3f,cap-bottom+1.3f,stone);
            if(r<width)face(a+u*((width+r)*.5f),u,width-r,bottom-1.3f,cap-bottom+1.3f,stone);
            if(row.id==94)places::parkReturn(*this,f,row,bottom-1.3f,y+e.first);
            else if(row.id==92)places::suseongReveal(*this,row,a,u,width,bottom-1.3f,cap);
            else if(row.id==116||row.id==108||row.id==93||row.id==85||row.id==80||row.id==78)
                places::plazaReveal(*this,row,a,u,width,bottom-1.3f,cap);
            else places::jiseongReveal(*this,row,a,u,width,bottom-1.3f,cap);
        }else if(opening.bay>=0){
            block(a,end,.065f);
            float start=bay*opening.bay,finish=start+bay;
            for(auto [l,r]:{std::pair{0.f,start},std::pair{finish,width}})if(r-l>.01f)
                face(a+u*((l+r)*.5f),u,r-l,bottom-1.3f,y+e.first-bottom+1.3f,stone);
            buildReveal(*this,f,opening,a,u,width,bay,bottom-1.3f,y+e.first);
        }else{
            // Water Valley's stationary gate keeps its full collision line.
            block(a,end,.065f);
            float omit=k==portal&&f.name=="107-2"&&n==5?bay:0.f;
            const float gap=places::twinPortals(*this,f,u,n)?bay:0.f;
            const float setback=park.id&&k==3?bay:0.f;
            face(p+u*((gap+setback-omit)*.5f),u,width-omit-gap-setback,bottom-1.3f,y+e.first-bottom+1.3f,stone);
            if(gap){
                V q=a+u*(bay*.5f);
                places::garageFront(*this,q,u,bay,ground(q),y+e.first);
            }
            if(omit){
                const bool linked=opening.form==places::Reveal::Valley;
                float openingWidth=linked?opening.width:bay*.665f;
                float offset=linked?width*(opening.fraction-1.f)+bay*.5f:0.f;
                places::valleyPortal(*this,a+u*(width-omit*.5f),u,omit,bottom-1.3f,
                                     y+e.first,openingWidth,offset);
            }
        }
        if(opening.form==places::Reveal::Mirae)
            places::miraeGate(*this,a+u*(width*opening.fraction),u);
        if(paragonReturn(*this,f,u,width)){
            returnFinish(*this,p,u,width,ground(p),y+e.first);
            continue;
        }
        if(!shops||width<2.3f){
            if(places::hallFace(*this,f,p,u,width)){
                // Continue the curtain wall below the rolled fascia, without
                // inferring a pedestrian entrance from the glass grid.
                face(p+v*.031f,u,width,y-.23f,e.first+.23f,
                     u.z<-.75f?Paint(0x203c42,CarPaint):Paint(0x878984,Cladding));
                int n=max(3,int(width/(u.z<-.75f?1.68f:1.22f)));
                for(int j=0;j<n;j++)
                    places::mounted(*this,a+u*(width*j/n)+v*.053f,u,.076f,.12f,
                                    y-.23f,e.first+.23f,{0x475053,Steel});
            }else if(width>5&&places::streetSkin(*this,f,c,v,width)==places::Skin::Generic)
                wallSkin(id,p+v*.02f,u,width-.42f,2.7f,y+.54f,1,Tower,0xadb0b2);
            continue;
        }
        for(int j=0;j<n;++j){
            const float start=row.id?row.edge(j,width):j*bay;
            const float cell=row.id?row.edge(j+1,width)-start:bay;
            V q=a+u*(row.id?start+cell*.5f:(j+.5f)*bay);
            float floor=ground(q)+.036f;
            if(park.id&&k==3&&!j)continue;
            if(places::serviceSide(*this,f,k,j,n)){
                // The two blind walls run in opposite directions.
                const bool streetCorner=id==108?j==0:j==n-1;
                places::serviceFinish(*this,q,u,cell,floor,y+e.first,id,streetCorner);
                continue;
            }
            if(places::alleyBay(*this,f,u,width,j,n)){
                places::alleyFinish(*this,q,u,bay,floor,y+e.first);
                continue;
            }
            V pier=q-u*(cell*.5f-.13f)+v*.055f;
            // Only the mesh is replaced by the civic facade. Retain
            // the existing pier and glazing collision cores below.
            if(!places::townhall::dressed(*this,f,k)){
                // Seat this return 2 cm deeper for the 7.6 m sight line.
                if(f.name=="103-7"&&v.z>.88f&&!j)
                    box(pier,u,.32f,.44f,floor-.31f,4.92f,{0xb73117,Steel});
                else if(id==71&&k==4&&!j&&places::hotelPair(*this))
                    box(pier-v*.02f,u,.32f,.44f,floor-.31f,4.92f,{color,Granite});
                else if(j==0)box(pier,u,.32f,.44f,floor-.31f,4.92f,{color,Granite});
                else places::mounted(*this,pier,u,.32f,.44f,floor-.31f,4.92f,{color,Granite});
            }
            block(pier,pier+v*.06f,.16f);
            // The twin garage already replaces the first shop. Preserve
            // the continuous wall and pier, but omit the phantom glazing.
            if((row.id&&j==row.garage())||j==opening.bay||(j==0&&places::twinPortals(*this,f,u,n)))continue;
            V glass=q+v*.126f;
            if(!j&&k==3&&n==5&&places::tower::tower93(*this,f))
                places::tower::bankBarrier(*this,a,u);
            if(row.id==93&&j==1){
                places::EinsteinGlass(q,u,cell).block(*this);
                const V foot=q-u*(cell*.5f)+v*.54f;
                block(foot+u*3.67f,foot+u*4.34f,.143f);
                block(glass+u*(4.48f-cell*.5f),glass+u*(cell*.5f-.13f),.21f);
                continue;
            }
            if(row.id==108&&j==1){
                V cabinet=q+u*.967f+v*.42f;
                block(cabinet-u*.51f,cabinet+u*.51f,.20f);
            }
            if(recess&&j==n/2){
                auto front=lobbyLayout(bay);
                block(glass-u*(bay*.5f-.29f),glass+u*front.left,.093f);
                glass=glass-v*places::highvillDepth;
                block(glass+u*front.left,glass+u*front.right,.093f);
            }else block(glass-u*(cell*.5f-.29f),glass+u*(cell*.5f-.12f),.093f);
        }
    }
    rng=saved;
    select(c);
    if(mixed)apartmentTowers(f,{c,e.base,top});
}

struct ShopBay {
    V q,u;
    float bay;
    places::Front front;
    int label;
    bool lobby,lit;
    unsigned variant;
    int index,count;
    bool market,street;
    int apron;
};

// The collision shell exists before street fittings are placed. Choose the
// actual door leaf after trees, vehicles, seats and planter boxes are known.
// Rendering and path planning use the same immutable World and bay decisions.
// No per-process cache: preview and linked maps may coexist.
template<class Visit>
static void planFronts(const World& w,const Feature& f,bool doorsOnly,Visit visit){
    const auto& pts=f.pts;
    const int id=f.id;
    const auto* b=places::record(f);
    const auto e=places::elevation(f,true);
    std::map<size_t,vector<int>> art;
    bool market=false;
    // Stable first-floor survey rows are in photo order along each wall.
    if(b)for(const auto& t:b->directory)if(t.floor==1&&t.art>=0&&(t.art<32||t.art>52)){
        art[places::frontage(w,f,t.outward)].push_back(t.art);
        market|=t.art==53;
    }
    // The market has one shop entrance, not a separate office lobby.
    const size_t entrance=b&&!market?places::frontage(w,f):pts.size();
    const auto park=places::parkCorner(w,f);
    for(size_t k=0;k<pts.size();++k){
        auto labels=art.find(k);
        if(doorsOnly&&labels==art.end())continue;
        if(places::townhall::dressed(w,f,k))continue;
        V a=pts[k],end=pts[(k+1)%pts.size()],u=(end-a).unit(),v=-u.left();
        float width=(a-end).len();
        if(width<2.3f||paragonReturn(w,f,u,width))continue;
        const auto opening=places::mouth(w,f,u,width);
        const auto row=places::apronRow(w,f,u,width);
        const int n=row.id?row.count():bayCount(f,width,opening);
        const float bay=width/n;
        // In the north view, the pub and convenience frontage share the
        // easternmost structural bay. The dark common entry is next to it.
        const bool jo=opening.form==places::Reveal::Jo;
        const int directory=k!=entrance||bay<5.6f?-1:jo?n-1:opening.form==places::Reveal::Tarae?0:
                            opening.form==places::Reveal::Story?0:
                            opening.form==places::Reveal::Spes?0:opening.form==places::Reveal::HyperExit?3:
                            f.name=="107-2"&&n==5?1:n/2;
        const bool strike=k==entrance&&places::strikeFront(w,f,u,n);
        const int lobbyIndex=row.id?row.lobby():strike?0:directory;
        vector<int> slots;
        if(labels!=art.end())slots=places::signSlots(n,lobbyIndex,labels->second);
        for(int j=0;j<n;++j){
            if((park.id&&k==3&&!j)||places::serviceSide(w,f,k,j,n))continue;
            if((row.id&&j==row.garage())||j==opening.bay||places::alleyBay(w,f,u,width,j,n))continue;
            int label=slots.empty()?-1:slots[j];
            if(doorsOnly&&label<0)continue;
            const float start=row.id?row.edge(j,width):0.f;
            const float cell=row.id?row.edge(j+1,width)-start:bay;
            V q=a+u*(row.id?start+cell*.5f:(j+.5f)*cell);
            bool lobby=j==lobbyIndex;
            const bool vent=w.localBuildings&&f.name=="106-1"&&v.z<-.94f&&width>15&&width<17&&!j;
            const bool window=(opening.form==places::Reveal::HyperExit&&j==4)||
                              (opening.form==places::Reveal::HyperEntry&&j==1);
            bool display=label<0&&!lobby&&(window||vent||(row.id==77&&j==2)||(jo&&j==2)||market||(e.hotel&&j!=n/2)||cell<3.1f||
                (id==3&&v.z>.6f&&j!=n/2));
            if(row.id==116)display=!j;
            if(row.id==94&&j==2)display=false;
            if(label>=0)display=std::any_of(b->directory.begin(),b->directory.end(),
                [&](const auto& t){return t.art==label&&t.signOnly;});
            unsigned variant=uint32_t(id)*713u+j*127u+uint32_t(k)*31u;
            auto front=places::layout(cell,market?3:label,display,variant);
            if(row.id==94&&!j){
                auto old=places::layout(width*.5f,label,display,variant);
                front.centre=width*.25f+old.centre-cell*.5f;
            }
            if(row.id==94&&j==2)front.centre=-.33f;
            // Preserve the outer shop's original leaf when subdividing the row.
            if((row.id==80&&j==3)||(row.id==78&&j==0)){
                const int oldIndex=j?2:0;
                const float oldBay=width/(j?3:2);
                auto old=places::layout(oldBay,label,display,variant-(j?127u:0u));
                front.centre=(oldIndex+.5f)*oldBay+old.centre-start-cell*.5f;
            }
            if(row.id==85&&j==3){
                // The pier moved, the neighbouring pedestrian leaf did not.
                auto old=places::layout(bay,label,display,variant);
                front.centre=3.5f*bay+old.centre-start-cell*.5f;
            }
            if(row.id==93&&j==1)front=places::EinsteinGlass::layout(cell);
            if(row.id==108&&j==1){
                front.width=1.32f;
                front.centre=-.73f;
            }
            if(row.id==92&&j==1){
                // Narrow the west display only. The existing pedestrian
                // leaf under the red awning stays at the original station.
                const auto old=places::layout(bay,label,display,variant);
                front.centre=width*.5f+old.centre-start-cell*.5f;
            }
            if(label==54)front.centre=0;
            if(lobby)front=lobbyLayout(cell);
            if(strike&&lobby){
                // West to east: printed wall, entrance, directory pier.
                front.left=2.99f-cell*.5f;
                front.right-=1.52f;
                front.centre=(front.left+front.right)*.5f;
                front.width=1.46f;
            }
            if(strike&&j==directory)front.centre=lobbyLayout(cell).centre;
            if(lobby&&(row.id==79||row.id==77||row.id==108||row.id==80)){
                // The directory pier moves to the right. Retain the hospital
                // leaf at its previous centre in the eastern half of the wall.
                front.left-=1.52f;
                front.right-=1.52f;
                front.centre=row.id==79?width*.75f+lobbyLayout(width*.5f).centre-start-cell*.5f:
                                        (front.left+front.right)*.5f;
                if(row.id==108||row.id==80)front.centre=width*.5f+lobbyLayout(width/3).centre-start-cell*.5f;
            }
            float inset=lobby&&highvillEntry(f,n)?places::highvillDepth:0.f;
            if(row.id==93&&j==1)inset=-places::EinsteinGlass::offset;
            positionDoor(w,q-v*inset,u,front,label>=0);
            visit(ShopBay{q,u,cell,front,label,lobby,!display||j%2==0,variant,j,n,market,k==entrance,row.id});
        }
    }
}

vector<places::Door> places::pilotDoors(const World& w){
    vector<Door> doors;
    if(w.mask.empty()||w.barriers.empty())return doors;
    for(const auto& f:w.data){
        if(f.type!='B'||!pilot(f)||buildings::role(f)==buildings::Role::Apartment)continue;
        planFronts(w,f,true,[&](const ShopBay& s){
            if(!s.front.width)return;
            V v=-s.u.left();
            doors.push_back({s.q+s.u*s.front.centre+v*leafOffset,v,s.front.width,approachDepth,s.label});
        });
    }
    return doors;
}

vector<places::Door> places::southDoors(const World& w){
    vector<Door> doors;
    if(w.mask.empty()||w.barriers.empty())return doors;
    for(const auto& f:w.data){
        if(f.type!='B'||(f.name!="103-7"&&f.name!="104-6")||
           buildings::role(f)==buildings::Role::Apartment)continue;
        // Reuse the very same occupied bays and obstruction test as glaze().
        // A sign-only window or an inaccessible entry never yields a leaf.
        planFronts(w,f,true,[&](const ShopBay& s){
            if(!s.front.width||(s.label!=53&&s.label!=54))return;
            V v=-s.u.left();
            doors.push_back({s.q+s.u*s.front.centre+v*leafOffset,v,s.front.width,approachDepth,s.label});
        });
    }
    std::sort(doors.begin(),doors.end(),[](const Door& a,const Door& b){return a.art<b.art;});
    return doors;
}

static void glaze(World& w,const Feature& f){
    const auto* b=places::record(f);
    const bool hotelLane=(f.id==71||f.id==78)&&places::hotelPair(w);
    const auto e=places::elevation(f,true);
    const bool study=pilot(f);
    planFronts(w,f,false,[&](const ShopBay& s){
        const auto& [q,u,bay,front,label,lobby,lit,variant,index,count,market,street,apron]=s;
        const bool south=b&&b->south;
        const bool prime=south&&label>=0&&!market;
        V v=-u.left();
        float floor=w.ground(q)+.036f;
        // These six leaves are offset within steeply sloping bays.
        // Seat the sill at the actual door, including the two shallow
        // granite steps in front of the timber storefront on 2-gil.
        if((apron==78||apron==80)&&front.width>0)
            floor=w.ground(q+u*front.centre+v*places::leafOffset)+
                  (apron==78&&index==2?.171f:.036f);
        float span=front.right-front.left;
        V centre=q+u*((front.left+front.right)*.5f);
        constexpr uint32_t trims[]={0x60777c,0x765b46,0x555e5f,0x54504b,0x364445};
        uint32_t trim=trims[variant%std::size(trims)];
        if(label==1)trim=0x183c35;
        if(label==0)trim=0x202b33;
        // Use the quieter seated interior for public lobbies. Different
        // unbranded display rooms keep neighbouring windows distinct.
        constexpr unsigned interiors[]={3,6,4,3,2,6,3,1};
        const unsigned room=lobby||e.hotel?9u:label==1||label==55?1u:
            label==0||label==21||market?10u:label==54?2u:
            interiors[(variant^(variant>>5))%std::size(interiors)];
        unsigned params=room|(min(255u,unsigned(span*16))<<8)|((variant%255u)<<16);
#if __has_include("../shop_light.hpp")
        constexpr unsigned daylight=shopDaylightShade;
#else
        constexpr unsigned daylight=0u;
#endif
        w.select(q);
        if(!lobby&&label<0&&places::iplaza::matches(w,f)){
            const bool west=count==4&&dot(u,(f.pts[2]-f.pts[1]).unit())>.999f;
            if(west&&index<3){
                unsigned glass=(params&~255u)|(index==0?10u:9u);
                if(index==1)glass|=daylight;
                places::storefront(w,front,q,u,floor,-1,glass,
                                   0x424748,false,0,false,false,{},
                                   index==0?places::Sides::ShadeLeft:places::Sides::Room);
                places::iplaza::westShop({w,q,u,floor},front,bay,index);
                return;
            }
            const bool corner=count==1&&dot(u,(f.pts[3]-f.pts[2]).unit())>.999f;
            if(west||corner||(apron==116&&!index)){
                const places::services::Wall wall{w,q,u,floor};
                places::storefront(w,front,q,u,floor,-1,(params&~255u)|(west?1u:3u),
                                   0x674339,false,0,false,false);
                if(corner){
                    places::iplaza::cornerShop(wall,bay);
                    places::iplaza::rackBlock(wall);
                }else if(west){
                    places::iplaza::snackDisplay(wall);
                    w.block(wall.at(-1.59f,.49f),wall.at(-.42f,.49f),.286f);
                }else places::iplaza::southPane(wall,bay);
                places::iplaza::bankBand(wall,bay,corner?places::IpBank:-1);
                return;
            }
        }
        if(!lobby&&label<0&&places::tower::tower93(w,f)){
            if(count==1&&(q-(f.pts[1]+f.pts[2])*.5f).len()<.01f){
                places::storefront(w,front,q,u,floor,-1,(params&~255u)|9u|daylight,0x32313a,false,0,false,false);
                places::tower::phoneChamfer({w,q,u,floor},front,f);
                return;
            }
            if(count==2&&!index&&v.x<-.89f){
                places::storefront(w,front,q,u,floor,-1,(params&~255u)|1u|daylight,0x73584d,false,0,false,false);
                places::tower::riceCorner({w,q,u,floor});
                return;
            }
            if(count==2&&index==1&&v.x<-.89f){
                places::storefront(w,front,q,u,floor,-1,(params&~255u)|1u|daylight,0x303533,false,0,false,false);
                places::tower::bankCorner({w,q,u,floor});
                return;
            }
            if(count==5&&!index&&v.z<-.90f){
                places::storefront(w,front,q,u,floor,-1,(params&~255u)|9u|daylight,0x707375,false,0,false,false);
                places::tower::bankReturn({w,q-u*(bay*.5f),u,floor});
                return;
            }
        }
        if(!index&&label<0&&!lobby&&places::twinPortals(w,f,u,count)){
            return;
        }
        if(w.localBuildings&&f.name.empty()&&(f.use==3101||f.use==19006)){
            // Preserve existing piers, glass and approach decisions, without
            // dressing the civic and telecommunications bays as restaurants.
            places::mounted(w,q+v*.104f,u,bay-.16f,.27f,floor+3.14f,1.48f,
                            {f.use==3101?0xc5cacdu:0x747d84u,Panels});
            places::storefront(w,front,q,u,floor,-1,(params&~255u)|9u,0x65757d,false,0,false,false);
            return;
        }
        if(w.localBuildings&&f.name=="93-9"&&label<0&&!lobby){
            if(v.z<-.94f&&count==8&&index==4){
                places::storefront(w,front,q,u,floor,-1,params,0x213e67,false,0,false,false);
                places::mounted(w,q+v*.18f,u,bay-.13f,.31f,floor+3.14f,1.38f,{0x1b3764,Cladding});
                places::plaque(w,q+v*.364f,u,bay-.49f,floor+3.41f,.84f,places::Davich);
                return;
            }
            if(v.x<-.93f&&count==6&&index==1){
                places::ropedWindow(w,q,u,bay,floor);
                return;
            }
        }
        if(w.localBuildings&&f.name=="106-1"&&v.z<-.94f&&count==2&&bay>7.5f&&bay<8.5f){
            if(!index){
                places::mounted(w,q+v*.194f,u,bay-.09f,.38f,floor-.28f,4.84f,{0x935f50,Granite});
                for(float s:{-1.f,1.f}){
                    V panel=q+u*(s*bay*.24f)+v*.407f;
                    w.face(panel,u,bay*.41f,floor+2.12f,1.92f,{0x656464,Grate});
                    for(int j=-1;j<=1;++j)
                        w.face(panel+u*(j*bay*.11f)+v*.023f,u,.044f,floor+2.12f,1.92f,{0xb2aaa3,Steel});
                }
            }else{
                places::storefront(w,front,q,u,floor,-1,params,0x94a9a9,false,0,false,false);
                places::mounted(w,q+v*.179f,u,bay-.18f,.208f,floor+3.13f,1.43f,{0x819fa5,CarPaint});
                places::plaque(w,q+v*.308f,u,4.6f,floor+3.38f,.74f,places::Tailor);
            }
            return;
        }
        if(w.localBuildings&&f.name=="103-8"&&v.z<-.94f&&index==1&&!lobby){
            // The photographed wood screen sits between the common entry
            // and the east-end ramp. Do not add an extra door to the API.
            places::storefront(w,front,q,u,floor,-1,params,0x593526,false,0,false,false);
            places::mounted(w,q+v*.185f,u,bay-.13f,.32f,floor+3.14f,1.43f,{0xdbd4c9,Panels});
            places::plaque(w,q+v*.368f,u,bay-.63f,floor+3.44f,.79f,places::TaraeBeef);
            for(float s:{-1.f,1.f})for(int i=0;i<5;++i){
                V screen=q+u*(s*(bay*.5f-.38f-.138f*i))+v*.282f;
                w.face(screen,u,.075f,floor+.1f,2.93f,{0x804329,Wood});
            }
            V d=u*(bay*.5f-.45f),lip=q+v*.86f;
            w.quad({q-d+v*.35f,floor+3.16f},{lip-d,floor+2.86f},
                   {lip+d,floor+2.86f},{q+d+v*.35f,floor+3.16f},{0xdccba8,Sunshade});
            w.face(lip,u,bay-.90f,floor+2.71f,.15f,{0xd7c293,Sunshade});
            return;
        }
        if(w.localBuildings&&f.name=="106-2"&&v.x<-.93f&&count==4&&(index==1||index==2)){
            // One restaurant fascia across two shop modules. Keep a single
            // glazed entrance and no separate door in the south pane.
            places::storefront(w,front,q,u,floor,-1,params,0xd5d1bf,false,0,false,false);
            if(index==1){
                V mid=q+u*(bay*.5f);
                places::mounted(w,mid+v*.19f,u,2*bay-.08f,.28f,floor+3.11f,1.43f,{0xe2e0d8,Panels});
                places::plaque(w,mid+v*.354f,u,7.83f,floor+3.37f,.92f,places::JoRestaurant);
                V c=q+u*(bay*.18f),d=u*(bay*.66f),edge=c+v*1.07f;
                w.quad({c-d+v*.35f,floor+3.13f},{edge-d,floor+2.82f},
                       {edge+d,floor+2.82f},{c+d+v*.35f,floor+3.13f},{0xc7bfae,Sunshade});
                w.face(edge,u,bay*1.32f,floor+2.69f,.13f,{0xbab7ac,Sunshade});
            }
            return;
        }
        if(w.localBuildings&&f.name=="104-13"&&v.z<-.94f&&count==2&&!index&&!lobby){
            places::mounted(w,q+v*.165f,u,bay-.38f,.29f,floor+3.08f,1.31f,{0x597942,Panels});
            w.face(q+v*.33f,u,bay-.44f,floor+3.22f,.99f,{0x438841,Cladding});
            places::storefront(w,front,q,u,floor,label,params,0x4a714c,false,0,false,false);
            return;
        }
        if(hotelLane&&label<0){
            const bool left=f.id==71;
            const V corner=f.pts[4],half=u*(bay*(left?.5f:-.5f));
            if((q-half-corner).len()<.01f){
                places::hotelReturn(w,q,u,bay,floor,left);
                return;
            }
            if((q+half-corner).len()<.01f){
                places::hotelRestaurant(w,q,u,bay,floor,front,params|daylight,*b,left);
                return;
            }
        }
        if(apron==94&&!lobby){
            places::parkFront(w,q,u,bay,floor,front,params,index==0);
            return;
        }
        if(apron==94&&lobby){
            places::storefront(w,front,q,u,floor,label,params,0x282125,false,0,false,false);
            places::lobby(w,q,u,floor,front,*b,true);
            // The building name spans the directory pier as well as the glass.
            V mid=q+u*.085f;
            w.select(q);
            places::mounted(w,mid+v*.192f,u,bay-.34f,.33f,floor+3.13f,1.38f,{0x37252a,Panels});
            places::plaque(w,mid+v*.382f,u,bay-.44f,floor+3.34f,.51f,b->title);
            return;
        }
        const bool cityFront=w.localBuildings&&f.id==103&&f.name=="88-11"&&street&&
                             u.x>.88f&&u.z<-.43f&&count==2;
        if(cityFront&&!index&&label<0){
            places::cityShop(w,q,u,bay,floor,front,params);
            return;
        }
        if((apron==80&&index==1)||(apron==78&&index==2)){
            // The door on the two granite steps has no projecting metal mat.
            places::storefront(w,front,q,u,floor,-1,params,apron==80?0x353c3d:0x553725,false,0,false,apron==78);
            places::passageShop(w,q,u,bay,floor,apron==80);
            if(apron==78)places::timberFascia(w,q,u,floor,front);
            return;
        }
        if(apron==93&&(index==2||index==3)){
            const bool pink=index==2;
            places::storefront(w,front,q,u,floor,-1,(params&~255u)|(pink?1u:6u),
                               pink?0xa94c79:0x846a41,false,0,false,false);
            places::tower::northShop({w,q,u,floor},front,pink);
#if __has_include("../mobility/northshops.hpp")
            if(pink)places::tower::northVerge(w);
#endif
            return;
        }
        if(apron==93&&index==1){
            V sill=q+u*front.centre+v*(places::EinsteinGlass::offset+places::leafOffset);
            places::einsteinEntry(w,q,u,bay,w.ground(sill)+.045f,front,params);
            return;
        }
        if(apron==85&&index==3){
            places::storefront(w,front,q,u,floor,-1,params,0x4c2b26,false,0,false,false);
            places::lohasShop(w,q,u,bay,floor);
            return;
        }
        if(apron==92&&index==1){
            places::storefront(w,front,q,u,floor,label,params,0x673833,false,0,false,false);
            places::suseongShade(w,q,u,bay,floor);
            return;
        }
        if(apron==108){
            places::leaders::fittings({w,q,u,floor},bay,index);
            w.select(q);
            if(index==3){
                places::storefront(w,front,q,u,floor,label,params,0x52483f,false,0,false,false);
                if(lit)w.light({q+v*1.16f,floor+3.0f},6.4f,4.3f,{1,.712f,.47f});
                return;
            }
#if __has_include("../mobility/northshops.hpp")
            if(index==1)places::leaders::streetTrees(w,mobility::northshops::Lane(w));
#endif
        }
        if((apron==108&&index==1)||(apron==116&&(index==2||index==3))){
            places::storefront(w,front,q,u,floor,-1,params,apron==108?0x213859:0x354c37,false,0,false,false);
            places::plazaShop(w,q,u,bay,floor,apron==108,index==2);
            return;
        }
        if(apron==116&&lobby){
            const V mid=q+u*front.centre;
            places::storefront(w,front,q,u,floor,-1,params,0x524139,false,0,false,false);
            places::mounted(w,q+v*.166f,u,bay-.13f,.29f,floor+3.13f,1.34f,{0xc69282,Granite});
            places::plaque(w,mid+v*.335f,u,front.right-front.left-.10f,floor+3.29f,.62f,places::IPlazaEntry);
            places::lobby(w,q,u,floor,front,*b,true);
            return;
        }
        if(apron==77&&lobby){
            places::storefront(w,front,q,u,floor,-1,params|daylight,trim,false,0,false,true,{},places::Sides::Custom);
            places::geumjeongLobby({w,q,u,floor},bay,front,*b);
            return;
        }
        if(apron==79&&lobby&&front.width>0){
            places::kmEntrance({w,q,u,floor},bay,front,*b);
            return;
        }
        if((apron==72||apron==77||apron==79)&&!lobby){
            // Samhyeon's restaurant fronts the street between the two
            // entrances. Across the other driveway only a window is known.
            const bool food=apron==72;
            if(food)params|=daylight;
            places::storefront(w,front,q,u,floor,-1,params,food?0x562d28:0x712734,false,0,false,false,
                               {},food?places::Sides::Custom:places::Sides::Room);
            places::mounted(w,q+v*.181f,u,bay-.18f,.32f,floor+3.12f,1.37f,
                            {food?0x4d3732u:0xbba59au,Panels});
            if(food){
                places::plaque(w,q+v*.365f,u,bay-.52f,floor+3.27f,1.045f,places::Gyeongseong);
                places::samhyunFrame({w,q,u,floor},bay,front.jamb(-1),front.jamb(1));
                places::samhyunShop({w,q,u,floor},bay,front.jamb(-1),front.jamb(1));
            }
            else places::mounted(w,q+v*.355f,u,bay-.22f,.56f,floor+3.04f,.21f,{0x90343d,Steel});
            return;
        }
        if(!lobby&&label<0&&places::coveredReturn(w,f,front,q,u,bay,floor,index,count,params))return;
        if(!lobby&&label<0&&places::terraceBay(w,f,front,q,u,bay,index,count,params))return;
        if(!lobby&&label<0&&places::squareEdge(w,f,front,q,u,bay,index,count,params))return;
        if(w.localBuildings&&b&&street&&f.id==27&&f.name=="104-9"&&v.z<-.96f&&
           count==2&&bay>9.6f&&bay<9.9f&&label<0&&lobby==(index==1)){
            places::smFront(w,*b,q,u,bay,floor,front,params,lobby);
            return;
        }
        if(w.localBuildings&&f.id==25&&f.name=="104-8"&&f.pts.size()==9&&label<0&&!lobby&&
           (q-(f.pts[3]+f.pts[4])*.5f).len()<.02f){
            places::cityScreen(w,q,u,floor,front,params);
            return;
        }
        if(lobby&&places::strikeFront(w,f,u,count)){
            places::strikeWall(w,q,u,bay,floor);
            places::mounted(w,q+v*.136f,u,bay-.30f,.22f,floor+3.14f,1.43f,{0x777779,Granite});
            places::storefront(w,front,q,u,floor,-1,params,0x36383a,false,0,false,false);
            places::lobby(w,q,u,floor,front,*b,false,true);
            return;
        }
        if(market){
            places::marketBay(w,*b,front,q,u,bay,floor,index,count,label==53,params);
            return;
        }
        if(south&&!lobby&&places::streetBay(w,f,*b,front,q,u,bay,floor,index,count,street,params))return;
        V pier=q-u*(bay*.5f-.13f)+v*.055f;
        places::mounted(w,q+v*.142f,u,bay,.47f,floor+4.52f,.22f,{0x55595c,Steel});
        const bool dressed=label<0&&!lobby&&places::squareHeader(w,f,q,u,bay,floor,index,count);
        if(prime){
            places::primeFascia(w,centre,u,span,floor,label);
        }else if(label>=0){
            // Do not stretch one tile over a double storefront. Continue
            // the fascia with solid returns either side of the lettering.
            const float signWidth=min(span,6.05f);
            constexpr float base=3.24f,height=1.26f;
            if(signWidth<span){
                w.box(centre+v*.258f,u,span,.23f,floor+base,height,{trim,Steel});
                float wing=(span-signWidth)*.5f;
                // Repeat only the blank ends of the existing GS25 tile. The
                // horizontal band then has the same hue and bloom at night.
                if(label==0)for(float side:{-1.f,1.f}){
                    V wingCentre=centre+u*(side*(signWidth+wing)*.5f)+v*.417f;
                    V a=wingCentre-u*(wing*.5f),z=wingCentre+u*(wing*.5f);
                    float y=floor+base+.02f;
                    w.quad({a,y},{z,y},{z,y+height-.04f},{a,y+height-.04f},
                           {0,Sign},.12f,1.f,side<0?.035f:.845f,0);
                }
            }
            w.box(centre+v*.22f,u,span,.33f,floor+3.10f,.14f,{trim,Steel});
            w.wallPanel(centre+v*.17f,u,signWidth,floor+base,height,label);
            w.select(q,1);
            places::hangingSign(w,pier,u,floor+3.36f,label,false);
        }else if(!dressed){
            // Recessed unlettered fascia, capping and downlight. No random
            // tenant names, freestanding price boards or fake upstairs ads.
            w.box(q+v*.164f,u,bay-.3f,.22f,floor+3.114f,1.385f,{trim,Panels});
            w.select(q,1);
            places::mounted(w,q+v*.274f,u,bay-.31f,.10f,floor+3.134f,.072f,{0x333539,Steel});
            if(!study&&!south&&!lobby&&bay>4.3f){
                // Alternate deep ventilation grilles with metal
                // canopies and slatted lintels at pedestrian distances.
                if(variant%3==1){
                    places::mounted(w,centre+v*.34f,u,span*.80f,.135f,floor+3.62f,.41f,{0x34393d,Grate});
                    for(int r=-1;r<=1;++r)
                        places::mounted(w,centre+v*.42f,u,span*.79f,.07f,floor+3.8f+r*.114f,.024f,{0x969185,Steel});
                }
                places::mounted(w,q+v*.29f,u,bay*.62f,.047f,floor+3.21f,.027f,{0xffd79c,Illuminated});
                if(variant%3==0)
                    for(int r=-3;r<=3;++r)
                        places::mounted(w,q+v*.29f+u*(r*.115f),u,.052f,.112f,floor+3.35f,1.f,{0x9e8263,Wood});
            }
        }
        if(bay>3.6f&&lit)
            w.light({q+v*1.16f,floor+3.0f},6.4f,lobby?6.6f:4.3f,
                  label==0?P{.22f,.76f,1}:P{1,.712f,.47f});
        // Surveyed south awnings are part of their fascia, never a second canopy.
        bool awning=!study&&!south&&label<0&&!lobby&&!e.hotel&&bay>4.6f&&variant%7==0;
        const bool recessed=lobby&&highvillEntry(f,count);
        V glazing=recessed?q-v*places::highvillDepth:q;
        const bool service=cityFront&&index==1&&lobby;
        places::storefront(w,front,glazing,u,floor,label,params,trim,false,0,awning,recessed,{},
                           service?places::Sides::Custom:places::Sides::Room);
        // Only the two anonymous west bays seen through the station fence.
        // Leave the door glass, active leaves and registered shop UVs intact.
        if(w.localBuildings&&f.id==79&&f.name=="91-10"&&f.pts.size()==4&&places::record(f)&&
           label<0&&!lobby&&index>=count-2&&dot(u,(f.pts[0]-f.pts[3]).unit())>.999f){
            const places::services::Wall side{w,glazing,u,floor};
            auto fixed=[&](float l,float r){
                float width=r-l-.112f,x=(l+r)*.5f;
                if(width<.15f)return;
                side.plate(x,.183f,.084f,width,.583f,{0x696864,Granite});
                side.plate(x,.183f,.667f,width,2.34f,{0x293333,Plain});
                side.plate(x,.194f,.646f,width,.053f,{0x484c49,Steel});
            };
            if(front.width){
                fixed(front.left,front.jamb(-1));
                fixed(front.jamb(1),front.right);
            }else fixed(front.left,front.right);
        }
        if(service){
            const places::services::Wall wall{w,q,u,floor};
            places::city::serviceWall(wall,front);
            places::city::pickupFan(wall,front);
        }
        if(lobby){
            places::lobby(w,q,u,floor,front,*b,south&&f.name=="107-2"&&front.width,
                          apron==79||apron==108||apron==80,service);
            if(south)places::streetLobby(w,f,q,u,floor,front);
        }
        else if(study)places::arcade(w,front,q,u,floor,label,variant,b->form==places::Form::Mixed);
        else if(street&&f.name=="107-2"&&label<0)places::valleyWindow(w,front,q,u,floor,index);
        else if(street&&f.name=="106-6"&&label<0)places::highvillWindow(w,front,q,u,floor,index);
        else if(south&&!prime&&!dressed)places::southWindow(w,front,q,u,floor,variant);
    });
}
void places::finishFronts(World& w){
#if __has_include("../mobility/platinum.hpp")
    if(w.localBuildings)places::platinumTrim(w);
#endif
    places::hotelHeader(w);
    places::sideBadge(w);
    places::terraceReturns(w);
    for(const auto& f:w.data){
        if(f.type!='B'||buildings::role(f)==buildings::Role::Apartment)continue;
        V c={};for(V a:f.pts)c=c+a;
        c=c*(1.f/f.pts.size());
        if(shopfronts(f,c))glaze(w,f);
    }
}
}
