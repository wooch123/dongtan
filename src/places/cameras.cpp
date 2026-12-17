#include "../world.hpp"
namespace village {
void World::cameras(){
    const V E{1,0},N{0,1};
    auto camera=[&](V p,V u){
        select(p,2);float y=ground(p)+5.98f;
        V q=p+u*1.47f;Paint shell(0xdadad6,Steel);
        Paint bracket(0x565e60,Steel);
        box(q,u,.21f,.177f,y-.074f,.163f,bracket);
        pole({q-u*.36f,y+.035f},{q,y+.263f},.024f,bracket,6);
        pole({q,y-.08f},{q,y+.37f},.035f,shell,6);
        V f=u.left();box(q,f,.47f,.19f,y+.32f,.179f,shell);
        box(q+f*.043f,f,.56f,.229f,y+.499f,.033f,shell);
        pole({q+f*.226f,y+.408f},{q+f*.26f,y+.408f},.068f,{0x212630},9);
        pole({q+f*.26f,y+.408f},{q+f*.276f,y+.408f},.044f,{0x233439,CarPaint},10);
        box(q+f*.262f,f,.022f,.091f,y+.366f,.085f,{0x18262c,CarPaint});
        for(float s:{-1.f,1.f}){
            box(q+u*(s*.105f)+f*.052f,f,.51f,.019f,y+.456f,.053f,shell);
            pole({q+u*(s*.085f),y+.301f},{q+u*(s*.085f),y+.386f},.032f,bracket,6);
        }
        V rear=q-f*.222f;
        pole({rear,y+.381f},{rear-f*.093f,y+.23f},.012f,bracket,5);
        pole({rear-f*.093f,y+.23f},{q,y+.128f},.012f,bracket,5);
        V cabinet=p+f*.191f;
        box(cabinet,u,.334f,.213f,y-2.52f,.54f,bracket);
        box(cabinet+f*.113f,u,.304f,.036f,y-2.501f,.49f,{0x868988,Steel});
        box(cabinet,u,.369f,.276f,y-2.006f,.042f,shell);
        box(cabinet+f*.14f+u*.103f,u,.029f,.03f,y-2.291f,.073f,bracket);
        for(int k=0;k<3;k++)box(cabinet+f*.14f,u,.166f,.029f,y-2.45f+.031f*k,.014f,bracket);
        for(float h:{.49f,1.08f,1.72f,2.96f,3.52f,4.51f,5.47f})
            pole({p,y-5.98f+h},{p,y-5.934f+h},.135f,{0x5b5c5c,Steel},12);
    };
    camera({-1.48f,16.58f},-E);camera({-16.2f,-2.35f},E);
    camera({-19.53f,16.64f},-N);camera({-.29f,-2.57f},N);
}
}
