#pragma once
#include "portals.hpp"
#include "trim.hpp"
#include "jiseong_fittings.hpp"

namespace village::places {
// These apron ends are not routes in frontage::locate. Keep the
// existing driveway contract unchanged. All distances are relative to
// the wall start; neither a road centre nor a private map point is stored.
struct ApronRow {
    int id=0;
    float centre=0,half=0;
    // The street climbs well above the mean grade of the rear corners.
    // Lift only the bottom of this retail window band, not the roof.
    float soffit(const World& w,V a,V u,float base)const{
        return max(base,w.ground(a+u*centre)+3.24f);
    }
    int garage()const{return (id==116||id==85)?4:(id==78||id==94)?3:id==72?2:0;}
    int lobby()const{return (id==108||id==85||id==80)?2:(id==92||id==93)?-1:id==72?0:1;}
    int count()const{return (id==116||id==85)?5:(id==108||id==93||id==80||id==78||id==94)?4:id==79?2:3;}
    float edge(int i,float span)const{
        if(!i)return 0;
        if(i==count())return span;
        // South face, from the west: convenience shop, lobby, dark timber
        // storefront, then the open side of the building beside Suseong.
        if(id==94)return i==1?7.84f:i==2?11.28f:centre-2.68f;
        // East to west. An intervening shop separates each passage from
        // its own lobby. These edges must not move the adjoining doors.
        if(id==80)return i==1?centre+half+.56f:i==2?8.95f:13.83f;
        if(id==78)return i==1?7.72f:i==2?11.53f:centre-half-.60f;
        if(id==93)return i==1?centre+half+.36f:span*i/4;
        // Keep the Lohas pier clear of the west end of the awning.
        if(id==85)return span*i/5-(i==4?.13f:0.f);
        if(id==116){
            // West display, lobby, red and green awnings, pink jambs.
            if(i==4)return centre-half-.48f;
            return span*(i==1?.226f:i==2?.428f:.585f);
        }
        if(id==108){
            if(i==1)return centre+half+.38f;
            return span*(i==2?.448f:.704f);
        }
        // Move the first pier only. Preserve the east shop and corner.
        if(id==92)return i==1?centre+half+.32f:span*2/3;
        if(id==72)return i==1?span/3:centre-half-.55f;
        if(id==77)return i==1?centre+half+.52f:span*.741f;
        return centre+half+.20f;
    }
};
inline ApronRow jiseong(const World& w,const Feature& f,V u,float span){
    if(!w.localBuildings||f.type!='B'||u.x<.90f||!record(f))return {};
    if(f.id==72&&f.name=="91-8"&&span>19&&span<19.3f)return {72,.8902f*span,1.59f};
    if(f.id==77&&f.name=="91-9"&&span>16.3f&&span<16.6f)return {77,.2239f*span,1.99f};
    if(f.id==79&&f.name=="91-10"&&span>17.2f&&span<17.4f)return {79,.518f*span,2.95f};
    return {};
}

// Guard both sides of the street by the linked records and their direction.
// No public substitute building inherits a real parking sign.
inline ApronRow apronRow(const World& w,const Feature& f,V u,float span){
    if(w.localBuildings&&f.type=='B'&&f.id==94&&f.name=="88-9"&&f.pts.size()==4&&
       span>19.40f&&span<19.49f&&u.x>.88f&&u.z<-.42f&&record(f))
        return {94,.866f*span,1.75f};
    if(w.localBuildings&&f.type=='B'&&u.x<-.90f&&u.z>.35f&&record(f)){
        if(f.id==80&&f.name=="91-5"&&span>19.50f&&span<19.60f)
            return {80,.15f*span,2.13f};
        if(f.id==78&&f.name=="91-6"&&span>19.40f&&span<19.48f)
            return {78,.873f*span,1.59f};
        if(f.id==93&&f.name=="91-1"&&span>30.6f&&span<31.f)
            return {93,.139f*span,2.05f};
        if(f.id==85&&f.name=="91-2"&&span>33.1f&&span<33.4f)
            return {85,.867f*span,1.85f};
    }
    if(w.localBuildings&&f.type=='B'&&u.x>.90f&&u.z<-.30f&&record(f)){
        if(f.id==92&&f.name=="88-8"&&span>20.6f&&span<21.f)
            return {92,.205f*span,3.12f};
        if(f.id==116&&f.name=="88-13"&&span>22.f&&span<22.3f)
            return {116,.845f*span,2.50f};
        if(f.id==108&&f.name=="88-12"&&span>19.9f&&span<20.2f)
            return {108,.127f*span,1.92f};
    }
    return jiseong(w,f,u,span);
}

// One atlas cell per caption. The five upright letters use the same
// gutters as DreamTitle. Address plates crop only the central two digits.
inline void jisCrop(World& w,V p,V u,float y,float width,float h,int label,int x,int pixels){
    auto r=labelRect(label);
    V l=p-u*(width*.5f),b=p+u*(width*.5f);
    w.quad({l,y},{b,y},{b,y+h},{l,y+h},{uint32_t(r.tile),Sign},
           pixels/896.f,26/256.f,(r.x+x)/896.f,1-(r.y+28)/256.f);
}
inline void jiseongReveal(World& w,ApronRow row,V a,V u,float span,float bottom,float top){
    const bool sam=row.id==72,clinic=row.id==79;
    const V v=-u.left(),p=a+u*row.centre;
    const float y=w.ground(p),head=min(top-.18f,y+(sam?3.06f:clinic?2.94f:3.02f));
    const float left=row.edge(row.garage(),span)-row.centre;
    const float right=row.edge(row.garage()+1,span)-row.centre;
    const float half=row.half;
    const V front=p+v*.216f,back=p-v*3.35f,mid=front+u*((left+right)*.5f);
    const Paint stone(sam?0x24232au:clinic?0xd6d3cfu:0xae9484u,Granite);
    w.select(p);
    // Finish a shallow dark recess only. The closed exterior collision
    // boundary remains, including at the unobserved end of the passage.
    w.face(back,u,2*half,bottom,head-bottom,{0x14171c,Plain});
    w.quad({front-u*half,head},{front+u*half,head},{back+u*half,head},{back-u*half,head},
           {0x474342,Panels});
    mounted(w,mid-v*.105f,u,right-left,.21f,head,max(top,y+4.55f)-head,
            clinic?Paint(0x19191f,Panels):stone,Fit::OnSill);
    for(float side:{-1.f,1.f}){
        const float wing=(side>0?right:-left)-half;
        V rim=front+u*(side*half),pier=rim+u*(side*wing*.5f);
        w.face(pier,u,wing,bottom,head-bottom,stone);
        for(int i=0;i<3;i++){
            float d=3.566f/3;
            const uint32_t shade[]={clinic?0xaaa69fu:0x71685du,0x474442,0x252528};
            w.face(rim-v*((i+.5f)*d),v*side,d,bottom,head-bottom,{shade[i],Panels});
        }
        for(float h=y+.54f;h<head;h+=.54f)
            w.face(pier+v*.012f,u,wing,h,.015f,{sam?0x343336u:0x79736cu,Plain});
    }
    if(sam){
        // The clinic notice is above the garage, not an upstairs window.
        plaque(w,front+v*.027f,u,3.16f,head+.62f,.50f,GolfParking);
        plaque(w,front+v*.027f,u,3.16f,head+.14f,.47f,WithNotice);
    }else if(clinic){
        mounted(w,mid+v*.064f,u,right-left,.115f,head+.025f,1.10f,{0x141419,Steel});
        plaque(w,front-u*.78f+v*.144f,u,7.62f,head+.116f,.92f,BestHospital);
        V marker=front-u*(half+.42f)+v*.062f;
        mounted(w,marker,u,.66f,.078f,y+.15f,1.78f,{0x20222a,Steel});
        jisCrop(w,marker+v*.063f,u,y+1.07f,.51f,.61f,BestParking,101,22);
        w.face(front-u*(half+2.74f)+v*.025f,u,2.92f,y+1.84f,.89f,{0x275e98,Panels});
        w.face(front+u*(half-.021f)-v*.69f,v,1.02f,y+.49f,.64f,{0x474748,Grate});
    }else{
        V sign=front-u*(half+.48f)+v*.12f;
        mounted(w,sign,u,.77f,.21f,y+.16f,2.96f,{0x1f357a,Steel});
        for(int i=0;i<5;i++)
            jisCrop(w,sign+v*.128f,u,y+2.53f-.56f*i,.49f,.49f,VehicleEntry,35+32*i,26);
        mounted(w,front+v*.054f,u,2*half+.06f,.10f,head+.08f,.36f,{0x343337,Steel});
        w.face(mid+v*.016f,u,right-left,head+.84f,.017f,{0x706258,Plain});
    }
    V plate=front+u*(half+(clinic?.245f:sam?.25f:.26f))+v*.096f;
    mounted(w,plate,u,.383f,.04f,y+1.82f,.355f,{0xbac0c6,Steel});
    jisCrop(w,plate+v*.042f,u,y+1.84f,.353f,.315f,sam?No14:clinic?No20:No18,96,32);
    jisHardware(w,p,u,row.id,half,head);
}
}
