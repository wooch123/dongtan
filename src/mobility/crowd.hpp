#pragma once
#include "aisle.hpp"
#include "garage.hpp"
#include "loose.hpp"
#include "leaders_landing.hpp"
#include "city_deck.hpp"
#include "platinum.hpp"
#include "../places/doors.hpp"

namespace village::mobility {
struct Visit {
    places::Door door;
    vector<V> path;
    vector<float> arc;
    float wait=0;
    V point(float metres)const;
};
struct Pedestrian {
    V p,dir;
    float distance=0,motion=0,glance=0,lookUp=0;
};
struct Crowd {
    static constexpr size_t count=std::size(walks);
    Aisle aisle,gate{.portal=Portal{}};
    levels::Garage garage;
    northshops::Landing leaders;
    northshops::CityDeck city;
    LooseItems loose;
    bool onRoad(int id)const{return aisle.onRoad(id)&&gate.onRoad(id)&&garage.onRoad(id);}
    std::array<Visit,count> visits;
    std::array<Pedestrian,count> people{};
    std::array<V,count> offset{};
    V observer;
    float last=-1;
    platinum::ShopStairs shopStairs;
    void plan(const World&,const vector<places::Door>&);
    void advance(const World&,float now,V player);
    Pedestrian sampleAt(size_t index,float time)const;
};
}
