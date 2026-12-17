#include "../world.hpp"
namespace village {
void World::streetFurniture(){
    V east{1,0},north{0,1};
    auto bench=[&](V p,V u){
        float y=ground(p);select(p,1);
        for(float s:{-.77f,.77f})box(p+u*s,u,.082f,.53f,y,.43f,{0x454342,Steel});
        for(int i=-2;i<=2;i++)box(p+u.left()*(i*.104f),u,1.92f,.091f,y+.44f,.072f,{0x976447,Wood});
        solid(p,u,1.91f,.56f);
    };
    bench({-35,-4.75f},east);bench({-31,20.16f},east);
    for(auto& f:data)if(f.type=='S'){
        V p=f.pts[0],u=fabsf(p.x)>270?east:north;
        if(p.x>0&&p.x<80)u=-north;
        float y=ground(p);select(p,1);
        for(float s:{-2.4f,2.4f}){
            V q=p+u*s;box(q,u,.15f,.55f,y,2.61f,{0x595b5b,Steel});block(q,q,.2f);
        }
        box(p,u,5.36f,1.84f,y+2.51f,.175f,{0x395259,Steel});
        face(p-u.left()*.93f,u,3.2f,y+2.21f,.54f,{uint32_t(p.z>60&&p.z<100?28:63),Sign});
        face(p+u.left()*.55f,u,4.8f,y+.41f,2.01f,{0x859c9e,Glass});
        bench(p,u);
    }
    for(int j=0;j<8;j++){
        V p{-138.f+15*j,-118.f+.097f*15*j};
        float y=ground(p);select(p,1);box(p,east,4,3,y,.48f,{0x969088,Granite});solid(p,east,4,3);
        tree(p,7);bench(p-north*2.21f,east);bench(p+north*2.21f,east);
    }
}

void World::entranceObjects(){
    V east{1,0},north{0,1};
    {
        V c{108,6};float y=ground(c);select(c,1);
        box(c,east,3.3f,.71f,y,.28f,{0xd5cbc4,Granite});
        box(c,east,.58f,.54f,y+.28f,.99f,{0xdf812b,Steel});
        for(int j=0;j<7;j++)box(c+north*(.3f+.38f*j),north,.38f,.075f,y+1.13f,.099f,{j%2?0xe1472bu:0xf0eee6u,Steel});
        block(c-north*.3f,c+north*2.91f,.13f);
        for(float s:{-1.f,1.f})for(int i=0;i<9;i++){
            V p{99+i*2.88f,6+s*5.03f};float g=ground(p);
            pole({p,g},{p,g+1.22f},.076f,{0x70503a,Wood});
            if(i<8)for(float h:{.53f,1.1f})pole({p,g+h},{p+east*2.88f,g+h-.017f},.058f,{0x754836,Wood});
        }
    }
    for(V p:vector<V>{{106,11},{-104,-106},{-34,-6}}){
        select(p,1);float y=ground(p);
        box(p,east,2.32f,.29f,y,1.51f,{0x423e38,Stone});
        face(p-north*.151f,east,2.25f,y+.31f,1.11f,{p.x>0?29u:p.z<-60?30u:57u,Sign});
        solid(p,east,2.32f,.3f);
    }
}
}
