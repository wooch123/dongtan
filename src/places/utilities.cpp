#include "../world.hpp"
#if __has_include("../mobility/taxi_rank.hpp")
#include "../mobility/taxi_rank.hpp"
#include "plaza_corner.hpp"
#include "rank_verge.hpp"
#include "rank_stop.hpp"
#endif
#include "station_street.hpp"
#include "station_west.hpp"
#include "portals.hpp"
#include "../mobility/streets.hpp"
#include "../mobility/mallramp.hpp"
namespace village {
namespace {
// Flat, recessed lenses keep the back of the signal dark. Both heads use the
// existing signal material so phase timing stays with the traffic simulation.
void lens(World& w,V p,V facing,float y,float r,unsigned phase){
    V u=facing.left();
    Paint hood(0x202423,Steel);
    auto rim=[&](int i,float depth,float radius){
        float a=i*pi/8;
        return P(p+facing*(depth*r)+u*(radius*r*cosf(a)),y+r*radius*sinf(a));
    };
    w.pole({p,y},{p+facing*(.39f*r),y},1.13f*r,hood,16);
    for(int i=0;i<16;i++){
        P a=rim(i,.39f,1.13f),b=rim(i+1,.39f,1.13f);
        P c=rim(i+1,.32f,.94f),d=rim(i,.32f,.94f);
        w.quad(a,b,c,d,{0x484c4a,Steel});
        w.tri({p+facing*(.4f*r),y},d,c,{phase,Signal});
        if(i<8){
            auto lip=[&](int k){return rim(k,.77f+.79f*sinf(k*pi/8),1.12f);};
            w.quad(a,lip(i),lip(i+1),b,hood);
        }
    }
}

#if __has_include("../mobility/taxi_rank.hpp")
// June, looking north from the taxi queue. The near west arm shows
// its back. The walk signals are on separate posts at opposite ends.
void rankSignals(World& w){
    if(!w.localBuildings||!places::iplaza::matches(w,w.find(116)))return;
    const mobility::northshops::Lane lane(w);
    const mobility::northshops::TaxiRank rank(lane);
    const V north=rank.line.u,east=-north.left();
    constexpr Paint zinc(0x9a9e9e,Steel),rim(0xb6b8b1,Steel),boot(0x48403e,Steel);
    constexpr Paint shell(0x202325,Steel),edge(0x36393b,Steel),ochre(0xe1ae37,Metal);

    // These are background props. Never leave a walk-through post if
    // a later change brings its foot into the playable area.
    auto shaft=[&](V p,float height,float r,bool yellow=false){
        const float y=w.ground(p);
        const Paint coat=yellow?ochre:zinc;
        w.select(p,1);
        w.pole({p,y-.042f},{p,y+.115f},r*1.86f,coat,10,.87f);
        w.pole({p,y+.115f},{p,y+.31f},r*1.62f,coat,10,.62f);
        w.pole({p,y+.31f},{p,y+1.68f},r,yellow?ochre:boot,10,.94f);
        w.pole({p,y+1.68f},{p,y+height},r*.94f,coat,10,.67f);
        w.pole({p,y+height},{p,y+height+.077f},r*.73f,coat,8,.37f);
        w.select(p,2);
        for(float h:{.31f,1.64f,1.73f})
            w.pole({p,y+h},{p,y+h+.041f},r*1.035f,yellow?boot:rim,10);
        w.select(p,1);
        return y;
    };
    auto arm=[&](V p,V in,V face,float nearHead,float lastHead){
        if(p.len()<=radius+.26f)return;
        const float y=shaft(p,7.68f,.129f),h=y+5.98f;
        V tip=p+in*(lastHead+.68f);
        w.pole({p,h},{tip,h},.083f,zinc,10,.70f);
        w.pole({p,y+7.52f},{tip,h+.056f},.017f,boot,5);
        w.pole({p,h-.132f},{p,h+.148f},.143f,zinc,10);
        w.pole({p,y+7.45f},{p,y+7.58f},.105f,rim,8);
        for(float offset:{nearHead,lastHead}){
            V c=p+in*offset;
            w.select(c,1);
            for(float side:{-1.f,1.f}){
                V clamp=c+in*(side*.559f);
                w.pole({clamp,h-.211f},{clamp,h+.075f},.037f,zinc,6);
                w.pole({clamp-in*.045f,h},{clamp+in*.045f,h},.092f,rim,8);
            }
            w.box(c,in,1.364f,.244f,h-.618f,.452f,shell);
            // Straight-through red, amber and green, with the existing
            // north/south clock. Never light the back of the housing.
            for(int i=0;i<3;++i)
                lens(w,c+face*.118f+face.left()*(.442f*(i-1)),face,h-.392f,.157f,i==2?3u:unsigned(i));
            w.select(c,2);
            for(float side:{-1.f,1.f}){
                w.box(c+in*(side*.672f),in,.043f,.298f,h-.628f,.472f,edge);
                w.box(c+in*(side*.218f)-face*.134f,in,.018f,.038f,h-.576f,.377f,edge);
            }
            w.box(c-face*.132f,in,1.304f,.038f,h-.214f,.027f,edge);
        }
    };
    auto walk=[&](V p,V face){
        if(p.len()<=radius+.2f)return;
        const float y=shaft(p,3.55f,.093f);
        for(float h:{2.38f,3.28f})
            w.pole({p,y+h},{p+face*.223f,y+h},.035f,zinc,6);
        V c=p+face*.236f;
        w.box(c,north,.366f,.25f,y+2.328f,1.007f,shell);
        for(int k=0;k<2;++k)lens(w,c+face*.12f,face,y+3.068f-.47f*k,.135f,12u+k);
        w.select(p,2);
        w.box(c-face*.13f,north,.288f,.038f,y+2.469f,.683f,edge);
        w.box(p-face*.115f,north,.19f,.105f,y+1.692f,.276f,zinc);
        w.pole({p-face*.148f,y+1.94f},{p-face*.076f,y+2.365f},.018f,boot,5);
    };
    // Behind the civic banner and clear of the hedge. Keep both heads over their lanes.
    arm(rank.at(32.40f,-20.49f),east,north,3.98f,7.95f);
    arm(rank.at(49.56f,.53f),-east,-north,3.25f,6.98f);
    walk(rank.at(47.18f,-20.06f),east);
    walk(rank.at(37.42f,.45f),-east);
    places::iplaza::crossingFurniture(w,rank);
    places::iplaza::rackPost(w,rank);
    places::iplaza::northStop(w);
    places::iplaza::northBooth(w,rank);

    // Yellow post across the crossing. Only the short bracket, face
    // of the attached box and pale downward fitting are identifiable.
    V p=rank.at(47.21f,.66f);
    if(p.len()<=radius+.24f)return;
    float y=shaft(p,4.63f,.107f,true);
    w.box(p,east,.318f,.267f,y+1.95f,.575f,ochre);
    w.box(p-north*.141f,east,.211f,.034f,y+2.11f,.236f,{0xc89432,Steel});
    V tip=p+east*.918f;
    w.box(p+east*.461f,east,.936f,.12f,y+3.18f,.15f,ochre);
    w.pole({p,y+2.98f},{tip,y+3.178f},.029f,ochre,6);
    w.pole({tip,y+3.171f},{tip,y+3.06f},.04f,boot,6);
    w.pole({tip,y+3.06f},{tip,y+2.93f},.112f,rim,8,.55f);
    w.box(p+east*.244f+north*.094f,east,.23f,.197f,y+1.948f,.66f,zinc);
}
#endif

void servicePlate(World& w,V p,V facing,float y,float r){
    w.select(p,2);
    V u=facing.left(),q=p+facing*(r*.52f);
    w.box(q,u,r*.74f,.046f,y+.64f,.39f,{0x5f6564,Steel});
    w.box(q+facing*.025f,u,r*.66f,.018f,y+.659f,.355f,{0x969b99,Steel});
    for(float s:{-1.f,1.f})for(float t:{-1.f,1.f}){
        V foot=p+(u*s+facing*t)*(r*.605f);
        w.box(foot,u,.044f,.044f,y+.023f,.06f,{0x565a59,Steel});
    }
    w.select(p,1);
}
}

#if __has_include("../mobility/jiseong.hpp")
namespace places::station {
// Apply only on the refitted landing. Earlier builds have an offset
// crossing and the narrow, slanted kerb at this location.
bool hasLanding(const Street& road){
    return fabsf(road.width(12)-8.04f)<.005f&&fabsf(road.width(18)-8.04f)<.005f;
}

static void bollard(const Wall& s){
    auto& w=s.w;
    auto ring=[&](float a,float b,float r,Paint m){
        w.pole(s.pt(0,0,a),s.pt(0,0,b),r,m,10);
    };
    w.select(s.base,1);
    constexpr Paint rubber{0x242424,Steel};
    ring(-.054f,.071f,.097f,{0x59564f,Metal});
    ring(.071f,.827f,.071f,rubber);
    ring(.827f,.894f,.071f,{0xb6974a,Steel});
    ring(.894f,.951f,.071f,rubber);
    w.pole(s.pt(0,0,.951f),s.pt(0,0,.962f),.071f,rubber,10,.79f);
    for(int i=0;i<10;++i)
        w.tri(s.pt(0,0,.962f),{s.base+dir(2*pi*i/10)*.056f,s.level+.962f},
              {s.base+dir(2*pi*(i+1)/10)*.056f,s.level+.962f},rubber);
    w.select(s.base,2);
    s.plate(0,.073f,.181f,.031f,.589f,{0x545351,Metal});
    ring(.071f,.136f,.073f,{0x494541,Steel});
}

static void crossingPost(const Wall& s){
    auto& w=s.w;
    constexpr Paint aged{0x493734,Steel},shade{0x282022,Steel};
    auto ring=[&](float a,float b,float r,Paint m){
        w.pole(s.pt(0,0,a),s.pt(0,0,b),r,m,12);
    };
    w.select(s.base,1);
    ring(-.084f,.076f,.234f,shade);
    ring(.076f,3.69f,.146f,aged);
    ring(3.69f,6.86f,.122f,aged);
    ring(3.636f,3.794f,.158f,shade);
    ring(6.86f,6.916f,.133f,shade);
    for(int k=0;k<6;++k){
        V u=dir(k*pi/3),v=u.left()*.017f;
        V a=s.base+u*.138f,b=s.base+u*.228f;
        w.tri({a-v,s.level+.076f},{a-v,s.level+.353f},{b-v,s.level+.076f},aged);
        w.tri({a+v,s.level+.076f},{a+v,s.level+.353f},{b+v,s.level+.076f},aged);
        w.quad({a-v,s.level+.353f},{a+v,s.level+.353f},{b+v,s.level+.076f},
               {b-v,s.level+.076f},aged);
    }
    // The pedestrian head faces the opposite landing, clear of the red kerb.
    V facing=-s.along.left();
    V c=s.at(-.284f,.201f);
    w.box(s.at(-.13f,.124f),s.along,.291f,.093f,s.level+2.526f,.114f,seal);
    w.box(c,s.along,.311f,.237f,s.level+2.123f,.929f,{0x202225,Steel});
    for(int i=0;i<2;++i)
        lens(w,c+facing*.113f,facing,s.level+2.889f-.598f*i,.114f,4+i);
    w.face(c+facing*.126f,s.along,.217f,s.level+2.472f,.222f,{0x131518,Glass});
    w.select(s.base,2);
    for(float y:{.563f,1.025f,2.188f,2.495f,2.788f,3.263f})
        ring(y,y+.021f,.152f,{0x928c7f,Steel});
    Wall box{w,s.base,(s.along-s.along.left()*.8f).unit(),s.level};
    box.panel(0,.165f,.596f,.184f,.115f,.356f,{0x8a877d,Steel});
    box.panel(0,.226f,.603f,.174f,.026f,.338f,{0xd6d4c8,Steel});
    for(float x:{-.068f,.068f})for(float y:{.635f,.906f})
        w.pole(box.pt(x,.236f,y),box.pt(x,.245f,y),.01f,seal,6);
    services::pipe(w,{box.pt(.028f,.184f,.603f),box.pt(.028f,.184f,.514f),
                      box.pt(.028f,.154f,.471f),box.pt(.028f,.154f,.075f)},.014f,shade,6);
}

static void lowLeaves(World& w,const Street& road){
    // A single low strip behind the turning pavement. Do not sample the
    // world's tree RNG or add a trunk where the two crossings meet.
    for(int i=0;i<7;++i){
        V p=road.edge(14.91f+.241f*i,6.52f+.05f*cosf(1.19f*i));
        P root(p,w.ground(p)-.045f);
        w.select(p,1);
        for(int j=0;j<24;++j){
            float a=i*1.85f+j*2.4f;
            V u=dir(a);
            float height=.628f+.079f*sinf(i*3.6f)+.083f*cosf(j*.992f);
            float r=.17f+.142f*sinf(j*4.7f+.11f*i);
            P lower=root+P(u*(r*.29f),0),upper=root+P(u*r,height);
            P side(u.left()*.164f,.055f*sinf(j*1.41f));
            uint32_t tint=j%3==1?0x8da96b:j%3==2?0x749352:0x9eb45e;
            w.quad(upper-side,upper+side,lower+side,lower-side,{tint,Sprig},1,1);
        }
    }
}

void cornerDetails(World& w,const Street& road){
    auto* prev=w.active;
    for(float s:{11.54f,18.22f})bollard(verge(w,road,s,.724f));
    crossingPost(verge(w,road,20.57f,.72f));
    lowLeaves(w,road);
    w.active=prev;
}

static void corner(World& w){
    if(!w.localBuildings||!matches(w,w.find(86),7))return;
    const Street road(w);
    if(!hasLanding(road))return;
    cornerDetails(w,road);
    westWalk(w,road);
    for(float s:{11.54f,18.22f}){
        V p=road.edge(s,.724f);
        w.block(p,p,.098f);
    }
    V pole=road.edge(20.57f,.72f);
    w.block(pole,pole,.237f);
}
}
#endif

void World::utilities(){
#if __has_include("../mobility/taxi_rank.hpp")
    rankSignals(*this);
#endif
#if __has_include("../mobility/jiseong.hpp")
    places::station::corner(*this);
#endif
    Paint poleMat(0x999b99,Steel),black(0x242423,Steel);
    auto fence=[&](V a,V b){
        int n=max(1,int((b-a).len()/1.96f));
        V prev=a,u=(b-a).unit();
        for(int j=0;j<=n;j++){
            V p=a+(b-a)*(float(j)/n);float y=ground(p);select(p,1);
            pole({p,y},{p,y+1.02f},.06f,black,7);pole({p,y+.73f},{p,y+.78f},.062f,{0xe1bd65},7);
            if(j)for(float h:{.39f,.71f,.944f})pole({prev,ground(prev)+h},{p,y+h},.028f,black,5);
            select(p,2);
            pole({p,y-.028f},{p,y+.104f},.093f,black,7,.85f);
            pole({p,y+.971f},{p,y+1.038f},.069f,{0x444442,Steel},7,.39f);
            if(j){
                V middle=(p+prev)*.5f;
                float base=(ground(p)+ground(prev))*.5f;
                pole({middle,base+.391f},{middle,base+.944f},.019f,black,5);
                box(middle,u,.124f,.055f,base+.657f,.102f,black);
                box(middle,u,.073f,.062f,base+.675f,.063f,{0xdab15b,Plain});
            }
            prev=p;
        }
        block(a,b,.075f);
    };
    fence({8,6.78f},{51,6.23f});fence({-10,24},{-10,54});fence({-10,54},{-.6f,118});
    fence({-152,7.81f},{-130,7.7f});fence({-195,8.25f},{-317,9.1f});
    fence({-171,-11},{-168,-61});fence({-172,25},{-169,81});
    fence({7,-2.4f},{49,-2.9f});
    // Keep the two solid portions and the rail between the boarding doors.
    // Include the end posts when reserving the 1.8 m of clear width.
    namespace bay=mobility::busBay;
    auto railAt=[](float z){return V{64.f+(-16.f-z)/34.f,z};};
    float from=-16.f;
    for(float d:bay::doors){
        float z=bay::doorZ(d),margin=bay::halfClearance+.12f;
        fence(railAt(from),railAt(z+margin));
        from=z-margin;
    }
    fence(railAt(from),railAt(-50.f));
    auto sign=[&](V p,V u,float y,float w,float h,int id){
        box(p,u,w,.09f,y,h,{0x606468,Steel});
        face(p-u.left()*.051f,u,w-.035f,y+.02f,h-.04f,{uint32_t(id),Sign});
    };
    auto signal=[&](V p,V facing,int name,float span){
        select(p,1);V u=facing.left();
        float y=ground(p);pole({p,y},{p,y+6.98f},.129f,poleMat,10,.68f);
        pole({p,y},{p,y+.36f},.249f,poleMat,10,.62f);block(p,p,.25f);
        servicePlate(*this,p,facing,y,.249f);
        V a=p+u*span;
        pole({p,y+5.98f},{a,y+5.98f},.064f,poleMat,8);
        pole({p,y+6.75f},{p+u*(span>0?2.65f:-2.65f),y+5.98f},.035f,poleMat,6);
        pole({p,y+6.24f},{p+u*3.61f,y+6.24f},.031f,poleMat,6);
        pole({p,y+6.81f},{p+u*3.61f,y+6.81f},.032f,poleMat,6);
        sign(p+u*1.9f,u,y+6.05f,3.36f,.94f,name);
        sign(p+u*(span*.588f),u,y+5.11f,1.07f,.9f,16);
        V lightP=a-u*(span>0?.87f:-.87f);
        for(float s:{-.56f,.56f})pole({lightP+u*s,y+5.76f},{lightP+u*s,y+5.98f},.048f,black);
        box(lightP,u,1.62f,.33f,y+5.32f,.49f,black);
        unsigned direction=fabsf(facing.x)>.5f?8:0;
        for(int i=0;i<4;i++){
            V c=lightP+u*((i-1.5f)*.39f)+facing*.161f;
            lens(*this,c,facing,y+5.56f,.146f,direction+i);
        }
        box(p+facing*.19f,u,.32f,.24f,y+2.06f,.74f,black);
        for(int i=0;i<2;i++)lens(*this,p+facing*.305f,facing,y+2.58f-.31f*i,.108f,direction+4+i);
        select(p,2);
        for(float s:{-1.f,1.f}){
            box(lightP+u*(s*.78f),u,.041f,.362f,y+5.301f,.527f,{0x4a4c45,Steel});
            box(p+u*(s*.14f)+facing*.186f,u,.046f,.267f,y+2.046f,.77f,black);
        }
        box(p+facing*.124f,u,.16f,.099f,y+1.08f,.261f,{0xd9ac4d,Steel});
        pole({p+facing*.17f,y+1.18f},{p+facing*.193f,y+1.18f},.052f,black,9);
        box(p+facing*.191f,u,.063f,.018f,y+1.15f,.063f,{0xb6c0bb,Steel});
    };
    signal({-1.48f,16.58f},{0,-1},13,-6.5f);
    signal({-16.2f,-2.35f},{0,1},13,-6.7f);
    signal({-19.53f,16.64f},{1,0},61,-8.94f);
    signal({-.29f,-2.57f},{-1,0},61,-8.4f);
    signal({93,-5},{-1,0},12,-7.5f);signal({93,17},{0,-1},15,-8);
    signal({62,-4},{0,1},12,-7);signal({-183,18},{1,0},58,-7.7f);
    signal({-161,-2},{-1,0},14,-7.7f);signal({-183,-2},{0,1},13,-7.7f);
    const places::DriveStrip first(*this,5,places::Reveal::Geoseong),last(*this,11,places::Reveal::DNC);
    const places::DriveStrip town(*this,18,places::Reveal::STown);
    const mobility::mallramp::Mouth mall(*this);
    auto lamp=[&](V p,V v){
        p=mall.setback(p,true);
        if(first.covers(p,1.05f)||last.covers(p,1.05f)){
            V q=first.covers(p,1.05f)?p+first.u*4.18f:p-last.u*6.27f;
            if(!pixel(q).asphalt&&clear(q,.92f))p=q;
        }
        // Continue up the same row beyond the round column and its apron.
        if(town.covers(p,.5f)){
            V q=p+town.u*4.f; // Keep the relocated pit clear of the lamp base.
            if(!town.covers(q,1.25f)&&!pixel(q).asphalt&&clear(q,.95f))p=q;
        }
        select(p,1);float y=ground(p);block(p,p,.182f);
        servicePlate(*this,p,-v,y,.181f);
        pole({p,y},{p,y+8.56f},.096f,poleMat,7,.58f);
        pole({p,y},{p,y+.47f},.181f,poleMat,8,.74f);
        V q=p+v*2.65f;
        pole({p,y+7.65f},{q,y+8.74f},.049f,poleMat);
        pole({p,y+8.43f},{q,y+8.74f},.035f,poleMat);
        box(q,v,1.13f,.39f,y+8.65f,.165f,{0x484948,Steel});box(q,v,1,.32f,y+8.62f,.07f,{0xfff2c9,Bulb});
        select(q,2);
        for(float s:{-.36f,-.12f,.12f,.36f})
            box(q+v*s,v,.027f,.356f,y+8.604f,.053f,poleMat);
        box(q-v*.48f,v,.39f,.295f,y+8.78f,.104f,{0x737876,Steel});
        light({q,y+8.54f},16,59,{1,.803f,.59f});
    };
    for(float s:{-1.f,1.f}){
        for(float x=-454;x<56;x+=27.4f)if(fabsf(x+10)>14&&fabsf(x+172)>12)lamp({x,6.82f-x*.006f+s*(x<-185?8.45f:9.32f)},{0,-s});
        for(float z=30;z<116;z+=25)lamp({-10+max(0.f,z-54)*.14f+s*8.86f,z},{-s,0});
        for(float z=-194;z<236;z+=30)lamp({77.2f+z*z*.00053f+s*13.51f,z},{-s,0});
    }
    for(float x:{-43.f,12.f,42.f}){
        V p{x,16.6f};
        if(!clear(p,.4f))p.x+=.81f;
        float y=ground(p);select(p,1);
        pole({p,y},{p,y+3.91f},.052f,poleMat);
        sign(p,{1,0},y+2.71f,2.1f,1.12f,17);block(p,p,.07f);
    }
    for(float x=-39;x<54;x+=2.19f)for(float z:{-2.56f,16.37f}){
        if(x<-20||x>1){
            V p{x,z-x*.006f};
            // Allow clearance around the actual east and west zebra stripes.
            bool crossing=false;
            for(const auto& c:mobility::crossings)if(c.u.x!=0&&fabsf(x-c.p.x)<c.width*.5f+.18f)
                crossing=true;
            if(crossing||!clear(p,.38f))continue;
            float y=ground(p);select(p,1);block(p,p,.096f);
            pole({p,y},{p,y+.759f},.076f,black);
            pole({p,y-.035f},{p,y+.091f},.096f,black,8,.89f);
            select(p,2);
            pole({p,y+.751f},{p,y+.788f},.077f,{0x494a47,Steel},8,.13f);
            pole({p,y+.561f},{p,y+.586f},.079f,{0xaea68b,Steel});
            pole({p,y+.61f},{p,y+.683f},.078f,{0xe7c577});
        }
    }
    for(float s:{-1.f,1.f})for(int j=0;j<=5;j++){
        V p{-30.77f+.54f*j,7.13f+s*1.54f};float y=ground(p);select(p,1);
        block(p,p,.074f);
        pole({p,y},{p,y+.77f},.059f,{0xef6433});pole({p,y+.45f},{p,y+.57f},.061f,{0xe6e4e2});
    }
}
}
