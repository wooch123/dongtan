#include "../world.hpp"
namespace village {
// Build vertical facades in local coordinates. A bay is an integral number of window modules.
void World::house(const Feature& f){
    int id=f.id;
    auto& pts=f.pts; V c={}; float bottom=1e5f,y=0;
    for(auto p:pts){c=c+p;float t=ground(p);y+=t;bottom=min(bottom,t);}
    c=c*(1.f/pts.size());y/=pts.size();
    bool meta=id==90||id==100||id==122||id==159;
    bool flats=f.use==2001||f.levels>=16;
    bool podium=(id==1||id==4||id==9||id==15||id==22||id==33||id==43||id==44||id==58||id==8);
    bool stores=(!flats&&f.levels>2&&c.x<104&&c.x>-164&&c.z>-270)||podium||id==3||id==69||id==95;
    int floors=podium?(id==4||id==1?4:3):max(1,f.levels);
    float pitch=stores?3.63f:flats?2.91f:3.35f;
    float first=stores?4.81f:3.65f;
    float top=y+first+(floors-1)*pitch;
    uint32_t color=flats?choose({0xe5e1d8,0xf5f3ef,0xd2d4cd,0xdee0db}):choose({0xcbc9c2,0x726562,0x889596,0xbeb1a7,0x8995a0});
    if(id==1)color=0x9b6553;if(id==2)color=0xd4cac2;if(id==4)color=0x565e65;
    if(id==8)color=0x454247;if(id==3)color=0x943639;if(meta)color=0xc6d0d3;
    auto skin=[&](V p,V u,float w,float h,float base,int n,int kind,uint32_t col){
        V a=p-u*(.5f*w),b=p+u*(.5f*w);
        quad({a,base},{b,base},{b,base+h},{a,base+h},{col,kind},float(max(1,int(roundf(w/(kind==Tower?3.05f:kind==Hotel?2.4f:4.05f))))),float(n));
        if(w>2.79f&&h>3.2f&&p.len()<538){
            auto saved=active;
            facadeDetail(id,p,u,w,base,h,n,kind,col);
            active=saved;
        }
    };
    auto panel=[&](V p,V u,float w,float base,float h,int sign){
        V v=-u.left();box(p+v*.113f,u,w,.236f,base,h,{0x252729,Steel});
        face(p+v*.247f,u,w-.04f,base+.02f,h-.04f,{uint32_t(sign),Sign});
        if(p.len()<170){
            box(p+v*.24f,u,w+.016f,.061f,base+h-.04f,.051f,{0x484747,Steel});
            box(p+v*.24f,u,w+.016f,.061f,base-.012f,.056f,{0x383438,Steel});
        }
    };
    for(size_t k=0;k<pts.size();k++){
        V a=pts[k],b=pts[(k+1)%pts.size()],u=(b-a).unit(),p=(a+b)*.5f,v=-u.left();
        float w=(a-b).len();if(w<.02f)continue;
        select(p);block(a,b,.065f);roadMask(a,b,.25f,2,1.62f);
        float base=bottom-1.3f;
        face(p,u,w,base,y+first-base,{color,id==1?BrickGrey:Panels});
        tri({a,top},{b,top},{c,top},{0x888a86,Granite});
        if(floors>1)skin(p,u,w,top-y-first,y+first,floors-1,id==8?Hotel:flats&&!podium?Tower:Facade,color);
        if(w>3){
            box(p,u,w,.31f,top-.28f,.66f,{0x9c9f9c,Steel});
            if(meta)box(p,u,w,.46f,top-8,.43f,{0xf3f4ea,Steel});
            if(floors>12)box(a,u,.47f,.57f,y,top-y+.58f,{0xc8cbcd,Panels});
        }
        if(id==45&&w>7&&(v.x>.4f||v.z>.4f))panel(p,u,5.5f,top-12,3,26);
        if((id==37||id==57)&&w>10&&v.x<-.5f)panel(p,u,9,y+5,1.65f,id==37?59:27);
        if(!stores||w<2.3f){
            if(w>5)skin(p+v*.02f,u,w-.42f,2.7f,y+.54f,1,Tower,0xadb0b2);
            continue;
        }
        bool prime=(id==2&&k==0)||(id==4&&k==0)||(id==1&&k==9);
        int n=max(1,int(w/6.5f));
        if(id==3&&v.z>.6f)n=3;
        float bay=w/n;
        int mainSign=id==1?1:id==2?0:id==3?3:id==4?2:id==5?10:id==6?8:id==26?24:id==8?7:id==9?22:id==10?21:-1;
        for(int j=0;j<n;j++){
            V q=a+u*((j+.5f)*bay);
            float floor=ground(q)+.036f;
            bool main=prime||(id==1&&((k==0&&j==0)||(k==8&&j==n-1)))||
                (id==4&&((k==1&&j==0)||(k==4&&j==n-1)))||(id==2&&((k==5&&j==n-1)||(k==1&&j==0)))||
                (id!=1&&id!=4&&id!=2&&(j==0||id==3||id==8));
            int shop=main&&mainSign>=0?mainSign:32+int(rng()%16);
            if(id==4&&k==4&&j==n-2)shop=6;
            if(id==2&&k==5&&j==n-2)shop=18;
            if(id==3)shop=3;
            if(id==8)shop=7;
            bool coffee=shop==1||shop==7||shop==22;
            uint32_t shade=coffee?0x74675b:shop==0?0x60def0:choose({0x819394,0xa68f75,0x779191,0x656461});
            // One continuous recessed room across every storefront, including both doors.
            unsigned decor=(shop==0||shop==21||shop==3)?10:shop==1||shop==22||shop==42?1:shop==7||shop==40||shop==44?9:
                (shop==2||shop==24||shop==34)?0:(shop==6||shop==8||shop==9||shop==18||shop==19||shop==43||shop==38)?2:
                shop==10?8:shop==41?5:shop==45?6:shop==36||shop==47?4:3;
            unsigned params=decor|(min(255u,unsigned((bay-.13f)*16))<<8)|(((id*713+j*127+int(k)*31)%255)<<16);
            face(q+v*.052f,u,bay-.13f,floor,3.19f,{params,Shop});
            box(q+v*.087f,u,bay-.075f,.12f,floor+.03f,.147f,{0x45484a,Steel});
            float head=shop==0||shop==21?2.52f:2.68f;
            box(q+v*.097f,u,bay-.08f,.103f,floor+head,.069f,{0x2d3234,Steel});
            box(q+v*.093f,u,bay-.09f,.094f,floor+3.06f,.089f,{0x343633,Steel});
            if(shop==0||shop==21)box(q+v*.122f,u,bay-.13f,.055f,floor+head+.061f,.49f,{shop==0?0x29abc3u:0x745489u,Illuminated});
            box(q-u*(bay*.5f-.13f)+v*.11f,u,.32f,.54f,floor-.31f,4.92f,{color,Granite});
            box(q+v*.142f,u,bay,.47f,floor+4.52f,.22f,{0x55595c,Steel});
            bool sideMain=main&&!prime&&(id==1||id==2||id==4);
            if(id==3&&v.z>.6f&&j!=n/2)box(q+v*.24f,u,bay,.25f,floor+3.12f,1.38f,{0xc42932,Panels});
            else if(sideMain){
                box(q+v*.27f,u,bay-.06f,.24f,floor+3.12f,1.33f,{shop==1?0x243b33u:0x1c2229u,Steel});
                if(shop==0)box(q+v*.402f,u,bay,.04f,floor+3.72f,.16f,{0x27b3c1,Illuminated});
                if(shop==1&&k==0)face(q+v*.402f,u,bay*.79f,floor+3.23f,1.13f,{1,Sign});
            }else if(id==8&&j!=n/2)box(q+v*.25f,u,bay,.16f,floor+3.12f,1.37f,{0x343439,Steel});
            else panel(q+v*.13f,u,bay-.23f,floor+3.12f,1.38f,shop);
            if(prime&&id==4){
                // Balloon arch and freestanding price boards on the chamfer of the phone shop.
                V center=q+v*.71f+u*(bay*.18f);
                for(int j=0;j<45;j++){
                    float a=j*pi/44;V at=center+u*(cosf(a)*1.8f);
                    float h=floor+.32f+sinf(a)*2.54f;
                    for(int r=0;r<3;r++)oval({at+dir(rand(0,6.28f))*.136f,h+rand(-.116f,.116f)},.142f,.143f,.137f,{choose({0xefbabf,0xc9d9e1,0xf3ecd9,0xf09b9d}),CarPaint},7,4);
                }
                box(center+v*.521f,u,3.26f,1.25f,floor,.029f,{0x367661,Cloth});
            }
            uint32_t advert=shop==1||shop==22?1u:shop==0||shop==21?0u:shop==2||shop==24?2u:shop==3?3u:
                shop==6||shop==8||shop==18?4u:shop==37?5u:shop==42?6u:shop==38||shop==43?7u:99u;
            if(prime||(id==3&&v.z>.5f&&j==1)){
                for(float s:{-1.f,1.f}){
                    V at=q+v*1.44f+u*(s*bay*.394f);
                    V axis=(u+v*(s*.29f)).unit();
                    float baseAt=ground(at);
                    box(at,axis,.73f,.48f,baseAt,.106f,{0x34322d,Steel});
                    box(at,axis,.648f,.095f,baseAt+.085f,1.36f,{0x343336,Steel});
                    for(float t:{-1.f,1.f}){
                        face(at-axis.left()*(t*.052f),axis*t,.607f,baseAt+.154f,1.218f,{s<0&&shop==1?6u:s<0&&shop==0?4u:advert,Poster});
                        box(at+axis*(t*.314f),axis,.018f,.11f,baseAt+.11f,1.34f,{0x8d8986,Steel});
                    }
                    block(at,at,.32f);roadMask(at,at,.255f,2,.56f);
                }
            }
            if(floors>=2&&w>4&&id!=8){
                int ad=(id==4&&main)?5:id==5?10:id==26?25:id==6?9:32+int(rng()%24);
                if(!(main&&id==1)&&!sideMain)panel(q+v*.159f,u,bay-.16f,y+first+.13f,.91f,(id==2&&prime)?4:ad);
                if(floors>3&&!(main&&id==1)&&!sideMain&&(main||rng()%3==0))panel(q+v*.159f,u,bay-.27f,y+first+pitch+.51f,1.93f,id==4?11:id==2?37:32+int(rng()%24));
                if(floors>5&&!main&&rng()%2==0)panel(q+v*.159f,u,bay-.4f,y+first+pitch*3+.49f,1.68f,id==2?4:40+int(rng()%16));
            }
            select(q,1);
            if(bay>3.6f){
                if(j==1&&bay<9&&id>4&&id!=8&&id!=9){
                    V anchor=q-u*(bay*.5f-.17f);
                    for(int k=0;k<min(4,floors-2);k++){
                        float y0=floor+4.79f+3.03f*k;
                        V side=anchor+v*.95f;
                        box(side,v,1.79f,.269f,y0,2.91f,{0x3d3f42,Steel});
                        for(float s:{-1.f,1.f})face(side+u*(s*.149f),v*s,1.74f,y0+.04f,2.83f,{32u+uint32_t(rng()%24),Sign});
                    }
                }
                V door=q+v*.126f+u*(bay*.18f);
                int panes=max(1,int((bay*.68f-.94f)/1.32f));
                for(int i=1;i<panes;i++){
                    V rail=q+v*.092f+u*(-bay*.5f+.11f+(bay*.68f-1.08f)*float(i)/panes);
                    box(rail,u,.054f,.083f,floor+.11f,3.02f,{0x2b3132,Steel});
                    box(rail-u*.021f+v*.045f,u,.009f,.009f,floor+.11f,3.02f,{0x909791,Steel});
                }
                if(bay>7.1f)box(door+u*(.32f*bay+.97f)*.5f,u,.061f,.082f,floor,3.11f,{0x303434,Steel});
                box(door+v*.01f,u,1.97f,.157f,floor+.03f,.115f,{0x959797,Steel});
                box(door+v*.012f,u,1.96f,.047f,floor+1.04f,.029f,{0xa5a78e,Steel});
                for(float s:{-1.f,1.f}){
                    for(float h:{.812f,1.47f})box(door+u*(s*.103f)+v*.043f,u,.046f,.072f,floor+h,.04f,{0x939ba1,Steel});
                    box(door+u*(s*.715f)+v*.026f,u,.36f,.071f,floor+2.53f,.079f,{0x8f9497,Steel});
                }
                box(door+v*.374f,u,2.22f,.8f,floor-.014f,.029f,{coffee?0x383534u:0x41423cu,Grate});
                for(int r=-1;r<=1;r++){
                    box(door+u*(r*.97f),u,.076f,.082f,floor,2.76f,{0x2f3332,Steel});
                    if(r)box(door+u*(r*.103f)+v*.073f,u,.035f,.05f,floor+.76f,.77f,{0xd7d1bf,Steel});
                }
                box(door,u,2,.1f,floor+2.68f,.087f,{0x979b99,Steel});
                if(shop==3||(!main&&rng()%6==0)){
                    Paint valance(shop==3?0x215248u:0x762c29u,Cloth);
                    V front=q+v*1.67f,span=u*(bay*.5f-.08f);
                    quad({front-span,floor+2.64f},{front+span,floor+2.64f},{q+span,floor+3.13f},{q-span,floor+3.13f},valance);
                    box(front,u,bay-.16f,.052f,floor+2.396f,.25f,valance);
                    box(front,u,bay-.16f,.056f,floor+2.421f,.022f,{0xe7dfc4,Cloth});
                    for(float s:{-1.f,1.f}){
                        pole({q+span*s,floor+2.33f},{front+span*s,floor+2.64f},.029f,{0x353530,Steel},6);
                        pole({q+span*s,floor+3.13f},{front+span*s,floor+2.64f},.025f,{0xa7a099,Steel},6);
                    }
                }
                if(!coffee&&shop!=0&&(main||rng()%4==0)&&advert!=99&&!prime)
                    face(q-u*(bay*.311f)+v*.151f,u,.611f,floor+.56f,1.22f,{advert,Poster});
                light({q+v*1.19f,floor+3.09f},6.8f,shop==0?10:6.6f,shop==0?P{.22f,.76f,1}:P{1,.662f,.391f});
            }
            select(p);
        }
    }
    select(c);
    box(c,{1,0},5.8f,4,top,.98f,{0x888981,Metal});
    auto tower=[&](V at,V u,float width,float depth,int levels,int style){
        float base=top+.06f,h=(levels-floors)*(style==Hotel?3.21f:2.99f);
        V v=u.left();V a=u*(width*.5f),b=v*(depth*.5f);
        V outline[]={at-a-b,at+a-b,at+a+b,at-a+b};
        uint32_t paint=style==Hotel?0x6f777b:choose({0xe3e4dd,0xd1d5d6,0xe6ded3,0xc5cacc});
        select(at);
        for(int j=0;j<4;j++){
            V l=outline[j],r=outline[(j+1)%4],d=(r-l).unit(),p=(l+r)*.5f;
            float w=(r-l).len();
            skin(p,d,w,h,base,levels-floors,style,paint);
            box(l,d,.74f,.79f,base,h+.9f,{paint,Panels});
            if(style==Hotel){
                if(j==3||j==0)panel(p,d,12,base+h-4.5f,2.36f,7);
            }else if(w>17){
                box(p,d,w*.167f,.78f,base,h+1,{0xa4afb7,Panels});
                for(float s:{-1.f,1.f})box(p+d*(s*w*.36f),d,.74f,.55f,base,h+.5f,{0xeaebe6,Panels});
            }
        }
        box(at,u,width+.48f,depth+.48f,base+h,.81f,{0xd9dbda,Granite});
        box(at,u,width*.58f,depth*.54f,base+h+.7f,3.42f,{0x999d99,Panels});
    };
    if(podium){
        if(id==1)tower({31,-25},{1,0},34,15,38,Tower);
        else if(id==4)tower({-48,42},{1,0},33,14,19,Tower);
        else if(id==8)tower({32,74},{.999f,-.044f},32,20,29,Hotel);
        else if(id==15){tower({-131,48},{1,0},19,29,38,Tower);tower({-102,57},{1,0},24,19,29,Tower);}
        else if(id==43||id==58){
            for(float s:{-1.f,1.f})tower(c+V{s*19,0},dir(-.22f),21,25,f.levels,Tower);
        }else tower(c,dir(-.091f),26,16,f.levels,Tower);
    }else if(meta){
        pole({c,top},{c,top+11},10.7f,{0x9eacb0,Cladding},30);
        pole({c,top+9},{c,top+12},14.f,{0xd6dad9,Steel},32);
        pole({c,top+11},{c,top+18},.16f,{0xc7ced1,Metal});
    }
}
}
