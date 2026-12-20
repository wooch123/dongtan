#pragma once
#include "storefront.hpp"
#include "trim.hpp"

namespace village::places {
// Gaps between buildings are service walls, not extensions of the
// retail frontage. Limit the treatment to the end visible from the square.
inline bool squareEdge(World& w,const Feature& f,const Front& front,V q,V u,float bay,
                       int index,int count,unsigned room){
    if(!w.localBuildings)return false;
    bool centre=f.id==142&&f.name=="88-3"&&f.pts.size()==6;
    bool phil=f.id==151&&f.name=="88-2"&&f.pts.size()==4;
    if(!centre&&!phil)return false;
    auto on=[&](int k){
        V a=f.pts[k],b=f.pts[(k+1)%f.pts.size()];
        return dot((b-a).unit(),u)>.9999f&&(q-nearest(q,a,b)).len()<.025f;
    };
    V v=-u.left();
    auto at=[&](float x,float d){return q+u*x+v*d;};
    if(on(3)&&(centre||!index)){
        const float g=w.ground(q);
        w.select(q);
        mounted(w,at(0,.124f),u,bay-.04f,.16f,g-1.12f,6.05f,
                {centre?0x976050u:0x4b4d4bu,centre?BrickGrey:Panels});
        if(phil){
            V pipe=at(.53f-bay*.5f,.292f);
            float y=w.ground(pipe);
            w.pole({pipe,y-.11f},{pipe,y+4.55f},.086f,{0x919797,Steel},10);
            w.select(q,1);
            for(float h:{.46f,2.29f,4.34f})
                w.pole({pipe,y+h},{pipe,y+h+.09f},.104f,{0x575d5e,Metal},10);
        }
        return true;
    }
    const bool east=centre&&on(5)&&index<2&&count==4;
    if(!east&&!(count==3&&on(centre?4:2)))return false;

    // Retain the generated shop openings. The photo establishes finishes
    // and ordering, not surveyed door centres or the current tenants.
    const bool metal=phil&&!index, timber=east&&!index;
    float sill=metal?.134f:timber?.17f:.036f;
    float y=w.ground(at(front.centre,leafOffset))+sill;
    float span=bay-.34f;
    storefront(w,front,q,u,y,-1,(room&~255u)|(centre?1u:3u),0x31363a,false,0,false,true);
    w.select(q);
    auto trim=[&](float x,float z,float width,float depth,float h,float rise,Paint m){
        mounted(w,at(x,z),u,width,depth,y+h,rise,m);
    };
    // On the uphill return a level plinth ends in the paving. Do not
    // float a horizontal doormat over the downhill end of the opening.
    trim(.08f,.136f,bay-.43f,.198f,east?-1.05f:-.28f,east?1.05f:.28f,{0x514b46,Granite});
    if(front.width){
        float half=front.width*.47f;
        V l=at(front.centre-half,.28f),r=l+u*(half*2);
        V a=l+v*.57f,b=r+v*.57f;
        P outerL{a,w.ground(a)+.044f},outerR{b,w.ground(b)+.044f};
        w.quad(outerL,outerR,{r,y+.012f},{l,y+.012f},{metal?0xa6aaa9u:0x595451u,Tread});
        if(metal){
            for(int i=0;i<3;++i)
                trim(front.centre,.39f+i*.151f,half*1.94f,.052f,-.086f-i*.022f,.08f,{0x373835,Steel});
        }
    }
    if(phil){
        if(metal){
            // Fluted silver surround and black/yellow threshold edge.
            trim(.08f,.245f,span,.29f,3.07f,1.49f,{0x9ca8b0,Metal});
            trim(.08f,.38f,span-.06f,.23f,2.91f,.19f,{0x31363a,Steel});
            trim(.08f,.21f,span,.16f,-.07f,.085f,{0x343435,Metal});
            for(float side:{-1.f,1.f})
                trim(.08f+side*(span*.5f-.18f),.218f,.36f,.263f,0,3.08f,{0xa2a8a9,Panels});
            w.select(q,1);
            for(int j=-24;j<=24;++j)
                trim(.08f+j*span/50,.397f,.043f,.044f,3.11f,1.41f,{0x737f88,Steel});
            for(int j=-12;j<=12;++j)
                trim(.08f+j*span/25,.291f,.121f,.019f,-.068f,.076f,{0xe8b236,Metal});
        }else{
            const bool middle=index==1;
            trim(.08f,.208f,span,.289f,3.09f,1.43f,{middle?0x333332u:0xe0d8c4u,Panels});
            if(middle){
                // Dark stone over the common entry, yellow shop return
                // to its right. Leave the upper directory anonymous.
                trim(.08f+span*.312f,.382f,span*.37f,.13f,2.74f,1.78f,{0xcf902b,Steel});
                trim(-span*.21f,.367f,span*.52f,.056f,3.29f,.042f,{0xbaa071,Metal});
            }else{
                for(float side:{-1.f,1.f})
                    trim(.08f+side*(span*.5f-.15f),.22f,.29f,.24f,0,3.1f,{0xede7dc,Panels});
                trim(.08f,.358f,span,.082f,3.06f,.13f,{0xc2b79b,Steel});
            }
        }
        return true;
    }

    // Exposed red awning along the plaza. The wood-framed return
    // around the corner has a lower burgundy valance and a short step.
    bool red=!east&&!index;
    Paint fabric(red?0xb22e24u:east&&index?0x2d514bu:0x673735u,Panels);
    Paint wood(0x643e2c,Wood);
    trim(.08f,.195f,span,.27f,3.08f,1.46f,
         timber?Paint(0x70675b,BrickGrey):red?Paint(0xa77664,Granite):wood);
    trim(.08f,.29f,span,.22f,4.51f,.14f,{0x403c38,Steel});
    float depth=east?1.03f:1.25f;
    V l=at(.08f-span*.5f,.26f),r=l+u*span;
    V a=l+v*depth,b=r+v*depth;
    w.quad({a,y+2.92f},{b,y+2.92f},{r,y+3.21f},{l,y+3.21f},fabric);
    w.quad({l,y+3.17f},{r,y+3.17f},{b,y+2.88f},{a,y+2.88f},{0x55413b,Panels});
    trim(.08f,.26f+depth,span,.072f,2.73f,.19f,fabric);
    if(timber||(!east&&index==2)){
        trim(.08f,.21f,span,.14f,-.18f,.31f,wood);
        for(int i=0;i<=9;++i){
            float x=.08f+span*(i*.111111f-.5f);
            if(front.width&&fabsf(x-front.centre)<front.width*.5f+.06f)continue;
            trim(x,.223f,.092f,.119f,.08f,2.75f,wood);
        }
    }
    w.select(q,1);
    for(float s:{-1.f,1.f}){
        float x=.08f+s*(span*.5f-.068f);
        w.pole({at(x,.235f),y+2.42f},{at(x,.26f+depth),y+2.86f},.024f,{0x414140,Steel},5);
        if(red)w.oval({at(x*.76f,.87f),y+2.61f},.116f,.13f,.116f,{0xece7d2,Plain},8,5);
    }
    return true;
}
}
