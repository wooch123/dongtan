#pragma once
#include "survey.hpp"

namespace village::places {
// Fractions along the CCW wall, matching the adjacent curb work.
// Keep these features off stand-in buildings, even those of the same size.
enum class Reveal { None, Asia, Jeil, Valley };
struct Mouth {
    Reveal form=Reveal::None;
    float fraction=0, width=0, approach=0;
    int bay=-1;
};

inline Mouth mouth(const World& w,const Feature& f,V u,float span){
    if(!w.localBuildings||f.type!='B'||!record(f))return {};
    if(u.x>.94f){
        if(f.name=="107-7"&&span>33&&span<36)return {Reveal::Asia,.10f,5.5f,10.f,0};
        if(f.name=="107-8"&&span>26&&span<29)return {Reveal::Jeil,.875f,5.4f,12.f,3};
    }
    if(u.x<-.94f&&f.name=="107-2"&&span>33&&span<37)
        return {Reveal::Valley,.89f,5.6f,7.f};
    return {};
}
}
