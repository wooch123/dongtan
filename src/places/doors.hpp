#pragma once
#include "../world.hpp"

namespace village::places {
// Metres in the ground plane. Centre lies on the recessed glass leaf.
// The first .56 m from the leaf includes the sill and player collision radius.
struct Door {
    V centre,outward;
    float width,depth;
    int art; // 0 GS25, 1 Starbucks, 53 Future Market, 54 Bukchangdong.
};

// Call after World::build. Only surveyed exterior shop doors in the pilot.
vector<Door> pilotDoors(const World&);
// After build, in art order. Wait at centre + outward * (.76 m for 53,
// 1.19 m for 54). The clear strip extends from .56 m to depth.
vector<Door> southDoors(const World&);
}
