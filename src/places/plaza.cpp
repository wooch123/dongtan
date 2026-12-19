#include "../world.hpp"
#include "places.hpp"
namespace village {
void World::terraces(){
    Paint steel(0x404341,Steel),wood(0x996a41,Wood),ivory(0xe9e6dd,Plain);
    V east{1,0},north{0,1};
    auto cylinder=[&](V p,float y,float r,float height,Paint paint){
        pole({p,y},{p,y+height},r,paint,16);
        for(int k=0;k<16;k++){
            V a=p+dir(pi*k/8)*r,b=p+dir(pi*(k+1)/8)*r;
            tri({p,y+height},{a,y+height},{b,y+height},paint);
        }
    };
    auto seat=[&](V p,V u){
        V v=u.left();float y=ground(p);
        select(p,1);
        for(float side:{-1.f,1.f}){
            for(float s:{-1.f,1.f}){
                V foot=p+u*(.205f*s)+v*(.18f*side);
                pole({foot,y},{p+u*(.17f*s)+v*(.153f*side),y+.44f},.017f,steel,6);
            }
            V stem=p-u*.16f+v*(side*.163f);
            pole({stem,y+.42f},{stem-u*.081f,y+.866f},.017f,steel,5);
        }
        for(int j=0;j<4;j++)box(p+u*(.106f*(j-1.5f)),u,.099f,.421f,y+.432f,.034f,wood);
        for(int j=0;j<3;j++)box(p-u*(.215f+.016f*j),u,.028f,.427f,y+.63f+j*.081f,.071f,wood);
        block(p,p,.232f);roadMask(p,p,.19f,2,.53f);
    };
    auto parasol=[&](V p,int id){
        float y=ground(p);select(p,1);
        cylinder(p,y,.292f,.076f,{0x555955,Steel});
        pole({p,y},{p,y+2.98f},.041f,steel,10,.78f);
        Paint shade(id%3==0?0x305751:id%3==1?0xe5d0a4:0x8f3931,Cloth);
        for(int k=0;k<8;k++){
            V a=p+dir(k*pi/4)*1.62f,b=p+dir((k+1)*pi/4)*1.62f;
            P peak(p,y+2.916f),left(a,y+2.19f),right(b,y+2.19f);
            P mid=(left+right)*.5f+P{0,-.024f,0};
            tri(peak,left,mid,shade);tri(peak,mid,right,shade);
            quad(left,right,right-P{0,.145f,0},left-P{0,.145f,0},shade);
            pole(left,right,.009f,ivory,4);
            pole(peak,left,.017f,steel,5);
            pole({p,y+2.17f},(peak+left)*.5f,.012f,steel,4);
        }
        oval({p,y+2.96f},.083f,.079f,.083f,steel,8,4);
        light({p,y+2.09f},3.76f,2.85f,{1,.62f,.33f});
        oval({p,y+2.096f},.084f,.117f,.084f,{0xfde6be,Bulb},8,4);
    };
    auto table=[&](V p,int id,bool canopy){
        if(!validSpawn(p)||!clear(p,1.25f))return;
        float y=ground(p);
        select(p,1);
        cylinder(p,y,.287f,.058f,steel);
        pole({p,y},{p,y+.723f},.058f,steel,8);
        cylinder(p,y+.722f,.497f,.043f,wood);
        cylinder(p,y+.699f,.501f,.022f,steel);
        block(p,p,.492f);roadMask(p,p,.47f,2,.97f);
        if(canopy)parasol(p,id);
        for(int k=0;k<3;k++){
            V v=dir(.32f*id+k*2.094395f);
            seat(p+v*(k==1?.871f:.742f),-v);
        }
        if(id%2==0){
            for(float s:{-1.f,1.f}){
                V q=p+V{.259f*s,.134f};
                cylinder(q,y+.768f,.043f,.122f,ivory);
                cylinder(q,y+.89f,.047f,.012f,{0x2c2826,Steel});
                cylinder(q,y+.809f,.044f,.045f,{0x305349,Plain});
            }
        }
    };
    auto planter=[&](V p,V u){
        if(!validSpawn(p)||!clear(p,.88f))return;
        float y=ground(p);
        select(p,1);
        box(p,u,1.46f,.49f,y-.052f,.47f,{0x836145,Wood});
        box(p,u,1.51f,.546f,y+.416f,.072f,{0x72523f,Wood});
        box(p,u,1.39f,.445f,y+.49f,.021f,{0x4b3828,Stone});
        for(float s:{-1.f,1.f})box(p+u*(.565f*s),u,.048f,.498f,y+.028f,.39f,{0x302b2b,Steel});
        for(int k=0;k<34;k++){
            V q=p+u*rand(-.59f,.59f)+u.left()*rand(-.13f,.13f);
            V v=dir(rand(0,6.28f))*.287f;
            float h=y+rand(.97f,1.26f);
            quad({q-v,h},{q+v,h},{q+v,y+.5f},{q-v,y+.5f},
                 {choose({0xc9d496,0xa5b279,0xadbf6d}),Sprig},1,1);
        }
        solid(p,u,1.5f,.55f);roadMask(p-u*.5f,p+u*.5f,.32f,2,.64f);
    };
    for(int j=0;j<4;j++){
        V p{-129.f+j*24.1f,-128.4f+j*2.31f};
        table(p,j,true);table(p+V{3.27f,.33f},j+1,false);
        planter(p+V{-.3f,2.24f},east);planter(p+V{2.13f,2.49f},east);
    }
    for(int j=0;j<3;j++){
        V p{-90.f+21.7f*j,-104.f+2.09f*j};
        table(p,j+2,true);
        planter(p+V{2.41f,.22f},north);
    }
    // In the plaza two runs of festoon lights dip between pairs of steel masts.
    for(int j=0;j<2;j++){
        V a{-132.f+j*46.81f,-130.78f+j*4.5f},b=a+V{33.3f,3.21f};
        for(V p:{a,b}){
            float y=ground(p);
            select(p,1);pole({p,y},{p,y+5.12f},.07f,steel,9,.63f);
            cylinder(p,y,.148f,.25f,steel);block(p,p,.148f);
        }
        P prev(a,ground(a)+5.01f);
        for(int k=1;k<=31;k++){
            float t=k/31.f;V q=a+(b-a)*t;
            P at(q,ground(a)*(1-t)+ground(b)*t+5.01f-4.18f*t*(1-t));
            select(q,1);pole(prev,at,.012f,steel,4);
            pole(at,at-P{0,.104f,0},.022f,steel,5);
            oval(at-P{0,.14f,0},.044f,.067f,.044f,{0xffe1bf,Bulb},7,5);
            if(k%3==0)light(at-P{0,.21f,0},6.55f,4.43f,{1,.542f,.234f});
            prev=at;
        }
    }
    for(int j=0;j<8;j++){
        V p{-138.f+15*j,-118.f+.097f*15*j};
        float y=ground(p);
        select(p,1);
        for(float s:{-1.f,1.f}){
            V q=p+V{1.64f*s,.68f*s};
            box(q,east,.246f,.246f,y+.46f,.591f,steel);
            box(q,east,.205f,.205f,y+1.048f,.266f,{0xe2c69f,Illuminated});
            for(float h:{1.115f,1.233f})box(q,east,.229f,.229f,y+h,.021f,steel);
            box(q,east,.274f,.274f,y+1.312f,.079f,steel);
            light({q,y+1.37f},6.86f,6.52f,{1,.672f,.396f});
        }
        if(j%2==0){
            V q=p+V{0,6.69f};float z=ground(q);
            if(!clear(q,.63f))continue;
            pole({q,z},{q,z+5.144f},.083f,steel,8,.61f);
            cylinder(q,z,.159f,.497f,steel);
            block(q,q,.159f);
            for(float s:{-1.f,1.f}){
                V end=q+V{0,s*1.26f};
                pole({q,z+4.48f},{end,z+5.04f},.041f,steel);
                oval({end,z+4.95f},.285f,.101f,.423f,{0xf9eeca,Bulb},12,6);
                box(end,north,.88f,.633f,z+5.04f,.113f,steel);
                light({end,z+4.78f},13.6f,41.4f,{1,.819f,.547f});
            }
        }
    }
    for(float x:{-34.f,-46.f,-55.f})planter({x,23.48f},east);
    // The south-side pedestrian stream runs between the shopfronts and trees.
    planter({-17.31f,-3.63f},north);
    for(float x:{8.2f,21.6f,33.7f})planter({x,-8.22f},east);
    for(float x:{10.f,18.f,25.f,32.f,45.f})planter({x,22.42f},east);
    places::finishFronts(*this);
    places::roadsideRows(*this);
}
}
