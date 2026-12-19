#include "../world.hpp"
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

void World::utilities(){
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
