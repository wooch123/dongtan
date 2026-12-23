#pragma once
#include "autos.hpp"

namespace village::mobility {
// The compact cab beside the shelter has a different nose from the long
// saloon. Fit the trim to its actual facets, including the swept corners.
template<class Mesh>
void compactCabFront(World& w,const Mesh& mesh,V center,V u,float ground){
    constexpr Auto car=cars[3];
    struct Face {P a,b,c;float x0,x1,y0,y1;};
    vector<Face> skin;
    auto local=[&](size_t i){
        P p=mesh.vertices[mesh.idx[i]].pos;
        return P{p.x*car.width,p.y*car.height,p.z*car.length};
    };
    for(size_t k=0;k+2<mesh.idx.size();k+=3){
        P a=local(k),b=local(k+1),c=local(k+2);
        // Exclude the wheel and inner arch behind the front fascia.
        if(max({a.z,b.z,c.z})<1.74f||max({a.y,b.y,c.y})<.25f||min({a.y,b.y,c.y})>.80f)continue;
        if(fabsf(cross(b-a,c-a).z)<1e-8f)continue;
        if(cross(b-a,c-a).z>0)std::swap(b,c);
        skin.push_back({a,b,c,min({a.x,b.x,c.x}),max({a.x,b.x,c.x}),
                            min({a.y,b.y,c.y}),max({a.y,b.y,c.y})});
    }
    vector<P> poly,temp;
    poly.reserve(12);temp.reserve(12);
    // Clip each source triangle to a convex trim outline in the front
    // elevation. Interpolation retains depth at every fold in the mesh.
    auto patch=[&](float side,std::initializer_list<V> outline,float lift,Paint paint){
        V lo=*outline.begin(),hi=lo;
        float orientation=0;
        V prev=*(outline.end()-1);
        for(V v:outline){
            lo={min(lo.x,v.x),min(lo.z,v.z)};hi={max(hi.x,v.x),max(hi.z,v.z)};
            orientation+=cross(prev,v);prev=v;
        }
        auto place=[&](P p){return P{center+u.left()*p.x+u*(p.z+lift),ground+p.y};};
        for(const auto& f:skin){
            if(max(side*f.x0,side*f.x1)<lo.x||min(side*f.x0,side*f.x1)>hi.x||
               f.y0>hi.z||f.y1<lo.z)continue;
            poly={f.a,f.b,f.c};
            V a=*(outline.end()-1);
            for(V b:outline){
                if(poly.empty())break;
                V normal=(b-a).left()*(orientation<0?-1.f:1.f);
                auto distance=[&](P p){return dot(V{p.x*side,p.y}-a,normal);};
                P p=poly.back();
                float d=distance(p);
                temp.clear();
                for(P q:poly){
                    float e=distance(q);
                    if((d<0)!=(e<0))temp.push_back(p+(q-p)*(d/(d-e)));
                    if(e>=0)temp.push_back(q);
                    p=q;d=e;
                }
                a=b;poly.swap(temp);
            }
            for(size_t k=2;k<poly.size();++k){
                P l=place(poly[0]),m=place(poly[k-1]),r=place(poly[k]);
                if(dot(cross(m-l,r-l).flat(),u)>1e-7f)w.tri(l,m,r,paint);
            }
        }
    };
    constexpr Paint dark{0x151b24,CarPaint},rim{0xa5afb9,Steel},glow{0xe7f0ec,CarPaint};
    // Keep the vanes inside the inset grille even at the rounded ends.
    patch(1,{{-.388f,.71f},{-.32f,.596f},{.32f,.596f},{.388f,.71f},
             {.381f,.728f},{-.381f,.728f}},.003f,dark);
    for(int i=-10;i<=10;++i){
        float x=i*.031f,s=x*.14f,y=.596f;
        patch(1,{{x-.006f,y},{x+.006f,y},{x+s+.006f,.728f},{x+s-.006f,.728f}},
              .004f,{i%3?0x424b53u:0x333943u,Steel});
    }
    patch(1,{{-.320f,.592f},{.320f,.592f},{.324f,.601f},{-.324f,.601f}},.005f,rim);
    patch(1,{{-.402f,.727f},{.402f,.727f},{.397f,.742f},{-.397f,.742f}},.005f,rim);
    for(float s:{-1.f,1.f}){
        // Dark lamp housing, projector lens, stepped light guide and chrome brow.
        patch(s,{{.365f,.694f},{.442f,.612f},{.566f,.603f},{.695f,.685f},
                 {.704f,.789f},{.639f,.782f},{.397f,.735f}},.003f,dark);
        patch(s,{{.406f,.693f},{.471f,.642f},{.584f,.648f},{.694f,.727f},{.63f,.745f}},
              .0045f,{0x3c4d64,Steel});
        auto disc=[&](float r,float z,Paint m){
            patch(s,{{.565f-r,.69f},{.565f-.7f*r,.69f-.7f*r},{.565f,.69f-r},
                     {.565f+.7f*r,.69f-.7f*r},{.565f+r,.69f},{.565f+.7f*r,.69f+.7f*r},
                     {.565f,.69f+r},{.565f-.7f*r,.69f+.7f*r}},z,m);
        };
        disc(.041f,.006f,rim);disc(.031f,.0075f,{0x20314a,CarPaint});
        disc(.014f,.009f,{0x91afc6,Steel});
        patch(s,{{.369f,.722f},{.704f,.765f},{.64f,.774f},{.392f,.743f}},.006f,rim);
        patch(s,{{.374f,.673f},{.437f,.618f},{.445f,.633f},{.386f,.685f}},.006f,glow);
        patch(s,{{.437f,.618f},{.567f,.616f},{.565f,.631f},{.445f,.633f}},.006f,glow);
        patch(s,{{.567f,.616f},{.662f,.703f},{.648f,.71f},{.565f,.631f}},.006f,glow);
        patch(s,{{.662f,.703f},{.699f,.739f},{.699f,.749f},{.648f,.71f}},.006f,glow);
        // The lower corner intake turns down towards the bumper lip.
        patch(s,{{.387f,.438f},{.644f,.273f},{.702f,.287f},{.674f,.436f},
                 {.619f,.465f},{.406f,.464f}},.003f,dark);
        patch(s,{{.429f,.427f},{.602f,.397f},{.65f,.42f},{.428f,.447f}},.005f,{0x424b53,Steel});
        patch(s,{{.45f,.386f},{.603f,.36f},{.614f,.378f},{.439f,.405f}},.005f,{0x323b46,Steel});
        patch(s,{{.32f,.26f},{.637f,.256f},{.672f,.273f},{.349f,.279f}},.005f,rim);
    }
}
}
