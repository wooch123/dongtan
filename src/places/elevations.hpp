#pragma once
#include "survey.hpp"
#include "storefront.hpp"

namespace village::places {
// Storeys are numbered as in the register. A parking or office band may
// occupy the same wide lower volume as the shops without being retail.
struct Elevation {
    int base,retail,levels;
    bool deck,hotel,office;
    float first;
    float slab(int floor)const;
};
Elevation elevation(const Feature& f,bool shops);
void upperWalls(World& w,const Feature& f,const Elevation& levels,V centre,float y,uint32_t color);
void lobby(World& w,V q,V u,float floor,const Front& front,const Block& block,bool valley=false,bool rightPier=false,bool compact=false);
size_t frontage(const World& w,const Feature& f,V normal={});
}
