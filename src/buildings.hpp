#pragma once
#include "world.hpp"

namespace village::buildings {
// Project routing, not a cadastral classification. A height alone cannot tell
// an officetel or a hotel from a block of flats.
enum class Role { Apartment, Mixed, Places };
constexpr Role role(int id,int use){
    switch(id){
    case 1: case 4: case 15: case 43: case 44: case 58: return Role::Mixed;
    case 8: case 9: case 22: case 33: return Role::Places;
    default: return use==2001?Role::Apartment:Role::Places;
    }
}
inline Role role(const Feature& f){return role(f.id,f.use);}

// The podium owner supplies the actual roof elevation, not just a floor count.
struct Podium {V centre; int floors; float top;};
}
