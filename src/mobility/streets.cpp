#include "../world.hpp"
namespace village {
void World::marking(V a,V b,float width,uint32_t color,float gap){
    float len=(b-a).len(); V u=(b-a).unit(),v=u.left()*(width*.5f);
    for(float t=0;t<len;t+=gap>0?gap:len+1){
        float end=min(len,t+(gap>0?gap*.46f:len));
        for(float x=t;x<end;x+=1.92f){
            V p=a+u*x,q=a+u*min(end,x+1.92f);
            select(p,1);
            auto at=[&](V l){return P{l,ground(l)+.021f};};
            quad(at(p-v),at(q-v),at(q+v),at(p+v),{color,RoadPaint});
        }
    }
}
void World::roads(){
    constexpr uint32_t white=0xfffdf1,yellow=0xefae2e;
    for(auto& f:data)if(f.type=='C'){
        for(size_t i=1;i<f.pts.size();i++){
            V a=f.pts[i-1],b=f.pts[i],u=(b-a).unit();
            float d=(a-b).len();
            for(float s=0;s<d;s+=2.05f){
                V p=a+u*s,q=a+u*min(d,s+2.05f);select(p,1);
                V v=u.left()*.099f;float y=ground(p),z=ground(q);
                Paint granite(0xc3b9a9,Granite);
                quad({p-v,y+.122f},{q-v,z+.122f},{q+v,z+.122f},{p+v,y+.122f},granite);
                for(float t:{-1.f,1.f})quad({p+v*t,y-.1f},{q+v*t,z-.1f},{q+v*t,z+.123f},{p+v*t,y+.123f},granite);
            }
        }
    }
    auto avenue=[&](V a,V b,float half,float median,int count){
        V u=(b-a).unit(),v=u.left();
        for(float s:{-1.f,1.f}){
            for(int j=0;j<=count;j++){
                V offset=v*(s*(median+(half-median)*j/count));
                marking(a+offset,b+offset,j==count?.116f:.14f,j&&j<count?white:yellow,j&&j<count?6.4f:0);
                if(j==count)marking(a+offset-v*(s*.21f),b+offset-v*(s*.21f),.077f,yellow);
            }
        }
    };
    avenue({-465,9.8f},{-189,8.1f},7.56f,.18f,2);
    avenue({-154,7.9f},{-130,7.68f},8.48f,.19f,2);
    avenue({-130,7.68f},{-30,7.1f},8.48f,1.78f,2);
    avenue({7,6.8f},{54,6.2f},8.44f,.17f,2);
    avenue({-10,24},{-10,54},7.94f,.17f,2);
    avenue({-10,54},{0,123},7.94f,.17f,2);
    avenue({0,123},{8,189},7.01f,.17f,2);
    avenue({-9,-6},{-8,-53},3.98f,.1f,1);
    avenue({-7,-66},{1,-146},3.98f,.1f,1);
    avenue({-163,-123},{-168,-66},9.3f,.16f,3);
    avenue({-168,-66},{-171,-9},9.3f,.16f,3);
    avenue({-171,25},{-169,82},9.3f,.16f,3);
    avenue({-169,82},{-161,147},9.3f,.16f,3);
    for(auto& f:data)if(f.type=='R'&&f.id!=1256&&f.width>8&&f.name!="동탄반석로"&&f.name!="메타폴리스로"&&f.name!="동탄중심상가1길"&&f.name!="만남교"){
        for(size_t j=1;j<f.pts.size();j++){
            V a=f.pts[j-1],b=f.pts[j],u=(b-a).unit(),v=u.left();float len=(b-a).len();
            if(f.width>15){avenue(a,b,9.04f,.14f,3);continue;}
            if(a.z>0&&a.z<10&&a.x>60&&a.x<92)a=a+u*15;
            if(b.z>0&&b.z<10&&b.x>60&&b.x<92)b=b-u*15;
            if(dot(b-a,u)<.25f)continue;
            for(float s:{-1.f,1.f}){
                marking(a+v*(s*1.73f),b+v*(s*1.73f),.128f,white,6.2f);
                marking(a+v*(s*5.07f),b+v*(s*5.07f),.139f,yellow);
            }
        }
    }
    auto zebra=[&](V p,V u,float half,float depth){
        V v=u.left();
        for(float x=-half+.32f;x<half;x+=.9f){
            V q=p+v*x;
            marking(q-u*(depth*.5f),q-u*.115f,.44f);
            marking(q+u*.115f,q+u*(depth*.5f),.44f);
        }
        V q=p+u*(depth*.5f+.92f);
        marking(q,q+v*half,.35f);
    };
    zebra({-24.8f,7.15f},{-1,0},8.46f,6.1f);
    zebra({3,6.9f},{1,0},8.45f,5.7f);
    zebra({-10,20},{0,1},7.9f,5.66f);
    zebra({-9,-4.15f},{0,-1},3.98f,3.17f);
    zebra({58.1f,6.17f},{-1,0},8.33f,5.15f);
    zebra({77,-10.9f},{0,-1},11.96f,5.13f);
    zebra({77,22.1f},{0,1},11.96f,5.13f);
    zebra({-157,8},{1,0},8.46f,5.66f);
    zebra({-187,8},{-1,0},7.6f,5.66f);
    zebra({-171,21},{0,1},9.12f,5.8f);
    zebra({-171.3f,-5},{0,-1},9.1f,5.8f);
    for(float x:{-5.11f,-1.83f})marking({x,17},{x-.2f,-.9f},.14f,white,3.3f);
    for(float z:{2.9f,10.66f})marking({-21,z},{-.7f,z-.15f},.14f,white,3.5f);
    for(float x:{19.f,39.f})for(float offset:{2.24f,6.372f}){
        V p{x,6.8f-.0128f*(x-7)-offset};V q=p+V{1.55f,0};V r=p+V{0,.68f};
        for(int n=0;n<2;n++){marking(q,r,.155f);marking(r,p*2-q,.155f);r=p*2-r;}
    }
    for(float x:{-33.f,-51.f,11.f,29.f}){
        V p={x,x>0?.42f-.0128f*(x-7):10.67f},u={x>0?1.f:-1.f,0};
        marking(p-u*2,p+u,.268f);
        for(float s:{-1.f,1.f})marking(p+u,p-u*.06f+V{0,s*.51f},.25f);
    }
    for(float x=-31;x<-27.6f;x+=1.1f)marking({x-1.5f,5.48f},{x,8.74f},.12f,yellow);
    for(float z:{5.5f,8.72f})marking({-31,z},{-28,z},.14f,yellow);
    for(V p:vector<V>{{-14,2},{-3,8},{-8,-12},{7,10},{23,1},{-34,12},{-10,44},{-175,4},{-91,3},{69,-2},{79,6}}){
        V u{.39f,0},v=u.left();float y=ground(p)+.03f;select(p,1);
        quad({p-u-v,y},{p+u-v,y},{p+u+v,y},{p-u+v,y},{0x5f5652,Cover},2,2,-1,-1);
    }
}
void World::median(){
    for(float x=-130;x<-31;x+=1.98f){
        V p{x,6.94f-x*.006f};float y=ground(p);select(p,1);
        box(p,{1,0},2,3.21f,y-.14f,.399f,{0x655c4f,Stone});
        for(float s:{-1.f,1.f})box(p+V{0,1.63f*s},{1,0},1.96f,.17f,y,.256f,{0xaaa49b,Granite});
    }
    block({-130,7.73f},{-31,7.12f},1.62f);
}
}
