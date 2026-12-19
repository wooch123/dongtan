#pragma once
#include "storefront.hpp"
#include "survey.hpp"

namespace village {
struct Canvas;
namespace places {
void southSigns(Canvas&);
void streetHeaders(Canvas&);
// Only the upper 64 pixels of these tiles. Directory cells start at y=72.
enum Header { Fire=32,Agency,Grill,Brunch,Hair,Ticket,Chicken,Port,Puff,Noodles,
              Dance,Art,Number18,Fish,Seafood,Pub,Mart,Valley,Parking,Cozy,Gyodae };
bool streetBay(World&,const Feature&,const Block&,const Front&,V,V,float,float,int,int,bool,unsigned);
void streetLobby(World&,const Feature&,V,V,float,const Front&);
void southCorner(World&,V,V,float,float);
struct Elevation;
void primeUpper(World&,const Feature&,const Elevation&,size_t edge,V p,V u,float width,float y);
void marketBay(World&,const Block&,const Front&,V q,V u,float bay,float floor,
               int index,int count,bool entrance,unsigned room);
void primeFascia(World&,V centre,V u,float span,float floor,int art);
void southWindow(World&,const Front&,V q,V u,float floor,unsigned variant);
float valleyScale(int floor);
void valleyPortal(World&,V q,V u,float bay,float bottom,float top,float opening,float offset);
void valleyTank(World&,V q,V u,DisplayCase tank,float floor);
void valleyStep(World&,V a,V b,float y,bool top);
void valleyWindow(World&,const Front&,V q,V u,float floor,int bay);
void highvillWall(World&,const Elevation&,V p,V u,float width,float ground);
// NN2 confirms a recess, not its measurement. Use the same model depth
// for the shell, existing lobby glazing and approach tests.
inline constexpr float highvillDepth=1.38f;
void highvillReveal(World&,V q,V u,const Front&,float bottom,float top);
void highvillWindow(World&,const Front&,V q,V u,float floor,int bay);
}
}
