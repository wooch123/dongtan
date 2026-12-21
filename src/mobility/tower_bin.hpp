#pragma once
#include "northshops.hpp"

namespace village::mobility::northshops {
// The June view along the row of black grilles shows a wheeled
// container just east of the blue meter. Its position varies by season.
struct TowerBin {
    V bin,sack,wrap,scrap,out;
    explicit TowerBin(const Lane& lane):
        bin(lane.kerb(39.64f,-1,.655f)),
        sack(lane.kerb(40.254f,-1,.686f)),
        wrap(lane.kerb(40.482f,-1,.376f)),
        scrap(lane.kerb(40.657f,-1,.815f)),
        out(lane.frame(39.64f).u.left()){}
    static constexpr unsigned lid=0xee8f55;
};
}
