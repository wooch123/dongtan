#pragma once
#include "manoeuvre.hpp"

namespace village::mobility {
struct Walk {
    V a,b;
    float speed,bias;
    int id;
    int crossing=0;
};
inline constexpr Walk walks[]={
    {{1.8f,18.88f},{59,18.01f},1.33f,1,0},{{6.4f,20.16f},{58,19.37f},1.42f,92,1},
    {{6.8f,21.41f},{57,20.62f},1.13f,21,2},{{2,-4.94f},{56,-5.81f},1.36f,98,3},
    {{3,-6.2f},{53,-7.02f},1.21f,14.2f,4},
    {{-21,21.68f},{-146,22.6f},1.46f,242,5},{{-21,21.68f},{-146,22.6f},1.46f,112,6},
    {{-39,18.94f},{-131,19.61f},1.18f,1,7},{{-39,20.2f},{-149,20.9f},1.4f,172,8},
    {{-21,-4.79f},{-31,-4.7f},1.18f,1,9},{{-38,-4.5f},{-143,-3.7f},1.47f,198,10},
    {{-39,-6.04f},{-142,-5.21f},1.59f,61,11},
    {{-20.56f,23.2f},{-20.56f,52},1.12f,3.4f,12},{{.88f,23.5f},{.88f,53},1.25f,46,13},
    // Turn on the plaza side of the covered underground ramp.
    {{-135,-114},{-41,-105.13f},1.39f,38,18},{{-135,-112.83f},{-41,-103.96f},1.31f,54,16},
    {{-135,-110},{-41,-101.13f},1.41f,139,17},{{-135,-114},{-41,-105.13f},1.39f,169,19},
    {{-19.94f,19.96f},{.1f,19.96f},1.61f,.47f,15,1},{{3.7f,-3.96f},{3.7f,17.87f},1.76f,.28f,14,2},
    {{-25.07f,18.24f},{-25.07f,-3.62f},1.74f,.21f,20,2},
    {{63.58f,22.26f},{91.77f,22.26f},2.09f,.18f,6,1},
    {{-14.15f,-4.03f},{-3.33f,-4.03f},1.29f,2.45f,21,1},
    {{58.08f,-3.61f},{58.08f,15.96f},1.63f,.5f,22,2},
    {{-181.35f,21.7f},{-161.30f,21.7f},1.63f,.75f,2,1},
    {{-156.7f,-2.5f},{-156.7f,18.5f},1.71f,.75f,1,2},
    // Side paths outside the gate piers and the east lot marked walkway.
    {{-260.12f,-4.2f},{-259.96f,-34.5f},1.23f,4,23},
    {{-249.46f,-4.2f},{-249.31f,-34.5f},1.37f,43,24},
    {{-407.66f,-4},{-407.5f,-50},1.39f,58,25},
    {{-175.8f,-114.44f},{-191.4f,-115.55f},1.31f,3,26},
    {{122.14f,16.5f},{122.14f,30.9f},1.18f,18,27},
    {{lot2::walkX,-9.15f},{lot2::walkX,-28.02f},1.04f,0,28},
    {{-259.29f,-3.013f},{-250.32f,-2.949f},1.08f,0,29}
};
inline constexpr size_t aisleWalker=std::size(walks)-2,gateWalker=aisleWalker+1;

struct Step {
    V p,dir;
    float tick,period,distance,length;
};
// Traffic prediction and rendering use one clock, including pauses at the
// curb and the direction reversal in the next traffic-light cycle.
inline Step sample(const Walk& walk,float time){
    float length=(walk.b-walk.a).len();
    float period=length/walk.speed+.84f;
    float clock=time+walk.bias/walk.speed;
    if(walk.crossing){
        period=40;
        clock=max(0.f,time-(walk.crossing==2?21.f:0.f)-walk.bias);
    }
    int phase=int(floorf(clock/period));
    float tick=clock-phase*period;
    V start=(phase&1)?walk.b:walk.a;
    V dir=((phase&1)?walk.a-walk.b:walk.b-walk.a).unit();
    float distance=min(length,walk.speed*tick);
    return {start+dir*distance,dir,tick,period,distance,length};
}
}
