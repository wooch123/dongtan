#include "../../src/places/storefront.hpp"
#include <iostream>
using namespace village;
namespace {
World world;
int failures=0;
void check(bool pass,const char* message){
    if(!pass){std::cerr<<"FAIL "<<message<<'\n';++failures;}
}

bool approach(V p,V forward,float distance,float halfWidth){
    // Sample player centres. The collision solver adds 29 cm on either side.
    float margin=halfWidth-.29f;
    int cols=max(1,int(ceilf(20*margin))),rows=max(1,int(ceilf(10*distance)));
    for(int i=0;i<=cols;i++)
        for(int j=0;j<=rows;j++){
            V q=p+forward*(distance*j/rows)+forward.left()*(margin*(2.f*i/cols-1));
            if(!world.clear(q,.29f)){
                if(!world.localBuildings)std::cerr<<"Obstacle near "<<q.x<<", "<<q.z<<'\n';
                return false;
            }
        }
    return true;
}
}

int main(){
    for(int cm=230;cm<=1300;cm+=5)for(int shop:{0,1,2,3,7,21,32,40})
        for(int k=0;k<3;k++)for(bool display:{false,true}){
            auto f=places::layout(cm*.01f,shop,display,k);
            check(f.left+.17f<f.jamb(-1)&&f.jamb(1)<f.right-.17f,"door clips a pier");
            check(display?f.width==0:f.width>=1.f,"door width");
        }
    world.build();
    check(approach({3,-3},{0,1},20,2.55f),"east crosswalk");
    check(approach({-24.8f,-2.7f},{0,1},20,2.55f),"west crosswalk");
    check(approach({-20,20},{1,0},20,2.25f),"north crosswalk");
    check(approach({-14.32f,-4.34f},{1,0},10.64f,1.2f),"south crosswalk");
    auto path=[](V a,V b,float radius=.29f){
        check(approach(a,(b-a).unit(),(b-a).len(),radius),"pedestrian or guide strip clearance");
    };
    for(float x:{-21.37f,1.37f})path({x,23},{x,54},.32f);
    for(float z:{18.99f,-5.33f})path({7,z},{55.3f,z-.62f},.32f);
    path({-21.19f,23},{-21.19f,52});
    path({-20.97f,20},{.97f,20},.32f);
    path({6.8f,21.87f},{57,21.08f});
    path({3,-6.52f},{53,-7.34f});
    for(float z:{-114.f,-112.f,-110.f})path({-135,z},{-29,z+10});
    check(approach({111,6},{1,0},19,1.1f),"park centre path");
    check(!world.clear({120.6f,11.03f},.29f),"walk-through park railing");
    int doors=0;
    vector<V> stops;
    // Inspect the built mesh so a forgotten shop or a displaced stop fails even
    // when the layout helper by itself still returns correct dimensions.
    for(const auto& [key,b]:world.batches){
        for(size_t i=0;i+3<b.vert.size();i++){
            const auto& a=b.vert[i];const auto& d=b.vert[i+1];
            if(a.color!=d.color||a.uv.z!=0||d.uv.z!=0||a.uv.x>=d.uv.x)continue;
            V p=(a.p.flat()+d.p.flat())*.5f;
            V outward=-(d.p.flat()-a.p.flat()).unit().left();
            if(a.color==Paint(28,Sign).code()||a.color==Paint(63,Sign).code()){
                stops.push_back(p-outward*1.002f);
                check(approach(p,outward,.6f,.61f),"shelter boarding area");
            }
            // Only the door spans a cropped interval strictly inside the room UVs.
            if((a.color>>24)!=Shop||a.uv.x<=.001f||d.uv.x>=.999f)continue;
            if(p.x< -31||p.x>55||p.z< -16||p.z>32)continue;
            ++doors;
            check(approach(p+outward*.56f,outward,1.f,.61f),"shop approach");
        }
    }
    if(!world.localBuildings){
        check(doors>=16,"missing central doors");
        for(auto& f:world.data)if(f.type=='S'&&f.pts[0].len()<=radius)
            check(std::any_of(stops.begin(),stops.end(),[&](V p){return (p-f.pts[0]).len()<4.21f;}),"unserved stop");
    }
    check(doors>0&&!stops.empty(),"missing storefronts or shelters");
    std::cout<<doors<<" central doors, "<<stops.size()<<" shelters, "<<failures<<" failures\n";
    return failures?1:0;
}
