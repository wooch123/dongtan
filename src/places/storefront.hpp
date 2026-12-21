#pragma once
#include "../world.hpp"

namespace village::places {
inline constexpr float leafOffset=.038f;
// Signs follow the surveyed wall direction, independent of unit numbers.
// Reserve the directory bay before assigning any merchandise frontage.
vector<int> signSlots(int count,int lobby,const vector<int>& ordered);
// Metres along a single wall. Leave the shared masonry pier outside the glass.
struct Front {
    float left,right,centre,width,head;
    bool automatic;
    float jamb(float side)const{return centre+side*width*.5f;}
};
inline Front layout(float bay,int shop,bool display,unsigned variant){
    const bool automatic=shop==0||shop==21||shop==3||shop==2||shop==40||shop==44;
    const float width=display?0.f:bay<3.8f?1.12f:automatic?2.08f:bay<5?1.76f:1.91f;
    const float offset=bay<4.8f||shop==3?0.f:shop==2?.18f:variant%3==0?-.16f:.15f;
    const float left=-bay*.5f+.29f,right=bay*.5f-.12f;
    const float centre=clamp(offset*bay,left+.18f+width*.5f,right-.18f-width*.5f);
    return {left,right,centre,width,automatic?2.46f:2.59f,automatic};
}

// A fixed display centred on the glazing can replace the lower mullions.
struct DisplayCase {float width=0,top=0;};
enum class Sides {Room,Custom,ShadeLeft};
void storefront(World&,const Front&,V q,V u,float floor,int shop,unsigned room,uint32_t trim,
                bool poster,unsigned advert,bool canopy,bool arch,DisplayCase display={},Sides sides=Sides::Room);
void hangingSign(World&,V anchor,V u,float y,unsigned sign,bool tall);
void arcade(World&,const Front&,V q,V u,float floor,int art,unsigned variant,bool stone);
void roofPlant(World&,const Feature&,V centre,float top);
}
