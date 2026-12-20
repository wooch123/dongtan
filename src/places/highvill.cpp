#include "south.hpp"
#include "elevations.hpp"
#include "trim.hpp"

namespace village::places {
namespace {
constexpr Paint sash(0x515c60,Steel),lip(0xa2abad,Steel),stone(0x9b9385,Granite);
constexpr Paint sill(0x363c41,Panels),lamp(0xffda9d,Illuminated);
}

// NN2: the common opening is behind the address pier. Keep the glazing
// and its stop at the rear, with continuous returns up to the canopy.
void highvillReveal(World& w,V q,V u,const Front& f,float bottom,float top){
    V v=-u.left(),p=q+u*((f.left+f.right)*.5f);
    const float span=f.right-f.left,y=w.ground(q)+.036f,head=y+3.05f;
    const float depth=highvillDepth;
    w.select(q);
    w.face(p-v*depth,u,span,bottom,top-bottom,sill);
    w.face(p,u,span,head,top-head,sill);
    w.box(p-v*(depth*.5f),u,span,depth+.16f,y-.17f,.186f,stone);
    // The three visible stone edges belong to the building. Compress
    // their rise to the existing sill, without changing walk height.
    for(int i=0;i<3;++i){
        V step=p+v*(.19f+.22f*i);
        float tread=y+.051f-.014f*i;
        w.box(step,u,span-.19f,.22f,tread-.063f,.063f,stone);
        w.face(step+v*.113f,u,span-.19f,tread-.021f,.021f,sill);
        w.box(step+v*.079f,u,span-.19f,.043f,tread,.004f,sash);
    }
    w.box(p-v*(depth*.5f-.06f),u,span,depth+.12f,head,.09f,sash);
    for(float side:{-1.f,1.f}){
        V edge=p+u*(side*span*.5f);
        w.block(edge+v*.26f,edge-v*depth,.10f);
        w.face(edge-v*(depth*.5f),v*side,depth,bottom,head-bottom,{0x746e65,Granite});
        V lining=edge-v*(depth*.5f-.102f);
        mounted(w,lining,v*side,depth+.204f,.169f,y,.24f,sill);
        mounted(w,lining+v*.633f,v*side,.314f,.194f,y+.24f,2.81f,sash);
        w.select(q,1);
        for(float d:{.32f,.84f})
            mounted(w,edge-v*d,v*side,.044f,.061f,y+.24f,2.81f,lip);
        w.select(q);
    }
    w.select(q,1);
    w.box(p-v*.67f,u,span*.61f,.69f,y+.016f,.018f,sill);
    for(int i=0;i<3;++i)
        w.box(p-v*(.18f+.395f*i),u,span-.29f,.354f,head-.048f,.05f,{0x684f40,Wood});
    w.select(q);
}

// The plan is concave. The register gives areas, not the position of the
// smaller third floor or the upper return. Keep the connected perimeter,
// separating those storeys through the frame and spandrel system.
void highvillWall(World& w,const Elevation& e,V p,V u,float width,float ground){
    const V v=-u.left(),a=p-u*(width*.5f),b=p+u*(width*.5f);
    const int pairs=max(1,int(roundf(width/4.75f)));
    const int panes=width<3.6f?1:pairs*2;
    auto y=[&](int n){return ground+e.slab(n);};
    w.select(p);
    // A whole texture row per storey keeps the night windows aligned.
    for(int n=3;n<=26;++n){
        uint32_t tint=n==3?0x485860u:n<21?0x849196u:0x728189u;
        w.quad({a,y(n)},{b,y(n)},{b,y(n+1)},{a,y(n+1)},
               {tint,Hotel},float(panes),1,0,float(n-3));
    }
    if(width<.48f)return;
    auto strip=[&](float depth,float thickness,float low,float h,Paint mat){
        w.box(p+v*depth,u,width,thickness,low,h,mat);
    };
    strip(.14f,.26f,y(3)-.42f,.54f,stone);
    strip(.12f,.27f,y(4)-.36f,.49f,stone);
    strip(.12f,.31f,y(21)-.34f,.46f,sill);
    strip(.06f,.39f,y(27)-.27f,.95f,stone);
    strip(.07f,.44f,y(27)+.68f,.084f,lip);
    if(width<2.f)return;
    float pitch=width/pairs;
    // Window pairs have painted columns, shallow inner returns and
    // independent outer metal sashes. The podium has a deeper stone reveal.
    for(int i=0;i<=pairs;++i){
        V pt=a+u*clamp(i*pitch,.16f,width-.16f);
        w.box(pt+v*.184f,u,.312f,.436f,y(2),y(4)-y(2),stone);
        mounted(w,pt+v*.113f,u,.313f,.29f,y(4),y(21)-y(4)-.34f,{0xc3bcb0,Panels});
        mounted(w,pt+v*.067f,u,.216f,.19f,y(21),y(27)-y(21),{0xa6a498,Panels});
        if(i==pairs)continue;
        V mid=a+u*((i+.5f)*pitch);
        if(panes>1)mounted(w,mid+v*.062f,u,.083f,.147f,y(3),y(27)-y(3),sash);
        float offset=pitch*(i%2?.19f:-.19f);
        w.box(mid+u*offset+v*.084f,u,pitch*.36f,.12f,y(3)+.47f,1.97f,{0x414d53,Grate});
    }
    w.select(p,1);
    strip(.304f,.086f,y(3)-.49f,.083f,sash);
    strip(.281f,.044f,y(4)-.216f,.034f,lamp);
    for(int n=5;n<=26;++n){
        if(n==21)continue;
        strip(.047f,.114f,y(n)-.225f,.305f,n>21?sill:sash);
        strip(.119f,.065f,y(n)+.046f,.05f,lip);
    }
    for(int i=0;i<pairs;++i){
        V mid=a+u*((i+.5f)*pitch);
        for(float side:{-1.f,1.f}){
            V at=mid+u*(side*(pitch*.5f-.184f));
            w.box(at+v*.087f,u,.056f,.127f,y(4),y(21)-y(4)-.34f,sash);
        }
        float offset=pitch*(i%2?.19f:-.19f);
        for(int j=0;j<6;++j)
            w.box(mid+u*offset+v*.167f,u,pitch*.36f,.072f,y(3)+.57f+j*.344f,.057f,lip);
    }
}

// V18 shows blue ceramic courses under a street counter. Use this material
// on anonymous fixed panes only. No unit number, menu text or street obstacle.
void highvillWindow(World& w,const Front& f,V q,V u,float floor,int bay){
    const V v=-u.left();
    const float width=f.right-f.left;
    if(width<3.1f)return;
    auto at=[&](float x,float d){return q+u*x+v*d;};
    w.select(q,1);
    const float mid=(f.left+f.right)*.5f;
    V hood=at(mid,.583f);
    bool warm=bay%3==1;
    w.box(hood,u,width,.864f,floor+2.94f,.163f,warm?Paint(0x704731,Wood):sash);
    w.box(hood+v*.441f,u,width,.045f,floor+2.954f,.097f,lip);
    w.box(hood,u,width-.19f,.68f,floor+2.922f,.019f,{0x80664c,Wood});
    int lights=max(2,int(width/(warm?1.34f:.93f)));
    for(int i=0;i<lights;++i){
        V pt=hood+u*(width*((i+.5f)/lights-.5f))+v*.13f;
        w.pole({pt,floor+2.895f},{pt,floor+2.925f},.104f,sill,8);
        w.oval({pt,floor+2.896f},.077f,.018f,.077f,lamp,7,3);
    }
    Paint ceramic(warm?0x926e54u:bay%2?0x617c8du:0x72827cu,Panels);
    const bool largerLeft=f.jamb(-1)-f.left>=f.right-f.jamb(1);
    auto pane=[&](float l,float r){
        l+=.079f;r-=.079f;
        float span=r-l;
        if(span<.4f)return;
        float x=(l+r)*.5f;
        w.box(at(x,.204f),u,span,.082f,floor+.107f,.57f,ceramic);
        w.box(at(x,.199f),u,span,.129f,floor+.677f,.068f,lip);
        w.box(at(x,.221f),u,span,.063f,floor+.758f,.032f,sash);
        w.select(q,2);
        for(int k=1;k<5;++k)
            w.face(at(x,.248f),u,span,floor+.107f+.114f*k,.009f,{0xb2b1a9,Plain});
        int tiles=max(1,int(span/.219f));
        for(int j=1;j<tiles;++j)
            w.face(at(l+span*j/tiles,.248f),u,.008f,floor+.107f,.57f,{0xb2b1a9,Plain});
        // Keep a clear view into the smaller pane. Alternate the wider
        // display between a backlit panel and a shallow set of prints.
        if(span>1.22f&&(x<f.centre)==largerLeft&&warm){
            int count=clamp(int(span/.67f),2,4);
            for(int j=0;j<count;++j){
                float offset=span*((j+.5f)/count-.5f);
                V atPrint=at(x+offset,.207f);
                float base=floor+1.14f+(j%2)*.092f;
                w.box(atPrint,u,.42f,.034f,base,.56f,{0x5d4738,Wood});
                w.face(atPrint+v*.02f,u,.38f,base+.02f,.52f,{0xe7dac1,Plain});
                w.face(atPrint+v*.023f,u,.32f,base+.134f,.354f,
                       {j%2?0x8c5544u:0x546568u,Plain});
                w.box(atPrint,u,.012f,.015f,base+.56f,floor+2.88f-base-.56f,lip);
            }
        }else if(span>1.22f&&(x<f.centre)==largerLeft){
            float centre=x<f.centre?l+.421f:r-.421f;
            V board=at(centre,.206f);
            w.box(board,u,.761f,.062f,floor+.84f,.895f,sash);
            w.face(board+v*.034f,u,.697f,floor+.876f,.824f,{0xd8c9a8,Plain});
            for(int j=0;j<3;++j){
                float y=floor+.949f+j*.249f;
                w.face(board+v*.036f-u*.17f,u,.207f,y,.172f,
                       {j==0?0xa16c43u:j==1?0x8d4630u:0x5a7657u,Plain});
                for(int k=0;k<3;++k)
                    w.face(board+v*.036f+u*.122f,u,k?.224f:.31f,y+.033f+k*.043f,.017f,sash);
            }
            w.box(board+v*.026f,u,.732f,.049f,floor+1.701f,.026f,lamp);
        }
        w.select(q,1);
    };
    pane(f.left,f.jamb(-1));
    pane(f.jamb(1),f.right);
}
}
