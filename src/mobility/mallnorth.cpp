#include "mallnorth.hpp"
#include "mallramp.hpp"
#include "parking_sign.hpp"
#include "streets.hpp"

namespace village::mobility::mallnorth {
float line(float z){
    float d=z+shift;
    return 5.055f+(d<0?.0624f:.02358f)*d;
}
float Entry::lip(V p)const{
    float z=across(p);
    if(fabsf(fabsf(z)-half)>1.28f)return .122f;
    float t=clamp((fabsf(along(p)-line(z)-3.93f)-2.51f)/1.09f,0.f,1.f);
    return .008f+.114f*t*t*(3-2*t);
}
void fit(World& w){
    if(!w.localBuildings)return;
    Entry e(w);
    auto f=std::find_if(w.data.begin(),w.data.end(),[](auto& f){return f.id==1599&&f.type=='C';});
    if(f==w.data.end())return;
    auto anchor=[&](float s,float z){
        return std::find_if(f->pts.begin(),f->pts.end(),[&](V p){return (p-e.at(s,z-shift)).len()<.27f;});
    };
    auto a=anchor(5.14f,3.77f),b=anchor(4.88f,-3.26f);
    if(a>=b||b==f->pts.end())return;
    auto edge=[&](float sign){
        float y=sign*half;
        if(sign>0){
            // The right turn from the exit needs a wider return than
            // the approach from the west. Ease into the straight kerb.
            float base=line(y+2.19f);
            return vector<V>{e.at(base,y+2.19f),e.at(base+.19f,y+1.34f),
                e.at(base+.56f,y+.81f),e.at(base+1.13f,y+.36f),e.at(base+1.63f,y+.106f),
                e.at(base+2.19f,y),e.at(base+7.1f,y),e.at(rear,y)};
        }
        float base=line(y+1.69f*sign);
        return vector<V>{e.at(base,y+1.69f*sign),e.at(base+.21f,y+.93f*sign),
            e.at(base+.58f,y+.39f*sign),e.at(base+1.14f,y+.1f*sign),
            e.at(base+1.73f,y),e.at(base+7.1f,y),e.at(rear,y)};
    };
    auto left=edge(1),right=edge(-1);
    left.insert(left.end(),right.rbegin(),right.rend());
    auto it=f->pts.erase(a,b);
    f->pts.insert(it,left.begin(),left.end());
    // The original terrain loses about a metre per ten metres.
    // Blend only within the cut to leave the adjacent frontage intact.
    mallramp::descend(w,e.road,15.f,20.4f,9.63f);
    constexpr float scale=maskN/1280.f;
    auto px=[](float v){return clamp(int((v+640)*(maskN/1280.f)),0,maskN-1);};
    V o=e.road.p;
    for(int j=px(o.z-63);j<=px(o.z+22);j++)for(int i=px(o.x-59);i<=px(o.x+65);i++){
        V p={(i+.5f)/scale-640,(j+.5f)/scale-640};
        float z=e.across(p),s=e.along(p),d=s-line(z);
        if(z< -52||z>57||d<-.08f)continue;
        auto& m=w.mask[j*maskN+i];
        if(z>=-13.24f&&z<13.24f&&s<39.24f){
            // Fill the old strip on the building side. Neither the
            // walk nor the old end cap belongs on the new ramp.
            float width=half+(z>0?2.18f*powf(clamp(1-d/2.21f,0.f,1.f),2.19f)
                                  :1.74f*powf(clamp(1-d/1.71f,0.f,1.f),2.47f));
            float gap=min(width-fabsf(z),rear-s);
            m.asphalt=uint8_t(255*clamp(.5f+gap*scale,0.f,1.f));
            m.path=gap<.13f?255:0;
        }else if(d<7.52f)m.path=255;
    }
}
namespace {
constexpr Paint ash{0x999890,Granite},light{0xdbd7cc,Cladding},boxwood{0x536336},
                steel{0xaeb5b5,Steel},black{0x353338,Metal},amber{0xe8ae30,Metal};
void junction(World& w,const Entry& e){
    // The far lane is offset. The guide across the junction curves
    // towards the west side of the south drive, past the north road.
    auto road=[&](float z,float s){return e.at(line(z)-5.055f+s,z);};
    for(float a:{-1.f,1.f}){
        float z=a>0?12.45f:-13.01f;
        w.marking(road(z,-.29f*a),road(z,-4.55f*a),.363f,district::ivory);
    }
    auto guide=[&](float start,float lane,float side,float r){
        auto point=[&](float t){return e.at(start+r*(1-cosf(t)),lane+side*r*(1-sinf(t)));};
        float k=2.83f/r;
        for(float t=.08f;t<1.04f;t+=k)
            w.marking(point(t),point(min(t+k*.48f,1.11f)),.128f,district::ivory);
    };
    guide(-.32f,-.26f,1,10.86f);
    guide(-3.51f,.58f,-1,11.93f);
    // Flush red bands seen in the later view. Do not reproduce the
    // movable fences or the platform over the work site.
    for(int j=-4;j<=9;j++){
        float z=6.43f*j-1.6f;
        if(z>55||z< -22)continue;
        float y=z> -9&&z<10?1.19f:1.74f;
        district::surface(w,road(z,-4.71f),road(z,4.64f),y,0x9d4545,.012f);
    }
    for(float z=-11.68f;z<12.25f;z+=.858f){
        float a=(z+10.12f)/23;
        district::surface(w,road(z,2.24f-a*.322f),road(z+.858f,2.24f-(a+.037f)*.322f),
                          .36f,0x509876,.017f);
    }
    // Small yellow exclusion area and short black posts on the
    // western corner. Keep the tactile path clear.
    w.marking(road(-8.5f,4.81f),road(-11.23f,3.32f),.113f,district::amber);
    w.marking(road(-11.23f,3.32f),road(-14.22f,4.63f),.113f,district::amber);
    for(int i=0;i<6;i++){
        float z=-9.51f-.716f*i;
        float width=1.34f-.53f*fabsf(z+11.26f);
        w.marking(road(z,4.72f),road(z+.162f,4.72f-width),.117f,district::amber);
    }
    for(float z:{-8.59f,-10.22f,-11.85f,-13.48f}){
        V p=e.at(line(z)+.51f,z);
        w.select(p,1);
        float y=w.ground(p);
        w.pole({p,y},{p,y+.813f},.075f,black,9);
        w.pole({p,y+.658f},{p,y+.741f},.079f,steel,9);
        w.block(p,p,.078f);
    }
}
void walk(World& w,const Entry& e){
    // Red pavers and a narrow line of tactile slabs on the mall side.
    // The construction barriers change between dates and are not permanent.
    for(float sign:{-1.f,1.f}){
        for(float r=half+.11f;r<(sign>0?56:42);r+=.5f){
            auto strip=[&](float lo,float hi,float h,Paint mat){
                auto at=[&](float z,float d){
                    V p=e.at(line(z)+d,z);return P{p,w.ground(p)+h};
                };
                float a=r*sign,b=(r+.5f)*sign;
                w.select(e.at(line(a)+lo,a),1);
                w.quad(at(a,lo),at(a,hi),at(b,hi),at(b,lo),mat,hi-lo,.5f,lo,r);
            };
            float first=sign>0?(r<7?1.78f:r<7.5f?1.07f:r<8?.46f:r<8.5f?.24f:.11f)
                              :(r<7?1.1f:r<7.5f?.46f:r<8?.24f:.11f);
            for(float d=first;d<7.14f;d+=.59f){
                uint32_t rgb=d<1.61f?0xb39e84:d<5.9f?0x9d6860:0xa69a8c;
                strip(d,min(7.14f,d+.59f),.024f,{rgb,BrickGrey});
            }
            strip(2.07f,2.29f,.034f,ash);
            if(r>7.16f)strip(3.51f,3.81f,.037f,{0xe9b532,Guide});
            strip(5.43f,5.58f,.036f,ash);
        }
        float z=sign*(half+.48f);
        for(int i=0;i<12;i++){
            V p=e.at(line(z)+1.86f+i*.3f,z);
            w.select(p,1);
            w.box(p,e.road.u,.293f,.599f,w.ground(p)+.029f,.024f,{0xe9b532,Tactile});
        }
    }
    for(int i=-7;i<=7;i++){
        float z=i*.869f;
        w.marking(e.at(line(z)+1.14f,z),e.at(line(z)+5.61f,z),.433f,district::ivory);
    }
    w.marking(e.at(line(-6.38f)+5.97f,-6.38f),e.at(line(6.38f)+5.97f,6.38f),.117f,district::ivory);
    for(int i=-14;i<=14;i++){
        float z=i*.436f;
        district::surface(w,e.at(11.67f,z),e.at(12.28f,z+.3f),.484f,i%2?0x8b8681:0x74716f,.023f);
    }
}
void divider(World& w,const Entry& e){
    V n=e.road.u;
    mallramp::parkingPost(w,e.at(post),n,L"A");
    w.block(e.at(post+.72f),e.at(rear),.557f);
    for(int i=0;i<31;i++){
        float s=13.53f+.735f*i;
        V p=e.at(s);
        float y=w.ground(p);
        w.select(p,1);
        w.box(p,n,.739f,1.08f,y-.095f,.298f,i%2||i<11?amber:black);
    }
    for(float z:{-.389f,.389f}){
        V p=e.at(17.12f,z);
        float y=w.ground(p);
        w.select(p,1);
        w.box(p,n,1.13f,.726f,y+.179f,.794f,amber);
        w.box(p,n,1.19f,.764f,y+.942f,.07f,{0xf7c54d,Metal});
        w.oval({p,y+.98f},.575f,.143f,.378f,amber,10,5);
    }
    w.block(e.at(16.61f),e.at(17.53f),.761f);
    for(float z:{-.82f,-6.08f,.82f,6.08f})
        w.marking(e.at(12.4f,z),e.at(rear-.44f,z),.104f,0xe2ad3c);
    for(float z:{-3.37f,3.37f}){
        V p=e.at(18.6f,z);
        w.select(p,1);
        for(int i=-4;i<=4;i++){
            V q=p+n.left()*(.62f*i);
            w.box(q,n,.276f,.62f,w.ground(q)+.011f,.017f,{0x646362,Grate});
        }
    }
    w.marking(e.at(13.54f,3.63f),e.at(rear-.29f,3.63f),.116f,district::ivory,3.1f);
    for(float z:{2.17f,4.98f})arrow(w,e.at(15.72f,z),-n,0,true,.65f);
}
void enclosure(World& w,const Entry& e){
    V n=e.road.u,right=-n.left();
    float top=w.ground(e.at(lintel))+3.71f;
    // The exit side is open above a low retaining wall. The covered
    // inbound side has a square front support and two round columns.
    float deck=w.ground(e.at(17.8f))+6.85f;
    V front=e.at(18.54f);
    w.select(front);
    w.box(front,n,1.56f,1.238f,w.ground(front)-.19f,deck-w.ground(front)+.19f,{0xbab09f,Granite});
    w.solid(front,n,1.56f,1.238f);
    for(float s:{21.12f,23.78f}){
        V q=e.at(s);
        w.select(q);
        w.pole({q,w.ground(q)},{q,deck},.47f,{0xbebebc,Metal},16);
        w.block(q,q,.47f);
    }
    for(float side:{-1.f,1.f}){
        float z=(half+.32f)*side;
        w.block(e.at(16.26f,z),e.at(rear,z),.314f);
        for(int i=0;i<21;i++){
            float s=16.74f+.971f*i;
            V p=e.at(s,z);
            float y=w.ground(p)-.15f;
            w.select(p,1);
            float high=s>lintel-.17f?top+.72f:side>0?y+1.29f:y+.52f;
            w.box(p,n,.976f,.611f,y,high-y,s<lintel?ash:light);
            w.box(p,n,.972f,.652f,high,.089f,steel);
            if(s>lintel&&i%3==0){
                V q=p+right*(side*.331f);
                w.box(q,n,.43f,.114f,y+.79f,.16f,black);
                w.box(q+right*(side*.059f),n,.317f,.061f,y+.84f,.073f,{0xfff2cc,Lantern});
            }
        }
    }
    auto slab=[&](float x,float end,float z,float h,float y,float depth,Paint mat){
        V p=e.at((x+end)*.5f,z);
        w.select(p);
        w.box(p,n,end-x,h,y,depth,mat);
        w.quad({e.at(x,z-h*.5f),y},{e.at(x,z+h*.5f),y},
               {e.at(end,z+h*.5f),y},{e.at(end,z-h*.5f),y},mat);
    };
    slab(17.84f,33.56f,-4.12f,9.41f,deck,1.86f,{0xc7b9ae,Cladding});
    slab(lintel,rear+.14f,0,14.22f,top,.85f,light);
    for(float s=26.24f;s<rear;s+=3.07f)slab(s,s+.349f,0,13.22f,top-.192f,.199f,ash);
    slab(lintel+.47f,33.53f,-7.82f,1.67f,top+.839f,deck-top-.808f,light);
    V beam=e.at(lintel-.05f);
    w.select(beam,1);
    w.box(beam,n,.13f,13.18f,top-.086f,.913f,{0x3c3032,Metal});
    V face=beam-n*.074f;
    mallramp::lettering(w,face+right*2.99f,right,top+.576f,.309f,L"A BLOCK 입구 IN",district::ivory);
    mallramp::lettering(w,face-right*3.28f,right,top+.576f,.342f,L"진입금지 OUT",district::ivory);
    parking_sign::Letter turn{w,face+right*5.67f,right,top+.635f,.422f,{0xe9e6dd}};
    turn.line(5,1,5,9);turn.line(1,5,5,9);turn.line(9,5,5,9);
    // Grilles below the projecting deck are visible above the IN sign.
    w.box(e.at(lintel+.32f,-3.51f),n,.61f,7.19f,top+.84f,deck-top-.81f,light);
    w.box(e.at(lintel-.064f,-3.48f),n,.175f,6.58f,top+1.06f,.97f,{0x3e474e,Glass});
    for(int j=0;j<12;j++)
        w.box(e.at(lintel-.173f,-.35f-j*.572f),n,.046f,.061f,top+1.01f,1.07f,steel);
    V end=e.at(rear);
    float y=w.ground(end)-.24f;
    w.select(end);
    w.box(end,n,.27f,13.72f,y,top-y,{0x373537,Cladding});
    w.block(e.at(rear,-half),e.at(rear,half),.147f);
}
void garden(World& w,const Entry& e){
    // Keep an accessible path behind the planter. It returns around
    // the corner of the building, next to the west retaining wall.
    auto tiles=[&](float from,float to,float left,float right){
        for(float s=from;s<to;s+=.49f){
            float b=min(to,s+.49f);
            for(float z=left;z<right;z+=.49f){
                auto at=[&](float s,float z){
                    V p=e.at(s,z);return P{p,w.ground(p)+.023f};
                };
                float c=min(right,z+.49f);
                w.select(e.at(s,z),1);
                w.quad(at(s,z),at(b,z),at(b,c),at(s,c),{0xa1998c,BrickGrey},b-s,c-z,s,z);
            }
        }
    };
    tiles(12.02f,21.06f,-15.66f,-12.39f);
    tiles(21.06f,24.43f,-15.66f,-7.23f);
    tiles(24.43f,38.72f,-11.16f,-7.23f);
    // Low planted corner between the west walk and the garage.
    V n=e.road.u;
    for(int k=0;k<8;k++){
        V p=e.at(13.67f+k*.955f,-9.85f);
        float g=w.ground(p);
        w.select(p,1);
        w.box(p,n,.956f,4.84f,g-.12f,.197f,{0x655440,Granite});
        for(int j=0;j<3;j++){
            V q=p+n.left()*((j-1)*1.51f+.115f*sinf(2.f*k+j));
            if(!k&&j>0)continue;
            float h=.41f+.066f*cosf(j-3.f*k);
            w.oval({q,w.ground(q)+.22f},.91f,h,.88f,
                   (j+k)%3?boxwood:Paint{0x485532},7,4);
        }
    }
    for(int i=0;i<3;i++){
        V p=e.at(13.72f+i*.14f,-8.f-i*.889f);
        float g=w.ground(p);
        w.select(p,1);
        w.oval({p,g+.205f},.584f,.484f-i*.049f,.519f,ash,7,4);
    }
    w.solid(e.at(17.01f,-9.85f),n,7.64f,4.82f);
    w.block(e.at(13.66f,-8),e.at(13.66f,-11.87f),.51f);
}
}
void paint(World& w){
    if(!w.localBuildings)return;
    Entry e(w);
    junction(w,e);
    walk(w,e);
    divider(w,e);
    enclosure(w,e);
    garden(w,e);
}
}
