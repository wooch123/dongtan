#pragma once
#include "elevations.hpp"

namespace village::places {
bool hallFace(const World& w,const Feature& f,V p,V u,float width);
bool landmarkWall(World& w,const Feature& f,V p,V u,float width,float y,const Elevation& e);
bool twinPortals(const World& w,const Feature& f,V u,int count);
void garageFront(World& w,V p,V u,float span,float y,float top);
}
