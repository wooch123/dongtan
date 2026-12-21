#pragma once
#include "jiseong.hpp"
#include "storefront.hpp"
#include "north_pair.hpp"
#include "passages.hpp"
#include "plaza_fittings.hpp"
#include "leaders_row.hpp"

namespace village::places {
// The two independent aprons face the same street. The intervening
// pavement, ramp furniture and the alley at the far end belong to A.
inline void plazaDirectory(World& w,V p,V u,float head,bool rose){
    const V v=-u.left(),face=p+v*.446f;
    const float width=rose?4.76f:3.68f;
    const Paint frame(rose?0xa69d8du:0x203d54u,Steel);
    mounted(w,face-v*.093f,u,width,.186f,head+.052f,1.19f,frame);
    const int cols=rose?3:2;
    const float cell=(width-.12f)/cols;
    const float y=head+(rose?.488f:.126f);
    w.face(face+v*.012f,u,width-.12f,y,.736f,{0xdedcd0,Panels});
    if(rose){
        w.face(face+v*.016f,u,width-.08f,head+.088f,.38f,{0xe5c039,Steel});
        plaque(w,face+v*.04f,u,2.83f,head+.102f,.35f,IPlazaPark);
    }else{
        plaque(w,face+v*.024f,u,3.25f,head+.879f,.34f,LeadersInfo);
        w.face(face+v*.028f,u,.32f,y,.736f,{0xe9c137,Steel});
    }
    // Preserve the board layout, not guesses at the small type.
    w.select(p,1);
    for(int col=0;col<cols;col++){
        V q=face+u*((col+.5f-cols*.5f)*cell);
        if(col&&rose)w.face(q-u*(cell*.5f)+v*.022f,u,.023f,y,.736f,frame);
        for(int i=0;i<5;++i){
            float h=y+i*.144f+.022f;
            if(!rose&&col&&i==2)
                w.face(q+u*.07f+v*.022f,u,cell-.19f,h,.116f,{0xb54d37,Panels});
            else for(int j:{-1,1})
                w.face(q+u*(j*.218f*cell)+v*.024f,u,cell*(.19f+.038f*((i+j+col+2)%4)),h+.028f,.047f,
                       {i%3==1?0x425779u:0x77716cu,Panels});
        }
    }
}

inline void plazaReveal(World& w,ApronRow row,V a,V u,float span,float bottom,float top){
    const bool rose=row.id==116,stepped=row.id==80||row.id==78,north=row.id==93||row.id==85;
    const V v=-u.left(),p=a+u*row.centre;
    const float y=w.ground(p),head=y+(row.id==80?3.46f:row.id==78?2.52f:rose?3.04f:2.98f);
    const float lo=row.edge(row.garage(),span)-row.centre;
    const float hi=row.edge(row.garage()+1,span)-row.centre;
    const float cap=max(top,head+1.31f);
    const V face=p+v*.245f,band=face+u*((hi+lo)*.5f);
    const Paint stone(stepped?(row.id==80?0x67696fu:0x514e50u):
                      north?(row.id==93?0xe1ded5u:0xc9b8a6u):rose?0xc69282u:0x958e80u,
                      north?Panels:Granite);
    w.select(p);
    // End the view in shadow. No new floor, threshold blocker or gate.
    // Both cuts cross the wall at a slight angle. Continue the line
    // from the grate to the jambs for the length of the visible return.
    const float skew=stepped?(row.id==80?.0512f:.0594f):north?(row.id==93?.0645f:.0453f):(rose?.0485f:.0462f);
    const V run=(u.left()+u*skew)*3.595f;
    V rear=face+run;
    w.face(rear,u,2*row.half,bottom,head-bottom,{0x11141b,Plain});
    V end=u*row.half;
    w.quad({face-end,head},{face+end,head},{rear+end,head},{rear-end,head},{0x39383a,Panels});
    mounted(w,band-v*.115f,u,hi-lo,.23f,head,cap-head,stone,Fit::OnSill);
    if(rose){
        // Carry the pink spandrel over the two small shops to the lobby.
        const float start=row.edge(1,span),length=row.edge(4,span)-start;
        V centre=a+u*(start+length*.5f);
        const float sill=w.ground(centre)+4.18f;
        if(cap>sill)mounted(w,centre+v*.064f,u,length,.107f,sill,cap-sill,stone);
        for(float h=head+1.49f;h<cap;h+=.69f)
            w.face(band+v*.014f,u,hi-lo,h,.017f,{0x966f66,Plain});
    }
    for(float side:{-1.f,1.f}){
        float width=(side>0?hi:-lo)-row.half;
        V jamb=face+end*side,mid=jamb+u*(side*width*.5f);
        // The inner pair of piers has large matte courses. Keep the
        // corrugated finish elsewhere on the two buildings.
        const bool inner=north&&(side>0)==(row.id==85);
        w.face(mid,u,width,bottom,head-bottom,inner?
               Paint(row.id==85?0xc9c4bcu:0xdedbda,Plain):stone);
        const bool plant=row.id==80&&side<0;
        if(plant){
            passageSide(w,jamb,run,y,head,bottom);
            w.select(p);
        }
        for(int i=0;i<(plant?2:4);i++){
            if(stepped&&i==0&&(side<0)==(row.id==80)){
                passageLining(w,jamb,run,y,bottom,head,row.id==80);
                w.select(p);
                continue;
            }
            if(north&&side<0&&i==0){
                departure::northReveal(w,jamb,run,y,bottom,head,row.id==93);
                w.select(p);
                continue;
            }
            constexpr uint32_t tones[]={0x9c9284,0x6d655a,0x423e3b,0x242328};
            w.face(jamb+run*((i+.5f)*.25f),-run.unit()*side,run.len()*.25f,bottom,head-bottom,{tones[i],Panels});
        }
        for(int i=1;i<=4;i++)
            w.face(mid+v*.011f,u,width,y+i*.63f,.013f,{rose?0x966f66u:0x615f5eu,Plain});
        if(north||stepped)continue;
        // Keep the edge guards on the masonry side of the clear width.
        V edge=jamb+u*(side*.104f)+v*.035f;
        mounted(w,edge,u,.176f,.055f,y+.025f,rose?.69f:.75f,{0xe7b320,Steel});
        if(rose)for(int i=0;i<4;i++)
            w.face(edge+v*.043f,u,.177f,y+.04f+i*.172f,.082f,{0x222325,Steel});
    }
    if(stepped)passageTrim(w,face,u,run,y,head,cap,row);
    else if(north){
        for(float h=head+1.27f;h<cap;h+=.73f)
            w.face(band+v*.012f,u,hi-lo,h,.014f,{0x8d8682,Plain});
        for(int i=1;i<5;i++)
            w.face(band+v*.013f+u*((hi-lo)*(.2f*i-.5f)),u,.011f,head,cap-head,{0x999191,Plain});
        northLintel(w,p,u,y,head,row.id==93,row.half);
        if(row.id==85){
            lohasReturn(w,a+u*span,u);
            lohasConnections(w,a+u*span,u);
            lohasPlant(w,a+u*row.edge(2,span),u);
        }
    }
    else{
        plazaDirectory(w,p,u,head,rose);
        plazaJambHardware(w,face,u,y,row.half,rose);
        pierWear({w,face,u,y},row.half,rose);
        if(rose){
            plazaMarker({w,face,u,y},row.half);
            const V corner=a+u*span;
            const V along=(w.find(row.id).pts.front()-corner).unit();
            iPlazaPipes(w,corner,along,w.ground(corner));
            serviceCorner(w,{corner,along});
        }
    }
}

// Only the attached trim. The right-hand shop does not extend onto
// the paving or the neighbouring passage beside City Plus.
inline void plazaShop(World& w,V q,V u,float width,float y,bool fish,bool porridge){
    const V v=-u.left();
    const float span=width-.34f;
    const V mid=q+u*.083f,back=mid+v*.35f,lip=mid+v*(fish?1.33f:1.07f);
    const V d=u*(span*.5f);
    Paint panel(fish?0xe6e4dfu:porridge?0x254d2eu:0x8caa37u,Panels);
    Paint cloth(fish?0x2664bcu:porridge?0x882d34u:0x216549u,Sunshade);
    w.select(q);
    mounted(w,mid+v*.177f,u,span,.31f,y+3.06f,1.29f,panel);
    if(fish||porridge)
        plaque(w,mid+v*.359f,u,span-.17f,y+3.25f,.91f,fish?GigaFish:Bonjuk);
    const float lipY=y+(fish?leaders::blueLift({w,q,u,y},width):0.f);
    w.quad({back-d,y+3.09f},{lip-d,lipY+2.72f},{lip+d,lipY+2.72f},{back+d,y+3.09f},cloth);
    w.face(lip,u,span,lipY+2.55f,.17f,cloth);
    w.face(lip+v*.013f,u,span,lipY+2.689f,.026f,{0xe2ddd3,Steel});
    if(fish){
        // Window-side refrigerated case, kept outside the left door leaf.
        V cabinet=q+u*.967f+v*.42f;
        constexpr Paint rail(0xb9c9cd,Steel);
        mounted(w,cabinet,u,1.43f,.40f,y-.02f,.67f,{0xd7d6cf,Panels});
        mounted(w,cabinet,u,1.39f,.38f,y+.65f,.36f,{0x23607c,Glass});
        for(float h:{.63f,1.01f})mounted(w,cabinet,u,1.44f,.414f,y+h,.043f,rail);
        fishCabinet(w,cabinet,u,y);
        w.select(q,1);
    }
    for(float side:{-1.f,1.f}){
        V a=back+d*side,b=lip+d*side;
        w.tri({a,y+3.09f},{b,lipY+2.72f},{a,lipY+2.72f},cloth);
        w.pole({a,y+2.46f},{b,lipY+2.70f},.018f,{0x505359,Steel},5);
    }
}
}
