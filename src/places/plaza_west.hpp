#pragma once
#include "plaza_corner.hpp"

namespace village::places::iplaza {
// West face in the direction of the existing bays, north to south.
// Keep the actual leaf centres. The striped sunshade is the adjoining
// frontage, not a second door into the bank.
inline void curvedShade(const Wall& s,float a,float b){
    auto& w=s.w;
    constexpr int panels=10,steps=6;
    constexpr Paint shadow(0x211e25,Steel);
    w.select(s.base);
    auto edge=[&](float x,int j){
        float t=(pi*.5f/steps)*j;
        return s.pt(x,.294f+sinf(t)*.963f,2.556f+cosf(t)*.68f);
    };
    // Narrow dark ribs replace part of the canvas, never a second
    // coplanar sheet. The skirt shares the arc's last edge.
    auto strip=[&](float x,float y,Paint cloth){
        for(int j=0;j<steps;++j)
            w.quad(edge(x,j),edge(x,j+1),edge(y,j+1),edge(y,j),cloth,y-x,.214f);
        w.quad(edge(x,steps),s.pt(x,1.257f,2.463f),s.pt(y,1.257f,2.463f),edge(y,steps),cloth);
    };
    float pitch=(b-a)/panels;
    for(int k=0;k<panels;++k){
        float x=a+k*pitch,y=a+(k+1)*pitch;
        float join=k+1==panels?y:y-pitch*.155f;
        strip(x,join,{k%3?0xb56345u:0xa8543bu,Sunshade});
        if(join<y)strip(join,y,{0x492c31,Sunshade});
    }
    s.panel((a+b)*.5f,.242f,2.681f,b-a,.086f,.437f,shadow);
    w.select(s.base,1);
    s.panel((a+b)*.5f,1.221f,2.443f,b-a,.051f,.042f,shadow);
    for(int j=0;j<steps;++j)
        w.tri(s.pt(b,.294f,2.556f),edge(b,j+1),edge(b,j),{0x723c32,Sunshade});
    // Recessed edge of the neighbouring display behind the rounded hood.
    s.panel(a+.237f,.184f,.126f,.115f,.109f,2.565f,shadow);
    s.plate((a+b)*.5f,.244f,2.376f,b-a-.034f,.237f,shadow);
    w.select(s.base,2);
    for(float x:{a,b}){
        for(int j=0;j<steps;++j)w.pole(edge(x,j),edge(x,j+1),.017f,iron,5);
        w.pole(s.pt(x,.262f,2.32f),edge(x,steps),.021f,iron,6);
    }
}

inline void shopShade(const Wall& s,float left,float right,float height){
    float c=(left+right)*.5f,b=right-left;
    auto& w=s.w;
    constexpr Paint teal(0x13556d,Sunshade);
    w.select(s.base,1);
    w.quad(s.pt(left,.24f,height+.41f),s.pt(left,1.06f,height),
           s.pt(right,1.06f,height),s.pt(right,.24f,height+.41f),teal,b,.92f);
    s.panel(c,1.059f,height-.107f,b,.037f,.12f,teal);
    w.select(s.base,2);
    for(float x:{left+.042f,right-.042f}){
        w.pole(s.pt(x,.24f,height-.361f),s.pt(x,1.048f,height-.06f),.019f,iron,6);
        w.pole(s.pt(x,.24f,height+.371f),s.pt(x,1.048f,height-.025f),.016f,silver,5);
    }
}

// Black and red weather screen on a fixed pane, with a roll-down
// window, piping, a low perimeter rail and two seats beside it.
// The June view shows a wire cart, a folding table and two chairs at
// the north end of the deck. Keep them inside the existing seating bay.
inline void shopFurniture(const Wall& s){
    auto& w=s.w;
    constexpr Paint cage(0x2279aa,Steel),tray(0x135492,Steel),rim(0x4998c1,Steel);
    constexpr Paint seat(0xe4dfcd,Panels),leg(0xb8bbc2,Steel),rubber(0x242634,Metal);
    w.select(s.base,1);
    // Flat colour and the visible ATM mark only, no machine or branding.
    s.panel(-3.365f,.243f,.128f,.674f,.027f,1.78f,{0x1a4e5f,Panels});
    s.plate(-3.365f,.266f,1.682f,.674f,.226f,{0xc87742,Panels});
    w.quad(s.pt(-3.701f,.266f,.974f),s.pt(-3.701f,.266f,1.274f),
           s.pt(-3.029f,.266f,1.678f),s.pt(-3.029f,.266f,1.378f),{0xae3753,Panels});
    constexpr float bay=-3.536f;
    w.box(s.at(bay,.49f),s.along,.39f,.391f,s.level+.095f,.049f,tray);
    for(float x:{bay-.18f,bay+.18f}){
        for(float d:{.31f,.672f})s.panel(x,d,.144f,.023f,.022f,1.393f,cage);
        for(float h:{.51f,1.025f,1.524f})s.panel(x,.491f,h,.019f,.34f,.024f,cage);
    }
    s.panel(bay,.31f,1.524f,.342f,.02f,.024f,rim);
    // The open front faces the walkway. The platform, wheels and table
    // feet follow the paving independently of the wall's height datum.
    for(float x:{bay-.137f,bay+.137f})for(float d:{.368f,.608f}){
        V p=s.at(x,d);
        float y=w.ground(p)+.047f;
        w.pole({p-s.along*.024f,y},{p+s.along*.024f,y},.047f,rubber,8);
        w.box(p,s.along,.025f,.038f,y+.033f,max(.009f,s.level+.065f-y),leg);
    }
    constexpr float table=-3.135f;
    w.box(s.at(table,.568f),s.along,.382f,.379f,s.level+.734f,.046f,{0x1853aa,Panels});
    for(float d:{.428f,.707f})for(float side:{-1.f,1.f}){
        V foot=s.at(table+side*.143f,d+side*.016f);
        w.pole({foot,w.ground(foot)},s.pt(table-side*.143f,d+side*.016f,.734f),.012f,leg,5);
    }
    // Stagger the two chairs within the old seating strip. Rotate the
    // legs with the shell so all four feet still meet the sloping walk.
    auto chair=[&](float x,float d,float turn){
        Wall c{w,s.at(x,d),(s.along-s.along.left()*turn).unit(),s.level};
        w.box(c.base,c.along,.334f,.267f,s.level+.464f,.059f,seat);
        c.panel(.154f,0,.522f,.037f,.253f,.295f,seat);
        c.panel(.154f,0,.817f,.037f,.205f,.042f,seat);
        for(float dx:{-.127f,.119f})for(float side:{-.102f,.102f}){
            V foot=c.at(dx,side);
            w.pole({foot,w.ground(foot)},{foot,s.level+.47f},.016f,silver,5);
        }
    };
    chair(-2.895f,.38f,-.05f);
    chair(-2.85f,.699f,.027f);
    w.select(s.base,2);
    for(int i=1;i<=4;++i)s.panel(bay,.313f,.144f+.276f*i,.341f,.012f,.013f,rim);
    for(float x:{bay-.09f,bay,bay+.09f})s.panel(x,.324f,.144f,.012f,.009f,1.383f,rim);
    for(float x:{bay-.18f,bay+.18f})s.panel(x,.49f,.144f,.012f,.011f,1.38f,rim);
    auto stroke=[&](float x,float y,float r,float h){
        s.plate(-3.365f+x,.275f,1.795f+y,r,h,seat);
    };
    for(float x:{-.192f,-.11f,.085f,.184f})stroke(x,-.065f,.018f,.13f);
    stroke(-.151f,.047f,.064f,.018f);stroke(-.151f,-.01f,.064f,.016f);
    stroke(-.014f,.047f,.117f,.018f);stroke(-.014f,-.065f,.018f,.112f);
    for(float side:{-1.f,1.f}){
        float x=-3.23f;
        w.quad(s.pt(x,.275f,1.778f),s.pt(x+side*.041f,.275f,1.838f),
               s.pt(x+side*.041f,.275f,1.858f),s.pt(x,.275f,1.804f),seat);
    }
}

inline void screen(const Wall& s){
    auto& w=s.w;
    constexpr Paint red(0xa8344f,Cloth),seam(0x702b3b,Sunshade);
    w.select(s.base,1);
    for(float x:{-1.26f,1.26f}){
        s.panel(x,1.011f,-.146f,.045f,.047f,2.266f,iron);
        s.panel(x,.623f,.055f,.041f,.773f,1.91f,red);
    }
    // Keep the shop visible through the clear section of the curtain.
    // The existing deck railing remains in front of the folded fabric.
    for(float x:{-1.127f,1.127f}){
        s.panel(x,1.003f,.591f,.22f,.042f,1.12f,red);
        s.panel(x,1.034f,.591f,.017f,.015f,1.12f,{0xb86872,Cloth});
    }
    s.panel(0,1.003f,1.711f,2.474f,.042f,.253f,red);
    constexpr int folds=10;
    auto hem=[&](int i,bool top){
        float x=-1.237f+2.474f*i/folds;
        return s.pt(x,top?1.024f:1.021f+.021f*(i%2),top?.591f:.04f+.025f*sinf(i*.97f));
    };
    for(int i=0;i<folds;++i)
        w.quad(hem(i,false),hem(i+1,false),hem(i+1,true),hem(i,true),
               {i%2?0x982b46u:0xa63250u,Cloth});
    s.panel(0,1.091f,1.964f,2.66f,.05f,.161f,seam);
    // Two shallow pitches meet at the crown. The valance follows it.
    auto roof=[&](int j,bool back){
        float rise=j==0?.162f:0.f;
        return s.pt(j*1.33f,back?.214f:1.112f,(back?2.435f:2.125f)+rise);
    };
    for(int j=-1;j<1;++j){
        w.quad(roof(j,true),roof(j,false),roof(j+1,false),roof(j+1,true),
               {j?0xbd6777u:0xca7b88u,Cloth},1.33f,.95f);
    }
    w.tri(roof(-1,false),roof(1,false),roof(0,false),red);
    for(float x:{-1.265f,0.f,1.265f})s.panel(x,1.139f,-.195f,.041f,.041f,1.119f,iron);
    for(float h:{.207f,.52f,.882f})s.panel(0,1.139f,h,2.586f,.038f,.032f,iron);
    w.select(s.base,2);
    for(float h:{.568f,1.687f})s.panel(0,1.03f,h,2.094f,.025f,.043f,seam);
    for(float x:{-1.017f,1.017f})s.panel(x,1.029f,.611f,.028f,.022f,1.076f,seam);
    s.plate(-.852f,1.044f,1.383f,.316f,.196f,{0xcac8bf,Panels});
    for(int i=-6;i<=6;++i)
        s.plate(i*.191f,1.122f,1.981f,.025f,.104f,{i%2?0x92324du:0xab475eu,Cloth});
}

// June, west frontage. Flatten the tall white notice against the fixed
// pane: the space under it and the way it is held up are not resolved.
inline void bankNotices(const Wall& s,const Front& f){
    const float x=f.centre;
    constexpr Paint stock(0xd7dce2,Panels),metal(0x747e8a,Steel),ink(0x435171,Panels);
    constexpr Paint green(0x378677,Panels),violet(0x846eaf,Panels);
    const float board=x+1.667f;
    s.w.select(s.base,1);
    s.panel(board,.255f,.101f,.566f,.066f,1.782f,metal);
    s.plate(board,.299f,.137f,.526f,1.706f,stock);
    s.plate(board,.31f,.206f,.524f,.108f,{0x9aad52,Panels});
    s.plate(board+.025f,.31f,.314f,.235f,.218f,violet);
    s.plate(board+.146f,.31f,1.462f,.159f,.172f,green);
    for(int i=0;i<3;++i)
        s.plate(board-.10f,.31f,1.607f-.088f*i,.232f+.027f*i,.049f,ink);
    // A small blue fitting above the narrow pier and two pale rectangles
    // on the fixed side of the opening. Keep the moving leaf untouched.
    const float post=x+1.192f;
    s.plate(post,.286f,1.924f,.12f,.201f,metal);
    s.plate(post,.296f,1.945f,.101f,.158f,{0x345eaa,Panels});
    for(float dx:{2.102f,2.342f}){
        s.plate(x+dx,.238f,1.603f,.207f,.301f,stock);
        s.plate(x+dx,.248f,1.772f,.166f,.056f,{0x859bb2,Panels});
    }
    // Distant colours on the two blue films, not a second window.
    s.plate(x+2.904f,.265f,1.287f,.226f,.226f,{0xcfcfb6,Panels});
    s.plate(x+2.904f,.275f,1.326f,.14f,.105f,{0xc29747,Panels});
    s.plate(x+3.696f,.244f,.527f,.397f,.356f,{0xbacbd9,Panels});
    s.plate(x+3.686f,.254f,.527f,.251f,.075f,green);
    s.w.select(s.base,2);
    for(float h:{.108f,1.833f})s.panel(board,.309f,h,.564f,.029f,.037f,silver);
    for(int i=0;i<4;++i){
        float h=1.223f-.137f*i;
        s.plate(board-.19f,.31f,h,.061f,.048f,green);
        s.plate(board+.04f,.31f,h,.328f-.019f*i,.032f,ink);
    }
    // Edge and dark return of the adjacent striped hood. The two
    // movable A-boards on the wooden deck do not belong to this mesh.
    const float left=-3.86f,right=f.jamb(-1)-.231f;
    s.plate((left+right)*.5f,.258f,2.377f,right-left,.028f,metal);
    s.panel(-3.59f,.214f,.13f,.038f,.057f,2.237f,iron);
    for(float side:{-1.f,1.f}){
        const float column=-3.025f+side*.317f;
        for(int i=0;i<3;++i)
            s.plate(column,.19f,1.75f-i*.128f,.276f-.025f*i,.054f,{0xb7975b,Panels});
    }
}

// Recess the front board under a worn lip. Keep the top and outside
// edge of the original step, including the space beside the bank door.
inline void woodStep(const Wall& s){
    constexpr float centre=-3.053f,width=1.361f,front=.9655f;
    constexpr Paint fascia(0x412e2a,Plank),groove(0x221e21,Wood);
    s.w.select(s.base,1);
    s.panel(centre,.583f,-.285f,width,.725f,.353f,fascia);
    s.panel(centre,.586f,.068f,width,.722f,.018f,groove);
    s.panel(centre,.593f,.086f,width,.745f,.028f,{0x5e423a,Plank});
    // Long seams never overlap the top. The dark support shows through.
    constexpr unsigned boards[]={0x503b34,0x49332d,0x523932,0x46302d,0x533a36};
    for(int i=0;i<5;++i){
        float d=front-.149f*i;
        float a=centre-width*.5f,b=centre+width*.5f;
        s.w.quad(s.pt(a,d-.144f,.125f),s.pt(b,d-.144f,.125f),
                 s.pt(b,d,.125f),s.pt(a,d,.125f),{boards[i],Plank},width,.144f);
    }
    s.plate(centre,front,.114f,width,.011f,{0x907463,Plank});
    s.w.select(s.base,2);
    for(int i=0;i<4;++i){
        float x=centre-.635f+i*.379f;
        s.w.tri(s.pt(x,front+.003f,.109f),s.pt(x+.036f,front+.003f,.091f),
                s.pt(x+.121f,front+.003f,.111f),{0x9c7965,Wood});
    }
}

// Only the exposed wood below the seating and the returns behind
// the curtain. Never add another sheet over the clear centre.
inline void screenTrim(const Wall& s){
    constexpr Paint skirt(0x443230,Plank),shade(0x241e23,Steel);
    s.w.select(s.base,1);
    s.panel(-2.977f,.859f,-.143f,.666f,.027f,.191f,skirt);
    s.plate(-2.977f,.876f,.038f,.663f,.016f,{0x887973,Metal});
    s.panel(-1.355f,1.106f,-.137f,2.462f,.108f,.198f,skirt);
    s.plate(-1.355f,1.166f,.035f,2.46f,.018f,{0x674c3f,Wood});
    s.panel(-1.355f,.606f,1.879f,2.446f,.729f,.057f,shade);
    for(float side:{-1.f,1.f}){
        float x=-1.355f+side*1.187f;
        s.panel(x,.609f,.065f,.079f,.727f,1.81f,shade);
    }
    s.w.select(s.base,2);
    for(int i=0;i<4;++i)
        s.plate(-2.279f+i*.562f,1.164f,-.074f,.014f,.109f,shade);
}

inline void westShop(const Wall& s,const Front& f,float width,int j){
    auto& w=s.w;
    constexpr Paint pale(0xc29d95,Granite),cool(0x9eb2b2,Steel);
    w.select(s.base);
    s.panel(0,.162f,3.126f,width-.04f,.253f,1.403f,j==0?wood:pale);
    if(j==0){
        s.panel(-.09f,.328f,3.282f,6.657f,.121f,1.051f,wood);
        plaque(w,s.at(-.09f,.414f),s.along,4.32f,s.level+3.429f,.73f,IpMini);
        for(float x:{-2.68f,2.50f})for(int k=0;k<3;++k){
            constexpr uint32_t inks[]={0xd33827,0x0e8452,0xe4872c};
            s.panel(x,.401f,3.484f+.22f*k,1.111f,.041f,.165f,{inks[k],Panels});
        }
        shopShade(s,-3.72f,3.13f,2.758f);
        Wall blind{w,s.at(-1.355f,0),s.along,s.level};
        screen(blind);
        screenTrim(s);
        shopFurniture(s);
        w.block(blind.at(-1.067f,.725f),blind.at(1.063f,.725f),.459f);
        w.block(blind.at(-2.19f,.53f),blind.at(-1.69f,.53f),.222f);
        w.select(s.base,1);
        s.panel(3.551f,.174f,-.284f,.803f,.193f,3.419f,stone);
        s.panel(3.55f,.299f,1.746f,.65f,.052f,.417f,blue);
        w.tri(s.pt(3.225f,.325f,2.163f),s.pt(3.875f,.325f,2.163f),
              s.pt(3.55f,.325f,2.238f),blue);
        plaque(w,s.at(3.55f,.35f),s.along,.628f,s.level+1.773f,.36f,Ip196);
        w.select(s.base,2);
        for(int i=0;i<5;++i)s.plate(3.551f,.278f,.31f+i*.68f,.79f,.012f,{0x79665f,Granite});
        for(float h:{.097f,.159f})s.plate(3.54f,.279f,h,.784f,.045f,{0x85635a,Granite});
        return;
    }
    if(j==1){
        // Self-service glazing at grade. The office is one storey above.
        const float x=f.centre;
        s.panel(x+1.235f,.365f,3.224f,5.483f,.133f,1.013f,blue);
        plaque(w,s.at(x+1.235f,.465f),s.along,5.19f,s.level+3.372f,.737f,IpCash);
        s.panel(x+1.236f,.411f,3.18f,5.49f,.074f,.053f,cool);
        constexpr Paint black(0x19212e,Steel),sheet(0x153a86,Panels);
        for(float dx:{-1.f,1.f}){
            s.panel(x+dx*1.143f,.184f,-.226f,.217f,.182f,3.353f,pale);
            s.panel(x+dx*1.073f,.269f,-.14f,.112f,.067f,3.118f,black);
        }
        s.panel(x,.24f,2.676f,2.032f,.076f,.308f,black);
        s.panel(x,.278f,2.988f,2.173f,.366f,.087f,black);
        // Two unequal fixed panes south of the working door. The blue
        // film has a continuous darker band near the foot of the window.
        constexpr float seam=3.072f;
        for(int k=0;k<2;++k){
            float a=k?seam+.026f:1.318f,b=k?4.181f:seam-.026f;
            float m=x+(a+b)*.5f;
            s.panel(m,.176f,.085f,b-a,.092f,2.96f,{k?0x2658b2u:0x214eaeu,Panels});
            s.plate(m,.231f,.478f,b-a,.239f,sheet);
            s.plate(m,.232f,.088f,b-a,.053f,black);
            s.plate(m,.232f,2.983f,b-a,.058f,black);
        }
        s.panel(x+seam,.214f,.014f,.052f,.092f,3.101f,black);
        s.panel(3.659f,.158f,-.266f,.584f,.201f,3.39f,pale);
        w.select(s.base,1);
        s.plate(x,.468f,3.02f,2.146f,.022f,cool);
        for(int k=0;k<3;++k)
            s.plate(x+1.692f,.238f,2.816f-.108f*k,.461f+.066f*k,.054f,cool);
        s.plate(x+3.693f,.238f,2.79f,.662f,.086f,cool);
        s.plate(x+3.811f,.239f,2.648f,.413f,.079f,{0xb3c6d3,Panels});
        // Only the colour and framing of the printed areas. No copy,
        // mascots or free-standing boards on the entrance approach.
        s.plate(x+2.461f,.241f,1.006f,.622f,.447f,black);
        s.plate(x+2.461f,.248f,1.049f,.531f,.359f,{0x819cbc,Panels});
        s.plate(x+2.51f,.255f,1.078f,.379f,.166f,{0x575c98,Panels});
        s.plate(x+1.192f,.287f,1.511f,.106f,.162f,{0xd5d6d2,Panels});
        s.plate(x+1.192f,.288f,1.294f,.106f,.179f,cool);
        s.plate(x+1.192f,.297f,1.381f,.081f,.025f,black);
        // Keep the wooden edge below the shade clear of the existing leaf.
        woodStep(s);
        w.block(s.at(-3.47f,.651f),s.at(-2.72f,.651f),.328f);
        curvedShade(s,-3.919f,f.jamb(-1)-.085f);
        bankNotices(s,f);
    }else{
        shopShade(s,f.centre-2.1f,f.right-.32f,2.679f);
        w.select(s.base,1);
        for(float x:{-3.348f,-1.55f,.02f}){
            s.panel(x,.172f,-.21f,.085f,.102f,3.326f,cool);
            s.panel(x,.174f,3.116f,.088f,.092f,.219f,cool);
        }
        s.panel(-1.665f,.216f,2.278f,3.432f,.054f,.073f,cool);
        s.panel(1.586f,.315f,3.402f,4.295f,.15f,.744f,{0xd3d6d5,Panels});
        s.plate(.054f,.411f,3.49f,.608f,.545f,{0xcd3537,Panels});
        s.panel(3.358f,.176f,-.236f,.707f,.218f,3.36f,stone);
    }
    bankBand(s,width,-1);
}
}
