#include "elevations.hpp"
#include "south.hpp"
#include "doors.hpp"
#include "portals.hpp"
#include "square.hpp"
#include "landmarks.hpp"
#include "streetwall.hpp"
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
int bayCount(const Feature& f,float width,places::Reveal form){
    if(form==places::Reveal::Dream)return 2;
    if(form==places::Reveal::Jo)return 4;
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

void buildReveal(World& w,const Feature& f,places::Mouth m,V a,V u,float span,float bay,
            float bottom,float top){
    using namespace places;
    const bool jeil=m.form==Reveal::Jeil;
    const V v=-u.left(),p=a+u*(span*m.fraction);
    const float y=w.ground(p);
    const bool bella=m.form==Reveal::Bella,icon=m.form==Reveal::Icon;
    const bool jo=m.form==Reveal::Jo,blue=m.form==Reveal::Blue;
    const float rise=jo?2.73f:blue?3.17f:bella||icon?3.82f:m.form==Reveal::Asia?4.08f:m.form==Reveal::Ginseng?3.32f:
                     m.form==Reveal::WorldPlaza?3.79f:3.07f;
    const float head=min(top-.32f,y+rise);
    const float half=m.width*.5f;
    constexpr float depth=3.35f,lip=.216f;
    const V front=p+v*lip,back=p-v*depth;
    const Paint stone(jo?0x22242a:blue?0x383337:bella?0x42454c:icon?0xc9bca8:jeil?0xb68e7eu:m.form==Reveal::Centre?0xc1bdba:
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
    if(jo){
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
    places::upperWalls(*this,f,e,c,y,color);

    for(size_t k=0;k<pts.size();++k){
        V a=pts[k],end=pts[(k+1)%pts.size()],u=(end-a).unit(),p=(a+end)*.5f,v=-u.left();
        float width=(a-end).len();
        if(width<.02f)continue;
        select(p);roadMask(a,end,.25f,2,1.62f);
        const auto opening=places::mouth(*this,f,u,width);
        const int n=bayCount(f,width,opening.form);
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
            face(p+u*((gap-omit)*.5f),u,width-omit-gap,bottom-1.3f,y+e.first-bottom+1.3f,stone);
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
            V q=a+u*((j+.5f)*bay);
            float floor=ground(q)+.036f;
            V pier=q-u*(bay*.5f-.13f)+v*.055f;
            if(j==0)box(pier,u,.32f,.44f,floor-.31f,4.92f,{color,Granite});
            else places::mounted(*this,pier,u,.32f,.44f,floor-.31f,4.92f,{color,Granite});
            block(pier,pier+v*.06f,.16f);
            if(j==opening.bay)continue;
            V glass=q+v*.126f;
            if(recess&&j==n/2){
                auto front=lobbyLayout(bay);
                block(glass-u*(bay*.5f-.29f),glass+u*front.left,.093f);
                glass=glass-v*places::highvillDepth;
                block(glass+u*front.left,glass+u*front.right,.093f);
            }else block(glass-u*(bay*.5f-.29f),glass+u*(bay*.5f-.12f),.093f);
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
    for(size_t k=0;k<pts.size();++k){
        auto labels=art.find(k);
        if(doorsOnly&&labels==art.end())continue;
        V a=pts[k],end=pts[(k+1)%pts.size()],u=(end-a).unit(),v=-u.left();
        float width=(a-end).len();
        if(width<2.3f)continue;
        const auto opening=places::mouth(w,f,u,width);
        const int n=bayCount(f,width,opening.form);
        const float bay=width/n;
        // In the north view, the pub and convenience frontage share the
        // easternmost structural bay. The dark common entry is next to it.
        const bool jo=opening.form==places::Reveal::Jo;
        const int directory=k!=entrance||bay<5.6f?-1:jo?n-1:f.name=="107-2"&&n==5?1:n/2;
        vector<int> slots;
        if(labels!=art.end())slots=places::signSlots(n,directory,labels->second);
        for(int j=0;j<n;++j){
            if(j==opening.bay)continue;
            int label=slots.empty()?-1:slots[j];
            if(doorsOnly&&label<0)continue;
            V q=a+u*((j+.5f)*bay);
            bool lobby=j==directory;
            bool display=label<0&&!lobby&&((jo&&j==2)||market||(e.hotel&&j!=n/2)||bay<3.1f||
                (id==3&&v.z>.6f&&j!=n/2));
            if(label>=0)display=std::any_of(b->directory.begin(),b->directory.end(),
                [&](const auto& t){return t.art==label&&t.signOnly;});
            unsigned variant=uint32_t(id)*713u+j*127u+uint32_t(k)*31u;
            auto front=places::layout(bay,market?3:label,display,variant);
            if(label==54)front.centre=0;
            if(lobby)front=lobbyLayout(bay);
            float inset=lobby&&highvillEntry(f,n)?places::highvillDepth:0.f;
            positionDoor(w,q-v*inset,u,front,label>=0);
            visit(ShopBay{q,u,bay,front,label,lobby,!display||j%2==0,variant,j,n,market,k==entrance});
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
    const auto e=places::elevation(f,true);
    const bool study=pilot(f);
    planFronts(w,f,false,[&](const ShopBay& s){
        const auto& [q,u,bay,front,label,lobby,lit,variant,index,count,market,street]=s;
        const bool south=b&&b->south;
        const bool prime=south&&label>=0&&!market;
        V v=-u.left();
        float floor=w.ground(q)+.036f;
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
        w.select(q);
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
        places::storefront(w,front,glazing,u,floor,label,params,trim,false,0,awning,recessed);
        if(lobby){
            places::lobby(w,q,u,floor,front,*b,south&&f.name=="107-2"&&front.width);
            if(south)places::streetLobby(w,f,q,u,floor,front);
        }
        else if(study)places::arcade(w,front,q,u,floor,label,variant,b->form==places::Form::Mixed);
        else if(street&&f.name=="107-2"&&label<0)places::valleyWindow(w,front,q,u,floor,index);
        else if(street&&f.name=="106-6"&&label<0)places::highvillWindow(w,front,q,u,floor,index);
        else if(south&&!prime&&!dressed)places::southWindow(w,front,q,u,floor,variant);
    });
}
void places::finishFronts(World& w){
    for(const auto& f:w.data){
        if(f.type!='B'||buildings::role(f)==buildings::Role::Apartment)continue;
        V c={};for(V a:f.pts)c=c+a;
        c=c*(1.f/f.pts.size());
        if(shopfronts(f,c))glaze(w,f);
    }
}
}
