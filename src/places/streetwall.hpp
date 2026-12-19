#pragma once
#include "elevations.hpp"

namespace village::places {
// Street appearances only. No parcel, entrance or access lookup.
enum class Skin { Generic, Civic, Station, Parade, Blue, Zinc, Gallery, Screen,
                  Court, WestShops, EastShops, BrickHouse, Sill, Noodles, Corner, Yellow,
                  Steam, Slate, Pantry, Museum, SouthRow, Grill, Frost, Bars, PaleBrick, Bend,
                  Roundels, LongGallery, BrickBase };
// Visible lettering only, in an appended part of the existing small-label atlas.
inline constexpr const char* streetNames[]={"Pancake Pantry","염소본가","ssecar Steam","짱구",
                                            "숯겹살집","노작홍사용문학관","화성시미디어센터"};
Skin streetSkin(const World&,const Feature&,V centre,V outward,float width);
bool plazaVault(World&,const Feature&,V centre,float y,float bottom);
bool streetWall(World&,const Feature&,V centre,V p,V u,float width,float y,const Elevation&);
}
