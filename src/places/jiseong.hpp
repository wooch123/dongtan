#pragma once
#include "portals.hpp"
#include "trim.hpp"
#include "jiseong_fittings.hpp"
#include "storefront.hpp"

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

// Geumjeong, looking north. Keep the same registered leaf and shop UVs.
// Only the fixed panes, stone return and directory differ from a shop.
inline void geumjeongLobby(const services::Wall& s,float bay,const Front& f,const Block& block){
    auto& w=s.w;
    const V q=s.base,u=s.along;
    const float l=f.jamb(-1),r=f.jamb(1),post=f.right+.78f;
    const Paint stone(0xaa9082,Granite),trim(0x655d59,Steel),joint(0x645250,Plain);
    w.select(q);
    s.panel(0,.102f,3.12f,bay,.21f,1.43f,stone);
    s.panel(-bay*.5f+.145f,.096f,-.19f,.29f,.236f,3.31f,stone);
    s.plate((l+f.left)*.5f,.154f,0,l-f.left,3.1f,{0x27313a,Glass});
    s.panel((l+f.left)*.5f,.112f,-.19f,l-f.left,.18f,.34f,trim);
    s.panel(post,.105f,-.19f,1.50f,.24f,3.31f,stone);
    // Splayed return between the glass and the numbered pier. The
    // louvres face the door, not the street-facing side of the pier.
    V start=s.at(r+.043f,.073f),end=s.at(f.right+.031f,.225f);
    V side=(end-start).unit();
    float run=(end-start).len();
    services::Wall cheek{w,start,side,s.level};
    cheek.plate(run*.5f,0,-.19f,run,3.31f,stone);
    const float vent=run*.59f;
    cheek.plate(vent,.009f,.395f,.494f,.611f,{0x302d32,Steel});
    cheek.plate(vent,.017f,.427f,.448f,.547f,{0x17181d,Plain});

    // The small blue panel sits clear of the existing operator. Keep
    // the surveyed directory rows, with no guessed text in the margin.
    const float top=f.head+.10f;
    s.panel(f.centre,.222f,top,1.926f,.184f,.89f,trim);
    s.plate(f.centre,.326f,top+.03f,1.864f,.83f,{0x173965,Steel});
    plaque(w,s.at(f.centre+.134f,.343f),u,1.32f,s.level+top+.69f,.135f,block.address);
    plaque(w,s.at(f.centre,.257f),u,2.35f,s.level+3.71f,.373f,block.title);
    // A narrow blue band on the glazed door. No shop or floor lettering.
    s.panel(f.centre,.061f,1.109f,f.width-.10f,.059f,.132f,{0x203665,Steel});

    const float number=post-.173f;
    s.panel(number,.245f,1.784f,.396f,.052f,.356f,{0xbac0c6,Steel});
    jisCrop(w,s.at(number,.293f),u,s.level+1.804f,.354f,.314f,No18,96,32);
    w.select(q,1);
    for(int i=0;i<6;++i)
        cheek.panel(vent,.026f,.465f+i*.087f,.439f,.032f,.027f,{0x51484a,Metal});
    for(float h:{.35f,1.076f,1.742f,2.45f,3.064f}){
        s.plate(post,.231f,h,1.49f,.012f,joint);
        cheek.plate(run*.5f,.006f,h,run,.012f,joint);
    }
    s.plate(f.centre-.784f,.337f,top+.062f,.085f,.747f,{0x64859b,Steel});
    const float pitch=.60f/max(1,int(block.directory.size()));
    for(size_t j=0;j<block.directory.size();++j){
        float h=top+.66f-(j+1)*pitch;
        s.plate(f.centre-.629f,.337f,h,.12f,pitch-.014f,{0xbeb9a9,Plain});
        plaque(w,s.at(f.centre+.134f,.343f),u,1.32f,s.level+h,pitch-.014f,block.directory[j].label);
    }
    w.select(q);
}

// At the hospital the two notices occupy the fixed lights to the right.
// Use the same leaf plane, width and cropped UV interval as storefront().
inline void kmEntrance(const services::Wall& s,float bay,const Front& f,const Block& block){
    auto& w=s.w;
    const V u=s.along;
    const float y=s.level,l=f.jamb(-1),r=f.jamb(1),span=f.right-f.left;
    const float end=bay*.5f-.12f,pitch=(end-r)*.5f;
    const Paint metal(0x8a8076,Steel),black(0x242328,Metal);
    w.select(s.base);
    V a=s.at(l,leafOffset),b=s.at(r,leafOffset);
    w.quad({a,y},{b,y},{b,y+3.14f},{a,y+3.14f},{0x293744,Glass},
           (r-l)/span,1,(l-f.left)/span);
    const float start=-bay*.5f;
    s.panel((start+l)*.5f,.101f,-.18f,l-start,.23f,3.28f,{0xc1bdb9,Granite});
    s.panel(0,.167f,3.035f,bay,.298f,1.45f,{0x19191f,Panels});
    s.plate((end+r)*.5f,.147f,0,end-r,3.06f,{0x2e3941,Glass});
    s.panel((end+r)*.5f,.148f,-.116f,end-r,.083f,.201f,metal);
    s.panel(f.centre,.091f,.005f,f.width,.137f,.075f,metal);
    s.panel(f.centre,.099f,2.806f,f.width,.158f,.223f,metal);
    for(float x:{l,f.centre,r,r+pitch,end})
        s.panel(x,.11f,-.018f,x==f.centre?.038f:.055f,.166f,3.075f,metal);
    // Keep the existing title, address and directory atlas entries together
    // in the fascia, leaving the two framed notices free of copied text.
    plaque(w,s.at(f.centre,.337f),u,1.98f,y+3.50f,.399f,block.title);
    float labelX=(end+r)*.5f;
    plaque(w,s.at(labelX,.338f),u,1.32f,y+3.861f,.169f,block.address);
    float step=min(.187f,.68f/max(1,int(block.directory.size())));
    for(size_t j=0;j<block.directory.size();++j)
        plaque(w,s.at(labelX,.338f),u,1.32f,y+3.824f-(j+1)*step,step-.012f,block.directory[j].label);
    for(int i=0;i<2;++i){
        const float x=r+(i+.5f)*pitch;
        s.plate(x,.166f,1.579f,pitch-.13f,1.102f,{0x9d2934,Plain});
        s.plate(x,.178f,1.628f,pitch-.225f,1.004f,{0xe2ded9,Plain});
    }
    w.select(s.base,1);
    s.panel(f.centre,.179f,2.878f,.254f,.044f,.053f,black);
    for(int i=0;i<2;++i){
        float x=r+(i+.5f)*pitch;
        s.plate(x,.19f,2.437f,pitch*.55f,.037f,{0x833947,Plain});
        for(int k=0;k<(i?2:5);++k)
            s.plate(x,.19f,2.316f-k*.085f,pitch*(k==4?.34f:.58f),.019f,{0x7f8082,Plain});
        s.plate(x,.162f,1.494f,pitch*.83f,.019f,metal);
    }
    // Only the cool patch on the second sheet is distinguishable at distance.
    s.plate(r+1.5f*pitch,.19f,1.773f,pitch*.53f,.315f,{0xa7bdca,Plain});
    w.select(s.base);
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
            if(row.id==77&&side>0&&i<2){
                // Two shaded panes behind the jamb plane, not across it.
                services::Wall inner{w,rim,v,y};
                float x=-(i+.5f)*d;
                inner.plate(x,0,bottom-y,d,y+.61f-bottom,stone);
                inner.plate(x,0,2.61f,d,head-y-2.61f,stone);
                inner.plate(x,-.032f,.61f,d,2.f,{0x242831,Glass});
                for(float h:{.636f,2.584f})
                    inner.panel(x,-.021f,h-.026f,d-.084f,.042f,.052f,{0x47434a,Steel});
                for(float edge:{x-d*.5f+.021f,x+d*.5f-.021f})
                    inner.panel(edge,-.021f,.61f,.042f,.042f,2.f,{0x47434a,Steel});
                continue;
            }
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
        V marker=front-u*(half+.42f)+v*.051f;
        float foot=w.ground(marker);
        mounted(w,marker,u,.495f,.085f,foot+.082f,1.263f,{0x191d2b,Steel});
        mounted(w,marker,u,.548f,.121f,foot-.064f,.153f,{0x77777c,Steel});
        jisCrop(w,marker+v*.063f,u,foot+.695f,.366f,.492f,BestParking,101,22);
        w.face(marker+v*.058f,u,.326f,foot+.112f,.082f,{0x386b95,Steel});
        // The blue field extends across most of the stone return. Use only
        // the light and dark bands, without reconstructing any lettering.
        V notice=front-u*(half+3.08f);
        mounted(w,notice+v*.021f,u,4.39f,.047f,y+1.936f,.785f,{0xbec0be,Steel});
        w.face(notice+v*.061f,u,4.31f,y+1.978f,.701f,{0x235491,Panels});
        w.select(notice,1);
        for(int i=0;i<5;++i){
            V mark=notice+u*(.79f*i-1.58f)+v*.071f;
            w.face(mark,u,.673f,y+2.358f,.117f,{0xced9de,Plain});
            w.face(mark-u*.067f,u,.539f,y+2.175f,.055f,{0x92acc4,Plain});
        }
        // Break the plinth clear of the open carton at the west end.
        for(float x=1.38f;x<5.31f;x+=.94f){
            V joint=a+u*x+v*.239f;
            w.face(joint,u,.017f,y+.226f,1.68f,{0x918d86,Plain});
            w.face(joint+u*.47f,u,.922f,y-.168f,.388f,{0x85837b,Granite});
        }
        w.select(p);
        w.face(front+u*(half-.021f)-v*.69f,v,1.02f,y+.49f,.64f,{0x474748,Grate});
    }else{
        V sign=front-u*(half+.48f)+v*.12f;
        mounted(w,sign,u,.77f,.21f,y+.16f,2.96f,{0x1f357a,Steel});
        for(int i=0;i<5;i++)
            jisCrop(w,sign+v*.128f,u,y+2.53f-.56f*i,.49f,.49f,VehicleEntry,35+32*i,26);
        mounted(w,front+v*.054f,u,2*half+.06f,.10f,head+.08f,.36f,{0x343337,Steel});
        w.face(mid+v*.016f,u,right-left,head+.84f,.017f,{0x706258,Plain});
        // Visible face only. Retain the closed back and the full throat.
        services::Wall rear{w,back,u,y};
        rear.panel(-.18f,.025f,.06f,2.04f,.064f,1.91f,{0x554a43,Panels});
        rear.plate(-.18f,.071f,1.018f,1.05f,.61f,{0x272429,Plain});
        rear.plate(-.18f,.081f,1.245f,.979f,.105f,{0x493637,Plain});
    }
    if(sam||clinic){
        V plate=front+u*(half+(clinic?.245f:.25f))+v*.096f;
        mounted(w,plate,u,.383f,.04f,y+1.82f,.355f,{0xbac0c6,Steel});
        jisCrop(w,plate+v*.042f,u,y+1.84f,.353f,.315f,sam?No14:No20,96,32);
    }
    jisHardware(w,p,u,row.id,half,head);
}
}
