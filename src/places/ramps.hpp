#pragma once
#include "jiseong.hpp"
#include "storefront.hpp"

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
inline void parkCooler(World& w,V base,V axis,float y){
    V v=-axis.left();
    const Paint shell(0xc7c4b6,Steel),fan(0x414344,Grate);
    mounted(w,base+v*.211f,axis,1.04f,.405f,y,1.20f,shell);
    for(float dy:{.31f,.89f}){
        V p=base-axis*.108f+v*.434f;
        w.pole({p,y+dy},{p+v*.029f,y+dy},.242f,fan,12);
        w.face(p+v*.047f,axis,.044f,y+dy-.224f,.448f,shell);
    }
    w.face(base+axis*.364f+v*.426f,axis,.142f,y+.10f,.98f,fan);
}
inline void parkReturn(World& w,const Feature& f,const ApronRow& row,float bottom,float top){
    const auto shell=parkShell(f,row);
    V u=(shell[3]-shell[2]).unit(),v=-u.left(),p=shell[2]+u*row.centre;
    const V run=shell[4]-shell[3],axis=run.unit();
    const float len=run.len();
    const Paint red(0x6b3730,Panels),stone(0xbfac8f,Granite),steel(0x888780,Steel);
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
        w.face(q-u*(s*.206f),-axis*s,len,y+.46f,.087f,{0x995149,Panels});
        for(int j=0;j<12;j++){
            V foot=a+run*((j+.5f)/12.f)-u*(s*.218f);
            w.face(foot,-axis*s,len/12.f,w.ground(foot)+.02f,.14f,
                   {j%2?0xe1b644u:0x2d2e30u,Steel});
        }
    }
    float y=w.ground(shell[3]);
    V pipe=shell[3]+u*.206f;
    w.pole({pipe+axis*.237f,y+3.63f},{pipe+run-axis*.185f,y+3.63f},.111f,steel,8);
    V ledge=shell[3]+run*.5f+u*.49f;
    w.box(ledge-u*.24f,axis,len,.50f,y+4.11f,.205f,stone);
    w.face(ledge,axis,len,y+4.32f,.86f,{0x7c7974,Grate});
    w.box(ledge,axis,len,.065f,y+5.18f,.06f,steel);
    w.select(shell[3]+run*.5f,1);
    for(float d:{1.35f,2.71f,4.12f}){
        V at=shell[3]+axis*d;
        parkCooler(w,at,axis,y+.98f);
        V duct=at+u*.184f+axis*.31f;
        w.pole({duct,y+2.18f},{duct,y+3.63f},.052f,steel,6);
    }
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
        mounted(w,q+v*.102f,u,bay-.14f,.12f,y+1.04f,.17f,{0xb0a18b,Granite});
        w.select(q,1);
        for(float x:{.56f,1.78f})parkCooler(w,q+u*x,u,y+1.21f);
        return;
    }
    const bool east=id==103;
    w.face(q+v*.032f,u,bay,y-1.f,top-y+1.f,{east?0x674339u:0x888989u,Panels});
    if(east){
        w.face(q+v*.054f,u,bay,y+.06f,.257f,{0xb9aa97,Granite});
        for(int i=-2;i<=2;i++)
            w.face(q+v*.067f+u*(bay*i*.20f),u,.085f,y+.34f,1.71f,{0xb6a68c,Steel});
        w.face(q+v*.066f,u,bay,y+2.05f,.085f,{0xb6a68c,Steel});
        mounted(w,q+v*.072f,u,bay,.076f,y+3.15f,.205f,{0x534e49,Granite});
        if(corner){
            // Blue panel behind the street corner. Its lettering is unresolved.
            V panel=q+u*(bay*.5f-2.02f);
            mounted(w,panel+v*.104f,u,1.61f,.048f,y+1.78f,1.21f,{0xbdb7a2,Steel});
            w.face(panel+v*.146f,u,1.49f,y+1.84f,1.09f,{0x244560,Panels});
        }
    }else{
        w.face(q+v*.047f,u,bay,y+2.76f,.72f,{0xb69534,Panels});
        w.face(q+v*.061f,u,bay,y+.12f,.99f,{0x937566,Brick});
    }
}
inline void cityShop(World& w,V q,V u,float bay,float y,const Front& f,unsigned params){
    const V v=-u.left(),mid=q+u*.085f;
    storefront(w,f,q,u,y,-1,params,0x242530,false,0,false,false);
    mounted(w,mid+v*.172f,u,bay-.32f,.30f,y+3.11f,1.42f,{0x392b2d,Steel});
    mounted(w,mid+v*.394f,u,5.76f,.132f,y+3.293f,.995f,{0x1a202c,Steel});
    plaque(w,mid+v*.482f,u,5.62f,y+3.388f,.80f,CityShop);
    for(float side:{-1.f,1.f})for(int i=0;i<7;i++)
        w.face(mid+u*(side*3.66f)+v*.342f,u,1.46f,y+3.28f+.17f*i,.027f,{0x877c79,Steel});
}
}
