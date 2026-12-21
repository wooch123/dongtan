#pragma once
#include "../world.hpp"

namespace village::mobility::northshops {
// Local to the Leaders parking mouth. Positive depth points out to
// the pavement. The stone tapers at the drive and near the door leaf.
struct Landing {
    V origin,right;
    static constexpr float start=2.22f,end=6.51f,back=.231f,front=1.64f;
    V at(float x,float d)const{return origin+right*x-right.left()*d;}
    float level(float x,float d)const{
        float side=clamp((x-start)/.462f,0.f,1.f);
        float depth=clamp((d-back)/.48f,0.f,1.f);
        return .035f+side*(.006f+.041f*depth);
    }
    float feet(V p)const{
        V v=p-origin;
        if(dot(v,v)>50)return 0;
        float x=dot(v,right),d=-dot(v,right.left());
        float edge=min(min(x-start,end-x),min(d-back,front-d));
        // Ease the camera over a shoe length at a step.
        return level(x,d)*clamp(.5f+edge/.32f,0.f,1.f);
    }
};
}
