#pragma once
#include "world.hpp"
#include <windows.h>
#include <mmsystem.h>

namespace village {
// The live mixer and the deterministic tour export share the same signal path.
struct Sound {
    static constexpr int hz=48000, chunk=960;
    struct Wind {
        float low=0,mid=0,high=0,dc=0;
        float step(float x,float strength);
    } breeze[2];
    uint32_t seed=0x9857ad6u;
    uint64_t cursor=0;
    float volume=0,water=0,meadow=0,evening=0,chime=0;
    float lastStride=0,leg=0,impactAge=10,hit=0,shoe=0,grit=0,knock=0,pitch=1;
    int floor=0;
    bool leftFoot=false;
    struct Engine {
        float phase=0,freq=0,left=0,right=0,rubber=0,low=0,mid=0,rush=0;
        float targetL=0,targetR=0,pitch=0,speed=0;
    };
    struct Tap {float phase=0,frequency=0,gain=0,pan=0;};
    vector<Engine> motors;
    std::array<Tap,6> taps;
    uint32_t nextTap=0;
    float random();
    void mix(const World&,const Player&,bool,int16_t*,int);
    HWAVEOUT device=nullptr;
    struct Ring {
        WAVEHDR header{};
        int16_t samples[chunk*2]{};
    };
    Ring queue[5]{};
    int next=0;
    bool start();
    void stream(const World&,const Player&,bool);
    void close();
    ~Sound(){close();}
};
}
