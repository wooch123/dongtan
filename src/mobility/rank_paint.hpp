#pragma once
#include "taxi_rank.hpp"

namespace village::mobility::district {
// The centre-lane turn and straight arrows share a continuous stem.
// Coordinates are metres along the road and to the left of the stem.
inline void civicArrows(World& w,const northshops::TaxiRank& rank){
    constexpr uint32_t white[]={0xf5f3e9,0xece9df,0xdeddd6,0xfaf8ed};
    enum class Shape { Arrow, TurnArrow, Stop };
    auto stencil=[&](float lane,Shape shape){
        bool stop=shape==Shape::Stop,turn=shape==Shape::TurnArrow;
        auto point=[&](V p){
            V q=rank.at((stop?35.46f:32.36f)+p.x,lane-p.z);
            return P{q,w.ground(q)+.021f};
        };
        // Clip the stencil against irregular paint fragments. Narrow
        // missing edges expose the actual roadway, also in wet weather.
        float step=stop?.181f:.103f;
        auto seed=[&](int i,int j){
            unsigned n=unsigned(i)*0x9871u+unsigned(j)*0x1d7bu+(turn?157u:88u);
            n=(n^(n>>15))*0x7feb352du;
            n=(n^(n>>16))*0x846ca68bu;
            return n^(n>>16);
        };
        auto site=[&](int i,int j){
            unsigned n=seed(i,j);
            return V{i+.13f+.74f*(n&255)/255,j+.13f+.74f*((n>>8)&255)/255}*step;
        };
        vector<V> poly,scratch;
        poly.reserve(16);scratch.reserve(16);
        auto piece=[&](std::initializer_list<V> outline){
            V lo=*outline.begin(),hi=lo;
            for(V v:outline){
                lo={min(lo.x,v.x),min(lo.z,v.z)};
                hi={max(hi.x,v.x),max(hi.z,v.z)};
            }
            for(int i=int(floorf(lo.x/step))-1;i<=int(floorf(hi.x/step))+1;++i)
                for(int j=int(floorf(lo.z/step))-1;j<=int(floorf(hi.z/step))+1;++j){
                    V p=site(i,j);
                    unsigned n=seed(i,j);
                    float wear=stop?.28f:(turn?1.f:.52f)*(p.x>.3f?1.f:.56f);
                    // Small spalls at the joins, and stretches of paint
                    // that have not yet cracked all the way through.
                    float flake=(n>>24)<17?.0028f:0.f;
                    poly.assign(outline);
                    for(int x=i-2;x<=i+2&&!poly.empty();++x)
                        for(int z=j-2;z<=j+2&&!poly.empty();++z){
                            if(x==i&&z==j)continue;
                            V q=site(x,z),normal=q-p;
                            unsigned pattern=(n^seed(x,z))>>16;
                            float gap=pattern%5<2?0.f:wear*(.0004f+.0039f*(pattern%23)/22);
                            gap+=flake*wear;
                            float bound=dot((p+q)*.5f,normal)-gap*normal.len();
                            scratch.clear();
                            V a=poly.back();
                            float u=dot(a,normal)-bound;
                            for(V b:poly){
                                float v=dot(b,normal)-bound;
                                if((u<0)!=(v<0))scratch.push_back(a+(b-a)*(u/(u-v)));
                                if(v<0)scratch.push_back(b);
                                a=b;u=v;
                            }
                            poly.swap(scratch);
                        }
                    if(poly.size()<3)continue;
                    unsigned tone=(n>>18)%19;
                    Paint paint{white[tone==0?2:tone<4?1:tone<16?0:3],RoadPaint};
                    P a=point(poly[0]);
                    w.select(a.flat(),1);
                    for(size_t k=2;k<poly.size();++k){
                        P b=point(poly[k-1]),c=point(poly[k]);
                        float area=cross(b.flat()-a.flat(),c.flat()-a.flat());
                        if(fabsf(area)<.000003f)continue;
                        if(area>0)std::swap(b,c);
                        w.tri(a,b,c,paint);
                    }
                }
        };
        if(stop){
            piece({{-.1935f,-4.27f},{.1935f,-4.27f},{.1935f,4.27f},{-.1935f,4.27f}});
            return;
        }
        // Shared edges keep the two arrowheads joined to the shaft
        // without coplanar overlapping triangles at the branch.
        piece({{-2.04f,-.098f},{.47f,-.098f},{.47f,.098f},{-2.04f,.098f}});
        V front{2.23f,0};
        piece({{.47f,-.098f},{.47f,.098f},front});
        for(float s:{-1.f,1.f})piece({{.47f,s*.098f},{.29f,s*.365f},front});
        if(!turn)return;
        piece({{-1.01f,.098f},{-.72f,.098f},{-.41f,.36f},{-.64f,.36f}});
        piece({{-.64f,.36f},{-.41f,.36f},{-.41f,.59f},{-.64f,.59f}});
        V left{-.525f,1.15f};
        piece({{-.64f,.59f},{-.41f,.59f},left});
        piece({{-.64f,.59f},{-1.24f,.47f},left});
        piece({{-.41f,.59f},{.21f,.47f},left});
    };
    stencil(-7.53f,Shape::TurnArrow);
    stencil(-4.45f,Shape::Arrow);
    stencil(-4.76f,Shape::Stop);
}
}
