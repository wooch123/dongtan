#include "../world.hpp"
#include "portals.hpp"
#include "../mobility/streets.hpp"
#include "../mobility/mallramp.hpp"
namespace village {
// Each twig is anchored in the crown. Its orientation stays fixed while the viewer moves.
static void spray(World& w,P a,P b,float width,Paint mat,float roll){
    P d=(b-a).unit();
    P side=cross(d,fabsf(d.y)<.96f?P{0,1,0}:P{1,0,0}).unit();
    side=(side*cosf(roll)+cross(d,side)*sinf(roll))*(.5f*width);
    w.quad(b-side,b+side,a+side,a-side,mat,1,1);
}
void World::tree(V p,float h,bool pine,int lod){
    select(p,lod?0:1);
    float y=ground(p);
    if(p.len()<506)block(p,p,h*.023f);
    if(!lod)roadMask(p,p,h*.13f,2,h*.35f);
    uint32_t c=pine?choose({0x9fbeab,0x94a988,0x90a76f,0xbab77e}):choose({0xdbda90,0xbadaad,0xb5c973,0xe6d398,0xadd193});
    auto previous=rng;
    int species=pine?Fern:(rand()>.52f?Twig:Sprig);
    if(!lod&&!pine&&h>=6.2f&&p.len()<435){
        V u=dir(rand(0,2*pi));
        int type=rand()<((p.x>98||h>11)?.77f:.265f)?1:0;
        float breadth=h*rand(.92f,1.19f);
        Pose m;
        m.x={u*breadth,0};m.y={0,h,0};m.z={u.left()*(breadth*rand(.87f,1.11f)),0};
        m.p={p,y-.025f};m.shade=rand(.88f,1.11f);m.tint=rand(.855f,1.15f);
        grove.push_back({m,type*2});rng=previous;return;
    }
    Paint trunk(0x72573f,Bark);
    V lean=dir(rand(0,pi*2))*h*rand(.012f,.071f);
    auto stem=[&](float t){return P{p+lean*(t*t),y+t*h};};
    pole({p,y-.19f},stem(.44f),h*.023f,trunk,lod?5:9,.69f);
    pole(stem(.43f),stem(.93f),h*.0165f,trunk,lod?4:7,.125f);
    float phase=rand(0,2*pi);
    int limbs=lod?8:(pine?18:13);
    for(int i=0;i<limbs;i++){
        float a=phase+2.39996f*i+rand(-.17f,.17f),t=float(i)/limbs;
        V u=dir(a);
        float reach=(pine?.231f*(1-.78f*t):.218f*(1-.55f*t*t))*rand(.70f,1.24f);
        P root=stem((pine?.245f:.316f)+t*(pine?.607f:.477f));
        P end=root+P(u*reach*h,h*(pine?rand(.025f,.114f):rand(.117f,.214f)*(1-.45f*t)));
        pole(root,end,h*(.0108f-.006f*t),trunk,lod?3:5,.24f);
        int forks=lod?1:5;
        for(int j=0;j<forks;j++){
            V dir2=dir(a+rand(-1.37f,1.37f));
            P branch=root+(end-root)*(.45f+.155f*j);
            P q=lod?end:branch+P(dir2*h*rand(.033f,.125f),h*(pine?rand(-.032f,.069f):rand(.025f,.128f)));
            if(!lod)pole(branch,q,h*.0039f,trunk,3,.23f);
            int count=lod?12:(pine?5:9);
            for(int n=0;n<count;n++){
                float size=h*(lod?rand(.155f,.298f):rand(.066f,.163f))*(pine?1-.37f*t:1);
                V toward=dir(rand(0,2*pi))+(lod?V{}:dir2*.6f);
                P out=P(toward,rand(-.62f,1.12f)+t*.44f).unit()*size;
                P base=q-out*(lod?.32f:.117f);
                spray(*this,base,base+out,size*rand(.78f,1.14f),Paint(c,species),rand(-1.55f,1.55f));
            }
        }
    }
    rng=previous;
}
void World::crowns(){
    struct Limb{P p,n;};
    struct Tip{P base,growth,round;};
    for(int type=0;type<2;type++)for(int lod=0;lod<2;lod++){
        std::ifstream in("assets/crown"+std::to_string(type)+std::to_string(lod)+".bin",std::ios::binary);
        uint32_t nv=0,ni=0,nt=0;
        in.read((char*)&nv,4);in.read((char*)&ni,4);in.read((char*)&nt,4);
        if(!in||!ni||ni>240000||nv>100000||nt>20000)throw std::runtime_error("Invalid tree geometry");
        auto& mesh=batches[templatesBase+type*2+lod];mesh.detail=10;
        vector<Limb> limbs(nv);vector<Tip> tips(nt);mesh.idx.resize(ni);
        in.read((char*)limbs.data(),nv*sizeof(Limb));
        in.read((char*)mesh.idx.data(),ni*4);
        in.read((char*)tips.data(),nt*sizeof(Tip));
        if(!in||*max_element(mesh.idx.begin(),mesh.idx.end())>=nv)throw std::runtime_error("Incomplete tree");
        for(auto& l:limbs){
            V uv{(l.p.x+l.p.z*.43f)*11,l.p.y*9};
            mesh.vert.push_back({l.p,l.n,uv,Paint(0x6d5844,Bark).code()});
        }
        active=&mesh;
        for(auto& tip:tips){
            float a=rand(0,2*pi),span=lod?rand(.129f,.194f):rand(.039f,.075f);
            V d=dir(a);
            for(int k=0;k<(lod?2:1);k++){
                P growth=(tip.growth*.67f+tip.round*.43f+P{d*(k?1.f:-1.f),rand(-.46f,1.03f)}).unit();
                P root=tip.base-growth*(span*.081f);
                Paint color(choose({0xc5d092,0xd2ca8c,0xc2c990,0xb9ce99,0xded689}),type?37:36);
                spray(*this,root,root+growth*span,span*rand(.84f,1.19f),color,rand(-pi,pi));
                // A card's lighting normal follows the crown instead of the flat card.
                for(size_t j=mesh.vert.size()-4;j<mesh.vert.size();j++){
                    auto& v=mesh.vert[j];v.n=(tip.round*.75f+v.n*.23f+growth*.32f+P{0,.12f,0}).unit();
                }
            }
        }
    }
}
static void bush(World& w,V p,float height,int count){
    P root{p,w.ground(p)-.07f};
    for(int i=0;i<count;i++){
        V v=dir(i*2.4f)*w.rand(.025f,.62f);
        P a=root+P{v*height*.28f,0};
        spray(w,a,a+P(v,w.rand(.59f,1.23f))*height,height*.88f,
            {w.choose({0xb5bf71,0xacc173,0xc0c584}),Sprig},w.rand(-1.38f,1.38f));
    }
}

namespace {
struct PlantingClearance {
    const Feature *roads[3];
    V crossing{},axis{};
    places::DriveStrip star,spes,town,triumph;
    explicit PlantingClearance(const World& w):roads{&w.find(1274),&w.find(1269),&w.find(1476)},
        star(w,2,places::Reveal::Star),spes(w,4,places::Reveal::Spes),town(w,18,places::Reveal::STown),
        triumph(w,9,places::Reveal::Triumph){
        const auto& market=w.find(1081).pts;
        axis=(market.back()-market[market.size()-2]).unit();
        crossing=market.back()-axis*13.92f;
    }
    bool starDrive(V p)const{return star.covers(p,1.03f);}
    bool northDrive(V p)const{
        return spes.covers(p,1.03f)||town.covers(p,1.03f)||triumph.covers(p,1.03f);
    }
    bool reserved(V p,bool hedge=false)const{
        if(!hedge&&p.x>=113&&p.x<=157&&p.z>=12&&p.z<=31)return true;
        for(auto road:roads)if(road->type=='R'){
            for(size_t i=1;i<road->pts.size();++i){
                V a=road->pts[i-1],d=road->pts[i]-a,u=d.unit();
                float along=dot(p-a,u);
                if(along>=6.f&&along<=d.len()&&fabsf(cross(u,p-a))<=5.7f)return true;
            }
        }
        return false;
    }
};
}
void World::landscaping(V a,V b,float spacing,float height,bool hedge){
    const PlantingClearance clearance(*this);
    const mobility::mallramp::Mouth mall(*this);
    const places::DriveStrip paragon(*this,43,places::Reveal::ParagonOut),
                             weaver(*this,58,places::Reveal::WeaverFront);
    const places::DriveStrip geoseong(*this,5,places::Reveal::Geoseong),
                             dnc(*this,11,places::Reveal::DNC),cheon(*this,19,places::Reveal::Cheonnyeon),
                             sky(*this,26,places::Reveal::Skyview);
    const places::DriveStrip bandal(*this,25,places::Reveal::Bandal);
    V u=(b-a).unit();
    for(float s=0;s<(b-a).len();s+=spacing){
        V p=a+u*s;
        if(!hedge)p=mall.setback(p,false);
        if(clearance.reserved(p,hedge)||!clear(p,.57f))continue;
        if(hedge&&clearance.starDrive(p))continue;
        if(hedge){select(p,1);bush(*this,p,height*rand(.84f,1.16f),27);roadMask(p,p,.43f,2,1.72f);}
        else{
            // Keep the whole tree pit clear of boarding passengers. Move a tree
            // parallel to the street within its own spacing interval, if possible.
            auto nearStop=[&](V q){
                namespace bay=mobility::busBay;
                if(q.x>bay::guideX-1&&q.x<bay::center.x)
                    for(float d:bay::doors)
                        if(fabsf(q.z-bay::doorZ(d))<bay::halfClearance+.91f)return true;
                for(const auto& f:data)if(f.type=='S'&&(q-f.pts[0]).len()<3.6f)return true;
                return false;
            };
            if(clearance.starDrive(p)){
                // Move the one affected station along its own row. Keep
                // height, species and all subsequent random draws in order.
                V q=p+u*((dot(u,clearance.star.u)>0?1.f:-1.f)*spacing*.48f);
                if(clearance.starDrive(q)||clearance.reserved(q)||nearStop(q)||
                   !pixel(q).path||pixel(q).asphalt||!clear(q,1.06f))continue;
                p=q;
            }
            if(nearStop(p)){
                for(float side:{1.f,-1.f}){
                    V candidate=p+u*(side*min(3.8f,spacing*.44f));
                    if(!clearance.reserved(candidate)&&!clearance.starDrive(candidate)&&!nearStop(candidate)&&pixel(candidate).path&&!pixel(candidate).asphalt&&clear(candidate,1.f)){
                        p=candidate;
                        break;
                    }
                }
                if(nearStop(p))continue;
            }
            // The west brace of the tree beside Skyview used to cross
            // the pedestrian line. Keep the tree inside the kerb.
            if(sky.covers(p,1.57f)){
                V q=p-sky.u.left()*.48f;
                if(pixel(q).path&&!pixel(q).asphalt&&clear(q,.91f)&&!nearStop(q)&&!clearance.reserved(q))p=q;
            }
            // The two adjacent entrances open toward opposite ends of
            // their walls. Move their supports away from one another.
            if(geoseong.covers(p,1.1f)||dnc.covers(p,1.1f)||cheon.covers(p,1.1f)){
                V q=geoseong.covers(p,1.1f)?p-geoseong.u*3.7f:
                    dnc.covers(p,1.1f)?p-dnc.u*3.8f:p+cheon.u*3.95f;
                if(!nearStop(q)&&!clearance.reserved(q)&&!geoseong.covers(q,1.1f)&&
                   !dnc.covers(q,1.1f)&&!cheon.covers(q,1.1f)&&pixel(q).path&&
                   !pixel(q).asphalt&&clear(q,1.11f))p=q;
                else{rng.discard(2);continue;}
            }
            if(paragon.covers(p,1.1f)||weaver.covers(p,1.1f)){
                V q=paragon.covers(p,1.1f)?p+paragon.u*5.17f:p+weaver.u*6.16f;
                if(!nearStop(q)&&!clearance.reserved(q)&&!paragon.covers(q,1.1f)&&
                   !weaver.covers(q,1.1f)&&pixel(q).path&&!pixel(q).asphalt&&clear(q,1.16f))p=q;
                else{rng.discard(2);continue;}
            }
            if(bandal.covers(p,1.04f)){
                V q=p+bandal.u*2.634f;
                if(!nearStop(q)&&!clearance.reserved(q)&&!bandal.covers(q,1.04f)&&
                   pixel(q).path&&!pixel(q).asphalt&&clear(q,1.11f))p=q;
                else{rng.discard(2);continue;}
            }
            if(clearance.northDrive(p)){
                // Stay on the same pavement. Move away from the closest
                // garage centre and keep the grate out of the adjacent drive.
                // Spes and Triumph meet just behind the two openings.
                // Move their trees apart, not towards that common edge.
                V away=clearance.spes.covers(p,1.03f)?-clearance.spes.u:
                       clearance.triumph.covers(p,1.03f)?clearance.triumph.u:clearance.town.u;
                bool moved=false;
                // At S Town the footway extends beyond the jamb. Keep the
                // near stake clear of the full last stride, too.
                const bool town=clearance.town.covers(p,1.03f);
                for(float d:{4.6f,6.62f,6.9f}){
                    if(town&&d<6.9f)continue;
                    V q=p+away*d;
                    if(clearance.northDrive(q)||clearance.reserved(q)||nearStop(q)||
                       !pixel(q).path||pixel(q).asphalt||!clear(q,1.12f))continue;
                    p=q;
                    moved=true;
                    break;
                }
                if(!moved){rng.discard(2);continue;}
            }
            // The Banseok-ro row used to run straight across the west
            // zebra. Keep the same height and colour draws for later trees.
            if(fabsf(dot(p-clearance.crossing,clearance.axis))<3.1f&&
               fabsf(cross(p-clearance.crossing,clearance.axis))<5.85f){
                rng.discard(2);
                continue;
            }
            tree(p,height*rand(.85f,1.16f),false,p.len()>432);
            if(pixel(p).path>0){
                select(p,1);float y=ground(p);
                // Flush tree pits keep the crossing side free. Stake pairs run
                // along the kerb, entirely within the length of the grille.
                for(float side:{-1.f,1.f}){
                    V edge=p+u.left()*(side*.55f);
                    box(edge,u,1.62f,.13f,ground(edge)-.052f,.093f,{0x998d7d,Granite});
                }
                box(p,u,1.54f,1,y-.034f,.072f,{0x514b41,Grate});
                select(p,2);
                for(float side:{-1.f,1.f}){
                    V stake=p+u*(side*.64f);
                    if(!clear(stake,.29f)||pixel(stake).asphalt)continue;
                    float base=ground(stake);
                    pole({stake,base},{stake,base+1.264f},.044f,{0x71533a,Wood},7);
                    pole({stake,base+1.137f},{p,y+1.137f},.027f,{0x5e503c,Cloth},5);
                    pole({stake,base+1.066f},{stake,base+1.186f},.049f,{0x353833,Steel},7);
                    block(p,stake,.049f);
                }
            }
        }
    }
}
void World::streetTrees(){
    for(float s:{-1.f,1.f}){
        landscaping({-126,7.7f+s*.76f},{-31,7.13f+s*.76f},.65f,1.41f,true);
        landscaping({-152,7.91f+s*10.48f},{-33,7.13f+s*10.48f},10.95f,9.1f);
        landscaping({9,6.76f+s*10.51f},{54,6.2f+s*10.51f},10.51f,9.13f);
        landscaping({-10+s*9.65f,27},{-10+s*9.65f,54},11.5f,8.55f);
        landscaping({-10+s*9.65f,56},{s*9.65f,124},11.4f,9.82f);
        V a{-8.7f+s*5.41f,-10},b{-7.8f+s*5.41f,-50};
        if(s<0){
            // The second west-side pit clears the exit from parking area 2.
            // Plant each station in its original order, with the same spacing
            // parameter for the bus-stop check and the same random draws.
            V u=(b-a).unit();
            for(float d:{0.f,16.4f,22.f,33.f}){
                V p=a+u*d;
                landscaping(p,p+u*5.f,11,7.18f);
            }
        }else landscaping(a,b,11,7.18f);
        landscaping({-461,9.81f+s*9.71f},{-198,8.3f+s*9.71f},9.69f,10.1f);
        landscaping({-170+s*11,-12},{-162+s*11,-124},8.55f,9.9f);
        for(int k=-7;k<=7;k++){
            float z=k*31.f;
            if(!k||k==-1)continue;
            auto at=[&](float z){return V{77.21f+z*z*.00053f+s*14.8f,z};};
            landscaping(at(z),at(z+30),9.86f,10.1f);
        }
    }
}

void World::landscape(){
    landscaping({-38,7.27f},{-128,7.81f},10.5f,7.4f);
    landscaping({-40,22.9f},{-62,23.1f},.59f,.84f,true);
    landscaping({.56f,-19},{1,-41},.64f,1.24f,true);
    landscaping({79,31},{83,96},.81f,1.73f,true);
    landscaping({103,-4},{157,-4},5.88f,12);
    landscaping({101,19},{113,71},6.3f,13.7f);
    landscaping({98,14},{101,85},.61f,1.83f,true);
    landscaping({97,-8},{102,-83},.73f,1.66f,true);
    landscaping({111,13},{115,87},4.15f,14);
    landscaping({120,-6},{116,-89},4.62f,14);
    landscaping({-194,24},{-303,25},.84f,2.5f,true);
    landscaping({-197,-5},{-324,-4},.79f,1.51f,true);
    const PlantingClearance clearance(*this);
    // The planting pass also samples unmapped paving in the private
    // forecourts. Retain its random draws when relocating a tree.
    const places::DriveStrip east(*this,43,places::Reveal::ParagonOut),
                             north(*this,58,places::Reveal::WeaverFront);
    for(int j=0;j<7900;j++){
        V p{rand(-584,629),rand(-581,590)};
        auto m=pixel(p);
        if(m.path||m.asphalt||m.shade||!clear(p,1.6f)||p.len()>632||clearance.reserved(p))continue;
        bool forest=p.x>98+max(-p.z,0.f)*.28f;
        if(!forest&&(rand()<.55f||p.len()<120))continue;
        float h=forest?rand(8,18.5f):rand(5,11.8f);
        if(east.covers(p,.92f)||north.covers(p,.92f)){
            auto& strip=east.covers(p,.92f)?east:north;
            bool placed=false;
            for(float shift:{6.4f,-7.4f,9.6f,-10.4f,12.8f,-14.f}){
                V q=p+strip.u*shift;
                auto surface=pixel(q);
                if(surface.asphalt||surface.path||surface.shade||!clear(q,1.61f)||
                   clearance.reserved(q)||east.covers(q,1.12f)||north.covers(q,1.12f))continue;
                p=q;
                placed=true;
                break;
            }
            if(!placed)continue;
        }
        tree(p,h,rand()<(forest?.41f:.17f),p.len()>163||j>850);
        if(p.len()<490&&j%3==0){select(p,2);bush(*this,p,rand(.84f,1.79f),18);}
    }
}
void World::parkland(){
    // Ground cover is confined to the park and ornamental beds. Keep paths
    // and carriageways clear even near bends in the imported road network.
    auto grass=[&](V p,float h,float base){
        select(p,2);
        uint32_t green=choose({0xcfd7b3,0xcac691,0x9da370,0xb9c48c});
        P root(p,base-.028f);
        V axis=dir(rand(0,6.28f));
        for(int j=0;j<3;j++){
            V u=axis*(h*.82f);P stem(root+P{axis.left()*(h*.18f),h*rand(.93f,1.45f)});
            quad(stem-P{u,0},stem+P{u,0},root+P{u,0},root-P{u,0},{green,Grass},1,1);
            axis=axis*.5f+axis.left()*.866f;
        }
    };
    auto bloom=[&](V p,float y,float h,uint32_t color){
        select(p,2);
        V leaf=dir(rand(0,6.28f));P root{p,y},tip=root+P{leaf*.07f,h};
        tri(root,tip,root+P{leaf.left()*.013f,0},{0x5b7833});
        for(int j=0;j<5;j++){
            V a=dir(j*1.25664f)*.033f;P rim=tip+P{a,rand(.009f,.028f)};
            tri(tip,rim+P{a.left()*.62f,0},rim-P{a.left()*.62f,0},{color,Petal});
        }
        tri(tip+P{.001f,.013f,0},tip+P{.011f,0,.006f},tip-P{.006f,0,.012f},{0xf4ae31});
    };
    for(int j=0;j<6400;j++){
        V p{rand(89,184),rand(-124,139)};
        Pixel m=pixel(p);
        if(m.asphalt||m.path||!clear(p,.09f))continue;
        float h=rand(.19f,.58f),y=ground(p);
        grass(p,h,y);
        if(j%10==0){
            uint32_t petals=choose({0xf1e6cb,0xe6b559,0xd5c3e6,0xf6f3dd});
            for(int k=0;k<7;k++)bloom(p+dir(k*2.4f)*rand(.04f,.23f),y,h*rand(.67f,.99f),petals);
        }
    }
    for(int i=0;i<8;i++){
        V p{-138.f+15*i,-118.f+.097f*15*i};
        float y=ground(p)+.482f;
        for(float side:{-1.f,1.f}){
            for(float x=-1.88f;x<1.96f;x+=.34f){
                V a=p+V{x,side*1.22f};
                grass(a,.36f,y);
                auto petals=choose({0xe77f90,0xd94b41,0xf9b467,0xf7f1ce});
                for(int k=0;k<6;k++)bloom(a+dir(k*2.4f)*.14f,y,rand(.22f,.37f),petals);
            }
        }
    }
    for(float x=-128;x< -32;x+=.28f){
        V c{x,6.94f-x*.006f};
        float y=ground(c)+.26f;
        for(float s:{-1.f,1.f}){
            V a=c+V{0,1.375f*s};
            grass(a,.27f,y);
            if(rand()>.55f)for(int j=0;j<4;j++)bloom(a+dir(j*2.4f)*.099f,y,rand(.23f,.43f),0xf5d080);
        }
    }
    for(auto& plant:grove){
        V p=plant.pose.p.flat();
        if(pixel(p).path&&p.len()<205)for(int k=0;k<6;k++){
            V q=p+dir(rand(0,6.28f))*rand(.09f,.3f);
            grass(q,rand(.09f,.24f),ground(q)+.048f);
        }
    }
}
}
