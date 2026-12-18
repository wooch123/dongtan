#include "south.hpp"

namespace village::places {
namespace {
constexpr Paint orange(0xe55319,Steel),rib(0xf4661e,Steel),rail(0x596165,Steel),
                dark(0x252d2c,Steel),lamp(0xffdda1,Illuminated),granite(0x936c59,Granite);

void crop(World& w,V p,V u,float width,float y,float h,unsigned art,int x,int top,int dx,int dy){
    V a=p-u*(width*.5f),b=p+u*(width*.5f);
    w.quad({a,y},{b,y},{b,y+h},{a,y+h},{art,Sign},dx/896.f,dy/256.f,x/896.f,1-(top+dy)/256.f);
}

void ribs(World& w,V q,V u,float width,float base,float height){
    V v=-u.left();
    w.select(q);
    w.box(q+v*.203f,u,width,.169f,base,height,orange);
    w.select(q,1);
    for(float y=.045f;y<height-.042f;y+=.132f)
        w.box(q+v*.293f,u,width,.044f,base+y,.063f,rib);
}

// Mount the displays on the fixed panes. Nothing extends past the clearance
// shell of the shop window, even at the outer corners of the cart handles.
void displayRack(World& w,V q,V u,float floor,bool carts){
    V v=-u.left();
    w.select(q,1);
    auto bar=[&](float x,float y,float width,float height,Paint paint){
        w.box(q+u*x+v*.197f,u,width,.039f,floor+y,height,paint);
    };
    if(carts){
        constexpr Paint chrome(0xb1b8b9,Steel),red(0xd92216,Plain);
        // The first basket is visible in full. Only the trailing quarter,
        // caster, frame and red grip recur on the nested carts.
        for(int i=0;i<9;++i){
            float x=1.33f-.264f*i;
            auto point=[&](float dx,float y){return P{q+u*(x+dx)+v*.201f,floor+y};};
            auto edge=[&](float a,float b,float c,float d,Paint paint){
                w.pole(point(a,b),point(c,d),.012f,paint,5);
            };
            float back=i==8?-.69f:-.25f;
            w.box(q+u*(x+back*.5f)+v*.184f,u,-back-.01f,.024f,floor+.51f,.326f,{0x59636a,Grate});
            edge(back,.835f,.013f,.845f,chrome);
            edge(back,.50f,-.119f,.50f,chrome);
            edge(-.135f,.24f,.017f,.92f,chrome);
            edge(-.135f,.24f,back,.24f,rail);
            edge(.017f,.92f,.085f,.96f,chrome);
            w.pole(point(.026f,.95f),point(.169f,.95f),.019f,red,6);
            bar(x-.045f,.545f,.094f,.26f,red);
            w.select(q,2);
            for(int j=1;j<=3;++j)edge(back*j*.25f,.505f,back*j*.25f,.83f,rail);
            edge(-.135f,.24f,-.17f,.113f,rail);
            w.pole(point(-.17f,.116f),point(-.17f,.116f)+P{v,0}*.016f,.068f,dark,8);
            if(i==8){
                edge(back,.835f,back+.09f,.50f,chrome);
                edge(back+.09f,.50f,back,.12f,chrome);
                w.pole(point(back,.116f),point(back,.116f)+P{v,0}*.016f,.068f,dark,8);
            }
            w.select(q,1);
        }
    }else{
        bar(0,.095f,3.21f,.116f,{0x74614a,Wood});
        for(int i=-2;i<=2;++i){
            const int count=i<0?5:i==0?8:i==1?7:5;
            float h=i<0?.293f:.164f;
            for(int j=0;j<count;++j){
                float x=i*.64f+(i>=0?.019f*(j%3-1):0),y=.22f+j*h;
                V p=q+u*x+v*.218f;
                bar(x,y,.618f,h-.009f,{i<0?0xdce4e0u:i==2?0xd89e45u:0xd5b989u,Cloth});
                w.face(p,u,i<0?.592f:.324f,floor+y+.023f,h*.62f,
                       {i<0?0x29508bu:i==2?0xa23f18u:0x915234u,Plain});
                w.select(q,2);
                w.face(p+v*.002f,u,.211f,floor+y+h*.36f,.027f,{0xe7d69d,Plain});
                w.face(p+v*.002f,u,.547f,floor+y+h*.84f,.014f,{i<0?0x4b99cau:0xaf8751u,Plain});
                w.select(q,1);
            }
        }
    }
}

void marketShade(World& w,V q,V u,float width,float y){
    V v=-u.left(),a=q+v*.29f,b=q+v*1.30f,edge=u*(width*.5f);
    w.select(q);
    w.quad({b-edge,y+2.77f},{b+edge,y+2.77f},{a+edge,y+3.19f},{a-edge,y+3.19f},{0x12837d,Cloth});
    w.box(b,u,width,.042f,y+2.60f,.172f,{0x09514d,Cloth});
    w.select(q,1);
    w.box(b+v*.026f,u,width,.025f,y+2.752f,.019f,{0xc4c9b8,Steel});
    w.box(a+v*.22f,u,width-.18f,.087f,y+3.012f,.042f,lamp);
    w.box(a+v*.115f,u,width,.25f,y+3.135f,.095f,rail);
    w.box(a+v*.248f,u,width,.028f,y+3.139f,.029f,{0xc5d8ca,Steel});
    w.box(b+v*.027f,u,width,.02f,y+2.61f,.022f,{0x6b9b91,Cloth});
    w.select(q,2);
    for(int i=0;i<5;++i){
        V offset=u*(width*(i/5.f-.5f));
        w.pole({a+offset,y+3.19f},{b+offset,y+2.77f},.013f,{0x57a19a,Cloth},4);
        if(i==0||i==3){
            V joint=a+offset+v*.42f+u*.14f;
            w.pole({a+offset,y+2.65f},{joint,y+2.83f},.025f,rail,5);
            w.pole({joint,y+2.83f},{b+offset,y+2.74f},.021f,rail,5);
            w.box(joint,u,.082f,.095f,y+2.79f,.091f,dark);
        }
    }
}
}

void marketBay(World& w,const Block& b,const Front& front,V q,V u,float bay,float floor,
               int index,int count,bool entrance,unsigned room){
    V v=-u.left();
    ribs(w,q,u,bay,floor+3.10f,1.72f);
    if(v.z<.88f){
        // Only the east wall has photographic evidence for food panels.
        // Do not turn the other elevations into independent businesses.
        w.select(q);
        w.box(q+v*.126f,u,bay,.18f,floor-.17f,3.27f,orange);
        ribs(w,q,u,bay,floor+.04f,.83f);
        if(v.x>.88f){
            w.select(q,1);
            w.box(q+v*.184f,u,bay,.267f,floor-.176f,.24f,{0x625b53,Granite});
            // Continue the red folded metal trim to both corner returns.
            for(float h:{.83f,3.063f})
                w.box(q+v*.31f,u,bay,.063f,floor+h,.045f,{0x933619,Steel});
            for(int i=0;i<3;++i)
                w.box(q+v*.32f,u,bay,.042f,floor+.22f+i*.245f,.058f,{0xb5361d,Steel});
            if(!index||index==count-1){
                V corner=q+u*((index?1.f:-1.f)*(bay*.5f-.047f));
                w.box(corner+v*.245f,u,.107f,.212f,floor+.065f,4.732f,{0xb73117,Steel});
            }
            const float pitch=bay/3.f;
            for(int j=0;j<3;++j){
                V panel=q+u*((j-1)*pitch);
                w.select(q);
                w.box(panel+v*.208f,u,pitch-.05f,.16f,floor+.86f,2.25f,rib);
                constexpr int panels[]={0,1,2,5,3,4};
                int kind=panels[(index*3+j)%std::size(panels)];
                crop(w,panel+v*.301f,u,pitch-.133f,floor+.945f,2.08f,
                     54+kind/4,kind%4*224+4,164,216,88);
                w.select(q,1);
                for(float side:{-1.f,1.f})
                    w.box(panel+u*((pitch*.5f-.04f)*side)+v*.286f,u,.062f,.092f,floor+.86f,2.22f,rib);
            }
            if(index==count-1){
                V end=q+u*(bay*.205f)+v*.345f;
                w.box(end,u,bay*.565f,.047f,floor+3.19f,1.39f,orange);
                crop(w,end+v*.037f,u,bay*.55f,floor+3.68f,.85f,53,6,75,884,122);
                crop(w,end+v*.037f,u,bay*.54f,floor+3.22f,.37f,53,196,205,504,48);
            }
        }else{
            w.select(q,1);
            w.box(q+v*.228f,u,bay*.49f,.076f,floor+2.03f,.65f,{0x763621,Grate});
        }
        return;
    }
    Front f=front;
    if(!index&&!entrance){
        V board=q+u*(f.left+.745f)+v*.204f;
        f.left+=1.51f;
        w.select(q);
        w.box(board-v*.056f,u,1.51f,.125f,floor-.1f,3.25f,orange);
        w.box(board,u,1.41f,.041f,floor+1.09f,.96f,dark);
        plaque(w,board+v*.032f,u,1.33f,floor+1.73f,.226f,b.address);
        float step=.55f/max(1,int(b.directory.size()));
        for(size_t i=0;i<b.directory.size();++i)
            plaque(w,board+v*.032f,u,1.33f,floor+1.68f-step*(i+1),step-.018f,b.directory[i].label);
    }
    storefront(w,f,q,u,floor,3,room,0x243732,false,0,false,false);
    marketShade(w,q,u,bay,floor);
    if(entrance){
        w.select(q);
        crop(w,q+v*.343f,u,min(6.44f,bay-.12f),floor+3.37f,1.30f,53,6,75,884,122);
        w.select(q,1);
        for(int j=-1;j<=1;++j){
            V foot=q+u*(j*2.36f)+v*.23f,head=foot+v*.48f;
            w.pole({foot,floor+4.69f},{head,floor+4.91f},.026f,rail,5);
            w.box(head,u,.38f,.164f,floor+4.85f,.159f,dark);
            w.box(head-v*.044f,u,.325f,.075f,floor+4.826f,.037f,{0xf2f3d9,Illuminated});
        }
        if(f.width){
            V at=q+u*f.centre;
            w.box(at+v*.15f,u,f.width+.21f,.224f,floor+2.46f,.22f,{0xb5b9ac,Steel});
            w.box(at+v*.267f,u,.234f,.064f,floor+2.48f,.076f,dark);
            w.box(at+v*.299f,u,.046f,.012f,floor+2.50f,.017f,{0x76eabe,Illuminated});
            for(float side:{-1.f,1.f}){
                V stile=at+u*(side*f.width*.5f);
                w.box(stile+v*.16f,u,.068f,.184f,floor,2.46f,{0xc7caca,Steel});
                w.box(stile-u*(side*.043f)+v*.075f,u,.019f,.045f,floor+.08f,2.34f,dark);
            }
        }
        w.light({q+v*.95f,floor+2.72f},6.4f,5.f,{1,.86f,.68f});
        w.select(q,2);
        if(f.width)for(float side:{-1.f,1.f}){
            V sticker=q+u*(f.centre+side*f.width*.25f)+v*.052f;
            w.face(sticker,u,.402f,floor+1.36f,.39f,{0xf5e8de,Plain});
            crop(w,sticker+v*.005f,u,.34f,floor+1.39f,.33f,53,54,82,113,107);
        }
    }else{
        float mid=(f.left+f.right)*.5f;
        displayRack(w,q+u*(mid+(index?-.6f:.55f)),u,floor,index>count/2);
        w.select(q,1);
        for(int i=0;i<3;++i){
            float x=mid+(i-1)*.63f;
            V at=q+u*x+v*.19f;
            w.face(at,u,.545f,floor+1.78f,.48f,{0xefe7d1,Plain});
            w.face(at+v*.008f,u,.538f,floor+2.15f,.106f,{0xb22f16,Plain});
            crop(w,at+v*.01f,u,.473f,floor+1.82f,.29f,54,i*224+4,164,216,88);
        }
    }
}

void primeFascia(World& w,V p,V u,float span,float floor,int art){
    V v=-u.left();
    Paint trim(art==54?0x3c2a24u:art==55?0xe1d5c1u:0x80665au,art==54?Wood:Granite);
    w.box(p+v*.209f,u,span,.31f,floor+3.10f,1.406f,trim);
    if(art==21){
        float width=min(4.14f,span*.76f);
        w.box(p+v*.361f,u,width+.04f,.084f,floor+3.276f,1.11f,granite);
        w.face(p+v*.411f,u,width,floor+3.29f,1.08f,{21,Sign});
    }else{
        crop(w,p+v*.39f,u,min(span-.04f,7.68f),floor+3.25f,1.105f,art,6,73,884,80);
    }
    w.select(p,1);
    w.box(p+v*.391f,u,span,.082f,floor+4.423f,.066f,dark);
    w.box(p+v*.379f,u,span,.095f,floor+3.128f,.041f,rail);
    for(float s:{-1.f,1.f}){
        V jamb=p+u*(s*(span*.5f-.086f));
        w.box(jamb+v*.112f,u,.16f,.21f,floor-.055f,3.169f,granite);
        for(int j=0;j<=5;++j)
            w.box(jamb+v*.219f,u,.158f,.01f,floor+.51f*j,.013f,rail);
    }
    if(art==54){
        // Keep the illustrated transom on the fixed panes below the valance.
        for(int j=0;j<6;++j){
            float pitch=(span*.5f-1.36f)/3;
            V panel=p+u*((j<3?-1.f:1.f)*(1.13f+(j%3+.5f)*pitch))+v*.246f;
            w.box(panel,u,pitch,.044f,floor+2.145f,.361f,dark);
            int cell=j==0||j==2?1:j==4?0:6;
            crop(w,panel+v*.026f,u,pitch-.032f,floor+2.182f,.292f,
                 54+cell/4,4+224*(cell%4),164,216,88);
        }
        for(int j=0;j<3;++j){
            V at=p+u*((j-1)*span*.364f)+v*.43f;
            w.pole({at,floor+4.45f},{at+v*.291f,floor+4.56f},.016f,rail,5);
            w.box(at+v*.29f,u,.338f,.104f,floor+4.492f,.086f,dark);
            w.box(at+v*.277f,u,.296f,.092f,floor+4.478f,.016f,lamp);
        }
        // Paired menu boards and safety strip on the fixed panes only.
        for(float s:{-1.f,1.f}){
            V glass=p+u*(s*span*.327f);
            w.box(glass+v*.197f,u,span*.32f,.027f,floor+1.04f,.11f,{0xd2cfbd,Plain});
            w.box(glass+v*.193f,u,span*.32f,.034f,floor+1.16f,.026f,{0xa8251e,Steel});
            for(int j=0;j<2;++j){
                V card=glass+u*((j-.5f)*.66f);
                w.box(card+v*.205f,u,.646f,.039f,floor+1.31f,.76f,{0xd9d3bd,Plain});
                crop(w,card+v*.231f,u,.574f,floor+1.59f,.41f,55,452,164,216,88);
                w.face(card+v*.231f,u,.49f,floor+1.42f,.068f,{0x93261c,Plain});
            }
        }
    }else if(art==55){
        w.box(p+v*.186f,u,span,.055f,floor+.17f,.43f,{0x644334,Wood});
        V edge=u*(span*.493f),a=p+v*.31f,b=p+v*.98f;
        w.quad({b-edge,floor+2.84f},{b+edge,floor+2.84f},
               {a+edge,floor+3.11f},{a-edge,floor+3.11f},{0x60443a,Cloth});
        w.box(b,u,span*.986f,.035f,floor+2.68f,.168f,{0x48332c,Cloth});
        w.box(b+v*.022f,u,span*.986f,.011f,floor+2.813f,.013f,{0xc3ab89,Steel});
        for(int i=0;i<4;++i){
            V at=p+u*((i-1.5f)*span*.236f);
            w.box(at+v*.413f,u,.233f,.18f,floor+4.39f,.104f,dark);
            w.face(at+v*.516f,u,.175f,floor+4.399f,.063f,lamp);
        }
    }else if(art==21){
        V screen=p-u*(span*.266f)+v*.185f;
        w.box(screen,u,span*.37f,.035f,floor+.26f,2.18f,{0xc6d0c8,Plain});
        for(int j=0;j<5;++j){
            V at=screen+u*((j%2-.5f)*.43f)+v*.022f;
            w.face(at,u,.27f,floor+.51f+.384f*j,.041f,{j%2?0x8172a9u:0x7bad65u,Plain});
        }
        V end=p+u*(span*.5f-.08f);
        w.box(end+v*.239f,u,.204f,.146f,floor+.012f,4.47f,granite);
        w.box(end+v*.323f,u,.063f,.056f,floor+.12f,4.31f,rail);
        w.box(end+v*.356f,u,.039f,.018f,floor+3.31f,.958f,{0xa2d966,Illuminated});
    }
}

void southWindow(World& w,const Front& f,V q,V u,float floor,unsigned variant){
    // Anonymous interiors: woven blinds, brass shopfront, fluted wood or
    // stainless kitchen vents. No text or addresses inferred from the style.
    arcade(w,f,q,u,floor,-1,variant,(variant>>2)&1);
    V v=-u.left();
    const bool left=f.centre>0;
    float a=left?f.left:f.jamb(1),b=left?f.jamb(-1):f.right;
    if(!f.width){a=f.left;b=f.right;}
    if(b-a<1.5f)return;
    float width=b-a-.14f;
    V p=q+u*((a+b)*.5f);
    w.select(q,2);
    auto strip=[&](float y,float height,Paint m){
        w.box(p+v*.192f,u,width,.042f,floor+y,height,m);
    };
    switch((variant/5)%4){
    case 0:
        strip(1.84f,.58f,{0xcdbaa1,Cloth});
        strip(1.81f,.042f,rail);
        for(int i=1;i<=4;++i)strip(.35f+i*.17f,.024f,{0x939e95,Plain});
        break;
    case 1:
        strip(.16f,.51f,{0x684432,Wood});
        strip(.68f,.041f,{0xc29d70,Steel});
        for(int i=-1;i<=1;++i){
            V at=p+u*(i*width*.29f)+v*.19f;
            w.face(at,u,width*.25f,floor+1.46f,.47f,{i?0x884035u:0xd5cabau,Cloth});
        }
        break;
    case 2:{
        strip(.17f,.31f,{0x9a9a8b,Steel});
        V pipe=q+u*(f.left-.151f)+v*.23f;
        w.pole({pipe,floor+.28f},{pipe,floor+3.02f},.054f,rail,7);
        for(float h:{.42f,1.9f})w.pole({pipe,floor+h},{pipe,floor+h+.04f},.063f,dark,7);
        break;
    }
    default:
        strip(.78f,.168f,{0xbbc9bf,Plain});
        strip(1.f,.032f,{0xb39362,Steel});
        strip(2.16f,.19f,{0x535957,Grate});
        break;
    }
}
}
