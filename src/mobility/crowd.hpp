#pragma once
#include "walk.hpp"

namespace village::mobility {
// Dimensions of an actual outdoor threshold, supplied after street fittings.
struct Threshold {
    V centre,outward;
    float width,depth;
    int art;
};
struct Visit {
    Threshold door;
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
    std::array<Visit,count> visits;
    std::array<Pedestrian,count> people{};
    std::array<V,count> offset{};
    V observer;
    float last=-1;
    void plan(const World&,const vector<Threshold>&);
    void advance(const World&,float now,V player);
    Pedestrian sampleAt(size_t index,float time)const;
};
}
