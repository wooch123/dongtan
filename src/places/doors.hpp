#pragma once
#include "../world.hpp"

namespace village::places {
// Metres in the ground plane. Centre lies on the recessed glass leaf.
// The first .56 m from the leaf includes the sill and player collision radius.
struct Door {
    V centre,outward;
    float width,depth;
    int art; // Existing artwork: 0 GS25, 1 Starbucks.
};

// Call after World::build. Only surveyed exterior shop doors in the pilot.
vector<Door> pilotDoors(const World&);
}
