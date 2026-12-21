#include "elevations.hpp"
#include "townhall.hpp"
#include "jiseong.hpp"
#include "south.hpp"
#include "square.hpp"
#include "landmarks.hpp"
#include "streetwall.hpp"
#include "station.hpp"
#include "../buildings.hpp"

namespace village::places {
float Elevation::slab(int floor)const{
    if(floor<=1)return 0;
    const int n=floor-2;
    if(!retail)return first+n*(levels>=16?2.99f:3.35f);
    int shopRows=min(n,retail-1);
    int transition=min(n-shopRows,base-retail);
    return first+shopRows*3.63f+transition*(deck?3.16f:3.02f)
           +(n-shopRows-transition)*(hotel?3.21f:3.02f);
}

Elevation elevation(const Feature& f,bool shops){
    const auto* b=record(f);
    bool mixed=buildings::role(f)==buildings::Role::Mixed;
    bool hotel=b&&b->form==Form::Hotel;
    bool office=b&&b->form==Form::Office;
    int levels=max(1,f.levels);
    int base=b&&b->base?b->base:mixed?(f.id==1||f.id==4?4:3):levels;
    int retail=b&&b->retail?b->retail:shops?base:0;
    return {base,retail,levels,(hotel||office)&&base>retail,hotel,office,shops?4.81f:3.65f};
}

size_t frontage(const World& w,const Feature& f,V normal){
    float best=-1e6f;
    size_t edge=f.pts.size();
    for(size_t i=0;i<f.pts.size();++i){
        V a=f.pts[i],b=f.pts[(i+1)%f.pts.size()],v=-(b-a).unit().left();
        float width=(b-a).len();
        if(width<(normal.len()?3.f:5.6f))continue;
        V p=(a+b)*.5f;
        float score=0;
        if(normal.len()){
            float match=dot(v,normal);
            if(match<.88f)continue;
            score=match;
        }else{
            // The shared hotel lobby is around the corner from the eastern
            // run of restaurants. Do not create a direct door to floor 2.
            if(f.name=="104-6"&&v.z>-.88f)continue;
            if((f.name=="106-6"||f.name=="107-2")&&v.z<.88f)continue;
            // Wayfinding boards need a usable walkway, even when the actual
            // position of a building's main entrance has not been published.
            score=min(width,26.f)*.24f;
            if(w.pixel(p+v*1.6f).asphalt)score-=20;
            float street=48.f;
            for(const auto& road:w.data)if(road.type=='R')
                for(size_t j=1;j<road.pts.size();++j){
                    V d=nearest(p,road.pts[j-1],road.pts[j])-p;
                    if(dot(d,v)>0)street=min(street,d.len()-road.width*.5f);
                }
            score-=fabsf(street-4);
        }
        if(score>best){edge=i;best=score;}
    }
    return edge;
}

namespace {
// Ear clipping keeps roofs over a concave arcade out of its recessed entry.
void roof(World& w,vector<V> p,float y){
    constexpr Paint stone{0x888a86,Granite};
    while(p.size()>=3){
        bool found=false;
        for(size_t i=0;i<p.size();++i){
            size_t prev=(i+p.size()-1)%p.size(),next=(i+1)%p.size();
            V a=p[prev],b=p[i],c=p[next];
            if(cross(b-a,c-b)<0)continue;
            bool inside=false;
            for(size_t j=0;j<p.size();++j){
                if(j==prev||j==i||j==next)continue;
                V d=p[j];
                if(cross(b-a,d-a)>=0&&cross(c-b,d-b)>=0&&cross(a-c,d-c)>=0){
                    inside=true;break;
                }
            }
            if(inside)continue;
            w.tri({a,y},{b,y},{c,y},stone);
            p.erase(p.begin()+i);
            found=true;break;
        }
        if(!found)break;
    }
}

void louvres(World& w,V p,V u,float width,float bottom,float top){
    V v=-u.left();
    w.face(p,u,width,bottom,top-bottom,{0x333a3f,Grate});
    int count=max(1,int(width/4));
    for(int j=0;j<=count;j++)
        w.box(p+u*(width*(float(j)/count-.5f)),u,.24f,.38f,bottom,top-bottom,{0x696e71,Panels});
    w.box(p+v*.12f,u,width,.31f,bottom,.49f,{0x898d8c,Panels});
    w.select(p,1);
    for(int j=1;j<=8;++j){
        float h=bottom+.48f+j*(top-bottom-.54f)/9;
        w.box(p+v*.11f,u,width,.19f,h,.075f,{0x9b9d99,Steel});
    }
    w.select(p);
}
}

void upperWalls(World& w,const Feature& f,const Elevation& e,V centre,float y,uint32_t color){
    float ledge=y+e.slab(e.base+1);
    const bool highvill=f.name=="106-6"&&e.office&&e.retail==2&&e.base==2&&e.levels==26;
    bool inset=!highvill&&e.base<e.levels&&(e.office||e.hotel);
    bool valley=f.name=="107-2"&&e.levels==9&&e.base==9;
    // Scale toward the centre only inside the polygon kernel. This keeps
    // the new tower silhouette on the same lot as its collision footprint.
    V prev=f.pts.back();
    for(V p:f.pts){
        if(cross(p-prev,centre-prev)<=0){inset=false;valley=false;}
        prev=p;
    }
    vector<V> upper=f.pts;
    if(valley){
        // WB reports equal areas on floors 2..5, then three smaller plates.
        // Setbacks change no ground footprint, collision, or floor heights.
        struct Tier {int lo,hi;uint32_t colour;};
        for(Tier t: {Tier{2,5,0x88776c},Tier{6,7,0x566470},Tier{8,8,0x73685e},Tier{9,9,0x595b60}}){
            for(size_t j=0;j<upper.size();++j)
                upper[j]=centre+(f.pts[j]-centre)*valleyScale(t.lo);
            float low=y+e.slab(t.lo),top=y+e.slab(t.hi+1);
            for(size_t j=0;j<upper.size();++j){
                V a=upper[j],b=upper[(j+1)%upper.size()],p=(a+b)*.5f;
                w.select(p);
                if(t.lo!=2||!squareUpper(w,f,p,(b-a).unit(),(b-a).len(),y,e))
                    w.wallSkin(f.id,p,(b-a).unit(),(b-a).len(),top-low,low,t.hi-t.lo+1,Facade,t.colour);
                valleyStep(w,a,b,top,t.hi==9);
            }
            w.select(centre);
            roof(w,upper,top);
        }
        Feature cap=f;
        cap.pts=std::move(upper);
        roofPlant(w,cap,centre,ledge);
        return;
    }
    if(inset)for(auto& p:upper)p=centre+(p-centre)*(e.hotel?.74f:.83f);
    for(size_t k=0;k<f.pts.size();++k){
        size_t next=(k+1)%f.pts.size();
        V a=f.pts[k],b=f.pts[next],p=(a+b)*.5f,u=(b-a).unit();
        float width=(b-a).len();
        if(width<.02f)continue;
        w.select(p);
        int retail=max(1,e.retail);
        const bool special=townhall::elevation(w,f,k,width,ledge)||
                           station::matches(w,f,k)||landmarkWall(w,f,p,u,width,y,e)||
                           streetWall(w,f,centre,p,u,width,y,e);
        if(!special&&f.name=="104-6"&&e.base==9&&e.levels==9)
            primeUpper(w,f,e,k,p,u,width,y);
        else if(highvill){
            // The shop headers and dressed piers share this row. Generic
            // projecting fins would split the lettering into fragments.
            w.quad({a,y+e.first},{b,y+e.first},{b,ledge},{a,ledge},
                   {color,Facade},float(max(1,int(roundf(width/4.05f)))),1);
        }
        else if(!special&&retail>1&&!squareUpper(w,f,p,u,width,y,e)){
            auto row=jiseong(w,f,u,width);
            float sill=row.id?row.soffit(w,a,u,y+e.first)-y:e.first;
            w.wallSkin(f.id,p,u,width,e.slab(retail+1)-sill,y+sill,retail-1,Facade,color);
        }
        if(highvill){
            highvillWall(w,e,p,u,width,y);
            continue;
        }
        if(!special&&e.deck){
            for(int j=retail+1;j<=e.base;++j){
                float low=y+e.slab(j),top=y+e.slab(j+1);
                if(e.hotel&&j==e.base)w.wallSkin(f.id,p,u,width,top-low,low,1,Facade,0x575355);
                else louvres(w,p,u,width,low,top);
            }
        }else if(!special&&e.base>retail){
            float low=y+e.slab(retail+1);
            w.wallSkin(f.id,p,u,width,ledge-low,low,e.base-retail,e.retail?Hotel:Tower,color);
        }
        w.select(p);
        if(k==7&&station::matches(w,f,k))continue;
        if(width>3)w.box(p,u,width,.31f,ledge-.27f,.63f,{0x9c9f9c,Steel});
        if(!(e.office||e.hotel)||e.levels<=e.base)continue;
        V l=upper[k],r=upper[next],q=(l+r)*.5f,v=-u.left();
        float top=y+e.slab(e.levels+1);
        float span=(r-l).len();
        w.select(q);
        w.wallSkin(f.id,q,u,span,top-ledge,ledge,e.levels-e.base,Hotel,e.hotel?0x615f60:0x78858b);
        w.box(q,u,span,.39f,top-.1f,.64f,{0xc4c7c8,Panels});
        // Projecting mullions break the long run into paired windows.
        if(span>5){
            int bays=max(1,int(roundf(span/2.4f)));
            for(int j=0;j<=bays;j+=e.hotel?4:3){
                V at=l+u*(span*j/bays)+v*.26f;
                w.box(at,u,.32f,.42f,ledge,top-ledge+.46f,{e.hotel?0x554b46u:0xc5c7c3u,Panels});
                w.box(at+v*.22f,u,.042f,.026f,ledge,top-ledge,{0xb5afa7,Steel});
            }
            if(e.hotel)w.box(q+v*.26f,u,span,.05f,top-.28f,.062f,{0xf7cb91,Illuminated});
        }
    }
    w.select(centre);
    if(inset||(!e.office&&!e.hotel))roof(w,f.pts,ledge);
    if(e.office||e.hotel){
        float top=y+e.slab(e.levels+1);
        roof(w,upper,top);
        Feature cap=f;
        cap.pts=std::move(upper);
        roofPlant(w,cap,centre,top);
    }else if(buildings::role(f)!=buildings::Role::Mixed)roofPlant(w,f,centre,ledge);
}

void lobby(World& w,V q,V u,float floor,const Front& front,const Block& b,bool valley,bool rightPier,bool compact){
    V v=-u.left();
    const Paint brass(b.form==Form::Office?0x96a9b1u:0xb59870u,Steel);
    const Paint ink(b.form==Form::Hotel?0x433a36u:0x242a30u,Steel);
    V centre=q+u*((front.left+front.right)*.5f);
    float span=front.right-front.left;
    // The directory owns a solid pier outside the glazing and door sweep.
    V pier=q+u*(rightPier?front.right+.78f:front.left-.78f);
    // City Plus has a narrow recessed entrance, not a full-width metal
    // marquee across the white service frontage. Keep all directory IDs.
    const float board=compact?.79f:1.f;
    if(compact){
        span=front.width+.44f;
        centre=q+u*front.centre;
    }
    w.select(q);
    w.box(pier+v*.105f,u,1.50f,.24f,floor-.12f,3.25f,compact?Paint(0x65504a,Granite):Paint(0x575047,Granite));
    w.box(pier+v*.24f,u,1.40f*board,.08f,floor+.54f,1.94f,ink);
    w.box(centre+v*.57f,u,span,.94f,floor+3.05f,.13f,ink);
    w.box(centre+v*1.04f,u,span,.038f,floor+3.05f,.125f,brass);
    // Water Valley's gold fascia in streetLobby replaces this title.
    if(!valley){
        w.box(centre+v*.37f,u,span*.95f,.08f,floor+3.41f,.70f,ink);
        plaque(w,centre+v*.417f,u,span*.925f,floor+3.43f,.66f,b.title);
    }
    w.select(q,1);
    for(float side:{-1.f,1.f}){
        w.box(pier+v*.28f+u*(side*.697f*board),u,.027f,.052f,floor+.54f,1.94f,brass);
        V strip=centre+u*(side*span*.29f);
        w.box(strip+v*.67f,u,span*.24f,.11f,floor+3.023f,.028f,{0xffd590,Illuminated});
    }
    // A recessed address strip below the directory and bronze jamb caps. The projecting lettering stays above the door head.
    w.box(pier+v*.244f,u,1.37f*board,.095f,floor+.23f,.26f,ink);
    plaque(w,pier+v*.298f,u,1.27f*board,floor+.252f,.213f,b.address);
    if(!compact)for(float side:{-1.f,1.f}){
        V end=centre+u*(side*(span*.5f-.075f));
        w.box(end+v*.226f,u,.086f,.088f,floor,3.05f,brass);
        w.box(end+v*.264f,u,.035f,.025f,floor+2.55f,.33f,{0xf8dbab,Illuminated});
    }
    if(b.directory.empty())return;
    float h=min(.235f,1.81f/b.directory.size());
    for(size_t j=0;j<b.directory.size();++j){
        float y=floor+2.41f-(j+1)*h;
        plaque(w,pier+v*.288f,u,1.32f*board,y,h-.011f,b.directory[j].label);
        w.box(pier+v*.288f,u,1.32f*board,.012f,y-.009f,.008f,brass);
    }
    w.box(pier+v*.29f,u,1.32f*board,.03f,floor+2.404f,.021f,{0xffca88,Illuminated});
    // A two-sided building marker, not a claim about a tenant's sign position.
    V blade=pier+v*1.03f;
    if(valley)w.select(q);
    w.box(blade,v,1.32f,.115f,floor+3.52f,.39f,ink);
    for(float side:{-1.f,1.f})
        plaque(w,blade+u*(side*(valley?.0795f:.062f)),-v*side,valley?1.216f:1.26f,
               floor+3.55f,.33f,b.title);
    for(float y:{3.58f,3.84f})w.box(pier+v*.23f,v,.55f,.08f,floor+y,.041f,brass);
}
}
