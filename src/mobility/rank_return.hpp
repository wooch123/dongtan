#pragma once
#include "taxi_rank.hpp"
#include "parking_sign.hpp"

namespace village::mobility::northshops {
// The last section of the plaza footway turns through the utility poles
// before joining the boarding apron. Measure along the taxi queue until
// the bend, then use the actual bus link rather than a parallel offset.
inline void rankReturn(World& w,const TaxiRank& lane,const district::Axis& bus){
    if(lane.at(46.5f).len()<radius+1)return;
    float turn=lane.along(bus.at(.31f,-9.70f));
    float slope=dot(bus.u,-lane.line.u.left())/dot(bus.u,lane.line.u);
    auto curb=[&](float t){
        return max(0.f,(t-turn)*slope);
    };
    auto lift=[&](float t,float d){
        float rise=clamp((t-46.53f)/1.21f,0.f,1.f);
        float taper=clamp((54.02f-t)/2.41f,0.f,1.f);
        float base=.015f*clamp((54.f-t)/2.1f,0.f,1.f);
        return base+.105f*rise*taper*clamp((1.22f-d)/1.12f,0.f,1.f);
    };
    auto p=[&](float t,float d,float extra=0.f){
        V q=lane.at(t,curb(t)+d);return P{q,w.ground(q)+lift(t,d)+extra};
    };
    for(int i=0;i<25;++i){
        float a=46.50f+.30f*i,b=a+.30f;
        w.select(lane.at(a,.5f),1);
        w.quad(p(a,.096f),p(b,.096f),p(b,1.22f),p(a,1.22f),{i%5?0x999492u:0x898884u,BrickGrey},
               .30f,1.124f,a,.096f);
        if(i>=9){
            w.quad(p(a,1.22f),p(b,1.22f),p(b,4.81f),p(a,4.81f),
                   {i%7?0x9c9792u:0x928d89u,BrickGrey},.30f,3.59f,a,1.22f);
        }
    }
    // Separate rectangular access plate at the end upright. The long
    // side points towards the booth. Trace the slope of the new panels.
    auto patch=[&](float a,float b,float x,float y,float h,Paint m){
        w.quad(p(a,x,h),p(b,x,h),p(b,y,h),p(a,y,h),m,b-a,y-x);
    };
    w.select(lane.at(46.63f,.59f),1);
    patch(46.435f,46.935f,.311f,.935f,.011f,{0x655750,Steel});
    patch(46.46f,46.91f,.34f,.906f,.016f,{0x806b5e,Steel});
    for(int i=0;i<9;++i)for(int j=0;j<6;++j){
        float t=46.479f+j*.069f,d=.363f+i*.059f;
        patch(t,t+.038f,d,d+.026f,.021f,{0x50443e,Steel});
    }
    // Join *both* sides of the existing yellow line. The two tangents
    // differ, so a simple straight rectangular overlay would leave slits.
    auto end=[&](float f,int side){
        V a=lane.at(49.20f,2.35f+.30f*side),b=bus.at(4.5f,-13.40f-.30f*side);
        V q=a+(b-a)*f;
        return P{q,w.ground(q)+.033f-.019f*clamp((f-.54f)/.46f,0.f,1.f)};
    };
    for(int i=0;i<15;++i){
        float a=i/15.f,b=(i+1)/15.f;
        w.quad(end(a,0),end(b,0),end(b,1),end(a,1),{0xcaa44c,Guide},.30f,.30f);
    }
    // Low rail and the two lengths of cloth in front of the trunks.
    // Pole bases at 47.21 and 49.56 are already part of the utilities.
    constexpr float start=46.72f,span=2.49f;
    const Paint tube{0x302c30,Steel};
    auto rail=[&](float t,float h){return p(t,.178f,h);};
    for(int i=0;i<=6;++i){
        float t=start+span*i;
        w.select(lane.at(t,.35f),1);
        w.pole(rail(t,-.021f),rail(t,1.047f),.029f,{0x29262a,Steel},7);
        w.pole(rail(t,-.008f),rail(t,.069f),.043f,tube,7);
        w.oval(rail(t,1.047f),.034f,.028f,.034f,{0x71615b,Steel},7,2);
        if(i)for(float h:{.26f,.54f,.745f,.956f})
            w.pole(rail(t-span,h),rail(t,h),.018f,tube,6);
    }
    // Bow the lower edges and leave the photographed gaps between sheets.
    // Retain the colour fields and short, non-identifying fragments.
    auto cloth=[&](float a,float b,bool top){
        w.select(lane.at(a,.25f),1);
        auto sample=[&](float f,float v){
            float t=a+(b-a)*f,flex=4*f*(1-f);
            float d=(top?.347f:.096f)-flex*(.045f+.017f*sinf(f*27+v*5)+.007f*cosf(v*22+f*4));
            float h=(top?2.22f:.96f)-(top?.91f:.67f)*v-flex*(.042f+.086f*v);
            return p(t,d,h);
        };
        // Both sides are visible with the scene's two-sided rasterizer.
        // Keep only one cloth surface to avoid identical-depth fragments.
        for(int i=0;i<32;++i)for(int j=0;j<12;++j){
            float x=i/32.f,y=(i+1)/32.f,h=j/12.f,k=(j+1)/12.f;
            unsigned ink=j==11?0xbfb9ae:0xdeddd5;
            if(top&&i<7)ink=0xb44740;
            auto l=sample(x,h),r=sample(y,h),s=sample(x,k),q=sample(y,k);
            w.quad(l,r,q,s,{ink,Cloth});
        }
        // Looking from the road, north is on the left. Fit the marks to
        // the folds and omit the names, contact numbers and campaign text.
        V right=-lane.line.u;
        auto label=[&](float f,float v,float size,std::wstring_view text,unsigned ink){
            for(auto c:text){
                P letter=sample(f,v)+P{lane.line.u.left()*.024f,0};
                parking_sign::Letter{w,letter.flat(),right,letter.y,size,{ink}}.glyph(c);
                f-=size*1.15f/(b-a);
            }
        };
        auto stroke=[&](float f,float v,float width,float height,unsigned ink){
            auto mark=[&](float x,float y){
                return sample(x,y)+P{lane.line.u.left()*.015f,0};
            };
            w.quad(mark(f,v),mark(f+width,v),mark(f+width,v+height),mark(f,v+height),{ink});
        };
        if(top){
            label(.171f,.16f,.36f,L"화성시",0xefe9d9);
            label(.911f,.568f,.259f,L"시민",0x487ca2);
            stroke(.036f,.71f,.144f,.029f,0xd5ada3);
        }else if(a<50){
            label(.919f,.245f,.213f,L"지역화폐",0x494477);
        }else label(.415f,.268f,.202f,L"통신",0x3e4962);
        for(int row=0;row<3;++row)for(int i=0;i<96;++i){
            unsigned k=unsigned(i*31+row*137+int(a))*2654435761u;
            if((i+row*3)%17<=1||(k>>28)==4)continue;
            float f=.046f+i*.0094f;
            if(top&&(f<.241f||(row==1&&f>.849f)||row==2))continue;
            if(!top&&row<2&&((a<50&&f>.771f)||(a>50&&f>.34f&&f<.45f)))continue;
            float y=top?.21f+.38f*row:.31f+.214f*row;
            unsigned ink=row==2?0x766d6cu:row?0x628098u:i%47<16?0x985a5du:0x50576bu;
            float width=.0045f+.001f*((k>>21)%5);
            float height=row==2?.022f:.056f+.015f*((k>>14)%5);
            stroke(f,y+.007f*((k>>11)%5),width,height,ink);
            if(row<2&&height<.09f)stroke(f+.001f,y+.119f,width*.73f,.019f,ink);
        }
        for(float t:{a,b})for(float v:{.02f,.98f}){
            P tie=sample(t==a?0.f:1.f,v);
            float z=top?(t==a?47.21f:61.f):start+span*roundf((t-start)/span);
            V q=top?lane.at(z,t==a?.66f:1.74f):rail(z,.5f).flat();
            w.pole(tie,{q,tie.y},.011f,{0xc9c4b8,Cloth},4);
        }
    };
    cloth(47.08f,54.03f,false);
    cloth(54.33f,61.31f,false);
    cloth(47.95f,60.14f,true);
}
}
