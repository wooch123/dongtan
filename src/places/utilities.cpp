#include "../world.hpp"
namespace village {
void World::utilities(){
    Paint poleMat(0x999b99,Steel),black(0x242423,Steel);
    auto fence=[&](V a,V b){
        int n=max(1,int((b-a).len()/1.96f));
        V prev=a,u=(b-a).unit();
        for(int j=0;j<=n;j++){
            V p=a+(b-a)*(float(j)/n);float y=ground(p);select(p,1);
            pole({p,y},{p,y+1.02f},.06f,black,7);pole({p,y+.73f},{p,y+.78f},.062f,{0xe1bd65},7);
            if(j)for(float h:{.39f,.71f,.944f})pole({prev,ground(prev)+h},{p,y+h},.028f,black,5);
            prev=p;
        }
        block(a,b,.062f);
    };
    fence({8,6.78f},{51,6.23f});fence({-10,24},{-10,54});fence({-10,54},{-.6f,118});
    fence({-152,7.81f},{-130,7.7f});fence({-195,8.25f},{-317,9.1f});
    fence({-171,-11},{-168,-61});fence({-172,25},{-169,81});
    fence({7,-2.4f},{49,-2.9f});fence({64,-16},{65,-50});
    auto sign=[&](V p,V u,float y,float w,float h,int id){
        box(p,u,w,.09f,y,h,{0x606468,Steel});
        face(p-u.left()*.051f,u,w-.035f,y+.02f,h-.04f,{uint32_t(id),Sign});
    };
    auto signal=[&](V p,V facing,int name,int mode,float span){
        select(p,1);V u=facing.left();
        float y=ground(p);pole({p,y},{p,y+6.98f},.129f,poleMat,10,.68f);
        pole({p,y},{p,y+.36f},.249f,poleMat,10,.62f);block(p,p,.15f);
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
        for(int i=0;i<4;i++){
            V c=lightP+u*((i-1.5f)*.39f)+facing*.181f;
            pole({c,y+5.56f},{c+facing*.128f,y+5.56f},.176f,black,12);
            oval({c+facing*.135f,y+5.56f},.144f,.144f,.144f,{uint32_t(i+(fabsf(facing.x)>.5f?8:0)),Signal},12,6);
        }
        box(p+facing*.19f,u,.32f,.24f,y+2.06f,.74f,black);
        oval({p+facing*.331f,y+2.58f},.103f,.116f,.11f,{uint32_t(4+(fabsf(facing.x)>.5f?8:0)),Signal},8,4);
        oval({p+facing*.331f,y+2.27f},.103f,.116f,.11f,{uint32_t(5+(fabsf(facing.x)>.5f?8:0)),Signal},8,4);
    };
    signal({-1.48f,16.58f},{0,-1},13,0, -6.5f);
    signal({-16.2f,-2.35f},{0,1},13,0,-6.7f);
    signal({-19.53f,16.64f},{1,0},61,3,-8.94f);
    signal({-.29f,-2.57f},{-1,0},61,3,-8.4f);
    signal({93,-5},{-1,0},12,0,-7.5f);signal({93,17},{0,-1},15,3,-8);
    signal({62,-4},{0,1},12,3,-7);signal({-183,18},{1,0},58,3,-7.7f);
    signal({-161,-2},{-1,0},14,3,-7.7f);signal({-183,-2},{0,1},13,0,-7.7f);
    auto lamp=[&](V p,V v){
        select(p,1);float y=ground(p);block(p,p,.105f);
        pole({p,y},{p,y+8.56f},.096f,poleMat,7,.58f);
        pole({p,y},{p,y+.47f},.181f,poleMat,8,.74f);
        V q=p+v*2.65f;
        pole({p,y+7.65f},{q,y+8.74f},.049f,poleMat);
        pole({p,y+8.43f},{q,y+8.74f},.035f,poleMat);
        box(q,v,1.13f,.39f,y+8.65f,.165f,{0x484948,Steel});box(q,v,1,.32f,y+8.62f,.07f,{0xfff2c9,Bulb});
        light({q,y+8.54f},16,59,{1,.803f,.59f});
    };
    for(float s:{-1.f,1.f}){
        for(float x=-454;x<56;x+=27.4f)if(fabsf(x+10)>14&&fabsf(x+172)>12)lamp({x,6.82f-x*.006f+s*(x<-185?8.45f:9.32f)},{0,-s});
        for(float z=30;z<116;z+=25)lamp({-10+max(0.f,z-54)*.14f+s*8.86f,z},{-s,0});
        for(float z=-194;z<236;z+=30)lamp({77.2f+z*z*.00053f+s*13.51f,z},{-s,0});
    }
    for(float x:{-43.f,12.f,42.f}){
        V p{x,16.6f};float y=ground(p);select(p,1);
        pole({p,y},{p,y+3.91f},.052f,poleMat);
        sign(p,{1,0},y+2.71f,2.1f,1.12f,17);block(p,p,.07f);
    }
    for(float x=-39;x<54;x+=2.19f)for(float z:{-2.56f,16.37f}){
        if(x<-20||x>1){
            V p{x,z-x*.006f};
            if(fabsf(x-3)<2.9f||fabsf(x+24.8f)<2.94f)p.z+=z>0?-.54f:.57f;
            float y=ground(p);select(p,1);block(p,p,.062f);
            pole({p,y},{p,y+.759f},.076f,black);
            pole({p,y+.61f},{p,y+.683f},.078f,{0xe7c577});
        }
    }
    for(float s:{-1.f,1.f})for(int j=0;j<=5;j++){
        V p{-30.77f+.54f*j,7.13f+s*1.54f};float y=ground(p);select(p,1);
        pole({p,y},{p,y+.77f},.059f,{0xef6433});pole({p,y+.45f},{p,y+.57f},.061f,{0xe6e4e2});
    }
}
}
