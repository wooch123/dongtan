#pragma once
#include "exit_alert.hpp"

namespace village::places::suseong {
using services::Wall;

// Two readable lines on the June notice. Use unlit strokes on the enamel
// face rather than another directory tile. Local coordinates run downwards.
inline void headline(const Wall& face){
    auto glyph=[&](float x,float top,wchar_t ch){
        auto stroke=[&](float a,float b,float c,float d){
            V n=V{c-a,d-b}.unit().left()*.68f;
            auto at=[&](float u,float v){return face.pt(x+.015f*(u-5),0,top-.015f*v);};
            face.w.quad(at(a+n.x,b+n.z),at(c+n.x,d+n.z),
                        at(c-n.x,d-n.z),at(a-n.x,b-n.z),{0xf0f0e5,Plain});
        };
        auto bar=[&](float y,float x0,float x1){stroke(x0,y,x1,y);};
        auto stem=[&](float u,float a,float b){stroke(u,a,u,b);};
        switch(ch){
        case L'쓰':
            for(float u:{2.7f,7.3f}){
                stem(u,.4f,3.4f);stroke(u,3, u-2.1f,6.65f);stroke(u,3,u+2.1f,6.65f);
            }
            bar(9.2f,.2f,9.8f);break;
        case L'레':
            bar(1,.4f,4.3f);stem(3.6f,1,4.65f);bar(4.65f,.4f,4.3f);
            stem(1.1f,4.65f,8.5f);bar(8.5f,.4f,4.85f);
            bar(5,4.7f,6.6f);stem(6.5f,.45f,10);stem(9.25f,0,10.4f);break;
        case L'기':
            bar(1.3f,.55f,6.2f);stem(5.55f,1.3f,5.3f);stroke(5.55f,5.1f,1,9);
            stem(9,0,10.4f);break;
        case L'배':
            stem(.8f,.85f,9);stem(4,.85f,9);bar(4.1f,.8f,4);bar(8.4f,.8f,4);
            stem(6.65f,.4f,10);bar(4.8f,6.65f,9.4f);stem(9.4f,0,10.4f);break;
        case L'출':
            bar(0,3.3f,6.7f);bar(1.75f,1.25f,8.75f);
            stroke(5,1.9f,1.25f,3.72f);stroke(5,1.9f,8.75f,3.72f);
            bar(5.18f,.26f,9.74f);stem(5,5.18f,7.1f);
            bar(7.1f,1.55f,8.45f);stem(7.8f,7.1f,9);bar(9,1.55f,8.45f);
            stem(2.2f,9,10.8f);bar(10.8f,1.55f,8.56f);break;
        case L'금':
            bar(.64f,1.35f,8.74f);stem(8.1f,.64f,3.8f);bar(5.06f,.25f,9.75f);
            bar(7.09f,1.44f,8.56f);bar(10.5f,1.44f,8.56f);
            stem(2.1f,7.09f,10.5f);stem(7.9f,7.09f,10.5f);break;
        case L'지':
            bar(1.35f,.45f,6.8f);stem(3.5f,1.35f,5.2f);
            stroke(3.5f,5,.55f,9);stroke(3.5f,5,6.83f,8.79f);stem(9.2f,0,10.45f);break;
        case L'구':
            bar(.82f,1.21f,8.75f);stem(8.1f,.82f,5.6f);bar(6.1f,.25f,9.75f);stem(5,6.1f,10.6f);break;
        case L'역':
            for(int i=0;i<10;++i){
                float a=pi*i/5,b=pi*(i+1)/5;
                stroke(3.14f+2.32f*cosf(a),3+2.39f*sinf(a),3.14f+2.32f*cosf(b),3+2.39f*sinf(b));
            }
            bar(1.64f,5.65f,9.12f);bar(4.35f,5.65f,9.12f);
            stem(9.12f,0,6.4f);bar(7.55f,1.53f,9.24f);stem(8.57f,7.55f,10.98f);break;
        }
    };
    for(int i=0;i<5;i++)glyph((i-2)*.188f,1.887f,L"쓰레기배출"[i]);
    for(int i=0;i<4;i++)glyph((i-1.5f)*.222f,1.665f,L"금지구역"[i]);
}

// Origin is the front end of the existing 94 east retaining wall.
// Keep the old cabinet, both railing runs and the full ramp throat.
inline void island(World& w,V start,V axis){
    auto* saved=w.active;
    V u=-axis.left();
    Wall s{w,start,u,w.ground(start)};
    const Paint rim(0xaba99e,Steel),edge(0x53585d,Steel),cloth(0xdad9ce,Cloth);
    w.select(start,1);
    // Extend the visible cheek down the narrow side of the coping.
    s.panel(.324f,-.407f,-.088f,.22f,.774f,1.87f,edge);
    s.panel(.12f,-.006f,.063f,.642f,.062f,1.731f,rim);
    s.panel(.135f,-.012f,1.783f,.644f,.106f,.047f,rim);
    // Light flexible cover held at the corners, folded at its lower edge.
    for(int i=0;i<5;i++){
        float l=-.152f+.109f*i,r=l+.109f;
        auto point=[&](float x,float y,int k){
            return s.pt(x,.051f+.014f*(k%2),y+.019f*sinf(k*2.5f));
        };
        w.quad(point(l,.105f,i),point(r,.105f,i+1),point(r,1.749f,i+1),point(l,1.749f,i),cloth);
    }
    // The small pale box sits on the original cabinet cap.
    s.panel(.018f,-.311f,1.83f,.328f,.416f,.261f,{0xc6c5b7,Panels});
    s.panel(.018f,-.311f,2.086f,.356f,.441f,.024f,rim);
    s.plate(.018f,-.095f,1.872f,.231f,.163f,edge);
    w.select(start,2);
    for(int i=0;i<4;i++)s.plate(.018f,-.084f,1.88f+i*.039f,.211f,.013f,rim);
    for(float x:{-.131f,.362f})for(float y:{.142f,1.712f})
        services::disc(s,x,.073f,y,.014f,edge,6);
    w.pole(s.pt(.319f,.071f,1.73f),s.pt(.552f,.218f,2.016f),.007f,rim,5);

    // One visible red lens to the left. No assumed lamp cycle.
    Wall alarm{w,s.at(0,.106f),u,s.level};
    departure::warning(alarm,-.047f,.412f,false);
    const Paint cobalt(0x214c95,Plain),ink(0xc5d4df,Plain);
    constexpr float x=1.072f;
    w.select(start,1);
    for(float t:{x-.548f,x+.548f}){
        float ground=w.ground(s.at(t,.242f))-s.level;
        s.panel(t,.242f,ground-.074f,.043f,.054f,2.134f-ground,rim);
        s.panel(t,.242f,ground+.013f,.104f,.112f,.041f,edge);
    }
    s.panel(x,.254f,.746f,1.075f,.052f,1.302f,rim);
    s.plate(x,.292f,.779f,1.024f,1.237f,cobalt);
    headline({w,s.at(x,.308f),u,s.level});
    w.select(start,2);
    // Only line lengths are suggested below the readable heading.
    for(int i=0;i<7;i++){
        float width=i==3?.248f:i==6?.733f:.899f;
        s.plate(x-.448f+.5f*width,.305f,1.382f-.083f*i,width,.021f,ink);
    }
    w.active=saved;
}

inline void islandStops(World& w,V start,V axis){
    Wall s{w,start,-axis.left(),0};
    w.block(s.at(-.047f,.252f),s.at(-.047f,.252f),.146f);
    w.block(s.at(-.146f,.025f),s.at(.405f,.025f),.051f);
    w.block(s.at(.384f,-.764f),s.at(.384f,0),.052f);
    w.block(s.at(.524f,.252f),s.at(1.62f,.252f),.06f);
}

// East shop edge. Use the garage jamb as the datum, not the adjacent leaf.
// The low taper is a surface pipe, not a new drain or an extension of the road.
inline void shopEdge(World& w,V jamb,V u){
    auto* saved=w.active;
    Wall s{w,jamb,u,w.ground(jamb+u*1.2f-u.left())};
    const Paint plinth(0x432f29,Wood),trim(0x29292b,Metal),tube(0xb4ada4,Steel);
    w.select(jamb,1);
    s.panel(1.379f,1.34f,-.137f,1.734f,1.986f,.373f,plinth);
    s.panel(1.379f,1.34f,.219f,1.766f,2.002f,.056f,trim);
    s.panel(.926f,1.359f,.272f,.666f,1.425f,1.828f,trim);
    s.panel(.926f,1.359f,2.096f,.712f,1.467f,.044f,{0x767474,Steel});
    s.plate(.926f,2.081f,.557f,.528f,1.36f,{0x434047,Panels});
    for(float x:{1.047f,2.21f})
        s.panel(x,2.277f,.266f,.038f,.042f,.916f,trim);
    s.panel(1.63f,2.278f,.361f,1.114f,.043f,.743f,{0xc49a35,Cloth});
    w.select(jamb,2);
    for(float h:{.378f,1.069f})s.plate(1.63f,2.307f,h,1.106f,.016f,{0x86572c,Plain});
    for(float x:{1.103f,2.157f})for(float h:{.41f,1.039f})
        services::disc(s,x,2.316f,h,.012f,trim,6);
    s.plate(.926f,2.09f,1.684f,.574f,.033f,tube);
    w.select(jamb,1);
    auto line=[&](float d,float h){return s.pt(.427f,d,h);};
    w.pole(line(.468f,.218f),line(1.923f,.145f),.054f,tube,9);
    w.pole(line(1.91f,.146f),line(2.008f,.141f),.065f,{0x969391,Metal},9);
    w.pole(line(2.005f,.141f),line(2.69f,.068f),.043f,tube,9);
    w.pole(line(2.684f,.069f),line(2.698f,.067f),.033f,trim,9);
    // June only. No assumption about contents or permanent installation.
    V tub=s.at(.202f,1.274f);
    float foot=w.ground(tub);
    w.pole({tub,foot-.013f},{tub,foot+.287f},.113f,{0xd5d3ce,Panels},10,1.125f);
    w.pole({tub,foot+.27f},{tub,foot+.295f},.136f,tube,10);
    w.pole({tub,foot+.29f},{tub,foot+.298f},.117f,{0x77787d,Metal},10);
    w.select(jamb,2);
    services::pipe(w,{s.pt(.105f,1.274f,foot-s.level+.29f),s.pt(.145f,1.274f,foot-s.level+.346f),
                     s.pt(.273f,1.274f,foot-s.level+.397f),s.pt(.481f,1.274f,.424f)},.012f,tube,6);
    w.active=saved;
}
inline void shopStops(World& w,V jamb,V u){
    Wall s{w,jamb,u,0};
    w.block(s.at(.545f,.345f),s.at(.545f,2.308f),.041f);
    w.block(s.at(2.207f,.345f),s.at(2.207f,2.308f),.055f);
    w.block(s.at(.545f,2.308f),s.at(2.207f,2.308f),.041f);
    w.block(s.at(.427f,.468f),s.at(.427f,2.68f),.065f);
    w.block(s.at(.202f,1.274f),s.at(.202f,1.274f),.136f);
}
}
