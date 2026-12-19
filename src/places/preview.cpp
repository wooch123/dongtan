#include "../world.hpp"
#include "places.hpp"
#include "survey.hpp"

namespace village::places {
// A fictional block plan for checkouts without the local building dataset.
// Only the named intersection and hotel models in the public walking tour
// demonstrate survey facades. No inference from preview ID or nearest address.
static void addPreviewBuildings(World& w){
    auto building=[&](int id,int floors,vector<V> corners,const char* model=""){
        Feature f;
        f.name=model;f.type='B';f.id=id;f.levels=floors;f.use=id==8?11101:floors>=16?2001:4999;
        f.pts=std::move(corners);
        w.data.push_back(std::move(f));
    };
    auto rect=[&](int id,int floors,float x,float z,float width,float depth,const char* model=""){
        building(id,floors,{{x,z},{x+width,z},{x+width,z+depth},{x,z+depth}},model);
    };
    // Keep the corner entrances facing the four pedestrian crossings.
    building(1,38,{{6,-15},{6,-41},{18,-41},{18,-37},{42,-37},
                   {42,-41},{54,-41},{54,-10},{12,-10},{9,-12}},"106-1");
    building(2,9,{{4,32},{12,24},{51,24},{55,28},{55,50},{4,50}},"92-7");
    rect(3,1,-38,-48,22,16,"103-7");
    building(4,19,{{-28,24},{-22,30},{-22,55},{-70,55},{-70,24}},"93-8");
    rect(5,8,-64,-27,22,19);
    rect(6,5,-64,-50,22,18);
    rect(8,29,10,60,46,29,"92-6");
    rect(15,38,-149,26,66,47);
    rect(90,45,-286,33,28,31);
    rect(100,49,-337,40,31,34);
    rect(122,53,-274,-53,29,30);
    rect(159,43,-344,-60,32,32);
    for(int i=0;i<3;++i)rect(3000+i,6+i,-149.f+26*i,-40,22,31);
    // Follow the bend of R1081 without moving the north shop row.
    for(int i=0;i<4;++i){
        float setback=i==3?5.f:i==2?1.5f:0.f;
        rect(3010+i,7,-142.f+30*i,-156+setback,25,16-setback);
    }

    // In the distance, place simple blocks only on open lots. Keep the
    // playable centre, the east park and the foreground landmarks clear.
    int index=4000;
    for(int row=-14;row<=14;++row)for(int col=-14;col<=14;++col){
        V c{col*41.f,row*41.f};
        if(c.x>85&&c.x<360&&fabsf(c.z)<300)continue;
        if(c.x>=-195&&c.x<=95&&fabsf(c.z)<190)continue;
        if(c.x>=-380&&c.x<=-220&&fabsf(c.z)<100)continue;
        bool available=true;
        for(float z=-14;z<=14&&available;z+=1)
            for(float x=-14;x<=14;x+=1){
                auto m=w.pixel(c+V{x,z});
                if(m.asphalt||m.path){available=false;break;}
            }
        if(!available)continue;
        int floors=5+(row*17+col*13+500)%22;
        rect(index++,floors,c.x-11,c.z-10,22,20);
    }
}

// Apply B's reviewed layout here, before collision, facades and the minimap
// consume the same footprints. Keep the local source files immutable.
void prepareBuildings(World& w){
    if(!w.localBuildings)addPreviewBuildings(w);
    applySurvey(w);
    if(!w.localBuildings)return;
    // The literary museum is one two-storey building. Use the reviewed
    // height only for a unique unlinked cultural building in G14.
    Feature* museum=nullptr;
    for(auto& f:w.data){
        if(f.type!='B'||f.use!=21999||!f.name.empty()||f.pts.empty())continue;
        V c{};
        for(auto p:f.pts)c=c+p;
        c=c*(1.f/f.pts.size());
        if(c.x<100||c.x>=300||c.z<300||c.z>500)continue;
        if(museum)return;
        museum=&f;
    }
    if(museum&&museum->levels==1)museum->levels=2;
}
}
