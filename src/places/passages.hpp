#pragma once
#include "jiseong.hpp"
#include "passage_fittings.hpp"
#include "exit_alert.hpp"

namespace village::places {
// Two wall-mounted units, not the post-mounted pair at 85/93.
// Both faces read downwards. The side face looks into its own passage.
inline void passageAlert(World& w,V face,V u,float y,float half,bool high){
    using services::Wall;
    const float side=high?-1.f:1.f;
    const V v=-u.left(),jamb=face+u*(side*half);
    const float x=high?-.26f:.416f,depth=high?.271f:.093f;
    const float h=high?1.239f:.382f;
    const V p=jamb+u*x+v*depth;
    const Paint frame(high?0xc9c5bcu:0xa29c92u,Steel),trim(0x443e3d,Steel);
    const float base=y+h;
    w.select(face,1);
    w.box(p,u,.19f,.156f,base,.768f,frame);
    w.box(p,u,.157f,.134f,base+.766f,.027f,trim);
    w.pole({p,base+.793f},{p,base+.863f},.058f,{0x931f29,CarPaint},9);
    w.pole({p,base+.862f},{p,base+.881f},.054f,{0xb04037,Steel},9);
    for(V axis:{u,v*side}){
        const bool front=dot(axis,u)>.5f;
        Wall panel{w,p-axis.left()*(front?.083f:.100f),axis,base};
        panel.plate(0,0,.019f,front?.16f:.147f,.732f,{high?0x222e75u:0x262345u,Plain});
        w.select(face,2);
        departure::warningText({w,panel.at(0,.007f),axis,base},.731f);
        w.select(face,1);
    }
    // Exposed tail along the mounting edge and a few rubbed patches.
    // Do not extend the conduit through the bin space to the ground.
    w.select(face,2);
    Wall s{w,p,u,base};
    services::pipe(w,{s.pt(side*.069f,-.043f,.029f),s.pt(side*.087f,-.051f,-.029f),
                      s.pt(side*.117f,-.065f,-.083f),s.pt(side*.121f,-.073f,-.142f)},.009f,trim,6);
    s.plate(side*.079f,.084f,.061f,.009f,.039f,{0x716d68,Steel});
    Wall pier{w,jamb,u,y};
    for(int i=0;i<4;++i)
        pier.plate(side*(.026f+.014f*(i%2)),.017f,.25f+i*.091f,.026f,.04f+.009f*i,
                   {i%2?0x807976u:0x625c5du,Granite});
    w.select(face);
}

// Only the visible first wall panel. Leave the existing splay and paint
// line in place. The recess ends before the cooler on the high side.
inline void passageLining(World& w,V jamb,V run,float y,float bottom,float head,bool high){
    const float len=run.len()*.25f;
    const V dir=run.unit()*(high?1.f:-1.f),mid=jamb+run*.125f;
    const float cut=high?2.18f:1.92f;
    const Paint seam(0x343438,Panels);
    services::Wall s{w,mid,dir,y};
    s.plate(0,0,cut,len,head-y-cut,{0x9c9284,Panels});
    s.plate(0,0,bottom-y,len,y+.235f-bottom,seam);
    s.plate(0,-.038f,.235f,len,cut-.235f,seam);
    for(float side:{-1.f,1.f})
        w.face(s.at(side*len*.5f,-.019f),dir.left()*side,.038f,y+.235f,cut-.235f,seam);
    for(float h:{.235f,cut})
        w.quad(s.pt(-len*.5f,0,h),s.pt(len*.5f,0,h),s.pt(len*.5f,-.038f,h),s.pt(-len*.5f,-.038f,h),seam);
    if(high){
        for(int i=0;i<3;++i)
            s.plate(0,-.027f,.239f+.647f*i,len-.006f,.638f,{i==2?0x56555cu:0x64646au,Granite});
    }else{
        s.plate(.309f,-.027f,.239f,len-.618f,1.676f,{0x6c6969,Granite});
        s.plate(-.14f,-.023f,.395f,.602f,1.067f,{0x777977,Steel});
        s.plate(-.14f,-.018f,1.479f,.602f,.23f,{0x193637,Steel});
        w.select(jamb,2);
        s.plate(-.15f,-.012f,.398f,.009f,1.06f,seam);
        s.plate(.062f,-.012f,1.316f,.07f,.076f,{0xcfb45f,Steel});
        s.plate(.12f,-.009f,1.276f,.029f,.08f,seam);
    }
    w.select(jamb,2);
    s.plate(high?-.353f:.395f,-.013f,.264f,.055f,.082f,{0x716b6c,Granite});
}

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
    passageAlert(w,face,u,y,row.half,high);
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

// Restaurant to the right of the tall passage. The three upright boards
// persist in both seasons. Fit them between the return and the door mat.
inline void dinerRail(World& w,V q,V u){
    using namespace services;
    const Wall s{w,q,u,w.ground(q)};
    const Paint timber(0x694736,Wood),ink(0x22252c,Steel),paper(0xe5e0d3,Plain);
    w.select(q);
    w.box(s.at(-1.216f,.423f),u,1.032f,.192f,s.level-.128f,.474f,timber);
    s.panel(-1.216f,.431f,.333f,1.05f,.199f,.042f,{0x45362e,Wood});
    // The near case is behind the boards. The fan on the inside of
    // the drive is separate and remains on its existing return.
    s.panel(-1.404f,.383f,.374f,.59f,.152f,1.248f,{0xbcbcb4,Steel});
    s.panel(-1.404f,.383f,1.618f,.604f,.168f,.029f,{0x898a84,Steel});
    w.select(q,1);
    s.plate(-1.405f,.467f,1.06f,.49f,.496f,{0x565d5b,Grate});
    for(float h:{.521f,.742f,1.114f})
        s.panel(-1.214f,.484f,h,.976f,.026f,.029f,ink);
    for(int i=0;i<4;++i){
        const float x=-1.701f+i*.324f;
        s.panel(x,.502f,.367f,.036f,.046f,1.206f,ink);
        s.panel(x,.506f,1.572f,.044f,.049f,.074f,{0xe1c68b,Plain});
        if(i==3)break;
        const float cx=x+.162f;
        s.panel(cx,.51f,.632f,.261f,.029f,.873f,ink);
        s.plate(cx,.532f,.653f,.232f,.832f,paper);
        w.select(q,2);
        // Schematic colour and line groups only, no copied menu or prices.
        for(int j=0;j<4;++j){
            float h=.734f+.178f*j;
            disc(s,cx-.048f,.539f,h,.049f,{(i+j)%2?0x95504au:0xac744au,Plain},8);
            for(int r=0;r<2;++r)
                s.plate(cx+.054f,.539f,h+r*.024f,r?.054f:.08f,.009f,{0x655357,Plain});
        }
        w.select(q,1);
    }
    w.select(q,2);
    for(int k=1;k<9;++k)s.plate(-1.732f+k*.1147f,.525f,.018f,.008f,.313f,{0x433026,Wood});
    w.block(s.at(-1.678f,.466f),s.at(-.754f,.466f),.073f);
    w.select(q);
}

// North face of 80. The red casting stands at the timber end. In the
// winter oblique the short yellow bend is behind it, not on its crown.
inline void dinerHydrant(World& w,V q,V u){
    using namespace services;
    const V v=-u.left(),foot=q-u*1.815f+v*.550f,back=q-u*1.855f+v*.335f;
    const Wall h{w,foot,u,w.ground(foot)+.032f};
    const Wall elbow{w,back,u,w.ground(back)};
    constexpr Paint red(0xb42b2b,Steel),lip(0x802324,Steel),brass(0xc7a56b,Metal);
    constexpr Paint worn(0xb4aaa0,Steel),yellow(0xd2a342,Steel);
    w.select(q);
    // Carry the foot into the support, leaving the flange above the cap.
    w.pole(h.pt(0,0,-.067f),h.pt(0,0,.012f),.071f,lip,12);
    w.pole(h.pt(0,0,.012f),h.pt(0,0,.026f),.071f,red,12,.70f);
    w.pole(h.pt(0,0,.025f),h.pt(0,0,.520f),.050f,red,12);
    w.pole(h.pt(0,0,.518f),h.pt(0,0,.564f),.051f,lip,12,.46f);
    h.panel(0,0,.562f,.042f,.042f,.039f,red);
    // Opposed short outlets clear the first upright at the rail end.
    w.pole(h.pt(-.092f,0,.422f),h.pt(.092f,0,.422f),.031f,brass,10);
    for(float side:{-1.f,1.f})
        disc({w,foot+u*(side*.092f),v*(-side),h.level},0,0,.422f,.031f,worn,10);
    pipe(w,{elbow.pt(0,0,-.046f),elbow.pt(0,0,.636f),elbow.pt(0,.006f,.667f),
            elbow.pt(0,.024f,.694f),elbow.pt(0,.051f,.712f),elbow.pt(0,.082f,.718f),
            elbow.pt(0,.142f,.718f)},.035f,yellow,9);
    w.pole(elbow.pt(0,.115f,.718f),elbow.pt(0,.152f,.718f),.043f,lip,10);
    disc(elbow,0,.152f,.718f,.043f,red,10);
    w.select(q,1);
    for(float y:{.061f,.345f,.489f}){
        w.pole(h.pt(0,0,y-.003f),h.pt(0,0,y),.049f,red,12,.059f/.049f);
        w.pole(h.pt(0,0,y),h.pt(0,0,y+.023f),.059f,lip,12);
        w.pole(h.pt(0,0,y+.023f),h.pt(0,0,y+.026f),.059f,red,12,.049f/.059f);
    }
    for(float side:{-1.f,1.f})
        w.pole(h.pt(side*.054f,0,.422f),h.pt(side*.07f,0,.422f),.039f,worn,8);
    w.select(q,2);
    for(int i=0;i<6;++i){
        float a=(i+.5f)*pi/3;
        h.panel(.060f*cosf(a),.060f*sinf(a),.016f,.010f,.010f,.011f,worn);
    }
    h.plate(0,.051f,.165f,.022f,.091f,{0xd3bfa5,Steel});
    for(float y:{.070f,.355f,.5f})h.plate(-.009f,.060f,y,.012f,.005f,worn);
    w.block(foot,foot,.105f);
    w.block(back,back+v*.152f,.058f);
    w.select(q);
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
        dinerRail(w,q,u);
        dinerHydrant(w,q,u);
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
