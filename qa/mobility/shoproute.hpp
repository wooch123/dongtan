#pragma once
#include "../../src/mobility/mallnorth.hpp"
#include "../../src/mobility/mallramp.hpp"
#include "../../src/mobility/northshops.hpp"
#include "../../src/mobility/tower_walk.hpp"
#include "../../src/mobility/west_apron.hpp"
#include "../../src/mobility/hanbit.hpp"
#include "../../src/mobility/hanbitlot.hpp"
#include "../../src/mobility/platinum.hpp"
#include "../../src/mobility/jiseong.hpp"

namespace village::mobility {
// Surveyed approaches, derived at runtime from the private map. Check
// the starting point rather than silently testing a different street.
struct ShopStop {int id; V eye,target;};
// Match the surveyed crossing, the protected shoulder, garage, hotel
// parking aisle and both mall entrances in a single nine-stop pass.
inline vector<ShopStop> eastRoute(const World& w){
    if(!w.localBuildings)return {};
    hanbit::Street street(w);
    auto& out=street.arms[3].road;
    platinum::Site site(w.find(70));
    hanbitlot::Site lot(w);
    mallnorth::Entry na(w);
    mallramp::Mouth so(w);
    return {
        {211,out.at(-.5f,1.1f),out.at(15,-2.75f)},
        {212,out.at(1.45f,.7f),out.at(8,-5.1f)},
        {213,out.at(8.35f,-.62f),out.at(19,-3.87f)},
        {214,out.at(13.62f,-4.43f),out.at(6,-4.73f)},
        {215,site.gate(7.91f,-1.07f),site.gate(.25f)},
        {216,lot.at(20),lot.at(36)},
        {217,lot.at(70),lot.at(78,5)},
        {69,so.at(12.7f,3.3f),so.at(21.77f,6.16f)},
        {95,na.at(12,-3.33f),na.at(19.1f,-6.71f)}
    };
}
// Visit each approach in all three lighting conditions. For each pass
// rotate the order to change the weather at each building as well.
inline vector<ShopStop> jiseongRoute(const World& w){
    vector<ShopStop> result;
    if(!w.localBuildings)return result;
    jiseong::Street st(w);
    constexpr int sites[]={79,77,72};
    for(int pass=0;pass<3;pass++)for(int k=0;k<3;k++){
        int id=sites[(pass+k)%3];
        for(auto c:jiseong::entries)if(c.building==id){
            auto at=[&](float x,float d){return st.edge(c.center+x,d);};
            V eye=pass==0?at(.28f,-3.85f):pass==1?at(-c.half-1.2f,1.66f):at(1.1f,1.9f);
            V target=pass==2?at(-c.half,-.4f):at(.06f,c.back-st.width(c.center));
            result.push_back({id,eye,target});
        }
    }
    return result;
}
// The green building also has a north-side garage. Use the two
// piers of the southern passage for the Hotel J approach instead.
inline vector<ShopStop> hotelRoute(const World& w){
    if(!w.localBuildings)return {};
    hanbit::Street st(w);
    const auto& a=st.arms[0];
    auto p=[&](float x,float d){return a.at(st.hotel+x,1,d);};
    return {
        {71,p(-6.11f,-2.45f),p(-3.38f,5.96f)},
        {78,p(4.82f,-2.76f),p(2.09f,5.34f)},
        {710,p(.28f,-3.55f),p(.16f,6.73f)},
        {78,p(5.62f,2.43f),p(1.83f,5.28f)},
        {710,p(-3.78f,1.93f),p(1.72f,4.35f)},
        {71,p(-2.6f,2.12f),p(-5.57f,5.45f)},
        {710,p(.02f,4.1f),p(.35f,-.15f)},
        {71,p(-6.13f,2.23f),p(-5.55f,5.62f)},
        {78,p(.77f,2.42f),p(2.22f,4.71f)}
    };
}

// Cover each of the five guide pairs plus the two ends of the public
// walk and the kerb. Changing the markings must not move the QA cameras.
inline vector<ShopStop> fireRoute(const World& w){
    if(!w.localBuildings)return {};
    jiseong::Street st(w);
    auto at=[&](float x,float d){return st.edge(jiseong::entries[0].center+x,d);};
    return {
        {861,at(-8.1f,1.75f),at(-8.1f,17)},
        {862,at(-4.6f,6.34f),at(-4.6f,17)},
        {863,at(-.3f,8.25f),at(-.3f,17)},
        {864,at(3.2f,6.34f),at(3.2f,17)},
        {865,at(7.8f,1.75f),at(7.8f,17)},
        {866,at(-12,2.1f),at(10,2.1f)},
        {867,at(12,2.1f),at(-10,2.1f)},
        {868,at(-3.72f,-2.1f),at(2,6)},
        {869,at(5.68f,-1.4f),at(-3,8)}
    };
}
// Use fixed street stations so changes to the kerb and the tactile
// guides cannot move the test cameras away from the junction.
inline vector<ShopStop> fireCrossingRoute(const World& w){
    if(!w.localBuildings)return {};
    jiseong::Street st(w);
    auto p=[&](float s,float z){return st.at(s,z);};
    return {
        {871,p(26,4.35f),p(9,6)},
        {872,p(21,6.86f),p(13,9.1f)},
        {873,p(14.85f,10.14f),p(14.85f,-7)},
        {874,p(14.85f,-7),p(14.85f,11)},
        {875,p(12,10.14f),p(26,10.14f)},
        {876,p(23,10.61f),p(9.5f,10.1f)},
        {877,p(8,3.55f),p(23,7)},
        {878,p(18,-3.56f),p(10,10)},
        {879,p(11.75f,13),p(15,4)}
    };
}
inline vector<ShopStop> fireWestRoute(const World& w){
    if(!w.localBuildings)return {};
    jiseong::Street st(w);
    auto p=[&](float s,float z){return st.at(s,z);};
    return {
        {881,p(12,10.7f),p(12,28)},
        {882,p(12,15),p(12,9)},
        {883,p(6,12),p(16,11)},
        {884,p(12,19),p(13,34)},
        {885,p(13,23),p(10,16)},
        {886,p(13,30),p(12,14)},
        {887,p(12.8f,36),p(13,47)},
        {888,p(13.1f,42),p(13,26)},
        {889,p(13.4f,47),p(12.8f,31)}
    };
}
inline vector<ShopStop> civicGateRoute(const World& w){
    if(!w.localBuildings)return {};
    northshops::Lane lane(w);
    northshops::TaxiRank rank(lane);
    northshops::WestApron west(rank);
    auto p=[&](float t,float x){return west.at(t,x);};
    return {
        {981,p(6,-5),p(18,5)},
        {982,p(12,1.98f),p(22,2)},
        {983,p(15,-4),p(12,5)},
        {984,p(17.85f,-4),p(17.85f,7)},
        {985,p(18,3.9f),p(18,7)},
        {986,p(19.48f,5),p(12,2)},
        {987,p(21,2),p(10,2)},
        {988,p(23,-5),p(18,6)},
        {989,p(26,-5),p(28,7)}
    };
}
inline vector<ShopStop> westApronRoute(const World& w){
    if(!w.localBuildings)return {};
    northshops::Lane lane(w);
    northshops::TaxiRank rank(lane);
    northshops::WestApron west(rank);
    auto p=[&](float t,float x){return west.at(t,x);};
    return {
        {971,p(-13,1.98f),p(2,2)},
        {972,p(-4,-3),p(2,4)},
        {973,p(1,2),p(15,2)},
        {974,p(5,-4),p(6,18)},
        {975,p(6,2),p(6,19)},
        {976,p(13,2),p(-7,2)},
        {977,p(4,9),p(5,20)},
        {978,p(7,17),p(6,2)},
        {979,p(6,20),p(6,10)}
    };
}
inline vector<ShopStop> rankMedianRoute(const World& w){
    if(!w.localBuildings)return {};
    northshops::Lane lane(w);
    northshops::TaxiRank rank(lane);
    auto p=[&](float t,float side){return rank.at(t,-9.69f+side);};
    // Both carriageways and the approach to the crossing, from inside
    // the walk limit. The continuation beyond the crossing is scenery.
    return {
        {1011,p(-7,1.28f),p(2,0)},
        {1012,p(1,-1.58f),p(4,0)},
        {1013,p(5,.96f),p(5.7f,0)},
        {1014,p(9,-2.17f),p(14,0)},
        {1015,p(13,2.31f),p(10,0)},
        {1016,p(17,-1.24f),p(16,0)},
        {1017,p(22,1.02f),p(22,0)},
        {1018,p(25,-1.67f),p(32,0)},
        {1019,p(27,2.71f),p(37,0)}
    };
}
inline vector<ShopStop> taxiRankRoute(const World& w){
    if(!w.localBuildings)return {};
    northshops::Lane lane(w);
    northshops::TaxiRank rank(lane);
    auto p=[&](float t,float d){return rank.at(t,d);};
    return {
        {961,p(-5,-4.4f),p(7,-1.5f)},
        {962,p(0,2.5f),p(18,2.5f)},
        {963,p(6,-4.5f),p(11,1.5f)},
        {964,p(11,2.5f),p(9,-1.4f)},
        {965,p(13,-7.2f),p(22,-2.2f)},
        {966,p(16,2.5f),p(26,2.5f)},
        {967,p(22,2.6f),p(16,-1.4f)},
        {968,p(26,-4.4f),p(13,-2.f)},
        {969,p(29,2.5f),p(12,2.5f)}
    };
}
inline vector<ShopStop> plazaBoothRoute(const World& w){
    if(!w.localBuildings)return {};
    northshops::Lane lane(w);
    northshops::TaxiRank rank(lane);
    auto p=[&](float t,float d){return rank.at(t,d);};
    // Approach the southern kiosk along the queue, from the carriageway
    // and behind the planter. Do not spawn beyond the playable radius.
    return {
        {1201,p(27.0f,2.49f),p(39.35f,4.25f)},
        {1202,p(34.20f,2.47f),p(40.20f,5.30f)},
        {1203,p(37.70f,2.85f),p(41.10f,2.49f)},
        {1204,p(34.80f,-1.40f),p(40.20f,5.50f)},
        {1205,p(30.0f,-4.40f),p(39.36f,5.74f)},
        {1206,p(37.51f,6.18f),p(38.31f,6.60f)},
        {1207,p(36.83f,7.94f),p(40.40f,7.50f)},
        {1208,p(40.68f,7.85f),p(37.20f,7.23f)},
        {1209,p(39.96f,9.47f),p(42.0f,4.20f)}
    };
}
inline vector<ShopStop> northBoothRoute(const World& w){
    // Repeat the validated approaches, this time looking at the north
    // kiosk's four-panel face and its returns instead of the south kiosk.
    auto stops=plazaBoothRoute(w);
    if(stops.empty())return {};
    northshops::Lane lane(w);
    northshops::TaxiRank rank(lane);
    for(size_t i=0;i<stops.size();++i){
        stops[i].id=1490+int(i);
        stops[i].target=rank.at(43.86f,5.45f);
    }
    return stops;
}
inline vector<ShopStop> northBayRoute(const World& w){
    if(!w.localBuildings)return {};
    const auto& path=w.find(1407).pts;
    if(path.size()<3)return {};
    northshops::Lane lane(w);
    northshops::TaxiRank rank(lane);
    auto line=district::line(path[1],path[2]);
    auto p=[&](float t,float d){return rank.at(t,d);};
    // The stop itself is beyond the map. Exercise the sight lines
    // from the approach and from either side of the queue.
    return {
        {1211,p(20,-6.3f),line.at(16,-11)},
        {1212,p(25,-5.54f),line.at(22.65f,-12)},
        {1213,p(29,-4.4f),line.at(19.5f,-10)},
        {1214,p(32,-3.9f),line.at(20.6f,-9.35f)},
        {1215,p(34.8f,-1.4f),line.at(19,-12.7f)},
        {1216,p(29,2.5f),line.at(14,-14)},
        {1217,p(32.2f,2.47f),line.at(24,-11.7f)},
        {1218,p(35,1.35f),line.at(17,-10)},
        {1219,p(37.7f,2.85f),line.at(22,-12)}
    };
}
inline vector<ShopStop> towerWalkRoute(const World& w){
    if(!w.localBuildings)return {};
    northshops::Lane lane(w);
    for(auto& cut:lane.cuts)if(cut.id==93){
        northshops::TowerWalk walk(w,lane,cut);
        auto p=[&](float s,float d){return walk.at(s,d);};
        auto g=[&](float s){return walk.guide(s);};
        // Both ends of the repaired guide, the glazed entries, the
        // meter and the warning strip before the garage mouth.
        return {
            {991,g(northshops::towerJoin),g(32)},
            {992,g(23.7f),p(22,walk.depth(22))},
            {993,p(26,1.7f),g(18)},
            {994,p(27.3f,5),p(27.3f,walk.depth(27.3f))},
            {995,g(30),g(21)},
            {996,g(32.8f),p(38,4)},
            {997,g(walk.end()),g(22)},
            {998,p(37,2.08f),p(38,6)},
            {999,p(cut.s-cut.half-.72f,2.08f),g(29)}
        };
    }
    return {};
}
inline vector<ShopStop> plazaGuideRoute(const World& w){
    if(!w.localBuildings)return {};
    northshops::Lane lane(w);
    for(auto& cut:lane.cuts)if(cut.id==116){
        float s=northshops::plazaJoin(cut);
        auto g=[&](float a){return lane.kerb(s+a,1,northshops::plazaInset);};
        auto p=[&](float a,float d){return lane.kerb(s+a,1,d);};
        // Approach the joint from both ends, look along the sill,
        // turn past the meter and stop before the driveway.
        return {
            {1001,g(-8),g(5)},
            {1002,g(-6),p(-1,5)},
            {1003,p(-4,2.74f),g(6)},
            {1004,g(-1.5f),g(6)},
            {1005,g(0),g(-7)},
            {1006,g(2),p(0,4.87f)},
            {1007,p(4,2.72f),g(-5)},
            {1008,g(5),p(7,1)},
            {1009,g(7),g(-4)}
        };
    }
    return {};
}
inline vector<ShopStop> plazaPairRoute(const World& w){
    if(!w.localBuildings)return {};
    northshops::Lane lane(w);
    auto drive=[&](int id){
        return std::find_if(lane.cuts.begin(),lane.cuts.end(),[&](const auto& c){return c.id==id;});
    };
    auto west=drive(116),east=drive(108);
    if(west==lane.cuts.end()||east==lane.cuts.end())return {};
    float mid=.5f*(west->s+west->half+east->s-east->half);
    auto p=[&](float s,float d){return lane.kerb(s,1,d);};
    auto drain=p(east->s+east->basinStart()+.23f,-.21f);
    return {
        {1011,p(west->s,1.85f),p(east->s,1.85f)},
        {1012,p(west->s,2.65f),p(west->s,west->depth)},
        {1013,p(mid-1,1.32f),p(mid,.1f)},
        {1014,p(mid,1.87f),drain},
        {1015,p(mid,2.65f),p(mid,west->depth)},
        {1016,p(mid+1,1.28f),p(west->s,2.65f)},
        {1017,p(east->s,1.18f),drain},
        {1018,p(east->s,2.48f),p(east->s,east->depth)},
        {1019,p(east->s+east->half,2.32f),p(west->s,1.85f)}
    };
}
inline vector<ShopStop> leadersBayRoute(const World& w){
    if(!w.localBuildings)return {};
    northshops::Lane lane(w);
    auto drive=[&](int id){
        return std::find_if(lane.cuts.begin(),lane.cuts.end(),[&](const auto& c){return c.id==id;});
    };
    auto west=drive(108),east=drive(103);
    if(west==lane.cuts.end()||east==lane.cuts.end())return {};
    const float start=west->s+west->half,end=east->s-east->half;
    const float a=northshops::leadersBay-northshops::bayHalf,b=northshops::leadersBay+northshops::bayHalf;
    auto p=[&](float s,float d){return lane.kerb(s,1,d);};
    return {
        {1021,p(start-.9f,1.86f),p(a,2.32f)},
        {1022,p(start+1,2.32f),p(a,.65f)},
        {1023,p(a,1.84f),p(b,1.84f)},
        {1024,p(a+1,2.32f),p(start+2,-1.45f)},
        {1025,p(b-2,2.72f),p(b,.65f)},
        {1026,p(b,1.84f),p(end,2.32f)},
        {1027,p(end-2.2f,2.32f),p(end-1.4f,-1.45f)},
        {1028,p(end-.6f,2.87f),p(end-.49f,1.11f)},
        {1029,p(end+1,2.32f),p(a,2.32f)}
    };
}
inline vector<ShopStop> cityApronRoute(const World& w){
    if(!w.localBuildings)return {};
    northshops::Lane lane(w);
    auto city=std::find_if(lane.cuts.begin(),lane.cuts.end(),[](const auto& c){return c.id==103;});
    if(city==lane.cuts.end())return {};
    auto p=[&](float s,float d){return lane.kerb(s,1,d);};
    float x=city->s,l=x-city->half,r=x+city->half;
    float m=northshops::cityMeter(*city),end=m+4*northshops::bayHalf;
    V inlet=p(x+city->basinStart()+.23f,-.25f);
    return {
        {1031,p(l-1.5f,2.32f),p(x,2.06f)},
        {1032,p(l-.29f,1.55f),inlet},
        {1033,p(x,1.4f),p(x,city->depth)},
        {1034,p(x,4.5f),p(r,.52f)},
        {1035,p(r+.42f,2.06f),p(l,2.32f)},
        {1036,p(m,1.83f),inlet},
        {1037,p(m+2,2.1f),p(m+4,-1.1f)},
        {1038,p(m+6.2f,1.88f),p(end,2.06f)},
        {1039,p(end-1,2.58f),p(m,1.5f)}
    };
}
inline vector<ShopStop> southBaysRoute(const World& w){
    if(!w.localBuildings)return {};
    northshops::Lane lane(w);
    auto p=[&](float s,float d){return lane.kerb(s,-1,d);};
    float a=northshops::southPay,b=northshops::southPayEnd;
    float west=northshops::southRow,end=northshops::southEnd;
    return {
        {1041,p(west-2,2.08f),p(west,1.52f)},
        {1042,p(west+1,1.72f),p(a,2.06f)},
        {1043,p(a-2,2.72f),p(a,.65f)},
        {1044,p(a,1.83f),p(a+.46f,-.23f)},
        {1045,p(a+2,2.72f),p(a,.65f)},
        {1046,p((a+b)*.5f,2.06f),p(b,1.8f)},
        {1047,p(b-2,2.72f),p(b,.65f)},
        {1048,p(b+2,2.72f),p(b,.65f)},
        {1049,p(end-1,2.58f),p(b,1.5f)}
    };
}
inline vector<ShopStop> civicLandingRoute(const World& w){
    if(!w.localBuildings)return {};
    northshops::Lane lane(w);
    northshops::TaxiRank rank(lane);
    northshops::WestApron side(rank);
    auto p=[&](float t,float d){return side.at(t,d);};
    // Look across the grate, the warning course and the bordering cycle strip.
    return {
        {1061,p(18.1f,1.1f),p(21.08f,4.57f)},
        {1062,p(19.95f,2.97f),p(21.08f,4.57f)},
        {1063,p(21.63f,2.95f),p(21.08f,4.57f)},
        {1064,p(20.6f,.28f),p(22.97f,2.12f)},
        {1065,p(22.15f,-.90f),p(22.47f,2.31f)},
        {1066,p(22.65f,1.35f),p(25.23f,2.05f)},
        {1067,p(23.42f,.51f),p(21.74f,2.8f)},
        {1068,p(22.85f,.66f),p(21.08f,4.57f)},
        {1069,p(22.65f,-2.9f),p(23.61f,3.52f)}
    };
}
inline vector<ShopStop> civicHallRoute(const World& w){
    if(!w.localBuildings)return {};
    northshops::Lane lane(w);
    northshops::TaxiRank rank(lane);
    northshops::WestApron side(rank);
    auto p=[&](float t,float d){return side.at(t,d);};
    // Look toward the skewed stair and shelter without extending
    // the playable radius. Every starting point is on the avenue.
    return {
        {1191,p(25,-4),p(34,6.21f)},
        {1192,p(26,-5),p(35.4f,6.21f)},
        {1193,p(27,-7),p(36,8)},
        {1194,p(28,-12),p(38,6)},
        {1195,p(29,-13),p(40.30f,4.888f)},
        {1196,p(30,-14),p(40.6f,8)},
        {1197,p(31,-13),p(33.8f,6.21f)},
        {1198,p(33,-15),p(39.29f,6.35f)},
        {1199,p(36,-21),p(40.30f,4.888f)}
    };
}
inline vector<ShopStop> westCornerRoute(const World& w){
    if(!w.localBuildings)return {};
    northshops::Lane lane(w);
    northshops::TaxiRank rank(lane);
    northshops::WestApron side(rank);
    auto p=[&](float t,float d){return side.at(t,d);};
    return {
        {1051,p(1.2f,1.87f),side.scooter()},
        {1052,p(4.78f,.83f),side.scooter()},
        {1053,p(5.82f,5.66f),side.scooter()},
        {1054,p(.4f,3.82f),side.scooter()},
        {1055,p(.94f,6.78f),p(.924f,4.22f)},
        {1056,p(-2.26f,2.54f),p(-5.3f,6)},
        {1057,p(-5.46f,3.41f),p(-5.46f,6)},
        {1058,p(-7,7),p(-3,9)},
        {1059,p(4,1),p(0,16)}
    };
}
inline vector<ShopStop> northReturnRoute(const World& w){
    if(!w.localBuildings)return {};
    northshops::Lane lane(w);
    auto p=[&](float s,float z){return lane.kerb(s,1,z);};
    auto arc=[&](float degrees){return lane.turn(degrees*rad,2.1f);};
    auto zebra=lane.base.at(15.65f,0);
    // From the avenue, turn past the tactile junction and approach
    // the meter in both directions. Cross from the opposite bank.
    return {
        {951,arc(89),arc(33)},
        {952,arc(64),arc(12)},
        {953,arc(45),zebra},
        {954,arc(22),p(20.4f,1.1f)},
        {955,p(18.7f,2.05f),arc(65)},
        {956,p(21.4f,2.05f),p(17.3f,.8f)},
        {957,lane.kerb(15.65f,-1,2.2f),arc(22)},
        {958,zebra,p(19.16f,.65f)},
        {959,p(15.65f,1.65f),arc(85)}
    };
}
inline vector<ShopStop> bankTurnRoute(const World& w){
    if(!w.localBuildings)return {};
    northshops::Lane lane(w);
    auto p=[&](float s,float z){return lane.kerb(s,-1,z);};
    // On the approaches, at both ends of the diagonal and across
    // the zebra. Use the southern kerb as the datum for all nine.
    return {
        {941,p(11.28f,11),p(11.37f,5.85f)},
        {942,p(11.38f,6.1f),p(15.65f,2.83f)},
        {943,p(13.75f,2.83f),p(11.4f,9)},
        {944,p(15.65f,2.83f),p(15.65f,-6.5f)},
        {945,p(15.65f,-3.31f),p(15.65f,2.83f)},
        {946,p(19.11f,-3.25f),p(13.24f,2.43f)},
        {947,p(18.69f,2.1f),p(11.82f,2.82f)},
        {948,p(15.65f,1.23f),p(14.34f,7.45f)},
        {949,p(11.42f,4.2f),p(11.39f,13.75f)}
    };
}
inline vector<ShopStop> bankWalkRoute(const World& w){
    if(!w.localBuildings)return {};
    const auto& bank=w.find(93).pts;
    if(bank.size()<4||(bank[2]-bank[3]).len()<15.f)return {};
    // Walk to both ends of the west wall. Keep the cameras relative to
    // the facade so a displaced or broken kerb is visible in a rerun.
    auto wall=district::line(bank[3],bank[2]);
    auto p=[&](float d,float x){return wall.at(d,x);};
    return {
        {931,p(.91f,1.14f),p(13,1.14f)},
        {932,p(3.6f,3.46f),p(3.21f,0)},
        {933,p(5.65f,1.18f),p(-1.41f,2)},
        {934,p(8.01f,1.58f),p(14.4f,1.51f)},
        {935,p(10.5f,3.63f),p(8.13f,.45f)},
        {936,p(11.46f,1.3f),p(5.42f,1.18f)},
        {937,p(14.12f,1.24f),p(18.9f,1.55f)},
        {938,p(16.32f,2.01f),p(9.31f,1.9f)},
        {939,p(12.94f,4.55f),p(5.17f,.83f)}
    };
}
inline vector<ShopStop> fireRearRoute(const World& w){
    if(!w.localBuildings)return {};
    // Use the wall as a common reference for both the previous surface
    // and the new kerb. The mapped service-road axis ends inside 86.
    const auto& station=w.find(86).pts;
    if(station.size()!=9)return {};
    auto wall=district::line(station[3],station[2]);
    auto p=[&](float t,float d){return wall.at(t,d);};
    return {
        {891,p(-4.02f,-4.7f),p(-3.8f,7.2f)},
        {892,p(-6.7f,-2.8f),p(4,2)},
        {893,p(-7.2f,2.01f),p(7,2)},
        {894,p(-3.86f,6.3f),p(-4,-9)},
        {895,p(-3.86f,2),p(6.2f,1.7f)},
        {896,p(1.7f,2.15f),p(6.4f,.8f)},
        {897,p(5.27f,2.31f),p(-8,1.55f)},
        {898,p(-3.6f,9.7f),p(-4.5f,3.1f)},
        {899,p(-6.4f,7.5f),p(-1,3.9f)}
    };
}
inline vector<ShopStop> shopRoute(const World& w,bool driveways=false){
    vector<ShopStop> result;
    if(!w.localBuildings)return result;
    northshops::Lane lane(w);
    auto add=[&](int id){
        for(auto c:lane.cuts)if(c.id==id){
            auto at=[&](float x,float d){return lane.kerb(c.s+x,c.side,d);};
            result.push_back({id,at(-.74f,-1.7f),at(.12f,c.depth)});
        }
    };
    if(driveways){
        // Keep the test order stable even when the cut registry changes.
        for(int id:{116,108,93,85,103,94,92,80,78})add(id);
        return result;
    }
    for(int id:{94,103,92,78,80})add(id);
    for(int id:{142,151}){
        const auto& pts=w.find(id).pts;
        int k=id==142?4:2;
        if(pts.size()<=size_t(k+1))return {};
        V a=pts[k],d=pts[k+1]-a,u=d.unit(),v=-u.left();
        if(id==142)result.push_back({id,a+d+u*3.5f-v*3.5f,a+d-v*2.1f});
        else result.push_back({id,a+d*.1f+v*13.f,a+d*.48f});
    }
    mallramp::Mouth b(w);
    mallnorth::Entry a(w);
    result.push_back({69,b.at(17,-27),b.at(49,-16)});
    result.push_back({95,a.at(11,-16),a.at(23,-21)});
    return result;
}
}
