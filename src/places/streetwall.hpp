#pragma once
#include "elevations.hpp"

namespace village::places {
// Street appearances only. Never a parcel, tenant, entrance or access lookup.
enum class Skin { Generic, Civic, Station, Parade, Blue, Zinc, Gallery, Screen };
Skin streetSkin(const World&,const Feature&,V centre,V outward,float width);
bool streetWall(World&,const Feature&,V centre,V p,V u,float width,float y,const Elevation&);
}
