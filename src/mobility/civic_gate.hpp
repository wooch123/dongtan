#pragma once
#include "west_apron.hpp"
#include "civic_post.hpp"
#include "civic_verge.hpp"
#include "streets.hpp"

namespace village::mobility::northshops {
// Dongtan 1-dong community centre. Local distances are measured from
// the same kerb as the other garage, on the far side of the planted bed.
struct CivicGate : WestApron {
    using WestApron::WestApron;
    static constexpr float mid=17.96f,half=3.03f,lipX=5.24f,armX=5.94f;
    static constexpr float nearBay=21.47f,pitch=2.56f,step=5.19f;
    static constexpr float bay(int i){return nearBay+(i+.5f)*pitch;}
    static constexpr float accessibleStart=nearBay+3*pitch;
    static constexpr float cycleEdge=4.56f,coverT=26.59f,coverX=4.85f;

    void entrance(World& w)const{
        V u=edge.u;
        float floor=w.ground(at(mid,lipX));
        Paint rail{0x544943,Steel},light{0xc1b9aa,Metal},wall{0xb4a797,Granite};
        Paint dark{0x292427,Steel},amber{0xe2ab3c,Metal};
        auto box=[&](float t,float x,float width,float deep,float h,float height,Paint m){
            w.box(at(t,x),u,width,deep,floor+h,height,m);
        };
        auto rib=[&](float t,float x,float h){return P{at(mid+t,x),floor+h};};
        auto deck=[&](float t,float x,float y){
            V p=at(t,x);
            return P{p,w.ground(p)+y};
        };
        w.select(at(mid,lipX));
        // The arm stays closed. Back the shallow recess immediately
        // before the building wall, leaving the public footway open.
        box(mid,6.86f,6.07f,.19f,-.74f,3.41f,{0x17151a,Plain});
        box(mid,6.74f,5.98f,.08f,1.18f,1.43f,dark);
        for(float s:{-1.f,1.f}){
            float t=mid+s*half;
            box(t,6.08f,.186f,1.86f,-.6f,1.31f,wall);
            box(t,6.08f,.205f,1.86f,.71f,.055f,light);
            box(t-s*.135f,6.76f,.41f,.42f,-.52f,3.26f,wall);
            w.block(at(t,5.2f),at(t,6.9f),.105f);
        }
        w.block(at(mid-half,armX),at(mid+half,armX),.069f);
        w.solid(at(mid,6.84f),u,6.06f,.23f);
        // Shallow bronze arch with rolled ends and a visible underside.
        auto roof=[&](int i,float depth){
            float t=(i-10)*.326f;
            return rib(t,depth,3.13f-.049f*t*t);
        };
        for(int i=0;i<20;++i){
            auto a=roof(i,5.01f),b=roof(i+1,5.01f),c=roof(i+1,7.08f),d=roof(i,7.08f);
            Paint sheet{i%4==2?0x8a7060u:0x826757u,Metal};
            w.quad(a,b,c,d,sheet);
            w.quad(d,c,b,a,{0x715a4d,Metal});
            w.pole(a,b,.047f,light,6);
        }
        w.select(at(mid,lipX),1);
        for(int i=0;i<=20;++i)w.pole(roof(i,5.02f),roof(i,7.08f),.021f,rail,5);
        for(float x:{5.09f,5.92f,6.91f}){
            for(int i=0;i<20;++i)w.pole(roof(i,x),roof(i+1,x),.033f,rail,5);
            box(mid,x,6.14f,.058f,2.51f,.09f,rail);
        }
        for(float s:{-1.f,1.f}){
            float t=mid+s*half;
            for(float x:{5.25f,6.76f}){
                box(t,x,.11f,.113f,.03f,2.61f,rail);
                box(t,x,.151f,.144f,-.1f,.24f,light);
                box(t,x,.127f,.126f,2.32f,.07f,light);
                w.pole(rib(s*half,x,2.19f),rib(s*2.61f,x,2.55f),.033f,rail);
            }
            box(t,6.02f,.054f,1.55f,1.26f,.041f,light);
            for(int j=0;j<6;++j)box(t,5.37f+j*.246f,.025f,.027f,.76f,.50f,light);
            for(int j=0;j<10;++j){
                float x=5.2f+.162f*j;
                box(t-.14f*s,x,.088f,.162f,w.ground(at(t,x))-floor-.046f,.23f,j%2?dark:amber);
            }
        }
        for(int i=0;i<8;++i)box(mid,6.668f,5.46f,.112f,1.31f+.16f*i,.051f,{0x786254,Metal});
        // Recessed grille, faded panel and two downslope kerb guards.
        box(mid,6.585f,2.36f,.028f,1.66f,.32f,{0xcabda5,Metal});
        mallramp::lettering(w,at(mid,6.563f),u,floor+1.912f,.168f,L"민원인 외 주차금지",{0x88392e,Plain});
        for(float s:{-1.f,1.f})for(int j=0;j<9;++j){
            float a=mid+s*2.71f,b=mid+s*2.91f,x=5.28f+j*.163f;
            Paint finish{j%2?0x514739u:0xc49e47u,Granite};
            w.quad(deck(a,x,.14f),deck(b,x,.14f),deck(b,x+.163f,.14f),deck(a,x+.163f,.14f),finish);
            w.quad(deck(a,x,.02f),deck(a,x,.14f),deck(a,x+.163f,.14f),deck(a,x+.163f,.02f),finish);
        }
        for(int j=0;j<10;++j){
            float x=5.15f+.167f*j;
            unsigned level=123-10*j;
            for(int i=0;i<8;++i){
                float t=15.03f+i*.733f;
                w.quad(deck(t,x,.026f),deck(t,x+.167f,.026f),
                       deck(t+.733f,x+.167f,.026f),deck(t+.733f,x,.026f),
                       {level*0x010101u,Granite},.167f,.733f,x,t);
            }
        }
        // Orange motor housing, hinge and striped arm. The yellow
        // clearance board applies to this arch alone.
        box(15.51f,armX,.334f,.431f,-.19f,1.21f,{0xd88b24,Metal});
        box(15.51f,armX,.35f,.447f,.95f,.118f,{0x284258,Steel});
        box(15.51f,armX,.36f,.45f,-.12f,.16f,dark);
        box(15.51f,armX-.223f,.136f,.022f,.80f,.081f,dark);
        box(15.51f,armX-.218f,.282f,.012f,.061f,.625f,{0xab701f,Metal});
        box(15.51f,armX-.228f,.263f,.013f,.082f,.583f,{0xcb8428,Metal});
        for(int i=0;i<4;++i)box(15.51f,armX-.242f,.163f,.009f,.153f+.028f*i,.012f,rail);
        // Weathered parking notice on the planted side of the post.
        V notice=at(14.57f,5.42f);
        box(14.57f,5.42f,.46f,.14f,-.07f,.13f,rail);
        box(14.57f,5.42f,.427f,.075f,.05f,.968f,{0xbcb9ac,Metal});
        box(14.57f,5.372f,.352f,.029f,.612f,.352f,{0x30506f,CarPaint});
        mallramp::lettering(w,at(14.57f,5.35f),u,floor+.921f,.266f,L"P",{0xe9ebde,Plain});
        mallramp::lettering(w,at(14.57f,5.377f),u,floor+.538f,.102f,L"입구",dark);
        box(14.57f,5.377f,.327f,.015f,.228f,.083f,{0x9a4536,Metal});
        w.solid(notice,u,.46f,.14f);
        box(18.12f,armX,5.19f,.055f,.893f,.101f,{0xf2ead9,Metal});
        for(int i=0;i<7;++i)box(15.98f+.705f*i,armX-.036f,.363f,.02f,.901f,.084f,{0xa63e33,Metal});
        box(mid,armX-.055f,.66f,.03f,.835f,.212f,amber);
        mallramp::lettering(w,at(mid,armX-.074f),u,floor+.996f,.116f,L"정지",dark);
        for(float dt:{-.72f,.72f})box(mid+dt,5.064f,.025f,.026f,2.44f,.42f,rail);
        box(mid,5.025f,1.91f,.062f,2.32f,.344f,{0xf4c342,Metal});
        mallramp::lettering(w,at(mid-.412f,4.988f),u,floor+2.601f,.166f,L"제한높이",dark);
        for(int i=0;i<4;++i){
            constexpr float offset[]={.199f,.329f,.454f,.657f};
            mallramp::lettering(w,at(mid+offset[i],4.987f),u,floor+2.607f,.181f,
                                std::wstring_view(L"2.2m"+i,1),{0xa33021,Plain});
        }
        for(int i=0;i<32;++i)box(mid-.922f+.059f*i,4.988f,.059f,.018f,2.316f,.064f,i%2?amber:dark);
    }

    // The raised planting bed separates the two garage approaches.
    // Match the rounded kerb in WestApron::fit and fade back to grass
    // before the blind end of the drive. Stay clear of the payment sign.
    void medianSoil(World& w)const{
        constexpr float front=5.433f;
        auto southEdge=[](float d){
            float y=max(0.f,6.52f-d);
            return 11.09f-sqrtf(max(0.f,1.086f*1.086f-y*y));
        };
        auto northEdge=[](float d){
            return 14.14f-.36f*clamp((d-6.1f)/1.6f,0.f,1.f);
        };
        auto bed=[&](float d,float f,float level){
            float a=southEdge(d),t=a+(northEdge(d)-a)*f;
            V p=at(t,d);
            // Keep the dry soil below the coping, sloping down at the
            // lawn end. The planting rises above the flat terrain mask.
            float end=12.81f+.43f*sinf(9.f*f)+.19f*cosf(23.f*f);
            float rise=.082f*clamp((end-d)*.74f,0.f,1.f)-.013f*clamp(d-end+.45f,0.f,1.f);
            return P{p,w.ground(p)+rise+level};
        };
        for(int j=0;j<40;++j){
            float d=front+j*.207f;
            for(int k=0;k<14;++k){
                float f=k/14.f,g=(k+1)/14.f;
                float y=d+.207f;
                unsigned hash=(j*31u+k*173u+7u)*2654435761u;
                unsigned base=k==0||j==0?0x544230u:j>31?0x5d562fu:0x413427u;
                w.select(at(12,d),1);
                w.quad(bed(d,f,0),bed(y,f,0),bed(y,g,0),bed(d,g,0),
                       {base+(hash%17)*0x010101u,Granite},.207f,.26f,d,k*.26f);
                if(j==0)w.quad(bed(d,f,-.102f),bed(d,g,-.102f),bed(d,g,0),bed(d,f,0),
                               {0x433224,Granite});
                if(k==0||k==13)
                    w.quad(bed(d,k?g:f,-.102f),bed(y,k?g:f,-.102f),
                           bed(y,k?g:f,0),bed(d,k?g:f,0),{0x433224,Granite});
                if(k!=0&&j>2&&hash%5)continue;
                w.select(at(12,d),2);
                for(int n=0;n<3;++n){
                    hash=1664525u*hash+1013904223u;
                    float u=.12f+(hash%768)*.001f,v=.18f+((hash>>10)%624)*.001f;
                    P p=bed(d+v*.207f,(k+u)/14.f,.013f);
                    V l=dir(.008f*(hash>>22))*(.019f+(hash%21)*.001f),z=l.left()*.48f;
                    w.quad(p-P{l,0},p+P{z,.003f},p+P{l,.006f},p-P{z,0},
                           {hash%4?0x796433u:0x988044u,Granite});
                }
            }
        }

        // Clip the border around the curve. Leave the middle open for
        // the civic tree and the taller sprays along its street side.
        // Do not advance the generator used by later street furniture.
        const auto previous=w.rng;
        w.rng.seed(148124);
        auto row=[&](float t,float d,float a,float x,float h){
            w.landscaping(at(t,d),at(a,x),.229f,h,true);
        };
        row(10.31f,10.62f,10.31f,6.39f,.35f);
        row(10.32f,6.38f,10.73f,5.89f,.35f);
        row(10.79f,5.87f,11.21f,5.71f,.32f);
        row(11.23f,5.71f,14.02f,5.71f,.34f);
        row(11.02f,6.81f,11.38f,6.92f,.48f);
        row(13.39f,6.92f,13.91f,6.81f,.49f);
        w.rng=previous;
        w.block(at(10.31f,10.6f),at(10.31f,6.39f),.19f);
        w.block(at(10.31f,6.39f),at(10.78f,5.88f),.19f);
        w.block(at(10.78f,5.88f),at(11.23f,5.71f),.19f);
        w.block(at(11.23f,5.71f),at(13.86f,5.71f),.19f);
        w.solid(at(12.455f,6.46f),edge.u,2.936f,1.196f);
    }
    // A long, rusted access cover sits between the bicycle symbol and
    // the empty parking space. Conform the rim and tread to the slope.
    void serviceCover(World& w)const{
        auto point=[&](float t,float x,float h){
            V p=at(coverT+t,coverX+x);
            return P{p,w.ground(p)+h};
        };
        w.select(at(coverT,coverX),1);
        auto rim=[&](float a,float b,float cut,float h,Paint mat){
            P center=point(0,0,h);
            P v[]={point(-a,cut-b,h),point(-a,b-cut,h),point(cut-a,b,h),point(a-cut,b,h),
                   point(a,b-cut,h),point(a,cut-b,h),point(a-cut,-b,h),point(cut-a,-b,h)};
            for(int j=0;j<8;++j)w.tri(center,v[j],v[(j+1)%8],mat);
        };
        rim(.738f,.253f,.075f,.021f,{0x69605c,Granite});
        rim(.695f,.224f,.059f,.025f,{0x433933,Steel});
        rim(.679f,.208f,.052f,.029f,{0x955f43,Metal});
        rim(.644f,.176f,.041f,.033f,{0x533933,Steel});
        rim(.627f,.161f,.036f,.036f,{0x815644,Steel});
        // Stagger the raised diamonds, leaving the lifting slots clear.
        for(int i=-10;i<=10;++i)for(int j=-2;j<=2;++j){
            if(abs(i)>=9&&j==0)continue;
            float a=i*.055f+.026f*(j&1),x=j*.059f;
            unsigned shade=(i+3*j)%7==0?0x986349u:(i+j)%3?0xb98566u:0xa7795bu;
            w.quad(point(a-.022f,x,.041f),point(a,x+.014f,.041f),
                   point(a+.022f,x,.041f),point(a,x-.014f,.041f),{shade,Metal});
        }
        for(float s:{-.525f,.525f}){
            w.quad(point(s-.043f,-.018f,.041f),point(s-.043f,.018f,.041f),
                   point(s+.043f,.018f,.041f),point(s+.043f,-.018f,.041f),{0x30282a,Steel});
        }
    }
    // Between the blue bay, entry stairs and covered bench. The wall
    // turns back into the building just past the right cheek of the steps.
    void forecourt(World& w)const{
        auto pt=[&](float t,float x,float h){
            V p=at(t,x);
            return P{p,w.ground(p)+h};
        };
        auto slab=[&](float a,float b,float x,float z,Paint m){
            w.select(at(a,x),1);
            w.quad(pt(a,x,.016f),pt(a,z,.016f),pt(b,z,.016f),pt(b,x,.016f),
                   m,z-x,b-a,x,a);
        };
        float line=accessibleStart+3.762f+.046f;
        // A pale border on the paved side, just clear of the parking line.
        for(int i=0;i<12;++i){
            float x=step+i*.42f;
            slab(line,33.10f,x,x+.42f,{i%5?0xbcb5a8u:0xafa99fu,Granite});
        }
        for(int j=0;j<38;++j){
            float t=33.10f+j*.30f;
            float depth=t<33.48f?10.23f:t<39.1f?9.07f:11.17f;
            for(int i=0;i<20;++i){
                float x=step+i*.30f;
                if(x>=depth)break;
                unsigned tone=(17*j+i*31)%29==3?0x817b74u:(3*j+i)%13?0x9e9286u:0xb1a699u;
                slab(t,t+.30f,x,min(depth,x+.30f),{tone,BrickGrey});
            }
        }
        // The short course from the cycle lane turns to meet the
        // warning tiles. Follow the slight skew of the stair nosing.
        auto stair=[&](float t,float d){
            return pt(t,5.955f-(t-35.84f)*.077f-d,.032f);
        };
        for(int j=0;j<10;++j){
            float a=34.44f+.30f*j,b=a+.30f;
            w.select(at(a,5.74f),1);
            w.quad(stair(a,.30f),stair(a,0),stair(b,0),stair(b,.30f),
                   {0xe7b653,Tactile},.30f,.30f);
        }
        w.select(at(37.29f,5.38f),1);
        w.quad(pt(37.14f,5.16f,.032f),stair(37.14f,.30f),
               stair(37.44f,.30f),pt(37.44f,5.16f,.032f),{0xe7b653,Tactile},.30f,.30f);
        for(int j=0;j<8;++j){
            float a=37.44f+j*.30f;
            w.quad(pt(a,5.46f,.032f),pt(a+.30f,5.46f,.032f),
                   pt(a+.30f,5.16f,.032f),pt(a,5.16f,.032f),
                   {0xe7b653,j==7?Tactile:Guide},.30f,.30f);
        }
        for(int j=0;j<2;++j){
            float x=cycleEdge+.30f*j;
            w.quad(pt(39.54f,x,.032f),pt(39.54f,x+.30f,.032f),
                   pt(39.84f,x+.30f,.032f),pt(39.84f,x,.032f),
                   {0xe7b653,Guide},.30f,.30f);
        }
    }
    void landing(World& w)const{
        entrance(w);
        medianSoil(w);
        civicPost(w,*this);
        CivicVerge::build(w,*this);
        forecourt(w);
        auto point=[&](float t,float x,float h){
            V p=at(t,x);
            return P{p,w.ground(p)+h};
        };
        auto panel=[&](float a,float b,float x,float y,float h,Paint mat){
            w.select(at(a,x),1);
            w.quad(point(a,x,h),point(a,y,h),point(b,y,h),point(b,x,h),mat,y-x,b-a,x,a);
        };
        for(int j=0;j<10;++j){
            float t=15.19f+j*.556f;
            panel(t,t+.547f,4.945f,5.155f,.026f,{0x4c4948,Steel});
            for(int k=0;k<10;++k){
                float a=t+.011f+k*.055f;
                panel(a,a+.022f,4.96f,5.14f,.031f,{0x827e78,Metal});
            }
        }
        // The catch pit lies in the asphalt in front of the post, short
        // of both the diagonal kerb and the first white parking stripe.
        panel(20.857f,21.297f,4.354f,4.794f,.015f,{0x69615a,Granite});
        panel(20.874f,21.28f,4.371f,4.777f,.020f,{0x874e34,Steel});
        panel(20.892f,21.262f,4.389f,4.759f,.023f,{0x373330,Steel});
        for(float x:{4.396f,4.566f,4.736f})
            panel(20.89f,21.264f,x,x+.016f,.027f,{0x73645b,Metal});
        for(int i=0;i<10;++i){
            float t=20.90f+.037f*i;
            panel(t,t+.014f,4.383f,4.765f,.031f,{i%4?0x938b81u:0x91735eu,Metal});
            // The exposed ribs are brighter at the middle. Leave the ends
            // dark with short, irregular ochre patches around the frame.
            float x=4.396f+.013f*((i*7)%5);
            panel(t,t+.014f,x,4.738f-.011f*((i*3)%4),.033f,{0xb6aea1,Metal});
            if(i%3!=0)panel(t,t+.014f,4.746f,4.765f,.033f,{0x83563e,Steel});
        }
        w.select(at(15.51f,3.45f),1);
        w.quad(point(15.12f,3.06f,.036f),point(15.12f,3.84f,.036f),
               point(15.90f,3.84f,.036f),point(15.90f,3.06f,.036f),
               {0x594637,Cover},2,2,-1,-1);
        // Start each strip at the actual return. Clamping its two ends to
        // each tile independently used to leave thin red triangles on the kerb.
        auto start=[](float x){
            if(x<.24f)return 22.74f+(.24f-x)*2.f;
            if(x<.54f)return 22.46f+(.54f-x)*(.28f/.30f);
            if(x<.94f)return 22.31f+(.94f-x)*.375f;
            if(x<2.97f)return 21.88f+(2.97f-x)*(.43f/2.03f);
            if(x<4.90f)return 21.46f+(4.90f-x)*(.42f/1.93f);
            return 21.46f-(x-4.90f)*(.47f/.41f);
        };
        for(int j=0;j<77;++j){
            float t=21.40f+j*.30f;
            auto strip=[&](float x,float y,float h,Paint mat){
                float a=start(x)+.127f,b=start(y)+.127f;
                // Cut the first slab obliquely, then resume whole courses.
                float first=max(a,b)+.025f;
                if(t+.30f<=first)return;
                if(t>=first)a=b=t;
                w.select(at(t,x),1);
                w.quad(point(a,x,h),point(b,y,h),point(t+.30f,y,h),point(t+.30f,x,h),mat,y-x,.30f,x,t);
            };
            for(int i=0;i<10;++i){
                if(CivicVerge::replacesTile(j,i))continue;
                float x=.12f+i*.3f;
                unsigned c=(i+5*j)%19==1?0xc1bdb5u:(i*3+j)%11?0x95928fu:0x767370u;
                if(i==0){
                    strip(x,.24f,.016f,{c,BrickGrey});
                    strip(.24f,x+.3f,.016f,{c,BrickGrey});
                }else strip(x,x+.3f,.016f,{c,BrickGrey});
            }
            strip(3.12f,3.26f,.019f,{0xa29890,Granite});
            strip(3.26f,cycleEdge,.018f,{j%12?0xb15e55u:0xa05d52u,Granite});
            strip(cycleEdge,cycleEdge+.026f,.016f,{0x76625c,Granite});
            // Reserve the two border stones in front of the shelter.
            if(j!=62&&j!=63)strip(cycleEdge+.026f,step,.016f,{j%13?0x918983u:0x958e87u,Granite});
            if(j>=5){
                // The shader lays the bars along U. Run them along the walk
                // and butt the first tile against the two warning courses.
                w.select(at(t,guide),1);
                w.quad(point(t,guide+.15f,.031f),point(t+.30f,guide+.15f,.031f),
                       point(t+.30f,guide-.15f,.031f),point(t,guide-.15f,.031f),
                       {0xe5b442,Guide},.30f,.30f);
            }
        }
        // A second, square inlet is visible in the winter frontage view.
        // Set the grate into the grey course, between the cycle strip
        // and the shelter. Its frame follows the local crossfall.
        constexpr float centreT=40.30f,centreX=(cycleEdge+.026f+step)*.5f;
        panel(40.f,40.60f,cycleEdge+.026f,step,.016f,{0x827b78,Granite});
        auto rim=[&](float half,float height,Paint material){
            panel(centreT-half,centreT+half,centreX-half,centreX+half,height,material);
        };
        rim(.235f,.018f,{0x544e49,Granite});
        rim(.224f,.020f,{0x875f4a,Steel});
        rim(.207f,.022f,{0x292827,Plain});
        for(float offset:{-.198f,-.061f,.061f,.198f})
            panel(40.093f,40.507f,centreX+offset-.008f,centreX+offset+.008f,.024f,{0x504a43,Metal});
        for(int i=0;i<9;i++){
            float a=40.106f+.046f*i;
            panel(a,a+.020f,centreX-.207f,centreX+.207f,.027f,{0x716961,Steel});
            panel(a,a+.004f,centreX-.196f,centreX+.191f,.028f,{0xaba097,Metal});
        }
        // Darkened joints, small chips along the exposed edge and
        // mineral streaks below the corners of the frame.
        for(int i=0;i<12;i++){
            float a=39.10f+.30f*i;
            if(i==4)continue;
            panel(a-.004f,a+.004f,cycleEdge+.036f,step-.005f,.018f,{0x625b57,Granite});
            float t=a+.12f*sinf(i*2.13f);
            w.tri(point(t-.024f,4.587f,.019f),point(t+.012f,4.613f,.019f),
                  point(t+.033f,4.587f,.019f),{0x726864,Granite});
        }
        for(float a:{40.083f,40.51f})
            w.tri(point(a-.025f,4.653f,.019f),point(a+.016f,4.653f,.019f),
                  point(a-.008f,4.589f,.019f),{0x6a5447,Granite});
        // Grey stone edging between the dropped kerb and the cut pavers.
        for(int i=0;i<30;++i){
            float x=.94f+.132f*i,y=min(x+.132f,4.90f);
            float a=start(x),b=start(y);
            w.select(at(a,x),1);
            w.quad(point(a+.042f,x,.020f),point(b+.042f,y,.020f),
                   point(b+.13f,y,.020f),point(a+.13f,x,.020f),
                   {i%8?0x85827du:0x706c68u,Granite});
        }
        for(int i=0;i<9;++i){
            float x=.54f+.3f*i,a=i==4||i==5?22.30f:start(x)+.18f;
            w.select(at(a,x),1);
            w.quad(point(a,x,.036f),point(a,x+.30f,.036f),
                   point(a+.60f,x+.30f,.036f),point(a+.60f,x,.036f),
                   {0xe4b24c,Tactile},.30f,.60f);
        }
        // Interrupt the cut edge with a few worn aggregate patches. Keep the
        // stripes, guide, cycle symbol and road mask untouched.
        for(int j=0;j<46;++j){
            float x=3.29f+.027f*j;
            float t=start(x)+.13f+.001f*((j*31)%17),len=.006f+.001f*((j*23)%29);
            if(j%7==2||j%5==0)continue;
            w.select(at(t,x),1);
            w.tri(point(t,x,.022f),point(t-.004f,x+.025f,.022f),point(t+len,x+.016f,.022f),
                  {j%3?0x88766bu:0xa28a7au,Granite});
        }
        serviceCover(w);
        bicycle(w,at(26.65f,(3.26f+cycleEdge)*.5f));
    }
    // The bays sit beyond the walking radius but are visible from the
    // crossing. Leave both the middle bay and the transfer space free.
    void parking(World& w)const{
        V u=edge.u,into=u.left();
        auto stripe=[&](float a,float x,float b,float y){
            w.marking(at(a,x),at(b,y),.088f,district::ivory);
        };
        float end=accessibleStart+3.762f;
        stripe(nearBay,step,end,step);
        stripe(nearBay,step+5.04f,end,step+5.04f);
        for(int i=0;i<=3;++i){
            float t=nearBay+i*pitch;
            stripe(t,step,t,step+5.04f);
            float c=i==3?accessibleStart+2.49f:bay(i);
            for(float d:{-.738f,.738f})wheelStop(w,at(c+d,step+4.19f),u);
        }
        float centre=accessibleStart+2.49f;
        accessible(w,at(centre,step+2.52f),-u,into,3.762f,0x5883a2);
        civicBaySigns(w,at(centre-.738f,step+5.12f),at(centre,step-.08f),u);
        stripe(end,step,end,step+5.04f);
        for(int i:{0,2}){
            int model=i?0:3;
            auto car=cars[model];
            V p=at(bay(i)+(i?.038f:-.032f),step+(i?2.52f:2.67f));
            w.vehicle(p,(-into+u*(i?-.012f:.015f)).unit(),model,car.length,car.width,car.height,
                      i?0xe9e7e1u:0xfaf8f4u);
        }
    }
};
}
