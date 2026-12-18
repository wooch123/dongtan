#pragma once
#include "storefront.hpp"
#include "survey.hpp"

namespace village {
struct Canvas;
namespace places {
void southSigns(Canvas&);
struct Elevation;
void primeUpper(World&,const Feature&,const Elevation&,size_t edge,V p,V u,float width,float y);
void marketBay(World&,const Block&,const Front&,V q,V u,float bay,float floor,
               int index,int count,bool entrance,unsigned room);
void primeFascia(World&,V centre,V u,float span,float floor,int art);
void southWindow(World&,const Front&,V q,V u,float floor,unsigned variant);
float valleyScale(int floor);
void valleyStep(World&,V a,V b,float y,bool top);
void valleyWindow(World&,const Front&,V q,V u,float floor,int bay);
void highvillWall(World&,const Elevation&,V p,V u,float width,float ground);
void highvillWindow(World&,const Front&,V q,V u,float floor,int bay);
}
}
