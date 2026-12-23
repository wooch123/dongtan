#pragma once
#include "../world.hpp"
namespace village::mobility {
enum class CabLivery {None,White,Yellow,Green};
void parkTaxi(World&,V p,V u,int model,uint32_t color,CabLivery livery);
void parkCourier(World&,V p,V u,bool blackCase=false);
void plazaScooter(World&,V p,V u);
void parkCivicBike(World&,V p,V u);
// Body axes are in unit bounds. Axles and track below refer to the 4.69 x
// 1.92 m moving templates (the wheel pivots in InstanceVS use this scale).
struct Auto {
    float length,width,height,rear,front,track;
};
inline constexpr Auto cars[]={
    {4.76f,1.90f,1.46f,1.329f,1.490f,.742f},
    {4.83f,1.91f,1.45f,1.319f,1.425f,.745f},
    {4.94f,1.97f,1.77f,1.403f,1.450f,.739f},
    {4.42f,1.82f,1.51f,1.375f,1.428f,.706f},
    {4.58f,1.89f,1.69f,1.467f,1.394f,.744f},
    {4.79f,1.96f,1.76f,1.367f,1.439f,.751f}
};
}
