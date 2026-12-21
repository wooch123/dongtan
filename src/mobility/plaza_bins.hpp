#pragma once
#include "../world.hpp"

namespace village::mobility::northshops {
// Only the two bins at the mouth of the service passage. The bins in
// the rear are obscured and their number changes between seasons.
struct PlazaBins {
    V corner,along,out;
    explicit PlazaBins(const World& w){
        const auto& wall=w.find(116).pts;
        corner=wall[4];
        along=(wall[0]-corner).unit();
        out=-along.left();
    }
    V at(float x,float d)const{return corner+along*x+out*d;}
    V centre(int i)const{return i?at(-1.56f,.02f):at(-.72f,.04f);}
    V facing(int i)const{return (out+along*(i?-.08f:.047f)).unit();}
    V oldCentre(int i)const{return at(i?-1.377f:-.739f,i?.033f:.054f);}
    static constexpr uint32_t lids[2]={0xbe7246,0xce3746};
};
}
