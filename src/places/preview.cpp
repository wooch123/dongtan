#include "../world.hpp"
#include "places.hpp"

namespace village::places {
// A fictional block plan for checkouts without the local building dataset.
// Landmark IDs select the shop fronts and tower presets in houses.cpp.
static void addPreviewBuildings(World& w){
    auto building=[&](int id,int floors,vector<V> corners){
        Feature f;
        f.type='B';f.id=id;f.levels=floors;f.use=id==8?11101:floors>=16?2001:4999;
        f.pts=std::move(corners);
        w.data.push_back(std::move(f));
    };
    auto rect=[&](int id,int floors,float x,float z,float width,float depth){
        building(id,floors,{{x,z},{x+width,z},{x+width,z+depth},{x,z+depth}});
    };
    // Keep the corner entrances facing the four pedestrian crossings.
    building(1,38,{{6,-15},{6,-41},{18,-41},{18,-37},{42,-37},
                   {42,-41},{54,-41},{54,-10},{12,-10},{9,-12}});
    building(2,9,{{4,32},{12,24},{51,24},{55,28},{55,50},{4,50}});
    rect(3,1,-38,-48,22,16);
    building(4,19,{{-28,24},{-22,30},{-22,55},{-70,55},{-70,24}});
    rect(5,8,-64,-27,22,19);
    rect(6,5,-64,-50,22,18);
    rect(8,29,10,60,46,29);
    rect(15,38,-149,26,66,47);
    rect(90,45,-286,33,28,31);
    rect(100,49,-337,40,31,34);
    rect(122,53,-274,-53,29,30);
    rect(159,43,-344,-60,32,32);
    for(int i=0;i<3;++i)rect(3000+i,6+i,-149.f+26*i,-40,22,31);
    for(int i=0;i<4;++i)rect(3010+i,7,-142.f+30*i,-156,25,16);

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
}
}
