#include "../draw.hpp"
#include "south.hpp"
#include "elevations.hpp"

namespace village::places {
namespace {
// Headers share the existing sign atlas. No new textures, samplers or lights.
struct Print {const wchar_t* text; uint32_t paper,ink;};
constexpr Print prints[]={
    {L"후  대  화  로",0xf4eee0,0x302923},{L"남광장 공인중개사",0x154b91,0xffde43},
    {L"고기의즐거움",0xfff9ec,0x1b1817},{L"B R U N C H   B E A N",0xf8f7f1,0x252424},
    {L"타마시헤어",0xfaf6e9,0x997438},{L"상 품 권",0x20578b,0xf6f7ee},
    {L"노랑통닭",0xfac644,0x31251f},{L"PORT CAN COFFEE",0xf8f5e8,0x233a33},
    {L"24시  뻥튀기공작소",0x128f92,0xf8faf1},{L"메밀소바 & 만두",0xf1eee2,0xa82717},
    {L"S.na 신경화무용학원",0x3a3742,0xf6eee6},{L"4B  미술학원",0x313941,0xffe7cb},
    {L"18",0x114c88,0xffffff},{L"회  ·  세꼬시",0xfcf9eb,0x1f4772},
    {L"대박수산",0x14437b,0xfff6e7},{L"놀부포차",0xa62d26,0xffedd1},
    {L"편 의 점",0xf3f1e2,0x147151},{L"워 터 밸 리",0x302923,0xe3bf72},
    {L"P",0x1e5079,0xfbf8ee},{L"COZY   HOTEL    8F  9F",0x22232d,0xf6dfae},
    {L"교 대 이 층 집    2F",0xe7d9ba,0x242825}
};
static_assert(std::size(prints)==Gyodae-Fire+1);
constexpr Paint iron(0x262929,Steel),chrome(0xb0ada5,Steel),timber(0x78492e,Wood),
                trim(0xc1a679,Steel),gold(0xffdda0,Illuminated);

void board(World& w,V p,V u,float width,float y,float h,Header art){
    const auto& face=prints[art-Fire];
    float factor=art==Number18||art==Parking?1.27f:art==Seafood||art==Pub?4.3f:8.8f;
    float text=min(width-.032f,h*factor);
    if(text<.1f)return;
    V v=-u.left(),side=u*(text*.5f);
    w.box(p-v*.039f,u,width,.078f,y,h,{face.paper,Panels});
    V c=p+v*.006f;
    float du=art==Number18||art==Parking?.104f:art==Seafood||art==Pub?.31f:
             art==Fire||art==Valley||art==Chicken||art==Hair||art==Grill?.37f:
             art==Brunch||art==Cozy||art==Port?.79f:.57f;
    w.quad({c-side,y},{c+side,y},{c+side,y+h},{c-side,y+h},{uint32_t(art),Sign},
           du,58/256.f,.5f-du*.5f,194/256.f);
}

void shade(World& w,V q,V u,float span,float y,uint32_t rgb,bool stripes=false){
    V v=-u.left(),edge=u*(span*.5f);
    V root=q+v*.28f,lip=q+v*1.104f;
    Paint cloth(rgb,Cloth);
    w.quad({lip-edge,y+2.81f},{lip+edge,y+2.81f},{root+edge,y+3.19f},{root-edge,y+3.19f},cloth);
    w.box(lip,u,span,.041f,y+2.626f,.19f,cloth);
    w.select(q,1);
    w.box(lip+v*.023f,u,span,.019f,y+2.64f,.023f,trim);
    if(stripes){
        int n=max(2,int(span/.37f));
        for(int j=0;j<n;++j){
            V a=lip-edge+u*(span*j/n),b=root-edge+u*(span*j/n),s=u*(.46f*span/n);
            w.quad({a,y+2.82f},{a+s,y+2.82f},{b+s,y+3.2f},{b,y+3.2f},{0xf6f0df,Cloth});
            w.face(a+s*.5f+v*.023f,u,s.len(),y+2.63f,.18f,{0xf6f0df,Cloth});
        }
    }
    for(float sign:{-1.f,1.f}){
        V arm=u*(sign*(span*.5f-.09f));
        w.pole({root+arm,y+2.71f},{lip+arm,y+2.774f},.023f,iron,5);
    }
}

// Treads are a shallow visual return on the wall side of the collision line.
// They never jut out into the crosswalk, parking approach or the door strip.
void deck(World& w,V p,V u,float span,float y){
    V v=-u.left();
    for(int i=0;i<3;++i){
        V q=p+v*(.245f-.042f*i);
        w.box(q,u,span,.049f,y+.068f*i,.067f,timber);
        w.face(q+v*.026f,u,span,y+.058f+.068f*i,.009f,trim);
    }
}

bool listed(const Block& b,Header art){
    return std::any_of(b.directory.begin(),b.directory.end(),
        [art](const Listing& t){return t.art==int(art);});
}

void glass(World& w,Front front,V q,V u,float floor,unsigned params,Header art,bool door,bool header=true){
    const float width=front.right-front.left;
    V v=-u.left(),mid=q+u*((front.left+front.right)*.5f);
    if(!door)front.width=0;
    unsigned room=art==Port?1u:art==Mart||art==Puff?10u:art==Agency||art==Ticket?9u:
                  art==Hair?4u:art==Seafood||art==Chicken?3u:art==Grill?6u:2u;
    params=(params&0xff0000u)|(min(255u,unsigned(width*16))<<8)|room;
    w.select(q);
    storefront(w,front,q,u,floor,-1,params,0x3e3c36,false,0,false,false);
    w.select(q);
    w.box(mid+v*.143f,u,width,.223f,floor+3.105f,1.64f,art==Fire?timber:iron);
    float height=art==Port||art==Agency?.81f:1.06f;
    if(header&&(art!=Fire||!door))board(w,mid+v*.331f,u,width-.021f,floor+3.29f,height,art);
    w.select(q,1);
    w.box(mid+v*.297f,u,width,.10f,floor+4.482f,.055f,chrome);
    int lamps=max(2,int(width/1.6f));
    for(int i=0;i<lamps;++i){
        V base=mid+u*(width*((i+.5f)/lamps-.5f))+v*.337f;
        w.box(base,u,.037f,.315f,floor+4.479f,.034f,iron);
        w.box(base+v*.164f,u,.17f,.118f,floor+4.424f,.064f,iron);
        w.face(base+v*.225f,u,.13f,floor+4.43f,.024f,gold);
    }
    if(art==Fire||art==Grill){
        shade(w,mid,u,width,floor,art==Fire?0x624332:0x202420);
        deck(w,mid,u,width,floor);
        for(float side:{-1.f,1.f}){
            V at=mid+u*(side*(width*.5f-.193f));
            w.box(at+v*.155f,u,.328f,.193f,floor+.04f,3.061f,art==Fire?timber:iron);
            for(int i=-2;i<=2;++i)
                w.box(at+u*(i*.061f)+v*.254f,u,.024f,.017f,floor+.201f,2.871f,
                      art==Fire?Paint(0x513326,Wood):Paint(0x504942,Steel));
        }
        if(art==Fire){
            // Four white squares wrap around the timber corner.
            int count=max(3,int(width/.162f));
            for(int i=0;i<count;++i)
                w.box(mid+u*(width*((i+.5f)/count-.5f))+v*.269f,u,.024f,.067f,
                      floor+3.119f,1.377f,{0x563728,Wood});
            if(door){
                float pitch=min(.89f,width*.215f);
                for(int i=0;i<4;++i){
                    V point=mid+u*((i-1.5f)*pitch)+v*.38f;
                    w.box(point,u,pitch*.947f,.079f,floor+3.324f,.953f,{0xf5eee1,Panels});
                    V s=u*(pitch*.45f),c=point+v*.046f;
                    w.quad({c-s,floor+3.46f},{c+s,floor+3.46f},{c+s,floor+4.15f},{c-s,floor+4.15f},
                           {uint32_t(Fire),Sign},60/896.f,58/256.f,(448+(i-1.5f)*74-30)/896.f,194/256.f);
                }
            }
        }
    }else if(art==Ticket||art==Hair){
        w.box(mid+v*.186f,u,width-.14f,.071f,floor+.108f,.65f,art==Hair?trim:chrome);
        w.face(mid+v*.219f,u,width-.178f,floor+1.041f,.146f,
               {art==Hair?0xf1e8d7u:0x316eabu,Plain});
        if(art==Ticket){
            for(int i=-1;i<=1;++i){
                V card=mid+u*(i*.53f)+v*.218f;
                w.face(card,u,.474f,floor+1.33f,.632f,{0xe7e5dc,Plain});
                w.face(card+v*.003f,u,.474f,floor+1.865f,.094f,{0x254986,Plain});
            }
        }
    }else if(art==Agency){
        // Listing cards attach only to the fixed side panes.
        for(float side:{-1.f,1.f}){
            float l=side<0?front.left:front.jamb(1),r=side<0?front.jamb(-1):front.right;
            if(!front.width||r-l<.83f)continue;
            int n=max(1,int((r-l)/.43f));
            for(int i=0;i<n;++i)for(int row=0;row<3;++row){
                V c=q+u*(l+(r-l)*(i+.5f)/n)+v*.214f;
                w.face(c,u,.34f,floor+.68f+.31f*row,.271f,{0xe9e7d6,Plain});
                w.face(c+v*.003f,u,.34f,floor+.87f+.31f*row,.075f,{row==1?0xb35139u:0x285d96u,Plain});
            }
        }
    }else if(art==Port||art==Puff||art==Fish||art==Seafood||art==Pub){
        shade(w,mid,u,width,floor,art==Port?0x17473b:art==Puff?0x008b87:art==Pub?0x9a332d:0x164e87,art==Puff);
        if(art==Fish)valleyTank(w,mid,u,width,floor);
        if(art==Seafood||art==Pub){
            Paint accent(art==Seafood?0xbd392e:0x633129,Steel);
            for(float h:{3.305f,4.247f})
                w.box(mid+v*.343f,u,width-.028f,.032f,floor+h,.085f,accent);
            w.face(mid+v*1.132f,u,width-.03f,floor+2.676f,.047f,accent);
            w.box(mid+v*.171f,u,width-.084f,.089f,floor+.02f,.474f,art==Pub?timber:iron);
            for(int i=-1;i<=1;++i){
                V sheet=mid+u*((width*.5f-.67f)+i*.309f)+v*.213f;
                w.face(sheet,u,.276f,floor+1.22f,.396f,{0xfff1cf,Plain});
                w.face(sheet+v*.003f,u,.276f,floor+1.56f,.055f,accent);
                for(int j=0;j<3;++j)
                    w.face(sheet+v*.003f,u,.183f,floor+1.31f+j*.06f,.012f,iron);
            }
        }
    }else if(art==Noodles){
        w.box(mid+v*.18f,u,width-.1f,.131f,floor+.15f,.61f,{0x788998,Panels});
        w.box(mid+v*.18f,u,width-.06f,.183f,floor+.76f,.073f,chrome);
        for(int i=0;i<3;++i){
            V pan=mid+u*((i-1)*.49f)+v*.095f;
            w.oval({pan,floor+.88f},.222f,.116f,.153f,chrome,10,4);
        }
    }else if(art==Mart){
        for(float y:{.87f,2.89f}){
            w.box(mid+v*.203f,u,width,.023f,floor+y,.073f,{0x24875d,Plain});
            w.face(mid+v*.215f,u,width,floor+y-.039f,.029f,{0xe68137,Plain});
        }
    }
}

// Supplemental graphics occupy only side gutters of existing headers.
void parkingPrint(World& w,V p,V u,float width,float y,float h,int x,int pixels){
    V a=p-u*(width*.5f),b=p+u*(width*.5f);
    w.quad({a,y},{b,y},{b,y+h},{a,y+h},{Parking,Sign},pixels/896.f,56/256.f,x/896.f,195/256.f);
}

void waterSigns(World& w,V q,V u,float bay,float y){
    V v=-u.left(),post=q+u*(bay*.414f);
    w.select(q);
    board(w,q+v*.324f,u,bay*.804f,y+3.42f,.81f,Valley);
    w.box(post+v*.197f,u,.667f,.156f,y+.588f,2.475f,iron);
    board(w,post+v*.311f,u,.606f,y+2.292f,.709f,Parking);
    for(int i=0;i<3;++i)
        parkingPrint(w,post+v*.286f,u,.486f,y+1.762f-i*.529f,.472f,539+72*i,58);
    w.select(q,1);
    for(float s:{-1.f,1.f}){
        w.box(q+u*(s*bay*.38f)+v*.218f,u,.032f,.035f,y+3.244f,1.403f,trim);
        w.box(q+v*.227f,u,bay*.88f,.043f,y+3.94f+s*.59f,.033f,trim);
    }
}

void tankPrint(Canvas& c,int x,int y,int variation){
    // Dark floor, waterline, reflections and silhouettes. No photo import.
    for(int row=0;row<65;++row){
        int k=65-row;
        c.rect(x,y+row,172,1,0x052638+k*0x000202);
    }
    for(int i=0;i<6;++i){
        int a=x+32+((i*43+variation*17)%108),b=y+23+(i*17+variation*9)%28;
        int dir=(i+variation)%3?-1:1,tail=a+dir*14;
        c.line(tail,b,tail+dir*6,b-4,0x234759,2);
        c.line(tail,b,tail+dir*6,b+4,0x234759,2);
        c.oval(a,b,15,5,0x153748);
        c.oval(a,b+2,14,3,0x557a87);
        c.line(a-dir*10,b+2,a+dir*7,b+2,0x7b9aa0);
        c.oval(a-dir*10,b,1,1,0x122738);
    }
    for(int i=0;i<27;++i){
        int a=x+18+(i*41+variation*17)%130;
        c.oval(x+33+variation*92+i*7%11,y+14+(i*19)%37,1,1,0x8ac4c3);
        c.line(a,y+9+i%3,a+12,y+9+(i+1)%3,0xa6dfda);
    }
    c.line(x+67,y+14,x+56,y+55,0x468593,2);
    c.line(x+71,y+14,x+60,y+55,0x468593);
}

// Follow the contiguous edges that meet the north wall. A concave courtyard
// can have the same normals as the road frontage. It must stay unassigned.
int returnIndex(const Feature& f,V q,size_t north,int step){
    const int count=int(f.pts.size());
    for(int i=1;i<count;++i){
        int k=(int(north)+step*i+count)%count;
        V a=f.pts[k],b=f.pts[(k+1)%count];
        if(-(b-a).unit().left().x*step>-.88f)break;
        if((nearest(q,a,b)-q).len()<.01f)return i-1;
    }
    return -1;
}
}

void streetHeaders(Canvas& c){
    for(int tile=Fire;tile<=Gyodae;++tile){
        const auto& item=prints[tile-Fire];
        int x=tile%4*896,y=tile/4*256;
        c.rect(x,y,896,66,item.paper);
        if(tile==Fire){
            const wchar_t* name=L"후대화로";
            for(int i=0;i<4;++i){
                wchar_t glyph[]={name[i],0};
                c.text(glyph,x+448+(2*i-3)*37,y+3,51,item.ink,true,800);
            }
        }else c.text(item.text,x+448,y+4,47,item.ink,true,780);
        if(tile==Gyodae){
            // Outside the 2F fascia crop, above the directory strip.
            c.rect(x+34,y,120,65,0x204644);
            c.text(L"2F",x+94,y+4,47,0xfff0cc,true,850);
        }else if(tile==Fish){
            tankPrint(c,x+6,y,0);
            tankPrint(c,x+718,y,1);
        }else if(tile==Parking){
            const wchar_t* label=L"주차장";
            for(int i=0;i<3;++i){
                wchar_t glyph[]={label[i],0};
                c.text(glyph,x+568+72*i,y+5,46,item.ink,true,800);
            }
            c.rect(x+4,y,374,66,0x282435);
            c.text(L"코인노래연습장",x+151,y+7,40,0xffefd0,true,750);
            c.text(L"2F",x+335,y+6,42,0xffb24f,true,850);
            c.text(L"8",x+822,y+4,48,0xffffff,true,820);
        }
    }
}

bool streetBay(World& w,const Feature& f,const Block& b,const Front& front,V q,V u,
               float bay,float y,int j,int n,bool street,unsigned params){
    V v=-u.left();
    auto draw=[&](Header sign,bool door=false){
        glass(w,front,q,u,y,params,sign,door,sign!=Seafood||listed(b,sign));
    };
    auto divide=[&](Header left,Header right){
        Front a=front,other=front;
        a.right=-.059f;other.left=.059f;
        glass(w,a,q,u,y,params,left,false);
        glass(w,other,q,u,y,params,right,false,right!=Pub||listed(b,right));
        w.box(q+v*.108f,u,.114f,.235f,y,4.67f,iron);
    };
    if(f.name=="107-2"&&street&&n==5){
        // Looking south, west is to the right. Only the two signs read in
        // NV2 carry names. Their glazing stays fixed, with no door assigned.
        if(j==0)divide(Mart,Pub);
        else if(j==2)draw(Seafood);
        else if(j==3){
            draw(Fish);
            // The 2F category is readable, not its unit or stair access.
            w.select(q);
            float width=min(bay-.41f,6.18f);
            w.box(q+v*.307f,u,width,.191f,y+6.705f,.991f,iron);
            parkingPrint(w,q+v*.418f,u,width-.061f,y+6.734f,.933f,12,358);
        }else if(j==4)waterSigns(w,q,u,bay,y);
        else return false;
        return true;
    }
    if(f.name!="106-6")return false;
    if(street){
        if(j==n-1&&listed(b,Fire)){draw(Fire,true);return true;}
        if(j==n/2-1&&listed(b,Art)){
            // A separate glass bay below the academy sign. No dedicated
            // exterior door or navigation target is assigned to the school.
            w.select(q);
            storefront(w,front,q,u,y,-1,params,0x475055,false,0,false,false);
            w.box(q+v*.131f,u,bay-.23f,.203f,y+3.12f,1.58f,iron);
            board(w,q+v*.354f,u,bay-.36f,y+3.337f,.98f,Art);
            return true;
        }
        return false;
    }
    if(fabsf(v.x)<.88f)return false;
    auto north=frontage(w,f,{0,1});
    if(north==f.pts.size())return false;
    int turn=returnIndex(f,q,north,v.x<0?1:-1);
    if(turn<0)return false;
    w.select(q);
    if(v.x<0){
        if(!listed(b,Fire)||!listed(b,Agency)||!listed(b,Grill))return false;
        if(turn==0){
            w.box(q+v*.122f,u,bay-.04f,.21f,y-.08f,4.8f,timber);
            shade(w,q,u,bay-.085f,y,0x624332);
            deck(w,q,u,bay-.085f,y);
            for(int i=0;i<12;++i)
                w.box(q+u*((i-5.5f)*bay/12)+v*.233f,u,.037f,.055f,y+.163f,4.56f,{0x4f3324,Wood});
        }
        else if(turn==1&&n==4){
            if(j==0)draw(Fire);
            if(j==1)draw(Agency,true);
            if(j==2)draw(Grill,true);
            if(j==3){
                Front fixed=front;fixed.width=0;
                storefront(w,fixed,q,u,y,-1,params,0x332e29,false,0,false,false);
                w.select(q);
                w.box(q+v*.14f,u,bay-.19f,.264f,y+3.102f,1.62f,{0x373330,Panels});
                shade(w,q,u,bay-.24f,y,0x202420);
            }
        }else return false;
        if(listed(b,Brunch)){
            w.select(q);
            board(w,q+v*.466f,u,bay-.28f,y+6.949f,.817f,Brunch);
        }
    }else{
        if(!listed(b,Hair)||!listed(b,Chicken)||!listed(b,Port)||!listed(b,Puff)||!listed(b,Noodles))
            return false;
        // Nojak-ro viewed south to north. Fit the smaller shop windows into
        // existing structural bays without splitting the collision shell.
        if(turn==2&&n==1)draw(Hair);
        else if(turn==1&&n==1)divide(Ticket,Chicken);
        else if(turn==0&&n==2){
            if(!j)draw(Port);else divide(Puff,Noodles);
        }else return false;
        Header academy=turn==0?Art:Dance;
        if(listed(b,academy)){
            w.select(q);
            board(w,q+v*.466f,u,bay-.29f,y+6.793f,1.049f,academy);
        }
    }
    return true;
}

void streetLobby(World& w,const Feature& f,V q,V u,float y,const Front& front){
    if(!front.width)return;
    V v=-u.left(),p=q+u*((front.left+front.right)*.5f);
    float span=front.right-front.left;
    w.select(q);
    // Sign return in front of the lobby's existing stone surround.
    if(f.name=="106-6"){
        board(w,q+u*(front.left-.46f)+v*.353f,u,.614f,y+2.57f,.446f,Number18);
    }else if(f.name=="107-2"){
        board(w,p+v*.456f,u,span*.937f,y+3.36f,.804f,Valley);
        V number=q+u*(front.left-.46f);
        w.box(number+v*.269f,u,.454f,.1f,y+2.52f,.451f,iron);
        parkingPrint(w,number+v*.33f,u,.402f,y+2.55f,.391f,796,52);
    }else if(f.name=="104-6"){
        board(w,p+v*.461f,u,span*.942f,y+3.307f,.601f,Gyodae);
        board(w,p+v*.46f,u,span*.941f,y+3.954f,.553f,Cozy);
    }else return;
    w.select(p,1);
    for(float side:{-1.f,1.f}){
        V pier=p+u*(side*(span*.5f-.188f));
        w.box(pier+v*.186f,u,.13f,.265f,y,3.01f,iron);
        w.box(pier+v*.329f,u,.061f,.031f,y+.102f,2.878f,trim);
        w.box(pier+v*.355f,u,.045f,.028f,y+2.28f,.514f,gold);
    }
}

void southCorner(World& w,V p,V u,float width,float top){
    V v=-u.left();
    float span=width*.319f;
    V at=p+u*((width-span)*.5f);
    w.select(p);
    board(w,at+v*.34f,u,span,top-1.246f,1.187f,Gyodae);
    w.select(p,1);
    for(int i=0;i<=5;++i)
        w.box(at+u*(span*(i*.2f-.5f))+v*.123f,u,.062f,.17f,top-3.56f,2.3f,iron);
    w.box(at+v*.181f,u,span,.129f,top-3.49f,.14f,trim);
    w.box(at+v*.18f,u,span,.105f,top-2.03f,.065f,iron);
}
}
