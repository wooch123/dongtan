#pragma once
#include <array>
#include "services.hpp"

namespace village::places {

// Folded glazing at No. 2. The existing joints are behind the satin
// cappings. Keep the leaf, its handle, and the tactile approach clear.
inline void towerFittings(World& w,V a,V u,float y){
    using namespace services;
    Wall s{w,a,u,y};
    auto* saved=w.active;
    const Paint satin(0xb3afa6,Steel),edge(0x716f6d,Steel),dark(0x29272a,Metal);
    w.select(a,1);
    // Dark face below the blue number plate. The short pale marks in
    // the panorama do not establish the function of the fitting.
    s.panel(4.02f,.726f,.46f,.53f,.097f,.394f,dark);
    s.plate(4.02f,.782f,.513f,.484f,.298f,{0x343338,Metal});
    for(float x:{2.01f,3.27f})
        s.plate(x,.742f,.07f,.079f,3.02f,satin);
    s.plate(2.64f,.747f,2.47f,1.31f,.13f,satin);
    s.plate(1.643f,.711f,2.561f,.642f,.077f,satin);
    // Two distinct small heads on the soffit and the front wall.
    w.pole(s.pt(.71f,.404f,3.187f),s.pt(.71f,.404f,3.115f),.068f,satin,8);
    auto rim=[&](int i){
        float angle=i*pi*.25f;
        return s.pt(.71f+.068f*cosf(angle),.404f+.068f*sinf(angle),3.115f);
    };
    for(int i=0;i<8;++i)
        w.tri(s.pt(.71f,.404f,3.07f),rim(i+1),rim(i),dark);
    w.pole(s.pt(1.78f,.707f,3.86f),s.pt(1.78f,.771f,3.86f),.046f,satin,8);
    disc(s,1.78f,.776f,3.86f,.032f,dark,8);

    w.select(a,2);
    for(float x:{3.90f,4.02f,4.14f})s.plate(x,.791f,.738f,.032f,.026f,edge);
    for(int i=0;i<4;++i){
        float width=i==3?.136f:.402f-.043f*(i%2);
        s.plate(3.807f+width*.5f,.791f,.649f-.041f*i,width,.009f,{0x555357,Plain});
    }
    for(float x:{2.105f,3.178f})disc(s,x,.753f,2.529f,.018f,edge,6);
    s.panel(2.045f,.757f,1.12f,.098f,.066f,.222f,edge);
    s.plate(2.045f,.797f,1.202f,.069f,.108f,dark);
    disc(s,2.045f,.801f,1.164f,.021f,satin,7);
    pipe(w,{s.pt(2.84f,.715f,4.57f),s.pt(2.84f,.732f,4.11f),
            s.pt(2.866f,.736f,3.72f),s.pt(2.853f,.742f,3.49f)},.008f,dark,5);
    s.panel(2.84f,.722f,4.09f,.065f,.042f,.031f,edge);
    w.active=saved;
}

// The low brown plinth butts against the stone pier, not the glass
// threshold. Keep its leading edge inside the pier's existing walk stop.
inline void towerPlinth(World& w,V a,V u){
    constexpr float back=.685f,front=.939f,mid=4.02f;
    V v=-u.left(),centre=a+u*mid;
    auto at=[&](float x,float d){return centre+u*x+v*d;};
    const float top=w.ground(at(0,front))+.193f;
    auto edge=[&](float half,float out,float h){
        return std::array<P,4>{{{at(-half,back),h},{at(-half,out),h},
                                {at(half,out),h},{at(half,back),h}}};
    };
    auto foot=edge(.415f,.925f,0);
    for(auto& p:foot)p.y=w.ground(p.flat())-.006f;
    auto band=[&](const auto& low,const auto& high,Paint paint){
        for(int i=0;i<3;++i)w.quad(low[i],low[i+1],high[i+1],high[i],paint);
    };
    auto* saved=w.active;
    w.select(centre,1);
    auto lower=edge(.415f,.925f,top-.096f),upper=edge(.415f,.925f,top-.085f);
    auto lip=edge(.415f,.925f,top-.021f),cap=edge(.432f,front,top);
    band(foot,lower,{0x4e382f,Plain});
    band(lower,upper,{0x211e1c,Plain});
    band(upper,lip,{0x644438,Plain});
    band(lip,cap,{0x805546,Metal});
    w.quad(cap[0],cap[3],cap[2],cap[1],{0x975f4d,Granite});

    w.select(centre,2);
    // A narrow stain above the cap and a few shoots in the front joint.
    for(int i=0;i<7;++i){
        float x=-.42f+.12f*i;
        auto high=[&](int j){return top+.018f+.008f*((j*5)%4);};
        w.quad({at(x,.691f),top},{at(x+.12f,.691f),top},
               {at(x+.12f,.691f),high(i+1)},{at(x,.691f),high(i)},{0x967869,Plain});
    }
    for(int i=0;i<6;++i){
        float x=.061f+.044f*i;
        V p=at(x,.936f),q=at(x+(i%2?.024f:-.032f),.956f);
        float h=w.ground(p);
        P stem{p,h+.016f},tip{q,h+.058f+.012f*((i*2)%5)};
        P r{u*.020f,.004f};
        w.quad(stem-r,stem+r,tip+r,tip-r,{i%2?0x57632fu:0x485732u,Twig},1,1);
    }
    w.active=saved;
}

// West jamb of No. 8. Stop at the return: the separation between the
// two buildings in the model is much larger than in the street view.
inline void lohasReturn(World& w,V corner,V u){
    using namespace services;
    Wall s{w,corner,u,w.ground(corner)};
    auto* saved=w.active;
    const Paint zinc(0x889293,Steel),collar(0x464a45,Metal);
    w.select(corner,1);
    pipe(w,{s.pt(-.62f,.222f,.13f),s.pt(-.62f,.366f,.13f),s.pt(-.56f,.39f,.17f),
            s.pt(-.406f,.39f,.31f),s.pt(-.38f,.39f,.4f),s.pt(-.38f,.39f,2.92f),
            s.pt(-.35f,.39f,3.003f),s.pt(-.275f,.386f,3.04f),s.pt(-.22f,.232f,3.04f)},
         .054f,zinc);
    for(float h:{.56f,1.37f,2.72f}){
        s.panel(-.38f,.30f,h,.068f,.111f,.046f,collar);
        w.pole(s.pt(-.38f,.39f,h),s.pt(-.38f,.39f,h+.047f),.065f,collar,8);
    }
    w.select(corner,2);
    for(float h:{1.14f,1.23f})
        w.pole(s.pt(-.38f,.39f,h),s.pt(-.38f,.39f,h+.042f),.083f,collar,10);
    w.pole(s.pt(-.38f,.39f,1.179f),s.pt(-.38f,.39f,1.231f),.069f,{0x867252,Metal},8);
    s.panel(-.38f,.454f,1.18f,.045f,.055f,.05f,collar);
    s.panel(-.38f,.489f,1.183f,.143f,.027f,.041f,{0xa38c59,Metal});
    w.active=saved;
}

// Four elbow outlets behind two red posts. Keep the array together by
// the existing riser at No. 8. Do not bridge the gap in the source map.
inline void lohasConnections(World& w,V corner,V u){
    using namespace services;
    auto* saved=w.active;
    V v=-u.left();
    constexpr Paint zinc(0x717b80,Steel),iron(0x46494c,Metal),cap(0xb0a99f,Steel),
                    red(0x8f2931,Metal),wine(0x601e28,Metal);
    constexpr float first=-.923f,pitch=.341f;
    for(int i=0;i<4;++i){
        V base=corner+u*(first+i*pitch)+v*.624f;
        Wall s{w,base,u,w.ground(base)};
        w.select(base,1);
        pipe(w,{s.pt(0,0,-.062f),s.pt(0,0,.786f),s.pt(0,.023f,.845f),
                s.pt(0,.074f,.868f),s.pt(0,.186f,.868f)},.057f,zinc,8);
        w.pole(s.pt(0,.146f,.868f),s.pt(0,.213f,.868f),.076f,iron,8);
        disc(s,0,.217f,.868f,.076f,cap,8);
        disc(s,0,.227f,.868f,.049f,i<2?red:iron,8);
        w.select(base,2);
        w.pole(s.pt(0,0,.027f),s.pt(0,0,.082f),.071f,iron,8);
        w.pole(s.pt(0,.161f,.868f),s.pt(0,.181f,.868f),.082f,i<2?wine:zinc,8);
        disc(s,0,.235f,.868f,.024f,i<2?wine:cap,6);
    }
    // One continuous envelope covers the four close pipes and their
    // projecting ends. There is no body across the open side passage.
    w.block(corner+u*first+v*.73f,corner+u*(first+3*pitch)+v*.73f,.164f);
    for(float x:{first,-.193f}){
        V base=corner+u*x+v*1.006f;
        Wall s{w,base,u,w.ground(base)};
        auto p=[&](float h){return s.pt(0,0,h);};
        w.select(base,1);
        w.pole(p(-.046f),p(.498f),.084f,red,9);
        w.pole(p(.493f),p(.58f),.09f,wine,9,.22f);
        w.pole(p(.568f),p(.603f),.028f,iron,6);
        w.pole(p(.603f),p(.608f),.028f,zinc,6,.02f);
        w.pole(s.pt(-.137f,0,.376f),s.pt(.137f,0,.376f),.059f,iron,8);
        w.pole(p(.056f),p(.107f),.111f,wine,9);
        w.select(base,2);
        for(float h:{.115f,.45f,.484f})w.pole(p(h),p(h+.021f),.097f,h>.46f?iron:wine,9);
        // Short, discontinuous areas of faded finish, without lettering.
        for(int i=0;i<3;++i){
            float h=.161f+.056f*i;
            float offset=x==first?-.021f:.013f;
            s.plate(offset,.091f,h,i==1?.029f:.049f,i==2?.012f:.021f,
                    {i==0?0xa77063u:0xa24b46u,Metal});
        }
        for(float sign:{-1.f,1.f}){
            w.pole(s.pt(sign*.108f,0,.376f),s.pt(sign*.141f,0,.376f),.071f,zinc,8);
            w.pole(s.pt(sign*.141f,0,.376f),s.pt(sign*.145f,0,.376f),.056f,iron,8,.04f);
        }
        w.block(base-u*.048f,base+u*.048f,.108f);
    }
    w.active=saved;
}

// Louvered unit against the last window before the shared lobby. Keep
// its whole footprint behind the pedestrian approach to that lobby.
inline void lohasPlant(World& w,V end,V u){
    using namespace services;
    auto* saved=w.active;
    V q=end-u*.865f;
    Wall s{w,q,u,w.ground(q-u.left()*.36f)};
    const Paint pale(0xd0d1cb,Steel),edge(0x999c99,Steel),slot(0x474949,Grate);
    w.select(q,1);
    // Brick screen below the right-hand window. Leave the adjacent leaf
    // and its handle to the original shop mesh.
    const Paint terracotta(0x873f30,Panels);
    s.panel(-.926f,.211f,-.381f,3.058f,.047f,.842f,terracotta);
    s.panel(-.926f,.228f,.461f,3.061f,.052f,.059f,{0x603b30,Wood});
    s.panel(-.926f,.209f,.52f,.066f,.053f,2.47f,{0x73442f,Wood});
    s.panel(.543f,.215f,.52f,.106f,.064f,2.47f,{0x603b30,Wood});
    s.panel(0,.294f,-.18f,1.116f,.363f,.254f,{0x434043,Granite});
    for(float x:{-.36f,.36f})s.panel(x,.328f,.074f,.079f,.24f,.068f,edge);
    s.panel(0,.329f,.142f,1.022f,.226f,1.238f,pale);
    s.plate(-.182f,.452f,.172f,.611f,1.164f,slot);
    for(int i=0;i<11;++i){
        float h=.19f+i*.104f;
        w.quad(s.pt(-.491f,.503f,h),s.pt(.126f,.503f,h),
               s.pt(.126f,.456f,h+.078f),s.pt(-.491f,.456f,h+.078f),i%3?pale:Paint(0xc2c4c1,Steel));
    }
    w.select(q,2);
    for(int i=0;i<3;++i)for(int j=0;j<6;++j)
        s.plate(-2.302f+j*.282f+(i%2)*.13f,.244f,.032f+.112f*i,.127f,.069f,{0x3a2621,Plain});
    s.panel(.316f,.452f,.248f,.304f,.024f,1.063f,edge);
    s.plate(.316f,.471f,.265f,.277f,1.028f,pale);
    s.panel(.36f,.476f,.193f,.148f,.044f,.165f,pale);
    for(float x:{.32f,.387f})disc(s,x,.506f,.249f,.016f,slot,6);
    pipe(w,{s.pt(.5f,.377f,.206f),s.pt(.568f,.377f,.206f),s.pt(.613f,.336f,.211f),
            s.pt(.613f,.136f,.254f)},.027f,edge,6);
    w.active=saved;
}

// Red shop only. The row of pearl-coloured caps above the letters is
// visible in both seasons. No illumination or additional printed signs.
inline void lohasTrim(World& w,V mid,V u,float y,float reach){
    using namespace services;
    auto* saved=w.active;
    Wall s{w,mid,u,y};
    const Paint black(0x29272a,Steel),wood(0x815338,Wood),trim(0xb8aca0,Steel);
    w.select(mid,1);
    s.panel(0,.373f,4.416f,2*reach,.145f,.066f,black);
    s.panel(0,.342f,3.116f,2*reach,.074f,.038f,trim);
    // Stop short of both jambs. This short frame is fixed to the sill.
    for(float x:{-2.77f,-1.51f,-.25f}){
        w.box(s.at(x,.263f),u,.046f,.091f,y+.065f,.82f,black);
        s.plate(x,.318f,.717f,.036f,.117f,trim);
    }
    for(float h:{.12f,.672f})w.box(s.at(-1.51f,.276f),u,2.56f,.05f,y+h,.036f,black);
    w.select(mid,2);
    for(int i=-9;i<=9;++i){
        float x=i*(reach-.16f)/9;
        s.panel(x,.39f,4.37f,.026f,.038f,.048f,black);
        disc(s,x,.39f,4.337f,.038f,{0xd4d0c4,Steel},8);
    }
    for(float side:{-1.f,1.f}){
        float x=(reach-.10f)*side;
        for(int i=-2;i<=2;++i)
            s.panel(x+i*.031f,.273f,.025f,.021f,.026f,2.98f,wood);
        pipe(w,{s.pt(x,.252f,2.99f),s.pt(x,.414f,2.99f),s.pt(x,.612f,2.769f),
                s.pt(x,1.29f,2.684f)},.015f,black,5);
    }
    w.active=saved;
}
}
