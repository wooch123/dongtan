#pragma once
#include "storefront.hpp"
#include "survey.hpp"

namespace village {
struct Canvas;
namespace places {
void southSigns(Canvas&);
void marketBay(World&,const Block&,const Front&,V q,V u,float bay,float floor,
               int index,int count,bool entrance,unsigned room);
void primeFascia(World&,V centre,V u,float span,float floor,int art);
void southWindow(World&,const Front&,V q,V u,float floor,unsigned variant);
}
}
