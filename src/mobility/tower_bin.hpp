#pragma once
#include "northshops.hpp"

namespace village::mobility::northshops {
inline constexpr float towerMeter=38.755f;
inline constexpr float towerStop=towerMeter+.454f;
// The June view along the row of black grilles shows a wheeled
// container just east of the blue meter. Its position varies by season.
struct TowerBin {
    V bin,sack,wrap,scrap,out;
    explicit TowerBin(const Lane& lane):
        bin(lane.kerb(towerMeter+.685f,-1,.646f)),
        sack(lane.kerb(40.054f,-1,.686f)),
        wrap(lane.kerb(40.282f,-1,.376f)),
        scrap(lane.kerb(40.457f,-1,.815f)),
        out(lane.frame(towerMeter).u.left()){}
    static constexpr unsigned lid=0xee8f55;
};
}
