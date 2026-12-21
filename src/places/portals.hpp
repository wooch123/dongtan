#pragma once
#include "survey.hpp"

namespace village::places {
// Fractions along the CCW wall, matching the adjacent curb work.
// Keep these features off stand-in buildings, even those of the same size.
enum class Reveal { None, Asia, Jeil, Valley, Centre, Ginseng, WorldPlaza, Dream, Bella, Icon, Jo, Blue,
                    Tarae, Prime, Gwangjang, Wonyoung, Paragon, Star, Stay, Mirae, Hansol, EnterPrime, HOne,
                    Spes, STown, HyperExit, HyperEntry, GWell, CentralCity, Triumph, Bandal, Geoseong, DNC, Cheonnyeon, Skyview,
                    Stars, ParagonIn, ParagonOut, Gold, Magellan, WeaverSide, WeaverFront,
                    Samsung, Story, Turntable, Business, Serim, Seongjin, Yonsei, Dongjin, Geosan };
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
                ParagonP, Tailor, StarP, StayP, MiraeTop, MiraeLower, HansolP, EnterP, HOneP,
                SpesName, TownP, HyperOut, Davich, HyperIn, WillSign, GWellP, CityName, CityP,
                Gyeongseong, GolfParking, WithNotice, VehicleEntry, BestHospital, BestParking,
                No14, No18, No20, SuseongTitle, SuseongLanes, IPlazaPark, LeadersInfo, Bonjuk, GigaFish, IPlazaEntry,
                EinsteinTitle, LohasGarage, LohasFood, CielP, GreenFive, GreenFour, GreenThree, GreenBar,
                ParkShop, ParkRamp, CityShop, HotelJ, Jeongcheol, EelTown, StrikeBoard, GrillGuide,
                GameLand, Daegu, HighvillSilver, HighvillBronze,
                BansongName, BansongOffice, BansongDoor, Hydrant, DispatchLimit, Enforcement,
                TowerToast, TowerAuto, TowerSide, TowerMobile, TowerCake, TowerHall,
                TowerPink, TowerPhone, IpClothing, IpSnack, IpBank, IpMini, Ip196, IpCash,
                RedName, RedSide, RedFood, CivicCrown, CivicEntry, CivicNumber, TowerGrille, TowerNumber };
inline constexpr const char* wallNames[]={"호텔애니콜","주 차 장","7080","불티나 꼬막짬뽕","Parking",
                                          "정기주차","3STAR 한우","COZY HOTEL  8F","지 하 주 차 장","진입금지",
                                          "P  Parking","옷  수  선","스타프라자 주차장 입구","PARKING",
                                          "미래도 프라자","전용주차장","한솔주차장","엔터프라임주차장",
                                          "OUT  나가는 곳  P  들어가는 곳  IN",
                                          "Spes Parking","주 차 장 입 구","OUT    HYPERION","DAVICH Optical",
                                          "P    IN   PARKING","24시 윌동물의료센터","OUT       IN","센트럴시티","PARKING",
                                          "경성순대국","GOLFZON PARK  주차장 입구","위드아동발달상담센터",
                                          "차량출입구","베스트아이들병원","P","14","18","20",
                                          "수성프라자","OUT   제한높이 2.3M   IN",
                                          "동탄 아이프라자 주차장","리더스프라자 INFORMATION","본죽&비빔밥","기가막회","I'PLAZA",
                                          "아인슈타인 타워","지 하 주 차 장","더맛있는족발보쌈",
                                          "P","5F","4F","3F","오뎅바",
                                          "GS25","IN    주차장    OUT","SHYMAN",
                                          "HOTEL.J","정철황소곱창","장어마을",
                                          "골프존의 스트라이크존","세광양대창 입구",
                                          "짱게임랜드","대구막창","HIGHVILL","HIGHVILL",
                                          "반송119안전센터","화성소방서","119","소화전","50","단속중",
                                          "Isaac   TOAST","365 AutoBank","농     협",
                                          "U+","동탄떡방","아인슈타인타워",
                                          "baskin  BR  robbins","휴대폰 할인매장",
                                          "속옷 · 잠옷","고봉민김밥인","신한은행",
                                          "7-ELEVEN","196","신한은행   365코너",
                                          "현대","현대","참맛집",
                                          "동탄1동 행정복지센터","동탄1동 행정복지센터","195",
                                          "香港酒店龍龍先生","2"};
static_assert(legacyLabels+std::size(portalNames)+1==JoTitle);
static_assert(JoTitle+std::size(wallNames)<=labelCount);
struct Mouth {
    Reveal form=Reveal::None;
    float fraction=0, width=0, approach=0;
    int bay=-1;
    // Optional modules and finish for a measured opening. Shared by shell
    // and door planning so the divider cannot land in a vehicle lane.
    int modules=0;
    float rise=0;
    uint32_t stone=0;
};

inline Mouth mouth(const World& w,const Feature& f,V u,float span){
    if(!w.localBuildings||f.type!='B'||!record(f))return {};
    if(u.x<-.98f){
        if(f.id==5&&f.name=="103-5"&&span>22.5f&&span<23.1f)
            return {Reveal::Geoseong,.12f,3.80f,5.64f,0,3,3.04f,0x614340};
        if(f.id==11&&f.name=="103-3"&&span>23.5f&&span<24.1f)
            return {Reveal::DNC,.89f,3.80f,6.67f,2,3,3.43f,0x453b37};
        if(f.id==19&&f.name=="103-2"&&span>23.8f&&span<24.4f)
            return {Reveal::Cheonnyeon,.11f,3.80f,6.47f,0,3,3.57f,0x86272d};
        if(f.id==26&&f.name=="103-1"&&span>18.5f&&span<18.9f)
            return {Reveal::Skyview,.14f,3.76f,5.80f,0,2,3.44f,0xb14f2d};
    }
    // The side approaches at Magellan and Weaver continue past the
    // outer corner. They are open gaps, not cuts through the shop wall.
    if(f.id==51&&f.name=="92-2"&&u.z<-.93f&&span>29.5f&&span<30.1f)
        return {Reveal::Magellan,1.f+2.95f/span,5.3f,13.f};
    if(f.id==58&&f.name=="93-1"){
        if(u.z<-.93f&&span>60&&span<61)
            return {Reveal::WeaverSide,1.f+4.4f/span,6.f,11.f};
        if(u.x<-.93f&&span>66&&span<67)
            return {Reveal::WeaverFront,.22f,6.8f,18.25f,1,7,3.37f,0x86756b};
    }
    if(f.id==43&&f.name=="93-3"){
        if(u.z<-.94f&&span>64&&span<65)
            return {Reveal::ParagonIn,.088f,6.6f,11.f,0,6,3.4f,0x826856};
        if(u.z>.94f&&span>77&&span<78)
            return {Reveal::ParagonOut,.95f,4.2f,16.f,10,11,3.28f,0x63574e};
    }
    if(f.id==59&&f.name=="93-2"&&u.z>.94f&&span>29&&span<30)
        return {Reveal::Gold,.127f,6.6f,12.f,0,4,3.17f,0x686259};
    if(f.id==63&&f.name=="94"&&u.z>.94f&&span>18.12f&&span<18.3f)
        return {Reveal::Stars,.69f,6.2f,25.f,1,2,3.57f,0x544d49};
    // The east-facing openings are on the north side of two narrow
    // gaps. The Lotteria-side opening faces a different street.
    if(u.z>.94f&&u.x<-.19f){
        if(f.id==35&&f.name=="107-4"&&span>16.f&&span<16.3f)
            return {Reveal::Yonsei,.165f,3.78f,3.48f,0,2,3.11f,0x694337};
        if(f.id==42&&f.name=="107-5"&&span>23.7f&&span<24.1f)
            return {Reveal::Dongjin,.108f,3.8f,3.32f,0,4,3.24f,0xae8169};
    }
    if(f.id==48&&f.name=="107-6"&&u.x>.94f&&u.z>.20f&&span>15.5f&&span<15.9f)
        return {Reveal::Geosan,.165f,3.72f,4.73f,0,2,2.83f,0x936854};
    // The access street turns west in front of 88-6. Test the two
    // different wall bearings, including the short return at 90-6.
    if(u.z<-.85f&&u.x<-.38f){
        if(f.id==82&&f.name=="90-8"&&span>17.9f&&span<18.2f)
            return {Reveal::Samsung,.14f,4.18f,2.71f,0,3,3.18f,0x675852};
        if(f.id==88&&f.name=="90-7"&&span>15.1f&&span<15.5f)
            return {Reveal::Story,.84f,4.14f,3.10f,1,2,3.16f,0x684b46};
        if(f.id==99&&f.name=="90-6"&&span>16.9f&&span<17.3f)
            return {Reveal::Turntable,.71f,7.94f,2.57f,0,1,3.51f,0x504c47};
        if(f.id==119&&f.name=="90-3"&&span>27.f&&span<27.4f)
            return {Reveal::Business,.15f,6.3f,2.86f,0,3,3.32f,0x252428};
    }
    if(u.x<-.84f&&u.z>.45f){
        if(f.id==125&&f.name=="88-6"&&span>24.6f&&span<24.9f)
            return {Reveal::Serim,.87f,4.2f,5.24f,2,3,3.11f,0xa19d97};
        if(f.id==132&&f.name=="88-5"&&span>15.9f&&span<16.2f)
            return {Reveal::Seongjin,.164f,3.98f,14.82f,0,2,3.04f,0x51715d};
    }
    // The hotel drive is recessed behind the two short return walls.
    if(f.id==25&&f.name=="104-8"&&u.x>.98f&&span>5.1f&&span<5.5f)
        return {Reveal::Bandal,.50f,4.20f,8.3f,0,1,3.14f,0x405949};
    // Triumph has two existing passages in the first eastern bay. Width
    // spans the pair including the centre pier. Keep garageFront in charge.
    if(f.name=="93-7"&&u.z>.94f&&int(span/6.5f)==4)
        return {Reveal::Triumph,.125f,span*.25f-.43f,8.1f,-1};
    if(u.z>.93f){
        if(f.name=="93-8"&&span>21&&span<23)return {Reveal::Spes,.78f,6.6f,5.2f,1,2,3.15f,0x1d2025};
        if(f.name=="93-6"&&span>29&&span<31)return {Reveal::STown,.16f,6.8f,10.4f,0,3,3.52f,0x90695c};
    }
    if(u.z<-.93f){
        if(f.name=="93-9"&&span>41&&span<43)return {Reveal::HyperEntry,.09f,3.8f,15.7f,0,6,3.23f,0x343638};
        if(f.name=="93-10"&&span>51&&span<53)return {Reveal::GWell,.84f,7.f,11.8f,3,4,3.91f,0xa47870};
        if(f.name=="92-3"&&span>38&&span<41)return {Reveal::CentralCity,.14f,7.f,11.f,0,4,3.22f,0x905f4b};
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
        if(f.name=="93-9"&&span>58&&span<60)return {Reveal::HyperExit,.69f,3.8f,13.6f,5,8,3.48f,0x524a47};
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

// Cache the small set of fitted driveways crossed by older street rows.
// A bare preview footprint has neither a vehicle entrance nor a keep-out.
struct DriveStrip {
    V at{},u{};
    float half=0,reach=0;
    DriveStrip(const World& w,int id,Reveal wanted){
        if(!w.localBuildings)return;
        const auto& f=w.find(id);
        if(f.pts.empty())return;
        V a=f.pts.back();
        for(V b:f.pts){
            float span=(b-a).len();
            V axis=(b-a).unit();
            auto m=mouth(w,f,axis,span);
            if(m.form==wanted){
                at=a+axis*(span*m.fraction);
                u=axis;half=m.width*.5f;reach=m.approach;
                return;
            }
            a=b;
        }
    }
    bool covers(V p,float margin)const{
        V d=p-at;
        float h=dot(d,-u.left());
        return half>0&&h>0&&h<reach+margin&&fabsf(dot(d,u))<half+margin;
    }
};
}
