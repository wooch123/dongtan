#include "estate.hpp"
#include "streets.hpp"
#include "portal.hpp"
#include "stonegate.hpp"

namespace village::mobility {
namespace {
// Fit the paved portion to a gentle crossfall. Blend back into the hill
// outside the line of the retaining wall. Land batches already exist here.
void levelPark(World& w){
    auto smooth=[](float t){t=clamp(t,0.f,1.f);return t*t*(3-2*t);};
    const float datum=w.ground({110,10});
    auto sample=[&](int x,int z)->float&{return w.terrain[(320+z/2)*641+320+x/2];};
    for(int z=0;z<=40;z+=2)for(int x=106;x<=170;x+=2){
        float weight=smooth((x-106)/5.f)*smooth((170-x)/14.f)*
                     smooth(z/10.f)*smooth((40-z)/8.f);
        float target=datum+.018f*(x-110)+.006f*(z-10);
        float& y=sample(x,z);
        y+=(target-y)*weight;
    }
    for(auto& [key,b]:w.batches)if(b.detail==0&&b.center.x>70&&b.center.x<208&&fabsf(b.center.z)<76){
        for(auto& a:b.vert){
            int x=int(a.p.x),z=int(a.p.z);
            if(x<104||x>172||z< -2||z>42||(a.color>>24)!=Ground)continue;
            a.p.y=sample(x,z);
            a.n=P{sample(x-2,z)-sample(x+2,z),4,sample(x,z-2)-sample(x,z+2)}.unit();
        }
    }
}

}
vector<Link> drives(const World& w){
    vector<Link> links;
    for(int id:entries){
        auto e=entrance(w,id);
        links.push_back({e.at(8),e.at(e.length)});
    }
    // Connect the three short mapped spurs. The intermediate control
    // points are a proposed internal road layout, not surveyed roads.
    V west=links[1].b+V{0,-14},north=links[0].b+V{2,-25};
    V south=north+V{7,-63},bend=links[2].b+V{-33,-2};
    links.insert(links.end(),{{links[0].b,north},{links[1].b,west},{north,west},
                              {north,south},{links[2].b,bend},{bend,south}});
    return links;
}
namespace {
void clearPreviewDrives(World& w,const vector<Link>& links){
    // Some synthetic blocks span a spur. Test the whole rectangle, not
    // just its centre. Do not mutate the local footprint layer.
    for(auto& f:w.data)if(f.type=='B'&&buildings::role(f)==buildings::Role::Apartment){
        auto [lo,hi]=std::pair(f.pts[0],f.pts[0]);
        for(V p:f.pts){lo={min(lo.x,p.x),min(lo.z,p.z)};hi={max(hi.x,p.x),max(hi.z,p.z)};}
        auto overlaps=[&](V shift){
            V centre=(lo+hi)*.5f+shift,half=(hi-lo)*.5f;
            for(auto& s:links){
                V axis=(s.b-s.a).unit(),normal=axis.left();
                if(fabsf(dot(centre-s.a,normal))>6.9f+half.x*fabsf(normal.x)+half.z*fabsf(normal.z))continue;
                if(fabsf(dot(centre-(s.a+s.b)*.5f,axis))>(s.b-s.a).len()*.5f+6.9f+half.x*fabsf(axis.x)+half.z*fabsf(axis.z))continue;
                return true;
            }
            return false;
        };
        if(!overlaps({}))continue;
        auto free=[&](V shift){
            if(overlaps(shift))return false;
            V a=lo+shift-V{2,2},b=hi+shift+V{2,2};
            for(auto& g:w.data)if(g.type=='B'&& &g!=&f){
                V l=g.pts[0],h=l;
                for(V t:g.pts){l={min(l.x,t.x),min(l.z,t.z)};h={max(h.x,t.x),max(h.z,t.z)};}
                if(h.x>=a.x&&l.x<=b.x&&h.z>=a.z&&l.z<=b.z)return false;
            }
            for(float z=a.z;z<=b.z;z+=1)for(float x=a.x;x<=b.x;x+=1)
                if(w.pixel({x,z}).asphalt)return false;
            return true;
        };
        bool done=false;
        for(float d=2;d<=110&&!done;d+=2)for(int i=0;i<24;i++){
            V move=dir(pi*i/12)*d;
            if(!free(move))continue;
            for(auto& pt:f.pts)pt=pt+move;
            done=true;break;
        }
    }
}
constexpr Paint zinc(0x898e90,Steel),ink(0x303735,Steel),stone(0x81796e,Granite);
void portal(World& w,Entrance e,bool automated){
    auto at=[&](float x,float z){return e.at(z,x);};
    const V u=e.axis.left(),v=e.axis;
    const float y=w.ground(at(0,21));
    if(automated)stoneGate(w,e);
    w.select(at(0,21),1);
    auto fixture=[&](float x,float z,float width,float depth,float top,Paint mat){
        V p=at(x,z);
        float bottom=w.ground(p)-.065f;
        w.box(p,u,width,depth,bottom,y+top-bottom,mat);
        w.solid(p,u,width,depth);
        w.roadMask(p,p,width*.37f,2,1.28f);
    };
    // Gatehouse sits on a traffic island between open 3.14 m lanes.
    fixture(0,21,1.42f,9.1f,.17f,stone);
    w.box(at(0,22),u,1.37f,3.22f,y+.17f,.96f,{0xb2ada2,Panels});
    w.box(at(0,22),u,1.32f,3.15f,y+1.13f,1.41f,{0x324046,Glass});
    for(float h:{1.1f,2.15f,2.5f})w.box(at(0,22),u,1.37f,3.25f,y+h,.068f,ink);
    for(float s:{-1.f,1.f}){
        for(int i=-2;i<=2;i++)w.box(at(.655f*s,22+.78f*i),u,.065f,.065f,y+1.1f,1.5f,ink);
        float x=s*4.31f;
        fixture(x,21.3f,.76f,1.44f,4.46f,stone);
        w.box(at(x,21.3f),u,.81f,1.5f,y+.46f,.082f,ink);
        for(int i=-2;i<=2;i++)w.box(at(x+i*.132f,20.56f),u,.072f,.067f,y+.63f,3.69f,{0x7e563b,Wood});
        w.box(at(x,20.5f),u,.47f,.085f,y+3.31f,.058f,{0xfbe2ba,Illuminated});
        // Plate reader, contactless terminal and vertical, open barrier.
        float z=21+s*3.34f;
        V p=at(s*.445f,z);
        w.box(p,v,.48f,.37f,y+.17f,1.06f,{0xd48635,CarPaint});
        w.box(p,v,.51f,.39f,y+1.18f,.124f,ink);
        w.box(p+u*(.2f*s),v,.305f,.044f,y+.68f,.32f,ink);
        w.box(p+u*(.226f*s),v,.217f,.025f,y+.81f,.137f,{0x87c1be,Illuminated});
        if(automated){
            // The moving arm is instanced at the pivot. A detector loop
            // and card reader face the driver beside each stop bar.
            V pivot=p+u*(s*.09f);
            w.box(pivot,v,.236f,.196f,y+1.098f,.221f,ink);
            w.pole({pivot-v*.146f,y+1.21f},{pivot+v*.146f,y+1.21f},.085f,zinc,10);
            V centre=at(s*2.23f,z+s*3.47f);
            for(float side:{-1.f,1.f}){
                V b=centre+u*(side*.818f);
                w.marking(b-v*.65f,b+v*.65f,.033f,0x363436);
                b=centre+v*(side*.65f);
                w.marking(b-u*.818f,b+u*.818f,.033f,0x363436);
            }
            V sensor=at(s*3.93f,z);
            float ground=w.ground(sensor);
            w.pole({sensor,ground},{sensor,ground+.74f},.054f,ink);
            w.box(sensor,v,.123f,.126f,ground+.5f,.166f,{0xf1b043,CarPaint});
            w.box(sensor-u*(s*.065f),v,.08f,.013f,ground+.534f,.084f,{0x36302e,Glass});
            w.block(sensor,sensor,.074f);
        }else for(int k=0;k<10;k++)w.box(p+u*(s*.09f),v,.113f,.076f,y+1.3f+.27f*k,.27f,
                                         {k%2?0xe7e5deu:0xc03c2bu,CarPaint});
        V eye=p+v*(s*.75f);
        w.pole({eye,y+.155f},{eye,y+1.37f},.046f,ink);
        w.box(eye,v,.436f,.209f,y+1.32f,.182f,zinc);
        w.box(eye+v*(.22f*s),v,.018f,.169f,y+1.326f,.147f,ink);
        w.pole({eye+v*(s*.231f),y+1.402f},{eye+v*(s*.251f),y+1.402f},.052f,{0x33434a,Glass},10);
        for(int k=0;k<9;k++){
            V p=at(s*4.f,14.f+k*1.97f);
            float g=w.ground(p);
            w.box(p,v,1.955f,.14f,g-.04f,.15f,{0xb5b1a3,Granite});
            if(k%2||k==4)continue;
            w.pole({p,g+.1f},{p,g+.85f},.073f,ink,8);
            w.pole({p,g+.68f},{p,g+.738f},.075f,{0xd5b36f,CarPaint},8);
            w.block(p,p,.075f);
        }
        for(float side:{-1.f,1.f}){
            V q=at(s*2.25f,21.3f+side*1.77f);
            w.box(q,u,.82f,.115f,y+3.97f,.36f,ink);
            if(!automated||s!=side)
                w.box(q+v*(side*.066f),u,.53f,.037f,y+4.11f,.069f,{s==side?0x62dc94u:0xff5c46u,Illuminated});
        }
        arrow(w,at(s*2.23f,21+s*6.f),v*(-s),0,true,.61f);
        w.marking(at(s*.89f,21+4.6f*s),at(s*3.78f,21+4.6f*s),.225f);
        w.marking(at(s*3.81f,14),at(s*3.81f,e.length-2),.1f,0xe8ac40);
        w.box(at(2.4f*s,21.3f),u,2.6f,.18f,y+4.335f,.06f,{0xffe7c1,Illuminated});
    }
    w.box(at(0,22),u,1.63f,3.54f,y+2.55f,.17f,ink);
    if(automated){
        // Recess the signal rack behind the masonry, clear of the booms.
        for(float s:{-1.f,1.f}){
            w.box(at(0,21.3f+1.77f*s),u,8.79f,.14f,y+4.18f,.135f,ink);
            w.box(at(4.31f*s,21.3f),v,3.73f,.18f,y+4.305f,.151f,ink);
            w.box(at(2.25f*s,21.3f),v,3.56f,.122f,y+4.223f,.109f,ink);
            w.box(at(2.25f*s,21.3f),u,4.36f,.21f,y+4.39f,.118f,ink);
            for(float side:{-1.f,1.f})w.box(at(2.25f*s,21.3f+1.77f*side),u,.063f,.078f,y+4.12f,.12f,ink);
        }
    }else{
        w.box(at(0,21.3f),u,11.71f,3.42f,y+4.38f,.36f,{0x484749,Steel});
        w.box(at(0,21.3f),u,11.8f,3.51f,y+4.68f,.114f,{0xb09e80,Steel});
    }
    w.light({at(0,21.3f),y+4.22f},8,6,{1,.79f,.58f});
    // Raised crossing, short yield bars and side ramps.
    for(int i=-5;i<=5;i++)w.marking(at(i*.69f,10.26f),at(i*.69f,12.53f),.356f);
    w.marking(at(-3.54f,13.14f),at(3.54f,13.14f),.105f,0xf3d58e);
}
}
void prepareEstates(World& w){
    levelPark(w);
    const auto links=drives(w);
    if(!w.localBuildings)clearPreviewDrives(w,links);
    // Round the northwest corner at the first residential parking row.
    // The straight masks alone leave a notch under the inside rear tyre.
    const auto& inner=links[3];
    V west=(links[5].b-inner.b).unit();
    V approach=(inner.a-inner.b).unit();
    w.roadMask(inner.b+approach*5,inner.b+west*5,2.77f,0,.39f);
    for(size_t i=0;i<links.size();i++){
        auto [a,b]=links[i];
        float radius=i<3?3.92f:3.18f;
        w.roadMask(a,b,radius,0,.38f);
        w.roadMask(a,b,radius+2.08f,3,.43f);
        if(i<3)continue;
        V u=(b-a).unit();
        if((a-b).len()>17)w.marking(a+u*4,b-u*4,.101f,0xeab142,4.1f);
    }
}
void estateGates(World& w){
    sideGate(w,entrance(w,1476));
    for(int id:entries)portal(w,entrance(w,id),id==Portal::id);
    boomMesh(w);
}

void gardenEdges(World& w){
    // Plant only within unused verges. Respect every paving and access
    // mask, including the lobby paths painted after road generation.
    auto state=w.rng;
    auto links=drives(w);
    for(size_t i=0;i<links.size();i++){
        auto [a,b]=links[i];
        V u=(b-a).unit();
        bool entry=i<std::size(entries);
        float length=(b-a).len();
        for(float side:{-1.f,1.f}){
            V v=u.left()*side;
            for(int j=0;;j++){
                float d=7.f+9.6f*j+(side>0?1.3f:0);
                if(d>length-4)break;
                V p=a+u*d+v*(entry?7.44f:6.76f);
                bool available=w.validSpawn(p)&&w.clear(p,2.45f);
                for(float x:{-2.28f,0.f,2.28f})for(float z:{-.91f,.91f}){
                    auto m=w.pixel(p+u*x+v*z);
                    if(m.path||m.asphalt)available=false;
                }
                if(!available)continue;
                w.rng.seed(unsigned(371*i+27*j+(side>0?95:32)));
                w.tree(p,w.rand(6.3f,8.7f));
                V edge=p-v*.83f;
                w.landscaping(edge-u*1.9f,edge+u*2.02f,.56f,.736f,true);
                w.select(p,1);
                for(int k=-2;k<=2;k++){
                    V q=edge+u*(k*.944f)-v*.416f;
                    w.box(q,u,.939f,.143f,w.ground(q)-.095f,.286f,stone);
                }
                w.block(edge-u*2.11f,edge+u*2.11f,.46f);
                V lamp=edge+u*2.153f;
                float y=w.ground(lamp);
                w.box(lamp,u,.157f,.175f,y-.035f,.68f,ink);
                w.box(lamp,u,.142f,.16f,y+.634f,.163f,{0xffe9bd,Illuminated});
                w.box(lamp,u,.19f,.191f,y+.785f,.043f,ink);
            }
        }
    }
    w.rng=state;
}
}
