#pragma once
#include "../world.hpp"

namespace village::places {
enum class Form { Plaza, Mixed, Office, Hotel, Mall, Facility };
struct Listing {
    int floor, through, label;
    int art=-1;           // Historical exterior artwork, never inferred from an address.
    V outward{};
    bool signOnly=false;
};
struct Block {
    Form form{};
    int levels=0, retail=0, base=0, title=-1, address=-1;
    vector<Listing> directory;
    bool south=false;
};
struct Survey {
    std::map<std::string,Block> blocks;
    vector<std::string> labels;
    int rejected=0;
    int streetText=-1;
};
const Survey& survey();
const Block* record(const Feature& f);
void applySurvey(World& w);

// The B shop tiles retain their original indices. Their lower strips hold
// small wayfinding panels sampled with cropped UVs, without a new draw pass.
struct LabelRect { int tile,x,y; };
// 32..52 share their top strips with street lettering. 53..55 are
// reserved for the south shops. These four unused full tiles have no
// geometry on either map. The mesh audit rejects new full-tile users.
inline constexpr int labelWidth=224, labelHeight=30, labelsPerTile=24;
inline constexpr int legacyLabels=21*labelsPerTile;
inline constexpr int spareTiles[]={60,56,59,27};
inline constexpr int sparePerTile=32;
inline constexpr int labelCount=legacyLabels+int(std::size(spareTiles))*sparePerTile;
inline constexpr LabelRect labelRect(int index){
    if(index<0||index>=labelCount)return {-1,0,0};
    if(index<legacyLabels)
        return {32+index/labelsPerTile,(index%4)*labelWidth,72+(index%labelsPerTile/4)*labelHeight};
    int slot=index-legacyLabels;
    return {spareTiles[slot/sparePerTile],(slot%4)*labelWidth,8+(slot%sparePerTile/4)*labelHeight};
}
static_assert(labelRect(legacyLabels-1).y+labelHeight<=256);
static_assert(labelRect(labelCount-1).y+labelHeight<=256);
void plaque(World& w,V at,V u,float width,float base,float height,int label);
}
