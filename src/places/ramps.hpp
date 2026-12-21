#pragma once
#include "jiseong.hpp"
#include "storefront.hpp"
#include "services.hpp"
#include "suseong_fittings.hpp"
#include "suseong_exit.hpp"
#include "city_front.hpp"

namespace village::places {
// South street front. Keep the full original edge for collision and
// apron calculation, but show the open sky above the sloping side lane.
// The first east-side module ends at the rear of the visible return.
inline ApronRow parkCorner(const World& w,const Feature& f){
    if(f.id!=94||f.pts.size()!=4)return {};
    V south=f.pts[3]-f.pts[2],east=f.pts[0]-f.pts[3];
    if(east.len()<30||east.len()>31||east.unit().z<.86f)return {};
    return apronRow(w,f,south.unit(),south.len());
}
inline vector<V> parkShell(const Feature& f,const ApronRow& row){
    const auto& a=f.pts;
    V u=(a[3]-a[2]).unit(),corner=a[2]+u*row.edge(row.garage(),(a[3]-a[2]).len());
    V rear=a[3]+(a[0]-a[3])*.25f;
    return {a[0],a[1],a[2],corner,rear-u*dot(rear-corner,u),rear};
}
// The slope is A's. Equipment sits on the building side of the coping.
// The visible duct bends are traced only as far as the wall and slab.
inline void parkEquipment(World& w,V start,V axis,float len,float y,float coping){
    using namespace services;
    Wall s{w,start,axis,y};
    const Paint zinc(0xadb2b0,Steel),iron(0x41474c,Metal),pale(0xc2bcab,Granite);
    V centre=s.at(len*.5f,0);
    const float shelf=coping-y;
    w.select(centre);
    s.panel(len*.5f,.294f,4.11f,len,.596f,.205f,pale);
    w.select(centre,1);
    // Low support continues the existing retaining wall towards the
    // building. Leave a dark reveal between the feet and cabinet.
    s.panel(3.84f,.233f,shelf-.097f,5.34f,.457f,.097f,pale);
    cooler(s,1.75f,.105f,shelf,.89f,1.31f,2,true);
    cooler(s,2.79f,.115f,shelf,.83f,1.31f,0);
    cooler(s,3.73f,.124f,shelf,.866f,1.26f,2);
    s.panel(5.30f,.321f,shelf,2.06f,.622f,.681f,pale);
    s.plate(5.30f,.644f,shelf+.045f,1.91f,.571f,{0x282f31,Grate});
    cooler(s,4.78f,.112f,shelf+.681f,.887f,.747f,1,true);
    cooler(s,5.79f,.116f,shelf+.681f,.884f,1.062f,2);
    rail(s,len,.559f,4.315f,.96f);
    for(int i=0;i<3;++i)
        cooler(s,2.26f+i*.93f,.046f,4.315f,.812f,1.26f,0);
    // Silver trunk above the rail, with a jog around the corner.
    pipe(w,{s.pt(.68f,.22f,4.30f),s.pt(.68f,.22f,6.36f),s.pt(.74f,.22f,6.50f),
            s.pt(.87f,.22f,6.56f),s.pt(3.71f,.22f,6.56f),s.pt(4.33f,.22f,5.97f),
            s.pt(5.18f,.22f,5.97f),s.pt(5.33f,.22f,5.90f),s.pt(5.40f,.22f,5.75f),
            s.pt(5.40f,.22f,5.14f),s.pt(5.47f,.22f,4.99f),s.pt(5.62f,.22f,4.92f),
            s.pt(len-.45f,.22f,4.92f),s.pt(len-.31f,.22f,4.83f),s.pt(len-.17f,.22f,4.73f),
            s.pt(len,.22f,4.73f)},.126f,zinc,10);
    // The lower elbow disappears behind the back return. The dark run
    // is separate from the light conduit on the floor above.
    pipe(w,{s.pt(3.21f,.32f,4.12f),s.pt(3.21f,.32f,3.79f),s.pt(3.28f,.32f,3.66f),
            s.pt(3.41f,.32f,3.60f),s.pt(5.13f,.32f,3.60f),s.pt(5.75f,.32f,3.48f),
            s.pt(6.91f,.32f,3.48f)},.112f,zinc,10);
    pipe(w,{s.pt(6.87f,.32f,3.48f),s.pt(7.04f,.32f,3.41f),s.pt(7.13f,.32f,3.28f),
            s.pt(7.29f,.32f,2.83f),s.pt(7.47f,.32f,2.71f),s.pt(len,.32f,2.71f)},.115f,iron);
    w.select(centre,2);
    for(float x:{1.32f,3.35f})
        w.pole(s.pt(x-.025f,.22f,6.56f),s.pt(x+.025f,.22f,6.56f),.135f,iron,10);
    w.pole(s.pt(5.40f,.22f,5.35f),s.pt(5.40f,.22f,5.40f),.135f,iron,10);
    for(int i=0;i<7;++i)
        s.panel(5.30f,.672f,shelf+.069f+.078f*i,1.917f,.045f,.024f,zinc);
    s.panel(5.30f,.698f,shelf+.044f,.039f,.045f,.574f,zinc);
    for(float x:{3.64f,4.92f,5.91f,6.65f}){
        float h=x<5.14f?3.60f:3.48f;
        w.pole(s.pt(x-.022f,.32f,h),s.pt(x+.022f,.32f,h),.12f,iron,10);
    }
    for(float x:{3.06f,3.57f}){
        w.pole(s.pt(x,.19f,2.88f),s.pt(x,.19f,4.13f),.119f,iron,8);
        w.pole(s.pt(x,.19f,2.85f),s.pt(x,.19f,3.09f),.134f,zinc,8);
    }
    // The thin light hose sags down from the slab. Its connection
    // behind the lower unit cannot be seen from the street.
    pipe(w,{s.pt(2.51f,.47f,4.32f),s.pt(2.51f,.598f,4.23f),s.pt(2.46f,.62f,4.02f),
            s.pt(2.12f,.41f,3.07f),s.pt(1.68f,.093f,2.28f),s.pt(1.29f,.12f,1.18f),
            s.pt(1.21f,.20f,shelf+.04f),s.pt(1.09f,.323f,shelf+.01f)},.016f,{0xbfbda8,Metal},6);
}

// West wall of City Plus, looking past the blue frame. The lighter
// conduit across the lane belongs to the Leaders side.
// Use the higher end of the wall, including the outer edge of the slab.
// The passage is not level across a complete bay.
inline float cityDeckLevel(const World& w,V q,V u,float bay){
    float high=w.ground(q);
    for(int i=0;i<=8;++i)for(float out:{0.f,.65f})
        high=max(high,w.ground(q+u*(bay*(i/8.f-.5f))-u.left()*out));
    return high+.036f;
}
inline void cityEquipment(World& w,V q,V u,float bay,float y,float deckLevel){
    using namespace services;
    Wall s{w,q,u,y};
    const Paint steel(0x898b89,Steel),dark(0x34383c,Steel);
    float half=bay*.5f,x=half-2.02f;
    w.select(q,1);
    // Maintain the upper clearance and keep the rail behind the shop corner.
    Wall deck{w,s.at(-half+.055f,0),u,deckLevel};
    float len=bay-.34f;
    deck.panel(len*.5f,.333f,3.15f,len,.616f,.205f,{0x79746e,Granite});
    rail(deck,len,.60f,3.355f,1.09f);
    cooler(deck,len-2.7f,.074f,3.355f,.82f,.802f,0);
    cooler(deck,len-3.92f,.074f,3.355f,.86f,.69f,0);
    float pipeX=len-1.49f;
    pipe(w,{deck.pt(pipeX,.286f,3.34f),deck.pt(pipeX,.286f,4.75f),
            deck.pt(pipeX,.239f,4.858f),deck.pt(pipeX,.137f,4.914f),
            deck.pt(pipeX,.024f,4.914f)},.103f,steel);
    // Split the lower blue panes and leave the two wall boxes unlabelled.
    s.plate(x,.159f,2.197f,1.54f,.043f,steel);
    s.plate(x,.161f,1.839f,.04f,.36f,steel);
    w.select(q,2);
    // Water marks underneath the existing posts, inside the balcony edge.
    for(int i=0;i<=4;++i){
        float anchor=.055f+(len-.11f)*i*.25f;
        deck.plate(anchor,.648f,3.16f,.062f,.189f,{0x605c55,Granite});
        float side=i==4?-1.f:1.f;
        deck.plate(anchor+side*.064f,.648f,3.225f,.053f,.127f,{0x706d69,Granite});
        deck.panel(anchor,.596f,3.355f,.093f,.078f,.049f,{0x48494c,Steel});
    }
    for(float offset:{.98f,-1.37f}){
        s.panel(x+offset,.108f,1.12f,.24f,.135f,.353f,dark);
        s.plate(x+offset,.185f,1.196f,.18f,.214f,{0x525655,Metal});
        pipe(w,{s.pt(x+offset,.096f,1.12f),s.pt(x+offset,.096f,.49f),
                s.pt(x+offset-.05f,.096f,.432f),s.pt(x+offset-.37f,.096f,.432f)},.016f,dark,6);
    }
    // Paired corner guards hug the masonry, inside the existing jamb.
    for(float h:{.36f,.64f}){
        pipe(w,{s.pt(half-.485f,.034f,h),s.pt(half-.485f,.122f,h),
                s.pt(half-.430f,.159f,h),s.pt(half-.084f,.159f,h),
                s.pt(half-.041f,.122f,h),s.pt(half-.041f,.034f,h)},.037f,{0xd8af41,Metal});
        w.pole(s.pt(half-.19f,.159f,h),s.pt(half-.114f,.159f,h),.041f,dark,8);
    }
    w.select(q);
}

inline void leadersConduit(World& w,V q,V u,float bay,float y){
    using namespace services;
    Wall s{w,q,u,y};
    const Paint zinc(0xb0b5b3,Steel);
    w.select(q,2);
    float x=.55f-bay*.5f;
    s.panel(x,.104f,1.02f,.36f,.139f,.56f,{0x777973,Metal});
    pipe(w,{s.pt(x,.124f,1.55f),s.pt(x,.124f,3.26f),s.pt(x+.036f,.124f,3.344f),
            s.pt(x+.12f,.124f,3.38f),s.pt(bay*.49f,.124f,3.38f),
            s.pt(bay*.49f,.035f,3.38f)},.042f,zinc);
    pipe(w,{s.pt(x-.13f,.139f,1.52f),s.pt(x-.046f,.156f,2.41f),s.pt(x+.27f,.17f,2.46f),
            s.pt(x+.73f,.17f,2.72f),s.pt(x+1.47f,.16f,3.4f)},.014f,{0x474949,Steel},5);
    w.select(q);
}

inline void parkReturn(World& w,const Feature& f,const ApronRow& row,float bottom,float top){
    const auto shell=parkShell(f,row);
    V u=(shell[3]-shell[2]).unit(),v=-u.left(),p=shell[2]+u*row.centre;
    const V run=shell[4]-shell[3],axis=run.unit();
    const float len=run.len();
    const Paint red(0x6b3730,Panels),stone(0xbfac8f,Granite);
    w.select(p);
    // One continuous side wall and an opaque back, not a vehicle route.
    w.face(shell[3]+run*.5f,axis,len,bottom,top-bottom,red);
    w.face((shell[4]+shell[5])*.5f,u,(shell[5]-shell[4]).len(),bottom,top-bottom,{0x514743,Panels});
    V end=p+run+v*.057f;
    float h=w.ground(end);
    w.face(end,u,3.58f,bottom,h+2.26f-bottom,{0x17181e,Plain});
    mounted(w,end+v*.104f,u,3.80f,.22f,h+2.26f,.627f,stone);
    plaque(w,end+v*.236f,u,3.53f,h+2.35f,.435f,ParkRamp);
    // The red stripe and coping belong to the retaining walls. A owns
    // the drain, the pavement and the black/yellow marks at the kerb.
    for(float s:{-1.f,1.f}){
        V a=p+u*(s*2.008f),q=a+run*.5f;
        float y=w.ground(a);
        w.box(q,axis,len,.38f,bottom,y+.864f-bottom,stone);
        w.box(q,axis,len,.417f,y+.864f,.079f,{0xbdb5a7,Granite});
        if(s>0){
            suseongDivider(w,a,axis,y+.943f);
            suseong::island(w,a,axis);
            suseong::islandStops(w,a,axis);
            w.select(p);
        }
        w.face(q-u*(s*.206f),-axis*s,len,y+.46f,.087f,{0x995149,Panels});
        for(int j=0;j<12;j++){
            V foot=a+run*((j+.5f)/12.f)-u*(s*.218f);
            w.face(foot,-axis*s,len/12.f,w.ground(foot)+.02f,.14f,
                   {j%2?0xe1b644u:0x2d2e30u,Steel});
        }
    }
    parkEquipment(w,shell[3],axis,len,w.ground(shell[3]),w.ground(p-u*2.008f)+.943f);
    w.select(p);
}
inline void parkFront(World& w,V q,V u,float bay,float y,const Front& front,unsigned params,bool west){
    const V v=-u.left(),mid=q+u*.085f;
    const Paint wood(0x542624,Wood);
    storefront(w,front,q,u,y,-1,params,west?0x475665:0x482a29,false,0,false,false);
    mounted(w,mid+v*.166f,u,bay-.32f,.288f,y+3.11f,1.42f,
            west?Paint(0x936957,Granite):wood);
    if(west){
        plaque(w,mid+v*.333f,u,5.18f,y+3.447f,.68f,ParkShop);
        return;
    }
    // Small tiled eave above the red timber corner, clear of the leaf.
    V d=u*(bay*.5f-.17f),root=mid+v*.33f,lip=root+v*.73f;
    Paint roof(0x363538,Cladding);
    w.quad({root-d,y+3.24f},{lip-d,y+2.82f},{lip+d,y+2.82f},{root+d,y+3.24f},roof);
    w.face(lip,u,2*d.len(),y+2.714f,.106f,wood);
    V panel=q+u*(bay*.5f-.482f)+v*.285f;
    mounted(w,panel,u,.77f,.26f,y-.22f,2.92f,wood);
    for(int i=0;i<9;i++)w.face(panel+v*.142f,u,.77f,y+.12f+.299f*i,.021f,{0x321c1b,Wood});
    w.face(panel+v*.152f,u,.632f,y+1.11f,.46f,{0x263335,Glass});
    w.select(q,1);
    for(int j=0;j<=12;j++){
        V dx=d*((j-6)/6.f);
        w.pole({root+dx,y+3.25f},{lip+dx,y+2.834f},.042f,roof,6);
    }
}

// Only the blind returns that face the two approaches. Preserve the
// street entrances and shops further back on each side.
inline bool serviceSide(const World& w,const Feature& f,size_t edge,int j,int n){
    if(!w.localBuildings||(f.id!=108&&f.id!=103&&f.id!=92)||!record(f))return false;
    if(f.id==92)return f.name=="88-8"&&f.pts.size()==5&&edge==2&&n==4&&j==3;
    if(f.pts.size()!=4)return false;
    return (f.id==108&&f.name=="88-12"&&edge==3&&n==5&&j<2)||
           (f.id==103&&f.name=="88-11"&&edge==1&&n==4&&j>=n-2);
}
inline void serviceFinish(World& w,V q,V u,float bay,float y,float top,int id,bool corner){
    const V v=-u.left();
    w.select(q);
    if(id==92){
        // Suseong's west return is visible across the low wall of the
        // narrow ramp. This bay had a display, no entrance.
        w.face(q+v*.031f,u,bay,y-1.f,top-y+1.f,{0x868182,Panels});
        suseongPlant(w,q,u,bay,y);
        return;
    }
    const bool east=id==103;
    w.face(q+v*.032f,u,bay,y-1.f,top-y+1.f,{east?0x674339u:0x888989u,Panels});
    if(east){
        w.face(q+v*.054f,u,bay,y+.06f,.257f,{0xb9aa97,Granite});
        for(int i=-2;i<=2;i++)
            w.face(q+v*.067f+u*(bay*i*.20f),u,.085f,y+.34f,1.71f,{0xb6a68c,Steel});
        w.face(q+v*.066f,u,bay,y+2.05f,.085f,{0xb6a68c,Steel});
        if(!corner)mounted(w,q+v*.072f,u,bay,.076f,y+3.15f,.205f,{0x534e49,Granite});
        if(corner){
            // Blue panel behind the street corner. Its lettering is unresolved.
            V panel=q+u*(bay*.5f-2.02f);
            mounted(w,panel+v*.104f,u,1.61f,.048f,y+1.78f,1.21f,{0xbdb7a2,Steel});
            w.face(panel+v*.146f,u,1.49f,y+1.84f,1.09f,{0x244560,Panels});
            cityEquipment(w,q,u,bay,y,cityDeckLevel(w,q,u,bay));
        }
    }else{
        w.face(q+v*.047f,u,bay,y+2.76f,.72f,{0xb69534,Panels});
        w.face(q+v*.061f,u,bay,y+.12f,.99f,{0x937566,Brick});
        if(corner)leadersConduit(w,q,u,bay,y);
    }
}
inline void cityShop(World& w,V q,V u,float bay,float y,const Front& f,unsigned params){
    const V v=-u.left(),mid=q+u*.085f;
    storefront(w,f,q,u,y,-1,params,0x242530,false,0,false,false,{},Sides::Custom);
    city::darkWindows({w,q,u,y},f);
    mounted(w,mid+v*.172f,u,bay-.32f,.30f,y+3.11f,1.42f,{0x392b2d,Steel});
    mounted(w,mid+v*.394f,u,5.76f,.132f,y+3.293f,.995f,{0x1a202c,Steel});
    plaque(w,mid+v*.482f,u,5.62f,y+3.388f,.80f,CityShop);
    for(float side:{-1.f,1.f})for(int i=0;i<7;i++)
        w.face(mid+u*(side*3.66f)+v*.342f,u,1.46f,y+3.28f+.17f*i,.027f,{0x877c79,Steel});
}
}
