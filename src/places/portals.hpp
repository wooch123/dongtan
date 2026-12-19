#pragma once
#include "survey.hpp"

namespace village::places {
// Fractions along the CCW wall, matching the adjacent curb work.
// Keep these features off stand-in buildings, even those of the same size.
enum class Reveal { None, Asia, Jeil, Valley, Centre, Ginseng, WorldPlaza, Dream, Bella, Icon, Jo, Blue,
                    Tarae, Prime, Gwangjang, Wonyoung, Paragon, Star, Stay, Mirae, Hansol, EnterPrime, HOne };
// Text observed above or inside the parking reveals. These are neither
// registry names nor tenant locations. Append without renumbering.
enum PortalText { CentreTitle=legacyLabels, RedPanel, Basement, DreamTitle,
                  BellaTitle, BellaParking, IconTitle, IconParking };
inline constexpr const char* portalNames[]={"센타프라자","정관장","지하주차장","드림프라자",
                                             "호텔벨라  8F","Parking","HOTEL ICON","P  주 차 장"};
// The Bella directory row followed IconParking at 512. Keep its position
// while extending the wall captions independently of the registry.
enum WallText { JoTitle=IconParking+2, JoParking, JoDigits, JoRestaurant, BlueParking,
                TaraeWarning, TaraeBeef, PrimeHotel, GwangjangGarage, WonyoungNotice,
                ParagonP, Tailor, StarP, StayP, MiraeTop, MiraeLower, HansolP, EnterP, HOneP };
inline constexpr const char* wallNames[]={"호텔애니콜","주 차 장","7080","불티나 꼬막짬뽕","Parking",
                                          "정기주차","3STAR 한우","COZY HOTEL  8F","지 하 주 차 장","진입금지",
                                          "P  Parking","옷  수  선","스타프라자 주차장 입구","PARKING",
                                          "미래도 프라자","전용주차장","한솔주차장","엔터프라임주차장",
                                          "OUT  나가는 곳  P  들어가는 곳  IN"};
static_assert(legacyLabels+std::size(portalNames)+1==JoTitle);
static_assert(JoTitle+std::size(wallNames)<=labelCount);
struct Mouth {
    Reveal form=Reveal::None;
    float fraction=0, width=0, approach=0;
    int bay=-1;
};

inline Mouth mouth(const World& w,const Feature& f,V u,float span){
    if(!w.localBuildings||f.type!='B'||!record(f))return {};
    if(u.z<-.93f){
        if(f.name=="92-7"&&span>23&&span<25)return {Reveal::Star,.16f,6.2f,7.2f,0};
        if(f.name=="92-6"&&span>28&&span<30)return {Reveal::Stay,.13f,5.8f,7.2f,0};
        if(f.name=="106-2"&&span>25&&span<27)return {Reveal::Jo,.105f,3.7f,3.4f,0};
        if(f.name=="106-7"&&span>11&&span<12)return {Reveal::Blue,.38f,6.4f,3.4f,0};
        if(f.name=="106-3"&&span>22&&span<24)return {Reveal::Bella,.16f,5.6f,3.4f,0};
        if(f.name=="106-5"&&span>26&&span<28)return {Reveal::Icon,.89f,3.7f,3.4f,3};
    }
    if(u.x<-.94f){
        // The Mirae passage is west of the end of the north wall. Its
        // gateway is outside the footprint, not through a storefront.
        if(f.name=="104-3"&&span>21&&span<23)return {Reveal::Mirae,1.f+2.05f/span,3.4f,7.2f};
        if(f.name=="104-2"&&span>21&&span<22)return {Reveal::Hansol,.86f,3.f,7.2f,2};
        if(f.name=="104-1"&&span>20&&span<21)return {Reveal::HOne,.20f,6.4f,5.4f,0};
    }
    if(u.x<-.94f&&span>19&&span<21){
        if(f.name=="104-6")return {Reveal::Prime,.87f,3.7f,5.4f,2};
        if(f.name=="104-5")return {Reveal::Gwangjang,.13f,3.7f,5.4f,0};
    }
    if(u.x>.94f){
        if(f.name=="106-1"&&span>9.5f&&span<10.5f)return {Reveal::Paragon,.5f,7.2f,11.f,0};
        if(f.name=="103-8"&&span>21&&span<23)return {Reveal::Tarae,.87f,3.9f,5.4f,2};
        if(f.name=="103-11"&&span>19&&span<20)return {Reveal::EnterPrime,.87f,3.5f,7.5f,1};
        if(f.name=="103-10"&&span>23&&span<25)return {Reveal::Wonyoung,.87f,3.6f,5.4f,2};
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
