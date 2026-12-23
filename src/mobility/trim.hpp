#pragma once
#include "../world.hpp"

namespace village::mobility {
void plate(World& w,V p,V front,float y,unsigned id,bool commercial=false);
void trim(World& w,V p,V u,int model,float length,float y,unsigned id,bool commercial=false);
enum class ParkingTrim {Standard,Taxi,Courier,BlackCourier,CivicBike,RedCourier,PlazaScooter};
void parkRedCourier(World&,V p,V u);
void courierTrim(World& w,size_t start,V p,V u,float y,ParkingTrim finish);
void coachwork(World& w,V p,V u,float length,float y,bool bus);
void seatOnGround(World& w,size_t start,V p,V u,float halfAxle,float track,float offset=0);
}
