#pragma once
#include "../world.hpp"

namespace village::mobility::northshops {
// Local to the first display window. Depth is measured out from the
// facade, not in from the road. The ground slopes across the frontage.
struct CityDeck {
    V origin,right;
    static constexpr float start=.012f,edge=5.12f,end=7.21f,back=.245f;
    static constexpr float lip=1.425f,slot=1.584f,front=1.743f;
    static constexpr float serviceLeft=10.28f,serviceRight=13.63f,serviceFront=1.26f,serviceTop=.071f;
    V at(float x,float d)const{return origin+right*x-right.left()*d;}
    float feet(V p)const{
        V v=p-origin;
        if(dot(v,v)>200.f)return 0;
        float x=dot(v,right),d=-dot(v,right.left());
        // A shoe bridges the exposed joists. Ease the two steps separately.
        auto blend=[](float t){return clamp(.5f+t/.30f,0.f,1.f);};
        if(x>serviceLeft-.16f){
            float margin=min(min(x-serviceLeft,serviceRight-x),min(d-back,serviceFront-d));
            return blend(margin)*serviceTop;
        }
        float outer=min(min(x-start,end-x),min(d-back,front-d));
        float full=max(.91f-x,lip-d);
        float wood=.053f+.033f*blend(full);
        return blend(outer)*(.058f+(wood-.058f)*blend(edge-x));
    }
    void build(World& w)const;
};
}
