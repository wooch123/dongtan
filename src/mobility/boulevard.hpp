#pragma once
#include "district.hpp"

namespace village::mobility::boulevard {
// South side of Metapolis-ro, measured westwards from the existing
// kerb. Positive transverse distances lead towards the shop doors.
struct Row {
    district::Axis kerb{};
    float start=0,end=0,red=0,breakAt=0,resume=0,finish=0;
    float dnc=0,cheon=0;
    explicit Row(const World&);
    float along(V p)const{return dot(p-kerb.p,kerb.u);}
    float across(V p)const{return dot(p-kerb.p,kerb.u.left());}
    bool painted(float s)const{return (s>=red&&s<breakAt)||(s>=resume&&s<finish);}
    static constexpr float guide=3.43f;
};
void pave(World&);
}
