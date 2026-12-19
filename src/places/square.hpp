#pragma once
#include "elevations.hpp"

namespace village::places {
// Wall-local profiles. Never use these identifiers to link a preview building.
bool squareUpper(World& w,const Feature& f,V p,V u,float width,float y,const Elevation& e);
bool squareHeader(World& w,const Feature& f,V q,V u,float bay,float floor,int index,int count);
}
