#pragma once
#include "../world.hpp"

namespace village::places {
enum class Form { Plaza, Mixed, Office, Hotel, Mall, Facility };
struct Listing {
    int floor, through, label;
    int art=-1;           // Historical exterior artwork, never inferred from an address.
    V outward{};
};
struct Block {
    Form form{};
    int levels=0, retail=0, base=0, title=-1, address=-1;
    vector<Listing> directory;
};
struct Survey {
    std::map<std::string,Block> blocks;
    vector<std::string> labels;
    int rejected=0;
};
const Survey& survey();
const Block* record(const Feature& f);
void applySurvey(World& w);

// The B shop tiles retain their original indices. Their lower strips hold
// small wayfinding panels sampled with cropped UVs, without a new draw pass.
struct LabelRect { int tile,x,y; };
inline constexpr int labelCount=24*20, labelWidth=224, labelHeight=36;
inline constexpr LabelRect labelRect(int index){
    return {32+index/20,(index%4)*labelWidth,72+(index%20/4)*labelHeight};
}
void plaque(World& w,V at,V u,float width,float base,float height,int label);
}
