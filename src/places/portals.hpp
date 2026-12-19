#pragma once
#include "survey.hpp"

namespace village::places {
// Fractions along the CCW wall, matching the adjacent curb work.
// Keep these features off stand-in buildings, even those of the same size.
enum class Reveal { None, Asia, Jeil, Valley, Centre, Ginseng, WorldPlaza, Dream };
// Text observed above or inside the parking reveals. These are neither
// registry names nor tenant locations. Append without renumbering.
enum PortalText { CentreTitle=legacyLabels, RedPanel, Basement, DreamTitle };
inline constexpr const char* portalNames[]={"센타프라자","정관장","지하주차장","드림프라자"};
static_assert(legacyLabels+std::size(portalNames)<=labelCount);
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
        if(f.name=="104-12"&&span>21&&span<24)return {Reveal::Ginseng,.87f,3.5f,6.f,2};
        if(f.name=="104-11"&&span>20&&span<23)return {Reveal::WorldPlaza,.13f,3.5f,6.f,0};
        if(f.name=="104-13"&&span>22&&span<24)return {Reveal::Dream,.72f,4.35f,6.f,1};
    }
    if(u.x<-.94f&&f.name=="107-1"&&span>30&&span<32)
        return {Reveal::Centre,.12f,5.6f,7.f,0};
    if(u.x<-.94f&&f.name=="107-2"&&span>33&&span<37)
        return {Reveal::Valley,.89f,5.6f,7.f};
    return {};
}
}
