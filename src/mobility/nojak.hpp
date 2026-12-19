#pragma once
#include "district.hpp"

namespace village::mobility::nojak {
struct Section {
    // Distance along the west kerb, starting at the first full-width
    // kerb stone beyond the corner return. Positive offsets face stores.
    vector<V> points;
    vector<float> lengths;
    explicit Section(const World&);
    bool complete()const{return !lengths.empty()&&lengths.back()>=178;}
    V at(float s,float offset=0)const;
    float track(float s)const;
    float foot(float s)const;
};
void prepare(World&);
void cycles(World&);
void surface(World&);
}
