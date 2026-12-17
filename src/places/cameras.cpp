#include "../world.hpp"
namespace village {
void World::cameras(){
    const V E{1,0},N{0,1};
    auto camera=[&](V p,V u){
        select(p,2);float y=ground(p)+5.98f;
        V q=p+u*1.47f;Paint shell(0xdadad6,Steel);
        pole({q,y-.08f},{q,y+.37f},.035f,shell,6);
        V f=u.left();box(q,f,.47f,.19f,y+.32f,.179f,shell);
        box(q+f*.043f,f,.56f,.229f,y+.499f,.033f,shell);
        pole({q+f*.226f,y+.408f},{q+f*.26f,y+.408f},.068f,{0x212630},9);
        pole({q+f*.26f,y+.408f},{q+f*.276f,y+.408f},.044f,{0x233439,Glass},10);
        box(p,u,.316f,.286f,y-2.52f,.54f,{0x71716c,Steel});
        for(float h:{.49f,1.08f,1.72f,2.96f,3.52f,4.51f,5.47f})
            pole({p,y-5.98f+h},{p,y-5.934f+h},.135f,{0x5b5c5c,Steel},12);
    };
    camera({-1.48f,16.58f},-E);camera({-16.2f,-2.35f},E);
    camera({-19.53f,16.64f},-N);camera({-.29f,-2.57f},N);
}
}
