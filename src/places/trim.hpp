#pragma once
#include "../world.hpp"

namespace village::places {
// The back (-outward) is embedded in opaque wall or shop glazing. Keep
// World::box's vertex order, UV scale and normals on every exposed face.
// Omit extra ends only when another piece in the same or a coarser LOD
// covers the whole section. Freestanding and projecting trim uses box().
enum class Fit { Backed, BetweenPosts, OnSill, BetweenRails };

inline void mounted(World& w,V p,V u,float width,float depth,float y,float height,
                    Paint m,Fit fit=Fit::Backed){
    V a=u*(width*.5f),b=u.left()*(depth*.5f);
    V l=p-a-b,r=p+a-b,br=p+a+b,bl=p-a+b;
    const float top=y+height;
    w.quad({l,y},{r,y},{r,top},{l,top},m);
    if(fit!=Fit::BetweenPosts){
        w.quad({r,y},{br,y},{br,top},{r,top},m);
        w.quad({bl,y},{l,y},{l,top},{bl,top},m);
    }
    if(fit!=Fit::BetweenRails)w.quad({l,top},{r,top},{br,top},{bl,top},m);
    if(fit!=Fit::BetweenRails&&fit!=Fit::OnSill)w.quad({bl,y},{br,y},{r,y},{l,y},m);
}
}
