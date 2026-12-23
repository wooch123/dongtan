#include "loose.hpp"

namespace village::mobility {
namespace {
using Item=LooseItems::Item;
uint32_t tone(uint32_t c,float k){
    auto channel=[&](int n){return uint32_t(min(255.f,k*((c>>n)&255)))<<n;};
    return channel(16)|channel(8)|channel(0);
}

// Emit into the existing dynamic walker buffer, including the moving shadow
// pass. Local Y is the long axis of a standing bottle; Z points down the fall.
struct Prop {
    Batch& mesh;
    const Item& a;
    P origin,x,y,z;
    Prop(const World& w,Batch& b,const Item& item):mesh(b),a(item){
        // A taper rests on both its wide base and its narrow tip. The
        // centreline slopes down once the body is lying on its side.
        float tilt=a.lean;
        if(a.tapered())tilt+=sinf(tilt)*atan2f(a.radius-(a.type==LooseItems::Cone?.032f:.046f),a.halfHeight*2);
        float c=cosf(tilt),s=sinf(tilt);
        V f=a.axis,r=-f.left();
        auto slope=[&](V dir){
            return (w.ground(a.p+dir*.13f)-w.ground(a.p-dir*.13f))/.26f;
        };
        P right=P(r,slope(r)).unit(),front=P(f,slope(f)).unit();
        P up=cross(front,right).unit();
        front=cross(right,up).unit();
        P back=front*c-up*s;
        float body=a.type==LooseItems::WheelBin?0.f:a.roll;
        x=right*cosf(body)+back*sinf(body);
        y=up*c+front*s;
        z=back*cosf(body)-right*sinf(body);
        // The collision capsule includes the corners of the packing.
        // When flat it rests on its thin face, not that larger radius.
        float edge=a.type==LooseItems::Folded?.077f:a.radius;
        if(a.type==LooseItems::AFrame)edge=a.legSpread();
        origin=P(a.p,w.ground(a.p)+a.lift+a.hop)+up*(a.halfHeight*c+edge*s)-y*a.halfHeight;
    }
    P at(P p)const{return origin+x*p.x+y*p.y+z*p.z;}
    void quad(P l,P r,P t,P h,uint32_t col){
        P p=at(l),q=at(r),s=at(h),n=cross(q-p,s-p).unit();
        uint32_t start=uint32_t(mesh.vert.size());
        mesh.vert.insert(mesh.vert.end(),{{p,n,{},col},{q,n,{1,0},col},
            {at(t),n,{1,1},col},{s,n,{0,1},col}});
        mesh.idx.insert(mesh.idx.end(),{start,start+1,start+2,start,start+2,start+3});
    }
    void box(P o,float width,float height,float depth,uint32_t color){
        float x=width*.5f,z=depth*.5f;
        P e[]={o+P{-x,0,-z},o+P{x,0,-z},o+P{x,0,z},o+P{-x,0,z}},h{0,height,0};
        for(int i=0;i<4;++i){
            P p=e[i],q=e[(i+1)%4];quad(p,q,q+h,p+h,color);
        }
        quad(e[0]+h,e[1]+h,e[2]+h,e[3]+h,color);
        quad(e[3],e[2],e[1],e[0],tone(color,.78f));
    }
    struct Ring {float h,r;uint32_t color;};
    void turned(std::initializer_list<Ring> rings,int sides){
        auto point=[&](Ring ring,int i){
            float t=(i%sides)*(2*pi/sides);
            return P{ring.r*cosf(t),ring.h,ring.r*sinf(t)};
        };
        for(auto k=rings.begin()+1;k<rings.end();++k){
            for(int i=0;i<sides;i++){
                Ring lo=k[-1],hi=*k;
                quad(point(lo,i),point(lo,i+1),point(hi,i+1),point(hi,i),hi.color);
            }
        }
    }
    void sack(bool nearView){
        // The contents rest on a broad base. Narrow pleats converge on an
        // off-centre knot; two free ends bend back under their own weight.
        struct Row {float h,r,knot,shade;};
        static constexpr Row rows[]={
            {0,.02f,0,.80f},{0,.72f,0,.89f},{.10f,.94f,0,.94f},
            {.26f,.91f,0,1.03f},{.35f,.97f,.02f,.92f},{.56f,.84f,.12f,1.f},
            {.69f,.64f,.38f,.95f},{.78f,.42f,.64f,1.02f},{.84f,.13f,.95f,.82f},
            {.88f,.18f,1,1.10f},{.91f,.07f,1,.79f},{.92f,.01f,1,1.f}
        };
        struct Flute {float dx,dz,depth,stretch;};
        static const auto folds=[]{
            std::array<Flute,20> f;
            for(int i=0;i<20;i++){
                float t=i*(pi/10);
                f[i]={cosf(t),sinf(t),.56f*sinf(3*t)+.28f*cosf(5*t)+.16f*sinf(9*t),
                      .39f*cosf(7*t)+.61f*sinf(2*t)};
            }
            return f;
        }();
        float width=a.radius,H=a.halfHeight*2;
        float sign=(a.color&2)?1.f:-1.f;
        float skew=sign*((a.color&8)?.51f:.33f);
        float speed=min(1.f,a.velocity.len()*.52f);
        float sag=1-.14f*speed-.10f*sinf(a.lean);
        // Lower and trail the loose top while the foot is driving the bag.
        P trail={-dot(x.flat(),a.velocity),0,-dot(z.flat(),a.velocity)};
        trail=trail*(.043f/max(1.f,a.velocity.len()));
        P knot=P{skew*width,0,sign*.027f}+trail;
        P ring[std::size(rows)][20];
        int sides=nearView?20:10;
        float c=cosf(a.lean),s=sinf(a.lean);
        P normal{-s*sinf(a.roll),c,-s*cosf(a.roll)};
        float low=0;
        for(int j=0;j<int(std::size(rows));j++){
            float h=rows[j].h,r=rows[j].r,k=rows[j].knot;
            for(int i=0;i<sides;i++){
                auto [dx,dz,d,e]=folds[i*20/sides];
                float fold=sign*d*(1.f-h)+e*h;
                float radius=width*r*(.939f+.086f*fold);
                float height=H*sag*h*(1+.16f*fold*(1-k)+.086f*dx*(1-k));
                P p=knot*k+P{dx*radius,height,dz*radius*(.89f+.068f*e)};
                low=min(low,p.x*normal.x+p.y*normal.y+p.z*normal.z);
                ring[j][i]=p;
            }
        }
        // Use the lowest real fold throughout the fall. A bounding cylinder
        // propped a crumpled bag in midair at intermediate tilt angles.
        origin=origin-(x*normal.x+y*normal.y+z*normal.z)*(low+width*s-.001f);
        for(int j=1;j<int(std::size(rows));j++)for(int i=0;i<sides;i++){
            int n=(i+1)%sides;
            float detail=folds[i*20/sides].depth;
            quad(ring[j-1][i],ring[j-1][n],ring[j][n],ring[j][i],
                 tone(a.color,rows[j].shade*(1+.13f*detail)));
        }
        P tie=knot+P{0,H*sag*.891f,0};
        for(float side:{-1.f,1.f}){
            P mid=tie+P{.033f*side,.069f*H,-.018f};
            P end=tie+P{.067f*side,.027f*H,side*.015f};
            P l{0,0,.01f},m{.005f,0,.023f},r{0,.017f,.014f};
            quad(tie-l,tie+l,mid+m,mid-m,tone(a.color,1.07f));
            quad(mid-m,mid+m,end+r,end-r,tone(a.color,.91f));
        }
    }
    void wrapping(float h,bool nearView){
        int count=nearView?10:5;
        // An airborne sheet curls back along its creases. Displacement
        // goes to zero at touchdown and stays smaller than the air gap.
        float bend=a.type==LooseItems::Wrapping?min(.043f,a.hop*.74f):0;
        float flex=bend>0?bend*sinf(a.rise*4.2f):0;
        auto fold=[&](int i,float rim){
            float t=2*pi*(i%count)/count;
            float height=h+.109f-.088f*rim+.021f*sinf(3*t+rim);
            if(bend>0)height+=rim*(flex*cosf(t)+.28f*bend*sinf(2*t));
            return P{.127f*rim*cosf(t),height,.083f*rim*sinf(t)};
        };
        for(int i=0;i<count;++i){
            P p=fold(i,1),q=fold(i+1,1);
            quad(p,q,fold(i+1,.55f),fold(i,.55f),i%2?0xa2a6a7:0xe6e7dc);
            quad(fold(i,.55f),fold(i+1,.55f),fold(i+1,.02f),fold(i,.02f),i%3?0xd2d4cf:0xf1eee1);
            quad(q,p,{p.x*.5f,h+.004f,p.z*.5f},{q.x*.5f,h+.004f,q.z*.5f},0x999c9e);
        }
    }
    void crushedBase(bool nearView){
        float h=a.cartonBase();
        uint32_t kraft=a.open?0x97734f:0xc0986c;
        // The loaded corner buckles inwards, with a dogleg in the
        // packing tape. Both silhouettes fit the original contact disc.
        P lo[]={{-.177f,0,-.128f},{.168f,0,-.128f},{.168f,0,.129f},{-.177f,0,.129f}};
        P mid[]={{-.174f,h*.43f,-.133f},{.138f,h*.55f,-.093f},
                 {.180f,h*.48f,.129f},{-.137f,h*.42f,.107f}};
        P hi[]={{-.177f,h,-.133f},{.175f,h,-.133f},{.175f,h,.130f},{-.177f,h,.130f}};
        for(int i=0;i<4;++i){
            int j=(i+1)%4;
            quad(lo[i],lo[j],mid[j],mid[i],tone(kraft,i%2?.82f:.93f));
            quad(mid[i],mid[j],hi[j],hi[i],tone(kraft,i%2?1.08f:1.f));
            if(!nearView)continue;
            auto seam=[&](float t,float v){
                P p=mid[i]*(1-t)+mid[j]*t;
                return p*(1-v)+(hi[i]*(1-t)+hi[j]*t)*v;
            };
            P n=(hi[i]+hi[j])*.006f;
            quad(seam(.04f,0)+n,seam(.92f,0)+n,seam(.92f,.012f)+n,seam(.04f,.047f)+n,tone(kraft,.66f));
            if(i%2==0){
                auto strip=[&](float v,float t){return seam(.44f+t+v*.07f,v)+n;};
                quad(strip(.24f,0),strip(.21f,.14f),strip(1,.14f),strip(1,0),0xd5b485);
            }
        }
        quad(hi[0],hi[1],hi[2],hi[3],tone(kraft,.6f));
        origin=origin+y*h;
        float angle=a.open?.183f:-.26f;
        P across=x;
        x=across*cosf(angle)+z*sinf(angle);
        z=z*cosf(angle)-across*sinf(angle);
    }
    void creasedFlap(float side,bool nearView){
        float angle=(side>0?1.26f:.82f)+a.lid*(side>0?1.f:-.74f);
        P rim{0,.218f,.136f*side},up{0,sinf(angle),-side*cosf(angle)};
        P l=rim+P{-.18f,0,0},r=rim+P{.18f,0,0};
        P bend=rim+P{.047f,0,0},notch=bend+up*.101f;
        P tip=l+up*.124f+P{.011f,-.011f,.016f*side},end=r+up*.119f;
        auto sheet=[&](P p,P q,P s,P t,float shade){
            quad(p,q,s,t,tone(a.color,shade));
            quad(t,s,q,p,tone(a.color,shade*.82f));
        };
        sheet(l,bend,notch,tip,1.14f);
        sheet(bend,r,end,notch,.92f);
        if(!nearView)return;
        sheet(tip,notch,notch+up*.005f,tip+up*.005f,.68f);
        sheet(notch,end,end+up*.005f,notch+up*.005f,1.27f);
        // A torn tab folded back over the long edge.
        P t=tip*.43f+notch*.57f,d{.057f,0,0},curl{.007f,-.052f,.032f*side};
        quad(t,t+d,t+d+curl,t+curl*.80f,0xe1d2b0);
        quad(t+d,t,t+curl*.80f,t+d+curl,0xcfb592);
    }
    void carton(bool nearView){
        float scale=a.cartonScale();
        x=x*scale;y=y*scale;z=z*scale;
        if(a.tiers==2)crushedBase(nearView);
        const uint32_t kraft=a.color,edge=tone(kraft,.72f),tape=0xc8a87c;
        box({0,0,0},.372f,.199f,.276f,kraft);
        if(a.open){
            box({0,.199f,0},.362f,.006f,.269f,tone(kraft,.44f));
            for(float sign:{-1.f,1.f}){
                box({0,.198f,sign*.136f},.372f,.023f,.006f,edge);
                box({sign*.183f,.198f,0},.006f,.023f,.269f,tone(kraft,1.13f));
                if(a.tiers==2){
                    creasedFlap(sign,nearView);
                    continue;
                }
                P l{-.18f,.215f,.137f*sign},r{.18f,.215f,.137f*sign};
                P dl{.012f,sign>0?.023f:.045f,-sign*.068f},dr{0,.044f,-sign*.079f};
                quad(l,r,r+dr,l+dl,tone(kraft,1.18f));
                quad(l+dl,r+dr,r,l,edge);
            }
            // Rumpled wrapping just above the open flaps.
            if(!a.spilled)wrapping(.217f,nearView);
        }else{
            for(float side:{-1.f,1.f}){
                box({0,.199f,side*.07f},.372f,.014f,.136f,tone(kraft,1.09f));
                box({side*.187f,.137f,0},.004f,.075f,.051f,tape);
            }
            box({0,.213f,0},.376f,.002f,.051f,tape);
        }
        if(!nearView)return;
        if(a.tiers==2){
            // Torn shipping slip and adhesive residue, with no legible
            // recipient or tracking data. Abrasion follows the fold.
            float x=a.open?.187f:-.187f;
            auto side=[&](float h,float z){return P{x,h,z};};
            quad(side(.075f,-.093f),side(.083f,.037f),side(.173f,.034f),side(.166f,-.094f),0xd4bd98);
            x*=1.006f;
            quad(side(.085f,-.078f),side(.081f,.039f),side(.162f,.042f),side(.165f,-.077f),0xe9dfcc);
            x*=1.006f;
            for(int i=0;i<4;++i){
                float h=.099f+.016f*i;
                float z=.02f-.018f*(i%3);
                quad(side(h,-.069f),side(h,z),side(h+.005f,z),side(h+.006f,-.069f),i?0x938673:0x453a31);
            }
            for(float sign:{-1.f,1.f}){
                float z=.139f*sign;
                for(int k=0;k<6;++k){
                    float h=.038f+.026f*k;
                    float stop=.176f-.008f*((k*3)%5);
                    quad({.185f,h,z},{stop,h-.006f,z},{stop+.006f,h+.001f,z},
                         {.185f,h+.018f,z},tone(kraft,k%2?1.38f:.77f));
                }
                quad({-.185f,.180f,z},{-.173f,.185f,z},{-.175f,.02f,z},{-.185f,.016f,z},tone(kraft,.78f));
            }
            for(int k=0;k<7;++k){
                float z=-.11f+.031f*k;
                P p{.187f,.039f,z};
                quad(p,p+P{0,.005f,0},p+P{0,.007f,.017f},p+P{0,-.001f,.022f},edge);
            }
        }
        for(float sign:{-1.f,1.f}){
            box({sign*.173f,.008f,0},.009f,.008f,.278f,edge);
            box({0,.093f,sign*.139f},.11f,.021f,.002f,edge);
            box({-.114f,.039f,sign*.14f},.082f,.01f,.003f,edge);
        }
        box({.114f,.105f,.14f},.094f,.063f,.002f,0xe0d8bf);
        for(int i=0;i<9;++i)
            box({.08f+i*.008f,.128f,.142f},i%3?.003f:.006f,.024f,.002f,0x494035);
    }
    void crates(bool nearView){
        // The top has an open cavity and divider grid. Lower crates are
        // nested and need no interior. Moulded ribs fade at a distance.
        constexpr float lift=.238f;
        for(int i=0;i<a.tiers;++i){
            float h=i*lift;
            uint32_t col=tone(a.color,i%2?.89f:1.04f);
            if(i+1==a.tiers&&a.color==0x2181b9)col=0x253879;
            auto dark=tone(col,.49f),rim=tone(col,1.27f);
            bool top=i+1==a.tiers&&nearView;
            box({0,h,0},.358f,.018f,.25f,dark);
            if(!top)box({0,h+.018f,0},.371f,.206f,.262f,col);
            if(!nearView){
                box({0,h+.224f,0},.38f,.014f,.27f,rim);
                continue;
            }
            if(top){
                for(int j=-1;j<=1;j++)
                    box({j*.089f,h+.018f,0},.005f,.145f,.251f,dark);
                for(float dz:{-.042f,.042f})
                    box({0,h+.018f,dz},.359f,.145f,.005f,dark);
            }
            for(float side:{-1.f,1.f}){
                if(top){
                    box({side*.181f,h+.018f,0},.009f,.206f,.251f,col);
                    box({0,h+.018f,side*.126f},.37f,.137f,.009f,col);
                    for(float x:{-.124f,.124f})
                        box({x,h+.155f,side*.126f},.122f,.069f,.009f,col);
                    box({0,h+.196f,side*.126f},.132f,.028f,.009f,col);
                }else box({0,h+.155f,side*.132f},.126f,.041f,.003f,dark);
                box({0,h+.224f,side*.129f},.38f,.014f,.012f,rim);
                box({side*.184f,h+.224f,0},.012f,.014f,.25f,rim);
                box({0,h+.048f,side*.132f},.371f,.013f,.005f,rim);
                for(float dx:{-.165f,-.144f,.144f,.165f})
                    box({dx,h+.025f,side*.132f},.008f,.199f,.005f,tone(col,1.13f));
                box({side*.186f,h+.113f,0},.004f,.012f,.252f,dark);
                box({-.044f,h+.089f,side*.132f},.077f,.022f,.004f,0xbcb9a1);
                box({.01f,h+.094f,side*.132f},.017f,.015f,.004f,0xa2a89f);
            }
        }
    }
    void binLid(bool detail){
        if(a.lid){
            P pin=at({0,.928f,-.266f}),up=y;
            float c=cosf(a.lid),s=sinf(a.lid);
            y=up*c-z*s;
            z=z*c+up*s;
            origin=pin-y*.928f+z*.266f;
        }
        box({0,.928f,0},.533f,.047f,.532f,tone(a.color,.86f));
        // Sloping faded shoulder of the lid and its inset top.
        auto lid=[](int i,bool top){
            return P{(i==0||i==3?-1.f:1.f)*(top?.218f:.258f),top?.999f:.974f,
                     (i<2?-1.f:1.f)*(top?.199f:.249f)};
        };
        for(int i=0;i<4;++i){
            int j=(i+1)%4;
            quad(lid(i,false),lid(j,false),lid(j,true),lid(i,true),tone(a.color,i%2?1.03f:.94f));
        }
        quad(lid(0,true),lid(1,true),lid(2,true),lid(3,true),tone(a.color,1.08f));
        if(!detail||a.plainLid)return;
        box({0,.933f,.266f},.203f,.018f,.032f,tone(a.color,.85f));
        for(float side:{-1.f,1.f})
            box({side*.19f,.998f,0},.013f,.005f,.363f,tone(a.color,1.16f));
        box({.008f,1.f,.019f},.167f,.001f,.091f,0xd4d0bb);
        box({-.014f,1.0012f,.018f},.063f,.001f,.061f,tone(a.color,.91f));
        for(int i=0;i<3;i++)box({.051f,1.0012f,.036f-.018f*i},.044f,.001f,.007f,0x9c9786);
        // Faded, broken rub marks along the front lip and lid corners.
        for(int i=0;i<9;i++){
            float l=-.227f+.048f*i,r=l+.011f+.007f*(i%3);
            float h=.942f+.004f*(i%4);
            quad({l,h,.267f},{r,h+.003f,.267f},{r,h+.006f,.267f},{l,h+.004f,.267f},
                 tone(a.color,i%3?1.21f:.71f));
        }
    }
    void wheelBin(bool detail){
        constexpr uint32_t ash=0x5b6168,rubber=0x292931,rim=0x676e74,steel=0x979d9a;
        // Shorten just the tapered tub. Preserve the wheel diameter,
        // skids, grip, lid thickness and pivot relative to the rim.
        float trim=1-2*a.halfHeight;
        auto p=[trim](int i,bool high){
            return P{(i==0||i==3?-1.f:1.f)*(high?.253f:.196f),high?.873f-trim:.099f,
                     (i<2?-1.f:1.f)*(high?.248f:.183f)};
        };
        for(int i=0;i<4;++i){
            int j=(i+1)&3;
            uint32_t paint=trim>0?(i%2?0x38353a:0x2c2b30):(i%2?ash:0x505660);
            quad(p(i,false),p(j,false),p(j,true),p(i,true),paint);
        }
        box({0,.863f-trim,0},.547f,.065f,.538f,a.plainLid?0x838991:rim);
        // Rotate a copy of the local frame, leaving body and axle fixed.
        Prop moving=*this;
        moving.origin=moving.origin-y*trim;
        moving.binLid(detail);
        if(!a.plainLid&&a.lid>0)
            quad({-.214f,.9286f-trim,-.211f},{.214f,.9286f-trim,-.211f},
                 {.214f,.9286f-trim,.211f},{-.214f,.9286f-trim,.211f},0x282b32);
        box({0,.084f,-.146f},.437f,.038f,.038f,0x3d4043);
        for(float side:{-1.f,1.f}){
            box({side*.158f,.001f,.144f},.053f,.116f,.062f,ash);
            box({side*.164f,.894f-trim,-.268f},.063f,.063f,.047f,rim);
            float outer=side*.257f,inner=side*.206f;
            int n=detail?12:7;
            auto wheel=[&](int i,float x,float r){
                float k=i*(2*pi/n)+a.roll;
                return P{x,.103f+r*cosf(k),-.146f+r*sinf(k)};
            };
            for(int i=0;i<n;++i){
                int l=i,j=(l+1)%n;
                if(side<0)std::swap(l,j);
                quad(wheel(l,inner,.10f),wheel(l,outer,.10f),wheel(j,outer,.10f),wheel(j,inner,.10f),rubber);
                quad(wheel(l,outer,.10f),wheel(l,outer,.034f),wheel(j,outer,.034f),wheel(j,outer,.10f),
                     detail&&i%3==0?0x383941:rubber);
                quad(wheel(l,outer,.034f),wheel(l,outer,0),wheel(j,outer,0),wheel(j,outer,.034f),
                     i<2?0x666766:steel);
                if(detail)quad(wheel(l,inner,.10f),wheel(j,inner,.10f),
                               wheel(j,inner,0),wheel(l,inner,0),rubber);
            }
        }
        if(!detail)return;
        box({0,.923f-trim,-.277f},.364f,.028f,.037f,0x404449);
        if(a.plainLid){
            // Light grey perimeter and a recessed, dull centre. Keep
            // the side bare except for rubs near the bottom corners.
            for(float side:{-1.f,1.f}){
                box({side*.214f,.994f,0},.026f,.012f,.415f,0xa4a6aa);
                box({0,.994f,side*.202f},.406f,.012f,.022f,0x96999e);
                box({side*.16f,.94f,-.266f},.048f,.052f,.039f,0x919598);
                for(int i=0;i<5;i++){
                    float h=.137f+.029f*i,d=-.137f+.047f*i;
                    auto scratch=[&](float z,float y){
                        return P{side*(.198f+.074f*(y-.099f)),y,z};
                    };
                    quad(scratch(d,h),scratch(d+.042f,h+.007f),scratch(d+.041f,h+.012f),
                         scratch(d,h+.005f),i%2?0x696d74:0x414752);
                }
            }
            box({0,.97f,-.265f},.277f,.024f,.034f,0x999b9f);
            return;
        }
        for(float side:{-1.f,1.f})
            box({side*.223f,.904f-trim,-.267f},.026f,.083f,.031f,tone(a.color,.78f));
        if(a.paperLabel){
            // A large off-white notice on the front and a smaller one
            // on the side. Keep the marks abstract and follow the taper.
            for(int face:{0,1}){
                auto paper=[&](float x,float y,float rise){
                    float t=(y-.099f)/(.774f-trim);
                    return face?P{.198f+.057f*t+rise,y,x}:P{x,y,.185f+.065f*t+rise};
                };
                float l=face?-.082f:-.137f,r=face?.081f:.143f,b=face?.592f:.546f;
                float h=face?.115f:.207f;
                quad(paper(l,b,0),paper(r,b+.008f,0),paper(r,b+h,0),paper(l,b+h-.006f,0),0xdddcd8);
                for(int i=1;i<=3;++i){
                    float y=b+i*h*.25f;
                    quad(paper(l+.023f,y,.002f),paper(r-i*.015f,y+.004f,.002f),
                         paper(r-i*.015f,y+.012f,.002f),paper(l+.023f,y+.008f,.002f),
                         i==1?0x8f8585:0x777e87);
                }
            }
            return;
        }
        // Faded printed bands, no legible labels. Follow the body taper.
        for(float side:{1.f,-1.f}){
            auto mark=[&](float x,float y){return P{x,y,side*(.185f+.065f*(y-.099f)/(.774f-trim))};};
            for(int row=0;row<2;++row)for(int i=0;i<5;++i){
                float l=-.154f+i*.065f,h=.505f+.176f*row-trim;
                auto stroke=[&](float t,float y,float w,float b){
                    auto ink=(i+row)%3?0x303341:0x393b4a;
                    quad(mark(t,y),mark(t+w,y),mark(t+w,y+b),mark(t,y+b),ink);
                };
                stroke(l,h,.041f,.013f);
                stroke(l,h+.025f,.026f,.032f);
                stroke(l+.034f,h+.014f,.011f,(i+row)%2?.050f:.037f);
                if(i%3!=row)stroke(l+.001f,h+.061f,.035f,.009f);
            }
            for(int i=0;i<7;++i){
                float l=-.149f+.041f*i,h=.235f+.013f*(i%3);
                quad(mark(l,h),mark(l+.027f,h),mark(l+.027f,h+.005f),mark(l,h+.005f),0x7b8084);
            }
        }
    }
    void foldingSign(bool nearView){
        float spread=a.legSpread();
        for(float side:{1.f,-1.f}){
            auto point=[&](float x,float h,float layer){
                return P{.856f*x,h,side*(spread+(.018f-spread)*h/.692f+layer)};
            };
            auto panel=[&](float l,float r,float bottom,float top,uint32_t color,float layer=0.f){
                quad(point(l,bottom,layer),point(r,bottom,layer),
                     point(r,top,layer),point(l,top,layer),color);
            };
            if(a.paperLabel){
                // Two printed inserts inside a narrow, chipped folding
                // frame. Each face follows the hinge as the feet close.
                panel(-.172f,.172f,.032f,.681f,0xc9c5bb);
                panel(-.172f,.172f,.032f,.681f,0x858580,-.016f);
                panel(-.153f,.153f,.06f,.658f,a.color,.002f);
                for(float s:{1.f,-1.f}){
                    float x=.172f*s;
                    panel(.119f*s,x,0,.032f,0x4d4948);
                    quad(point(x,0,0),point(x,0,-.016f),point(x,.681f,-.016f),point(x,.681f,0),0x807d77);
                }
                if(!nearView)continue;
                panel(-.137f,.137f,.138f,.242f,0xe6d4ae,.004f);
                panel(-.074f,.064f,.305f,.462f,0x953234,.004f);
                for(int k=0;k<4;++k){
                    float y=.57f-.029f*k;
                    panel(-.108f,k%2?.043f:.096f,y,y+.011f,k?0xd1b49a:0xf3e2cc,.004f);
                    float x=.028f*k-.078f;
                    panel(x,x+.014f,.152f,.183f+.008f*(k%3),0x804b44,.006f);
                    panel(.157f,.17f,.061f+.121f*k,.079f+.121f*k,0x817069,.003f);
                }
                continue;
            }
            // Open handle, hinge bar, inner face and two feet on each leaf.
            panel(-.172f,.172f,.056f,.602f,a.color);
            panel(-.171f,.171f,.056f,.602f,0xbd811e,-.017f);
            panel(-.15f,.15f,.651f,.692f,0xe6b435);
            for(float sign:{-1.f,1.f}){
                float x=sign*.172f;
                panel(.067f*sign,.15f*sign,.602f,.651f,a.color);
                panel(.122f*sign,x,0,.056f,0xb68626);
                quad(point(x,0,0),point(x,0,-.017f),point(x,.602f,-.017f),point(x,.602f,0),0xba831e);
            }
            bool green=a.color==0xefba29;
            panel(-.14f,.14f,.24f,.48f,green?0x278c68u:0xf0e8d8u,.002f);
            if(!nearView)continue;
            // Indistinct printing in the reference. No invented message.
            for(int i=0;i<5;i++){
                float y=.436f-.038f*i;
                panel(-.112f,i%2?.076f:.105f,y,y+.009f,green?0xeee2bfu:i==2?0xac4436u:0x696461u,.004f);
            }
            for(int i=0;i<4;i++){
                float x=-.121f+.065f*i;
                panel(x,x+.038f,.52f,.563f,0x533923,.002f);
            }
            panel(-.113f,.113f,.104f,.183f,0x8a4632,.003f);
        }
        box({0,.671f,0},.258f,.019f,.041f,a.paperLabel?0x8e8880u:0xc59126u);
    }
    void build(bool nearView){
        auto col=a.color;
        int sides=nearView?12:7;
        constexpr uint32_t metal=0xbfc2b9,ivory=0xe2dbbf;
        switch(a.type){
        case LooseItems::AFrame:
            foldingSign(nearView);
            break;
        case LooseItems::Cone:
            turned({{0,.002f,col},{0,.158f,0x6c322c},{.023f,.158f,0x92362b},
                    {.035f,.145f,col},{.042f,.139f,col},{.229f,.103f,0xba382b},
                    {.423f,.063f,0xca4634},{.536f,.039f,col},{.578f,.032f,col},
                    {.594f,.032f,0xd24b36},{.594f,.019f,0xf17554},
                    {.55f,.018f,0x5c3129},{.55f,.001f,0x391d18}},nearView?20:9);
            break;
        case LooseItems::Delineator:
            // Knocked loose from its fixing. The dark flange and two
            // faded bands distinguish it from the weighted hospital cone.
            turned({{0,.001f,0x442822},{0,.130f,0x743428},{.017f,.130f,col},
                    {.030f,.114f,col},{.053f,.057f,0xb4422d},{.075f,.046f,col},
                    {.463f,.046f,col},{.524f,.046f,0xb6aca2},{.621f,.046f,col},
                    {.674f,.046f,0xc9beb1},{.736f,.046f,col},
                    {.751f,.046f,0x8c392a},{.751f,.002f,0x632a24}},nearView?16:8);
            break;
        case LooseItems::Marker:
            turned({{0,.001f,col},{0,.173f,0x8c3826},{.044f,.173f,0xae3921},
                    {.061f,.154f,col},{.094f,.154f,0xc33b21},{.252f,.046f,col},
                    {.277f,.042f,col},{.353f,.041f,0xe4d8c6},{.539f,.041f,col},
                    {.719f,.041f,0xd94327},{.765f,.046f,0xe7dfce},
                    {.853f,.046f,col},{.862f,.046f,0xce4428},{.862f,.001f,col}},nearView?18:9);
            break;
        case LooseItems::Folded:{
            y=y*(a.halfHeight/.582f);
            // Several scuffed double-wall sheets folded into a narrow fan.
            // Stagger the top cuts, the score lines and the tape remnants.
            for(int i=0;i<5;i++){
                float d=(i-2)*.032f,h=1.164f-.042f*((i*3+2)%5);
                float x=.008f*(i-2),width=.358f+.009f*(i%3);
                auto liner=tone(col,.89f+.073f*((i*3)%5));
                box({x,0,d},width,h,.025f,liner);
                if(!nearView)continue;
                box({x,h-.005f,d},width,.006f,.026f,tone(liner,.60f));
                box({x,h+.001f,d},width,.002f,.017f,tone(liner,1.27f));
                if(i==0||i==4){
                    float z=d+(i?.0132f:-.0132f);
                    if(a.halfHeight<.4f){
                        // Dark, uneven tide marks above the compressed
                        // bottom edge; the outer paper lifts at the fold.
                        float side=i?1.f:-1.f,depth=z+side*.0008f;
                        float l=x-width*.5f,step=width/9.f;
                        float h0=.052f;
                        for(int j=0;j<9;++j){
                            float h1=.023f+.009f*((j*7+i)%8);
                            float p=l+j*step;
                            quad({p,.002f,depth},{p+step,.002f,depth},
                                 {p+step,h1,depth},{p,h0,depth},tone(liner,j%3?.74f:.69f));
                            h0=h1;
                        }
                        for(float level:{.113f,.168f,.194f}){
                            float lift=depth+side*.002f;
                            quad({l+.018f,level,depth},{l+.087f,level+.014f,depth},
                                 {l+.091f,level+.018f,lift},{l+.016f,level+.007f,lift},
                                 tone(liner,1.19f));
                        }
                    }
                    // Frayed paper shows the pale liner along a crushed corner.
                    float edge=x+width*.5f;
                    for(int j=0;j<6;++j){
                        float top=h-.016f-j*.027f;
                        float lip=z+(i?.002f:-.002f);
                        float cut=edge-.006f-.011f*((j*7)%4);
                        quad({edge,top,lip},{cut,top-.017f,lip},{cut+.004f,top-.022f,lip},
                             {edge,top-.015f,lip},tone(liner,j%2?1.36f:.67f));
                    }
                    for(float side:{-1.f,1.f}){
                        box({x+side*.09f,.02f,z},.003f,h-.034f,.002f,tone(liner,.70f));
                        box({x,.36f+side*.27f,z},width,.006f,.002f,tone(liner,.71f));
                    }
                    box({x-.039f,h-.203f,z},.043f,.201f,.002f,0xc7a175);
                    box({x+.083f,h-.32f,z},.092f,.056f,.002f,0xd9ccaf);
                    for(int k=0;k<9;k++)box({x+.054f+k*.0062f,h-.313f,z+(i?.002f:-.002f)},
                        k%2?.004f:.002f,.023f,.002f,0x615246);
                }
            }
            // Worn binding around the short axis holds the pack together.
            for(float h:{.323f,.826f}){
                for(float sign:{-1.f,1.f}){
                    box({0,h,.0745f*sign},.394f,.013f,.004f,0xd8c6a7);
                    box({.196f*sign,h,0},.004f,.013f,.15f,0xb29a79);
                }
            }
            break;
        }
        case LooseItems::Drum:{
            // Rolled bottom hoop and a slightly wider cap. Keep the handle
            // below the envelope used when the vessel lies on its side.
            turned({{.006f,.001f,0x17181a},{.001f,.169f,0x1d1e20},
                    {.008f,.195f,0x393a3d},{.030f,.204f,0x262729},
                    {.041f,.204f,0x3e3f42},{.048f,.185f,0x292a2c},
                    {.163f,.189f,col},{.171f,.196f,0x414245},
                    {.187f,.196f,0x232427},{.194f,.190f,0x46474a},
                    {.407f,.195f,col},{.415f,.202f,0x27282b},
                    {.433f,.202f,0x414246},{.441f,.196f,0x4e4f50},
                    {.501f,.197f,col},{.513f,.210f,0x1f2022},
                    {.542f,.210f,0x303136},{.552f,.203f,0x58595a},
                    {.553f,.186f,0x414246},{.545f,.172f,0x242529},
                    {.558f,.128f,col},{.565f,.001f,0x404145}},nearView?24:10);
            for(float s:{-.051f,.051f})box({s,.56f,0},.017f,.029f,.027f,0x202123);
            box({0,.584f,0},.121f,.016f,.029f,0x2b2c30);
            if(nearView){
                // Pale grit caught on short sections of the bottom lip.
                for(int i=0;i<13;i++){
                    float t=.21f+i*2.367f,dt=.032f+.021f*(i%4);
                    auto edge=[](float a,float h){return P{.2045f*cosf(a),h,.2045f*sinf(a)};};
                    quad(edge(t,.034f),edge(t+dt,.033f),edge(t+dt,.037f),
                         edge(t,.040f),i%3?0x595854:0x787468);
                }
            }
            break;
        }
        case LooseItems::Cover:
            turned({{.005f,.002f,0x212229},{.001f,.286f,0x202128},
                    {.004f,.302f,0x25262a},{.019f,.304f,0x23252b},
                    {.025f,.301f,0x52545c},{.029f,.288f,0x292c34},
                    {.039f,.276f,0x43464e},{.055f,.187f,col},
                    {.061f,.064f,0x353840},{.061f,.002f,col}},nearView?36:14);
            for(float s:{-.052f,.052f})box({s,.058f,0},.019f,.029f,.033f,0x1d1f27);
            box({0,.084f,0},.121f,.014f,.035f,0x252731);
            if(nearView){
                for(int i=0;i<12;i++){
                    float t=.19f+i*1.41f,dt=.026f+i%3*.027f;
                    auto rim=[](float t,float r){return P{r*cosf(t),.0258f,r*sinf(t)};};
                    quad(rim(t,.295f),rim(t,.301f),rim(t+dt,.301f),rim(t+dt,.295f),
                         i%3?0x68696d:0x999892);
                }
            }
            break;
        case LooseItems::WheelBin:
            wheelBin(nearView);
            break;
        case LooseItems::Crates:
            crates(nearView);
            break;
        case LooseItems::Wrapping:
            wrapping(0,nearView);
            break;
        case LooseItems::Carton:
            carton(nearView);
            break;
        case LooseItems::Sack:
            sack(nearView);
            break;
        case LooseItems::Box:
            box({0,0,0},.392f,.181f,.273f,col);
            box({0,.181f,0},.401f,.007f,.281f,tone(col,.72f));
            box({0,.188f,0},.403f,.027f,.283f,tone(col,1.06f));
            for(float i:{-1.f,1.f})box({i*.128f,.002f,0},.029f,.214f,.285f,0xc9b687);
            box({-.014f,.216f,.027f},.096f,.0015f,.071f,0xbab5a2);
            for(int i=0;i<5;++i)box({-.041f+.009f*i,.218f,.032f},.005f,.001f,.037f,0x676462);
            break;
        case LooseItems::Bottle:
            turned({{0,.001f,metal},{0,.031f,0x667577},{.02f,.043f,0x92a49d},
                {.047f,.04f,0xaebcaf},{.06f,.043f,0x718683},{.077f,.039f,0xabbaaf},
                {.095f,.043f,col},{.14f,.043f,col},{.155f,.043f,ivory},{.162f,.041f,col},
                {.185f,.043f,0x9daea8},{.214f,.019f,0xb9c2b7},{.228f,.016f,0x95a29e},
                {.229f,.019f,col},{.249f,.019f,col},{.249f,.001f,tone(col,1.24f)}},sides);
            break;
        case LooseItems::Cup:
            turned({{0,.001f,ivory},{0,.032f,ivory},{.024f,.034f,ivory},{.027f,.036f,col},
                {.105f,.043f,col},{.143f,.048f,ivory},{.145f,.052f,0x47403b},
                {.156f,.052f,0x322e29},{.156f,.001f,0x544b42}},sides);
            box({0,.051f,.039f},.029f,.028f,.006f,ivory);
            box({0,.157f,.031f},.012f,.002f,.004f,0x1d1c1b);
            break;
        case LooseItems::Can:
            turned({{0,.001f,metal},{0,.029f,metal},{.008f,.036f,metal},
                {.035f,.036f,col},{.041f,.036f,ivory},{.052f,.036f,col},
                {.059f,.036f,ivory},{.115f,.036f,col},{.125f,.031f,metal},
                {.13f,.032f,metal},{.13f,.001f,0x85857c}},sides);
            box({0,.131f,.011f},.018f,.002f,.02f,0x363937);
            box({0,.131f,-.008f},.012f,.003f,.019f,metal);
            break;
        case LooseItems::Leaflet:
        case LooseItems::Cardboard:{
            bool paper=a.type==LooseItems::Leaflet;
            float u=paper?.064f:.169f,v=paper?.042f:.133f;
            float h=paper?.006f:.013f;
            if(!paper&&nearView){
                // A collapsed box has two offset liners and an exposed
                // corrugated edge. Keep them inside the contact circle.
                box({-.004f,.001f,.004f},.321f,.004f,.252f,tone(col,.69f));
                box({.003f,.009f,0},.322f,.004f,.254f,tone(col,1.17f));
                for(int i=0;i<24;i++){
                    float l=-.152f+i*.0125f,r=l+.0125f;
                    float y0=i%2?.005f:.009f,y1=.014f-y0;
                    quad({l,y0,-.121f},{r,y1,-.121f},{r,y1,-.105f},{l,y0,-.105f},
                         tone(col,i%2?1.26f:.82f));
                }
                box({0,.005f,.01f},.315f,.004f,.225f,tone(col,.52f));
            }else box({0,.001f,0},u*1.89f,h*.92f,v*1.93f,tone(col,.78f));
            // Bent flap and exposed fibre along the torn edge.
            for(int i=-2;i<2;++i){
                float r=i*.5f*v,t=r+.5f*v;
                float left=-u+((i&1)?.07f:0)*u;
                float high=(i==1?2.6f:i==0?1.5f:1.f)*h;
                quad({left,h,r},{u,h,r},{u*.94f,high,t},{-u,high,t},tone(col,1+.035f*i));
                quad({-u,high,t},{u*.94f,high,t},{u,h,r},{left,h,r},tone(col,.67f));
            }
            if(nearView)for(int i=0;i<4;++i)
                box({u*.13f,h+.0005f,v*(-.76f+i*.17f)},u*(i==2?.57f:1.1f),.001f,.003f,
                    paper?0x746d67:0x755139);
            break;
        }
        case LooseItems::Broom:
            box({0,.009f,-.064f},.018f,.021f,.738f,0x988151);
            box({0,.007f,-.381f},.023f,.025f,.116f,0x59775a);
            box({0,.003f,.233f},.184f,.039f,.055f,0x558078);
            box({0,.01f,.268f},.193f,.032f,.022f,0xddbc63);
            if(nearView){
                // Worn lacquer and a collar below the rubber grip.
                box({0,.015f,-.263f},.022f,.018f,.015f,0xb79c67);
                box({0,.015f,-.306f},.021f,.018f,.016f,0x37594a);
                box({0,.017f,-.104f},.012f,.014f,.074f,0xc2aa7d);
                box({0,.017f,.191f},.025f,.019f,.04f,0x68725a);
                for(float x:{-.066f,.066f})box({x,.042f,.232f},.012f,.004f,.011f,0x9a9b8d);
            }
            for(int i=-6;i<=6;++i){
                float x=i*.014f;
                float length=.148f+.012f*sinf(i*4.f);
                box({x,.002f,.275f+length*.5f},.013f,.025f,length,tone(col,i%3?.97f:.77f));
                if(nearView){
                    float z=.275f+length;
                    quad({x-.006f,.027f,z-.068f},{x+.006f,.027f,z-.068f},
                        {x*1.19f+.004f,.003f,z+.009f},{x*1.19f-.004f,.003f,z+.009f},
                        tone(col,i%2?1.13f:.91f));
                }
            }
            break;
        }
    }
};
}

void LooseItems::draw(const World& w,Batch& mesh,V eye)const{
    for(auto& a:items){
        float d=dot(eye-a.p,eye-a.p);
        float range=a.radius>.1f?28.f:15.f;
        if(d<=range*range)Prop(w,mesh,a).build(d<8*8);
    }
}
}
