#pragma once
#include "station.hpp"
#include "sprays.hpp"
#if __has_include("../mobility/jiseong.hpp")
#include "../mobility/jiseong.hpp"

namespace village::places::station {
using mobility::jiseong::Street;

bool hasLanding(const Street& road);
void cornerDetails(World& w,const Street& road);

// Keep the whole installation on the verge when the junction flare changes.
// Wall::out points towards the traffic side of the north pavement.
inline Wall verge(World& w,const Street& road,float s,float back){
    V p=road.edge(s,back);
    return {w,p,(road.edge(s+.1f)-road.edge(s-.1f)).unit(),w.ground(p)};
}

inline void caption(const Wall& s,float y,float z,int id,float crop,float width,float rise){
    // Middle of one 224px directory cell, cropped to the printed caption.
    auto a=labelRect(id);
    float x=width*.5f,b=y-rise*.5f;
    s.w.quad(s.pt(-x,z,b),s.pt(x,z,b),s.pt(x,z,b+rise),s.pt(-x,z,b+rise),
           {uint32_t(a.tile),Sign},crop/896.f,26/256.f,(a.x+112-crop*.5f)/896.f,1-(a.y+28)/256.f);
}

inline void roundel(const Wall& s,float y,float r,Paint rim,Paint field,int id,float width,float rise){
    auto& w=s.w;
    s.panel(0,.019f,y-.055f,.069f,.05f,.11f,seal);
    w.pole(s.pt(0,.036f,y),s.pt(0,.086f,y),r,rim,24);
    services::disc({w,s.base,-s.along,s.level},0,-.036f,y,r,zinc,24);
    services::disc(s,0,.086f,y,r,rim,24);
    services::disc(s,0,.091f,y,r*(id==Hydrant?.632f:.808f),field,24);
    caption(s,y,.099f,id,id==Hydrant?72.f:34.f,width,rise);
}

inline void hydrant(const Wall& s){
    auto& w=s.w;
    constexpr Paint red(0xbb302b,Steel),gold(0xf4b822,Steel);
    w.select(s.base,1);
    w.pole(s.pt(0,0,-.06f),s.pt(0,0,.428f),.077f,red,10);
    w.pole(s.pt(-.16f,0,.35f),s.pt(.16f,0,.35f),.056f,red,8);
    for(float side:{-1.f,1.f}){
        float x=.34f*side;
        services::pipe(w,{s.pt(x,-.278f,-.068f),s.pt(x,-.278f,.493f),s.pt(x,-.249f,.573f),
                           s.pt(x,-.182f,.596f),s.pt(x,.182f,.596f),s.pt(x,.249f,.573f),
                           s.pt(x,.278f,.493f),s.pt(x,.278f,-.068f)},.036f,gold,7);
        w.pole(s.pt(-.34f,side*.278f,.184f),s.pt(.34f,side*.278f,.184f),.03f,gold,7);
    }
    V stem=s.at(.042f,.418f);
    w.pole({stem,s.level-.09f},{stem,s.level+1.995f},.023f,zinc,7);
    roundel({w,stem,(s.along+s.along.left()*.52f).unit(),s.level},2.f,.235f,
            {0x254681,Steel},red,Hydrant,.282f,.094f);
    w.select(s.base,2);
    for(float y:{.119f,.279f,.409f})
        w.pole(s.pt(0,0,y),s.pt(0,0,y+.035f),.093f,{0x8f2f29,Steel},10);
    w.pole(s.pt(0,0,.437f),s.pt(0,0,.49f),.087f,red,10,.47f);
    w.box(s.base,s.along,.065f,.065f,s.level+.483f,.036f,red);
    for(float side:{-1.f,1.f}){
        w.pole(s.pt(.34f*side,-.278f,.184f),s.pt(.34f*side,.278f,.184f),.03f,gold,7);
        w.pole(s.pt(.34f*side,-.057f,.184f),s.pt(.34f*side,.057f,.184f),.034f,red,7);
        w.pole(s.pt(.142f*side,0,.35f),s.pt(.174f*side,0,.35f),.067f,{0x773a33,Steel},8);
        for(float sign:{-1.f,1.f}){
            float x=.34f*side,z=.278f*sign;
            w.pole(s.pt(x,z,.253f),s.pt(x,z,.367f),.04f,red,7);
            w.box(s.at(x,z),s.along,.117f,.116f,s.w.ground(s.at(x,z))+.013f,.029f,zinc);
        }
        w.pole(s.pt(.34f*side,-.068f,.596f),s.pt(.34f*side,.068f,.596f),.04f,red,7);
    }
}

inline void callBox(const Wall& s){
    auto& w=s.w;
    constexpr Paint enamel(0xb2afa8,Steel),edge(0x716b68,Steel);
    w.select(s.base,1);
    auto trunk=[&](float a,float b,float r,Paint c){w.pole(s.pt(0,0,a),s.pt(0,0,b),r,c,8);};
    trunk(-.095f,.173f,.138f,enamel);
    trunk(.173f,1.012f,.102f,enamel);
    trunk(.943f,1.02f,.137f,edge);
    w.box(s.base,s.along,.49f,.368f,s.level+1.02f,.705f,enamel);
    w.box(s.base,s.along,.557f,.424f,s.level+1.725f,.041f,edge);
    for(float side:{-1.f,1.f})
        w.box(s.at(0,side*.074f),s.along,.218f,.113f,s.level+1.766f,.046f,{0xdedcd3,Steel});
    s.panel(0,.205f,1.055f,.433f,.05f,.638f,edge);
    s.panel(0,.237f,1.196f,.372f,.025f,.353f,enamel);
    s.plate(0,.257f,1.221f,.289f,.303f,{0x555452,Glass});
    w.select(s.base,2);
    for(float h:{.135f,.207f,.86f})trunk(h,h+.024f,.144f,edge);
    for(float x:{-.115f,.115f})for(float d:{-.11f,.11f})
        w.pole(s.pt(x,d,.012f),s.pt(x,d,.059f),.018f,seal,6);
    s.panel(.008f,.108f,.554f,.101f,.045f,.089f,edge);
    s.plate(0,.241f,1.591f,.316f,.066f,{0xa79a83,Metal});
    s.plate(-.054f,.266f,1.249f,.139f,.235f,{0xaca9a3,Panels});
    s.plate(.077f,.266f,1.25f,.102f,.098f,{0x913f36,Metal});
    s.plate(.077f,.266f,1.361f,.102f,.121f,{0x657c89,Metal});
    for(float hand:{-1.f,1.f}){
        s.panel(hand*.201f,.236f,1.271f,.022f,.029f,.119f,seal);
        Wall side{w,s.at(hand*.245f,0),s.along.left()*hand,s.level};
        side.panel(0,.009f,1.496f,.109f,.05f,.099f,seal);
        side.panel(0,.031f,1.588f,.161f,.091f,.029f,edge);
        for(int k=0;k<4;++k)side.plate(0,.007f,1.102f+.031f*k,.186f,.014f,edge);
    }
}

inline void standards(const Wall& slim,const Wall& broad){
    auto& w=slim.w;
    constexpr Paint brown(0x564440,Steel),white(0xd9d7ce,Steel);
    for(auto s:{slim,broad}){
        bool big=(s.base-broad.base).len()<.01f;
        float r=big?.167f:.083f;
        w.select(s.base,1);
        auto base=big?white:brown;
        w.box(s.base,s.along,big?.724f:.426f,big?.724f:.426f,s.level-.065f,.159f,base);
        w.pole(s.pt(0,0,.094f),s.pt(0,0,.399f),big?.358f:.186f,base,10,big?.564f:.649f);
        w.pole(s.pt(0,0,.399f),s.pt(0,0,1.911f),r+.036f,brown,12);
        w.pole(s.pt(0,0,1.911f),s.pt(0,0,big?6.58f:5.01f),r,zinc,10);
        w.select(s.base,2);
        for(float h:{.39f,1.855f,2.729f,3.48f}){
            float band=r+(h<2?.045f:.011f);
            w.pole(s.pt(0,0,h),s.pt(0,0,h+.063f),band,h<2?brown:seal,12);
        }
        for(int j=0;j<12;j++){
            V q=dir((j+.5f)*pi/6)*(r+.035f)+s.base;
            w.pole({q,s.level+.41f},{q,s.level+1.869f},.009f,{0x795f53,Steel},5);
        }
    }
    w.select(slim.base,1);
    Wall face{w,slim.base,(slim.along+slim.along.left()*1.81f).unit(),slim.level};
    face.base=face.at(0,.073f);
    roundel(face,3.71f,.352f,{0xbc2428,Steel},white,DispatchLimit,.365f,.27f);
    // The yellow panel is on the larger standard, facing approaching traffic.
    Wall notice{w,broad.base,(broad.along+broad.along.left()*1.78f).unit(),broad.level};
    notice.panel(0,.206f,2.211f,.567f,.084f,.874f,seal);
    notice.plate(0,.259f,2.224f,.54f,.841f,{0xebb422,Steel});
    notice.panel(0,.207f,2.003f,.556f,.079f,.195f,white);
    w.select(broad.base,2);
    // Red slash and blue field above the camera warning. Leave the
    // small print under the disc unassigned.
    notice.panel(0,.188f,3.122f,.45f,.057f,.428f,white);
    services::disc(notice,0,.22f,3.827f,.251f,{0xb43035,Steel},24);
    services::disc(notice,0,.226f,3.827f,.211f,{0x244c91,Steel},24);
    w.quad(notice.pt(-.162f,.232f,3.958f),notice.pt(.132f,.232f,3.665f),
           notice.pt(.162f,.232f,3.695f),notice.pt(-.132f,.232f,3.988f),{0xb43035,Steel});
    notice.plate(-.033f,.27f,2.842f,.156f,.124f,seal);
    notice.plate(.079f,.27f,2.863f,.053f,.084f,seal);
    caption(notice,2.65f,.273f,Enforcement,74.f,.427f,.151f);
}

inline constexpr float divide=49.59f,first=4.54f,last=17.78f;

// Keep the foliage on the shop side of the mesh. Both loose sacks sit
// nearer the road, with the walk to the east and the dispatch apron west.
inline void screenPlanting(World& w,const Street& road,V u){
    V v=u.left();
    for(int i=0;i<7;++i){
        V p=road.edge(divide,6.38f+1.61f*i)-v*.406f;
        float y=w.ground(p),h=1.76f+.36f*sinf(i*2.1f)+.075f*i;
        w.select(p,1);
        for(int j=0;j<12;++j){
            float phase=1.73f*j+i;
            V stem=p+u*(.54f*cosf(phase))+v*(.107f*sinf(phase));
            V crown=stem+u*(.24f*sinf(phase*3));
            V r=u*(.44f+.17f*cosf(phase*2))+v*(.128f*cosf(phase));
            float top=y+h+.31f*sinf(phase*4);
            w.quad({stem-r*.66f,y-.042f},{stem+r*.66f,y-.042f},{crown+r,top},
                   {crown-r,top-.128f},{j%3==0?0xa5bd78u:0x779654u,Twig});
        }
    }
    for(int i=0;i<6;++i){
        V p=road.edge(divide,i==0?first-.068f:5.34f+1.56f*i)+v*.181f;
        w.select(p,2);
        sprayFan(w,{p,w.ground(p)-.018f},.113f+.049f*(i%3),.073f,9,84+i,false);
    }
}

inline void screen(World& w,const Street& road){
    constexpr Paint concrete(0xb6b4aa,Stucco),top(0x87877e,Granite),leaf(0x629145,Steel),
                    wire(0x496f3f,Metal),frame(0x81a55b,Steel);
    // Sloped coping follows the verge independently of the changes to the apron.
    constexpr int spans=7;
    auto pos=[&](int i){return road.edge(divide,first+(last-first)*i/spans);};
    V u=(pos(spans)-pos(0)).unit(),v=u.left();
    screenPlanting(w,road,u);
    for(int i=0;i<=spans;++i){
        V p=pos(i);
        float y=w.ground(p)+.34f;
        w.select(p,1);
        w.box(p,u,.079f,.085f,y,.927f,frame);
        w.box(p,u,.099f,.102f,y+.927f,.036f,leaf);
        w.select(p,2);
        for(float h:{.132f,.857f}){
            w.box(p,u,.109f,.103f,y+h-.026f,.052f,{0x627c54,Steel});
            w.face(p+v*.059f,-u,.026f,y+h-.012f,.024f,{0xadb09a,Metal});
        }
        w.select(p,1);
        if(i==spans)break;
        V q=pos(i+1);
        float rise=w.ground(q)+.34f-y;
        auto at=[&](float t,float z,float h){return P{p+(q-p)*t+v*z,y+h+rise*t};};
        for(float hand:{1.f,-1.f}){
            float a=hand>0?0.f:1.f,b=1-a,z=.153f*hand;
            w.quad(at(a,z,0),at(b,z,0),at(b,z,-.62f),at(a,z,-.62f),concrete);
            w.quad(at(a,z,.031f),at(b,z,.031f),at(b,z,0),at(a,z,0),top);
        }
        w.quad(at(0,-.153f,.031f),at(1,-.153f,.031f),at(1,.153f,.031f),at(0,.153f,.031f),top);
        if(i==0||i==spans-1){
            float a=i?1.f:0.f,k=i?.153f:-.153f;
            w.quad(at(a,k,.031f),at(a,-k,.031f),at(a,-k,-.62f),at(a,k,-.62f),concrete);
        }
        if(i==0||i==2||i==5){
            float end=i==2?.227f:.177f;
            for(int j=0;j<3;++j){
                float a=end+.042f*j,b=a+.026f;
                w.quad(at(a,.156f,0),at(b,.156f,0),at(b,.156f,-.078f-.084f*j),
                       at(a,.156f,-.124f-.054f*j),{0x88897e,Stucco});
            }
        }
        for(float h:{.132f,.857f})w.pole(at(0,0,h),at(1,0,h),.023f,leaf,5);
        w.select(p,2);
        // Narrow double-sided strips keep the gap behind the green mesh open.
        if(i<3)
            w.quad(at(.025f,.158f,-.272f),at(.96f,.158f,-.236f),at(.96f,.158f,-.365f),
                   at(.025f,.158f,-.365f),{0x777b68,Stucco});
        for(int j=1;j<16;++j){
            float t=j/16.f;
            w.quad(at(t-.003f,0,.132f),at(t+.003f,0,.132f),at(t+.003f,0,.857f),at(t-.003f,0,.857f),wire);
        }
        for(float h:{.266f,.44f,.608f,.769f})
            w.quad(at(0,.012f,h),at(1,.012f,h),at(1,.012f,h+.01f),at(0,.012f,h+.01f),wire);
    }

    // The small control enclosure and risers sit at the inboard end.
    Wall s{w,pos(spans),u,w.ground(pos(spans))};
    w.select(s.base,1);
    w.box(s.at(.22f,0),u,.368f,.244f,s.level+.742f,.584f,{0xb5b7af,Steel});
    w.box(s.at(.22f,0),u,.401f,.282f,s.level+1.326f,.036f,zinc);
    for(float x:{.141f,.299f})
        w.pole(s.pt(x,0,-.124f),s.pt(x,0,.746f),.036f,{0x666c68,Metal},7);
    w.select(s.base,2);
    w.box(s.at(.22f,-.128f),u,.313f,.019f,s.level+.772f,.512f,{0x8a928b,Steel});
    for(int j=0;j<3;++j)
        w.box(s.at(.22f,-.142f),u,.123f,.022f,s.level+1.f+.055f*j,.021f,seal);
    for(float x:{.504f,.623f}){
        float z=x<.55f?-.063f:.063f;
        services::pipe(w,{s.pt(.394f,z,1.12f),s.pt(x-.033f,z,1.12f),
                          s.pt(x,z,1.067f),s.pt(x,z,-.127f)},.023f,zinc,6);
    }
}

inline void fittings(World& w,const Street& road){
    auto* prev=w.active;
    hydrant(verge(w,road,23.26f,.72f));
    callBox(verge(w,road,24.57f,.542f));
    standards(verge(w,road,25.54f,.532f),verge(w,road,26.62f,.62f));
    screen(w,road);
    w.active=prev;
}

inline void roadside(World& w){
    if(!w.localBuildings||!matches(w,w.find(86),7))return;
    const Street road(w);
    fittings(w,road);
    struct Stand {float s,d,r;};
    constexpr Stand pads[]={{23.26f,.72f,.426f},
                      {24.57f,.542f,.27f},{25.54f,.532f,.207f},{26.62f,.62f,.354f}};
    for(auto [s,d,r]:pads){
        V p=road.edge(s,d);
        w.block(p,p,r);
    }
    w.block(road.edge(divide,first),road.edge(divide,last+.62f),.155f);
}
}
#endif
