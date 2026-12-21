#pragma once
#include "jiseong.hpp"
#include "passage_fittings.hpp"

namespace village::places {
// Looking south from the street. The numeric panels are transcribed
// markings, not a floor or tenant assignment. Nothing spans the gap.
inline void passageTrim(World& w,V face,V u,V run,float y,float head,float cap,const ApronRow& row){
    const bool high=row.id==80;
    const V v=-u.left(),axis=run.unit();
    const Paint dark(0x21222b,Steel),gold(0xefd553,Steel),blue(0xb3d8ec,Steel);
    if(high){
        const V post=face-u*(row.half+.26f)+v*.11f;
        mounted(w,post,u,.49f,.171f,y+.84f,2.42f,dark);
        jisCrop(w,post+v*.108f,u,y+2.64f,.43f,.49f,CielP,96,32);
        for(float h:{.998f,1.085f,2.48f})
            w.face(post+v*.101f,u,.32f,y+h,.019f,{0xc4c4bf,Steel});
        // Louvres above the higher opening and a shallow header.
        mounted(w,face+v*.045f,u,2*row.half+.06f,.084f,head+.025f,.302f,{0x97969a,Panels});
        w.face(face+v*.013f,u,2*row.half-.03f,head+.34f,.57f,dark);
        for(int i=0;i<4;i++)
            mounted(w,face+v*.073f,u,2*row.half,.106f,head+.375f+i*.139f,.047f,{0x525459,Steel});
    }else{
        // The lower lintel leaves a strip of glazing over the signs.
        // Stop under the existing upper facade, even on sloping ground.
        float sill=head+1.61f,height=cap-sill-.18f;
        if(height>.44f){
            const V window=face+v*.039f;
            mounted(w,window,u,3.18f,.064f,sill,height,{0x334549,Glass});
            for(float x:{-1.55f,-.56f,.52f,1.55f})
                mounted(w,window+v*.047f+u*x,u,.06f,.04f,sill,height,{0x788083,Steel});
            for(float h:{sill-.071f,cap-.18f})
                mounted(w,face+v*.048f,u,3.24f,.093f,h,.071f,{0x989796,Panels});
        }
        const V top=face+v*.124f;
        mounted(w,top,u,3.20f,.224f,head+.046f,.48f,{0xa49c8b,Panels});
        for(int i=0;i<2;i++){
            float h=head+.555f+i*.486f;
            mounted(w,top,u,3.21f,.232f,h,.46f,i?dark:gold);
            jisCrop(w,top+v*.139f+u*1.256f,u,h+.028f,.566f,.399f,i?GreenFive:GreenFour,96,32);
        }
        const V blade=face+u*(row.half+.414f)+v*.13f;
        mounted(w,blade,u,.637f,.222f,y+1.35f,2.12f,blue);
        jisCrop(w,blade+v*.134f,u,y+2.967f,.556f,.41f,GreenThree,96,32);
        for(float s:{-1.f,1.f})
            w.face(blade+u*(s*.128f)+v*.132f,u,.112f,y+1.55f,1.26f,s>0?gold:Paint(0x426781,Steel));
    }
    passageWiring(w,face,u,y,row.half,high);
    passagePier(w,face,u,y,row.half,high);
    // Alternating edge paint stays on the INSIDE of the returns. Never
    // place a kerb across the apron, duplicate its grille, or infer a ramp.
    for(float side:{-1.f,1.f}){
        V foot=face+u*(side*row.half)+axis*.32f;
        for(int i=0;i<6;i++){
            V q=foot+axis*(.375f*(i+.5f))-u*(side*.024f);
            w.face(q,-axis*side,.375f,w.ground(q)+.03f,.149f,i%2?dark:Paint(0xe1ad35,Steel));
        }
    }
}

inline void passageShop(World& w,V q,V u,float bay,float y,bool high){
    const V v=-u.left(),mid=q+u*.085f;
    const Paint trim(high?0x343337u:0x52362cu,high?Steel:Wood);
    w.select(q);
    mounted(w,mid+v*.16f,u,bay-.32f,.295f,y+3.11f,1.45f,trim);
    // The restaurant sign changed between June and September. Keep
    // the yellow canopy and the adjacent timber frontage anonymous.
    const V sill=mid+v*.332f,lip=sill+v*(high?.83f:.545f),d=u*(bay*.5f-.185f);
    const Paint fabric(high?0xe9bd33u:0xb69a88u,Sunshade);
    if(high){
        w.quad({sill-d,y+3.128f},{lip-d,y+2.835f},{lip+d,y+2.835f},{sill+d,y+3.128f},fabric);
        w.face(lip,u,d.len()*2,y+2.713f,.122f,fabric);
    }else foldedAwning(w,mid,u,d.len(),y);
    for(float side:{-1.f,1.f}){
        w.tri({sill+d*side,y+3.128f},{sill+d*side,y+2.835f},{lip+d*side,y+2.835f},fabric);
        mounted(w,mid+d*side+v*.219f,u,.112f,.13f,y-.22f,3.34f,trim);
    }
    if(!high){
        for(int i=0;i<5;i++)
            w.face(sill,u,bay-.4f,y+3.23f+.115f*i,.039f,{0x2e221e,Wood});
        const V sign=sill+v*.111f;
        mounted(w,sign,u,1.16f,.183f,y+3.17f,.543f,{0x2c2626,Steel});
        jisCrop(w,sign+v*.114f,u,y+3.218f,1.08f,.442f,GreenBar,72,80);
    }
}
}
