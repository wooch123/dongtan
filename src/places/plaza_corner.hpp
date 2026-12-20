#pragma once
#include "services.hpp"
#include "storefront.hpp"
#include "portals.hpp"

namespace village::places::iplaza {
using services::Wall;
inline constexpr Paint stone(0xa37a69,Granite),wood(0x51372e,Plank),silver(0xb8b6af,Steel),
                       blue(0x204b9b,Panels),iron(0x342e34,Steel),brass(0x9b7339,Metal);
inline bool matches(const World& w,const Feature& f){
    return w.localBuildings&&f.id==116&&f.name=="88-13"&&f.pts.size()==5;
}

inline void bankBand(const Wall& s,float width,int caption){
    auto& w=s.w;
    w.select(s.base);
    s.panel(0,.143f,4.546f,width-.058f,.239f,2.612f,{0x365573,Panels});
    s.panel(0,.182f,7.158f,width-.047f,.24f,.953f,blue);
    if(caption>=0)
        plaque(w,s.at(0,.332f),s.along,min(4.69f,width-.25f),s.level+7.29f,.667f,caption);
    for(float y:{7.111f,8.068f})s.panel(0,.292f,y,width-.033f,.057f,.053f,silver);
    w.select(s.base,1);
    int n=max(2,int(roundf(width/1.74f)));
    float pitch=(width-.132f)/n;
    for(int j=0;j<=n;++j){
        float x=pitch*(j-n*.5f);
        s.panel(x,.265f,4.546f,.059f,.059f,2.55f,silver);
        if(j==n)break;
        Paint film(j%2?0x314571:0x3e677e,Cladding);
        s.plate(x+pitch*.5f,.271f,4.595f,pitch-.068f,2.507f,film);
    }
    for(float y:{4.538f,6.49f})s.panel(0,.286f,y,width-.089f,.04f,.058f,silver);
}

inline void rail(const Wall& s){
    auto& w=s.w;
    w.select(s.base,1);
    for(float x:{-.383f,.383f}){
        w.pole(s.pt(x,0,.106f),s.pt(x,0,1.412f),.02f,iron,6);
        w.box(s.at(x,0),s.along,.043f,.482f,s.level+.103f,.043f,iron);
    }
    w.pole(s.pt(-.441f,0,1.38f),s.pt(.441f,0,1.38f),.021f,silver,6);
    w.select(s.base,2);
    // Small casters sit under both cross bars. Each axle follows the
    // end bar so the wheel rolls in the direction of the rail.
    for(float x:{-.383f,.383f})for(float z:{-.198f,.198f}){
        w.pole(s.pt(x,z,.067f),s.pt(x,z,.12f),.014f,silver,5);
        w.pole(s.pt(x,z-.02f,.052f),s.pt(x,z+.02f,.052f),.051f,iron,8);
        w.pole(s.pt(x,z-.026f,.052f),s.pt(x,z+.026f,.052f),.019f,silver,6);
    }
}

// A gathered shoulder, a different hem length per garment and an open
// underside. Restrict folds, hooks and fabric bands to the near mesh.
inline void garments(const Wall& s,int row){
    constexpr uint32_t dye[]={0x3a3148,0xceacb1,0x968795,0xdacbcc,0x68516b,0xa66d7e,0x53434e};
    auto& w=s.w;
    for(int i=0;i<9;++i){
        float x=(i-4)*.085f,base=.204f+((i*5+row*3)%7)*.064f;
        Paint fabric(dye[(i*3+row)%7],Cloth);
        auto spot=[&](float side,int j,int k){
            float z=(j-2)*.11f;
            float fold=.009f*cosf(2.61f*j+i*.9f);
            return s.pt(x+side*(k?.029f:.038f)+fold,z*(k?.76f:1),
                        k?1.264f-.044f*abs(j-2):base+fold);
        };
        w.select(s.base,1);
        for(float side:{-1.f,1.f}){
            auto end=[&](int k,int j){return spot(side,j,k);};
            for(int j=0;j<4;++j)
                w.quad(end(0,j),end(0,j+1),end(1,j+1),end(1,j),fabric);
            w.select(s.base,2);
            w.pole(s.pt(x,0,1.373f),s.pt(x,side*.163f,1.156f),.007f,iron,4);
            w.select(s.base,1);
        }
        for(int j:{0,4})w.quad(spot(-1,j,0),spot(1,j,0),spot(1,j,1),spot(-1,j,1),fabric);
        w.quad(spot(-1,0,1),spot(1,0,1),spot(1,4,1),spot(-1,4,1),fabric);
        if(i%3==1){
            w.select(s.base,2);
            for(int k=0;k<4;++k)
                s.plate(x,.229f-.032f*(.08f+k*.086f),base+.08f+k*.086f,.06f,.017f,
                        {i==4?0x997082u:0xe0c9cbu,Cloth});
        }
    }
}

inline constexpr float rackX[]={.786f,1.832f};
inline void rackBlock(const Wall& s){
    for(float x:rackX)
        s.w.block(s.at(x-.214f,.559f),s.at(x+.214f,.559f),.278f);
}
inline void rackDisplay(const Wall& s){
    auto& w=s.w;
    for(int j=0;j<2;++j){
        V base=s.at(rackX[j],.559f);
        Wall rack{w,base,s.along,w.ground(base)+.016f};
        rail(rack);
        garments(rack,j);
        w.select(base,2);
        rack.panel(.124f,.186f,1.35f,.218f,.012f,.128f,{0xece5d9,Panels});
        rack.panel(.124f,.152f,1.326f,.013f,.01f,.109f,iron);
    }
}

inline void cornerShop(const Wall& s,float width){
    auto& w=s.w;
    w.select(s.base);
    s.panel(0,.165f,3.125f,width-.12f,.267f,1.407f,stone);
    s.panel(0,.298f,3.159f,width-.457f,.057f,1.304f,{0xf5efe4,Panels});
    plaque(w,s.at(0,.354f),s.along,width-.599f,s.level+3.637f,.741f,IpClothing);
    w.select(s.base,1);
    // Omit the changing promotion and keep only the coloured blocks.
    for(int i=0;i<3;++i)
        s.plate((i-1)*1.538f,.338f,3.235f,1.476f,.267f,
                {i==0?0xb0747eu:i==1?0xe1d7c6u:0x887da1u,Panels});
    for(int j=0;j<3;++j)for(int i=0;i<3;++i){
        float x=.564f+.688f*i,y=1.344f+.423f*j;
        if(i==0&&j==1)continue;
        s.plate(x,.18f,y,.621f,.367f,{(i+j)%4?0x93c5bdu:0xdad8ccu,Panels});
        w.select(s.base,2);
        for(int k=0;k<3;++k)s.plate(x-.043f*k,.187f,y+.229f-k*.055f,.396f-.086f*k,.012f,
                                    {0x668684,Steel});
        w.select(s.base,1);
    }
    s.plate(-2.158f,.183f,2.031f,.519f,.455f,{0xb9d6ce,Panels});
    rackDisplay(s);
}

inline void snackDisplay(const Wall& s){
    auto& w=s.w;
    w.select(s.base);
    s.panel(.246f,.169f,3.121f,5.382f,.264f,1.41f,wood);
    plaque(w,s.at(.246f,.331f),s.along,4.59f,s.level+3.457f,.723f,IpSnack);
    w.select(s.base,1);
    auto edge=[&](float x,bool out){return s.pt(x,out?1.24f:.282f,out?2.676f:3.187f);};
    w.quad(edge(-2.4f,false),edge(-2.4f,true),edge(2.901f,true),edge(2.901f,false),
           {0x59494e,Sunshade},5.3f,1.07f);
    s.panel(.25f,1.238f,2.568f,5.307f,.048f,.119f,{0x48383c,Sunshade});
    for(float x:{-2.304f,2.804f}){
        w.pole(s.pt(x,.24f,2.39f),edge(x,true),.021f,silver,6);
        w.pole(edge(x,false),edge(x,true),.018f,iron,5);
    }
    s.panel(3.422f,.177f,-.296f,1.103f,.209f,4.816f,stone);
    for(int j=0;j<6;++j)s.plate(3.422f,.288f,.156f+j*.68f,1.103f,.016f,{0x695349,Granite});
    s.plate(3.422f,.29f,.085f,1.091f,.063f,{0x765544,Granite});
    // Low timber enclosure beside the existing door, not across it.
    w.box(s.at(-1.005f,.476f),s.along,1.725f,.558f,s.level-.196f,.305f,wood);
    for(float x:{-1.816f,-.196f}){
        s.panel(x,.715f,.1f,.094f,.095f,.765f,wood);
        s.panel(x,.712f,.873f,.117f,.111f,.034f,silver);
    }
    for(float h:{.238f,.692f})s.panel(-1.007f,.716f,h,1.672f,.083f,.089f,wood);
    w.select(s.base,2);
    for(int i=0;i<6;++i)s.panel(-1.67f+.239f*i,.708f,.216f,.037f,.035f,.516f,wood);
    for(int j=0;j<4;++j)s.plate(-.99f,.765f,.696f+j*.021f,.389f,.013f,{0x796358,Plank});
}

inline void southPane(const Wall& s,float width){
    auto& w=s.w;
    w.select(s.base);
    s.panel(0,.168f,3.119f,width-.055f,.269f,1.404f,stone);
    s.panel(0,.182f,.087f,width-.641f,.09f,2.997f,{0x6c828a,Panels});
    w.select(s.base,1);
    for(float x:{-1.f,1.f})
        s.panel(x*(width*.5f-.221f),.174f,-.327f,.33f,.218f,3.46f,stone);
    for(int j=0;j<4;++j)s.plate(0,.307f,3.275f+.35f*j,width-.095f,.01f,{0x845d52,Granite});
}
}
