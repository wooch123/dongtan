#pragma once
#include "../world.hpp"

namespace village::mobility::northshops {
// This header signals that the two bins by the ramp belong to the
// dynamic collection. The Places-only build retains the fixed pair.
struct LeadersBins {
    V corner,along,out;
    explicit LeadersBins(const World& w){
        const auto& wall=w.find(108).pts;
        corner=wall[3];
        along=(corner-wall[2]).unit();
        out=-along.left();
    }
    V centre(int i)const{
        // Leave room for the lid corners to turn beside the mirror post.
        // Set the orange bin just beyond the raised shop threshold.
        return corner-along*(i?.18f:1.02f)+out*(i?.92f:1.13f);
    }
    V facing(int i)const{return (out+along*(i?-.084f:.125f)).unit();}
};
}
