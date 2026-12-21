#include "../draw.hpp"
#include "portals.hpp"
#include "south.hpp"
namespace village {
void Canvas::signs(){
    struct Panel{const wchar_t* name;int bg,fg;const wchar_t* sub;};
    static const Panel art[]={
        {L"GS25",0x19212e,0xe7f6ff,L"Life is Delightful"}, {L"STARBUCKS",0x10352e,0xe4e9da,L"COFFEE"},
        {L"폰 할인마트",0x201e20,0xfff0be,L"모바일  전문매장"}, {L"롯데슈퍼",0xbd2630,0xffffff,L"fresh  &  deli"},
        {L"스타  ★  GOLFZON",0x363e72,0xffffff,L"스크린 골프"}, {L"아이디헤어",0x6bdbbb,0x122e35,L"iD HAIR"},
        {L"본도시락",0x353034,0xffeeeb,L"한식 도시락"}, {L"SHILLA STAY",0x363536,0xf5f3eb,L"D O N G T A N"},
        {L"BLACKBAB",0xf1f0ec,0x15151a,L"KOREAN DINING"}, {L"거 래 처",0x23201c,0xefd99f,L"프리미엄 한우"},
        {L"제우스  ROOM",0x211f26,0xf8e4c1,L"ZEUS"}, {L"미소 국어교습소",0xb34448,0xfce6ea,L"국어  ·  논술"},
        {L"에코스쿨삼거리",0x194a99,0xf5f9ff,L"Eco School Junction"}, {L"메타폴리스로",0x13488c,0xf5faff,L"Metapolis-ro"},
        {L"동탄반석로",0x1a549f,0xf5faff,L"Dongtanbanseok-ro"}, {L"노작로",0x16488c,0xf6f9ff,L"Nojak-ro"},
        {L"과 속 금 지",0xffb628,0x46260c,L"SLOW"}, {L"P  시차제 주차구역",0x2055a1,0xe2f1ff,L"점심시간  주차 허용"},
        {L"대게나라",0x6d2d29,0xf2dcc3,L"동탄점"}, {L"콩나물국밥",0x373231,0xfff5e9,L"전주 명가"},
        {L"HANS",0x2b302e,0xf1e9df,L"PÂTISSERIE"}, {L"CU",0x633196,0xb8eb6a,L"Nice to CU"},
        {L"COFFEESMITH",0x262629,0xfaeee0,L"ESPRESSO BAR"}, {L"동탄 약국",0xfaf8f0,0xbe3133,L"PHARMACY"},
        {L"휴대폰 도매 아울렛",0x194997,0xfff7db,L"MOBILE SHOP"}, {L"유의태한의원",0x245065,0xf6f8f5,L"한방 진료"},
        {L"306",0xd2d3cd,0x494e50,L"LOTTE CASTLE"}, {L"동탄복합문화센터",0x31373c,0xede6d8,L"DONGTAN CULTURAL CENTER"},
        {L"화성미디어센터",0x2b5c73,0xf8f8f4,L"BUS   ·   정류장"}, {L"반석산",0x315844,0xe7eee2,L"근린공원   |   산책로  →"},
        {L"동탄남광장",0x4a4b4c,0xebe2d1,L"DONGTAN SQUARE"}, {L"주차장   P  →",0x272e3c,0xf4f9fc,L"PARKING"},
        {L"드림 치과",0xf2f1ec,0x176889,L"DENTAL CLINIC"},{L"봄   필라테스",0x584946,0xf7e3d6,L"P I L A T E S"},
        {L"오늘안경",0x313237,0xf2f3fa,L"OPTICAL"},{L"수학 전문학원",0x23507e,0xffda74,L"MATH CLASS"},
        {L"프라임 부동산",0xf6ce46,0x2a2926,L"공인중개사 사무소"},{L"이층 미용실",0x22252b,0xf9f2e2,L"HAIR SALON"},
        {L"보리밥과 청국장",0x7c3227,0xffebd2,L"한정식"},{L"스마트 영어",0x203a75,0xf8f3e8,L"ENGLISH ACADEMY"},
        {L"동 탄 내 과",0xf8f6eb,0x1a605d,L"건강검진   ·   예방접종"},{L"노래 연습장",0x3c284a,0xeeb7d6,L"MUSIC BOX"},
        {L"오후의 빵집",0x5f4639,0xf4d599,L"BAKERY & CAFE"},{L"해물 칼국수",0x183848,0xfef4d2,L"바지락  ·  들깨"},
        {L"우리 동물병원",0xf3ede3,0x1b716e,L"ANIMAL HOSPITAL"},{L"스터디 카페",0x444551,0xf1e8d2,L"STUDY   /   24H"},
        {L"정통 중화요리",0x652b24,0xffce77,L"中華料理"},{L"한마음 공인중개사",0x285485,0xfff8ea,L"매매  ·  전세  ·  월세"},
        {L"재활의학과",0x246773,0xf5f7ef,L"MEDICAL CENTER"},{L"한결 법률사무소",0x253345,0xe3d2ad,L"LAW OFFICE"},
        {L"코어 헬스",0x29282a,0xffbf3f,L"FITNESS  ·  PT"},{L"바른 정형외과",0xf1f3f4,0x264891,L"진료  ·  물리치료"},
        {L"서울 피부과",0x4a525f,0xf8e7d6,L"CLINIC"},{L"세무사 사무소",0x2c424c,0xf4efe5,L"TAX ACCOUNTANT"},
        {L"라온 음악학원",0x50716c,0xffe9d5,L"PIANO STUDIO"},{L"동탄 탁구장",0x203a65,0xffffff,L"TABLE TENNIS"},
        {L"메타폴리스",0x364450,0xe3ebeb,L"M E T A P O L I S"},{L"P   고객 전용",0x34435b,0xffffff,L"주차 안내"},
        {L"동탄반석사거리",0x145499,0xf1f5ff,L"Dongtanbanseok Junction"},{L"화성반석아트홀",0x435561,0xeae6db,L"BANSEOK ART HALL"},
        {L"SALE   20%",0x9e3e4c,0xfff3dc,L"여름 정기 행사"},{L"동탄중심상가1길",0x174e97,0xf0f4ff,L"Dongtanjungsimsangga 1-gil"},
        {L"동탄역    73",0x141918,0xf0b755,L"DONGTAN   STATION"},{L"동탄",0x304952,0xf5f8fe,L"BUS  ·  정류장"}
    };
    static_assert(std::size(art)==64);
    for(int i=0;i<64;i++){
        int x=i%4*896,y=i/4*256;
        auto& a=art[i];rect(x,y,896,256,a.bg);int n=lstrlenW(a.name);
        int fs=min(155,(i==1||i==7?1330:820)/n);
        if(i>=32&&i<=55){
            // Preserve the numbered B artwork as a header. The legacy fictional
            // shop faces are no longer sampled as full tiles by the scene.
            text(a.name,x+280,y+4,44,a.fg,true,800);
            text(a.sub,x+705,y+12,30,a.fg,true,500);
            rect(x,y+69,896,187,0x19232a);
            continue;
        }
        if(!i){
            rect(x+5,y+120,183,32,0x20c9cf);rect(x+708,y+120,182,32,0x20c9cf);
            text(L"GS",x+339,y+12,157,0xf4f9ff,true,900);text(L"25",x+533,y+12,157,0x6cd9ed,true,900);
        }else text(a.name,x+448,y+94-int(fs*.65f),fs,a.fg,true,i==7?450:800);
        text(a.sub,x+448,y+177,44,i? a.fg:0xd4f1eb,true,500);
        line(x+3,y+5,x+892,y+5,0x726e68,3);line(x+3,y+250,x+892,y+250,0x151716,4);
    }
    places::southSigns(*this);
    places::streetHeaders(*this);
    const auto& labels=places::survey().labels;
    for(int i=0;i<int(labels.size());++i){
        auto r=places::labelRect(i);
        if(r.tile<0)break;
        int x=r.tile%4*896+r.x,y=r.tile/4*256+r.y;
        // Clear just the claimed tile, including its final column.
        // An unused bank keeps its original artwork byte for byte.
        if(i>=places::legacyLabels&&r.x==0&&r.y==8){
            RECT bounds{x,y-r.y,x+896,y-r.y+256};
            SetDCBrushColor(dc,RGB(0x19,0x23,0x2a));
            FillRect(dc,&bounds,(HBRUSH)GetStockObject(DC_BRUSH));
        }
        wchar_t title[128]{};
        int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,labels[i].c_str(),-1,title,128);
        if(n<=1)continue;
        // Budget one em per character and clip wide Hangul and unit numbers to
        // one cell. Avoid spilling glyphs into the adjacent tenant at any mip.
        int saved=SaveDC(dc);
        IntersectClipRect(dc,x+7,y+2,x+217,y+places::labelHeight-2);
        int size=clamp(207/(n-1),10,21);
        if(i==places::DreamTitle||i==places::VehicleEntry){
            // Five upright glyphs from one cell, with a gutter on both sides.
            const bool entry=i==places::VehicleEntry;
            rect(x+7,y+2,210,26,entry?0x1f357a:0xf7c736);
            for(int j=0;j<5&&j<n-1;++j){
                wchar_t glyph[]={title[j],0};
                text(glyph,x+48+32*j,y+(entry?1:3),21,entry?0xf5f3ea:0x19255b,true,750);
            }
        }else if(i>=places::Gyeongseong&&i<=places::No20){
            const bool food=i==places::Gyeongseong,with=i==places::WithNotice;
            rect(x+7,y+2,210,26,food?0xf0e3d4:with?0xf0c737:i==places::GolfParking?0x27794b:
                 i>=places::No14?0x192e53:0x17171d);
            if(i==places::GolfParking){
                text(L"P   GOLFZON PARK",x+112,y+2,14,0xfffcec,true,800);
                text(L"주차장 입구",x+112,y+15,11,0xfffcec,true,700);
            }else{
                text(title,x+112,y+1,21,food?0x312422:with?0x1c2136:0xfaf8ed,true,800);
            }
        }else if(i==places::IPlazaPark||i==places::LeadersInfo||i==places::Bonjuk){
            const bool parking=i==places::IPlazaPark,food=i==places::Bonjuk;
            rect(x+7,y+2,210,26,parking?0xe5c039:food?0x254d2e:0x203d54);
            text(title,x+112,y+1,food?21:size,parking?0x231f1b:0xfff6ec,true,800);
        }else if(i>=places::CielP&&i<=places::GreenThree){
            rect(x+7,y+2,210,26,i==places::GreenFour?0xefd553:i==places::GreenThree?0xb3d8ec:0x21222b);
            text(title,x+112,y+1,21,i==places::GreenFour?0xad3426:i==places::GreenFive?0xffe66a:
                 i==places::GreenThree?0x1d304a:0xf5f1ef,true,800);
        }else if(i==places::GameLand){
            rect(x+7,y+2,210,26,0xbd8627);
            text(L"짱 게 임 랜 드",x+113,y+2,21,0x272328,true,900);
            text(L"짱 게 임 랜 드",x+112,y,21,0xffecb2,true,900);
        }else if(i==places::Daegu){
            rect(x+7,y+2,210,26,0xf8efe4);
            text(L"대구",x+85,y+1,22,0x2d2429,true,900);
            text(L"막창",x+138,y+1,22,0xb23525,true,900);
        }else if(i==places::CivicCrown||i==places::CivicEntry){
            bool roof=i==places::CivicCrown;
            rect(x+3,y+1,218,28,roof?0x4a5158:0xf3f4ef);
            text(L"동탄1동",x+48,y+2,20,roof?0xf6f5f4:0x333943,true,850);
            text(L"행정복지센터",x+151,y+2,20,roof?0xffceb1:0x905035,true,850);
        }else if(i==places::CivicNumber){
            rect(x+3,y+1,218,28,0xf2f2eb);
            int saved=SaveDC(dc);
            XFORM scale{5.26f,0,0,1,float(x+112),float(y)};
            if(saved&&SetGraphicsMode(dc,GM_ADVANCED)&&SetWorldTransform(dc,&scale))
                text(title,0,1,22,0x314875,true,850);
            else text(title,x+112,y,21,0x314875,true,850);
            if(saved)RestoreDC(dc,saved);
        }else if(i>=places::RedName&&i<=places::RedFood){
            const bool food=i==places::RedFood;
            rect(x+3,y+1,218,28,food?0xe8e3da:0xb92e31);
            int state=SaveDC(dc);
            XFORM scale{food?2.57f:3.35f,0,0,1,float(x+112),float(y)};
            if(state&&SetGraphicsMode(dc,GM_ADVANCED)&&SetWorldTransform(dc,&scale)){
                text(title,0,3,21,food?0x514e4b:0x7b2224,true,900);
                if(food){
                    text(L"참",-21,1,21,0x284c71,true,900);
                    text(L"맛집",10,1,21,0x148177,true,900);
                }else text(title,0,0,22,0xffdf83,true,900);
            }else text(title,x+112,y,22,food?0x247672:0xffdc85,true,900);
            if(state)RestoreDC(dc,state);
        }else if(i==places::IpMini||i==places::IpCash||i==places::Ip196){
            rect(x+3,y+1,218,28,i==places::IpMini?0x51382c:i==places::IpCash?0x164eb0:0x213e75);
            if(i==places::Ip196){
                // This tile is sampled onto a short address plate. Stretch
                // glyphs in atlas space so they retain their street aspect.
                int saved=SaveDC(dc);
                XFORM scale{3.58f,0,0,1,float(x+112),float(y)};
                if(saved&&SetGraphicsMode(dc,GM_ADVANCED)&&SetWorldTransform(dc,&scale))
                    text(title,0,1,22,0xffffff,true,800);
                else text(title,x+112,y+1,22,0xffffff,true,800);
                if(saved)RestoreDC(dc,saved);
            }else text(title,x+112,y,22,0xf5f6f7,true,800);
        }else if(i==places::IpClothing||i==places::IpBank||i==places::IpSnack){
            bool snack=i==places::IpSnack;
            rect(x+7,y+2,210,26,snack?0x3e2c27:i==places::IpBank?0x1e4595:0x517bb1);
            text(title,x+112,y,22,snack?0xf2c26b:0xf3f3f5,true,850);
        }else if(i==places::TowerPink){
            rect(x+7,y+2,210,26,0xcfafa5);
            text(L"baskin",x+58,y+1,19,0x3c3137,true,800);
            text(L"BR",x+109,y,22,0x9b225c,true,900);
            text(L"robbins",x+164,y+1,19,0x3c3137,true,800);
        }else if(i==places::TowerPhone){
            rect(x+7,y+2,210,26,0xeceae7);
            text(title,x+112,y,22,0x78552e,true,850);
        }else if(i==places::TowerMobile||i==places::TowerCake||i==places::TowerHall){
            bool cake=i==places::TowerCake;
            rect(x+7,y+2,210,26,cake?0xe9e3dc:0x292734);
            text(title,x+112,y,22,cake?0x572e23:i==places::TowerMobile?0xf43c94:0xf3f3ed,true,850);
        }else if(i==places::TowerToast||i==places::TowerAuto||i==places::TowerSide){
            bool bank=i==places::TowerAuto;
            rect(x+7,y+2,210,26,bank?0x173841:0xecebe6);
            text(title,x+112,y,22,bank?0xe8edf4:i==places::TowerToast?0x9f2228:0x233c79,true,850);
        }else if(i==places::Hydrant||i==places::DispatchLimit||i==places::Enforcement){
            bool water=i==places::Hydrant;
            rect(x+7,y+2,210,26,water?0xbb302b:i==places::DispatchLimit?0xd9d7ce:0xebb422);
            text(title,x+112,y+1,21,water?0xfffaf2:0x242329,true,900);
        }else if(i==places::BansongName||i==places::BansongOffice){
            rect(x+7,y+2,210,26,0x384553);
            text(title,x+113,y+2,21,0x131c2a,true,900);
            text(title,x+112,y,21,0x8baed3,true,900);
        }else if(i==places::BansongDoor){
            rect(x+7,y+2,210,26,0xe7e2d9);
            rect(x+7,y+23,210,5,0x98222a);
            text(title,x+65,y,20,0xbf2030,true,900);
            text(L"반송119안전센터",x+147,y+5,10,0x362f32,true,800);
        }else if(i==places::HighvillSilver||i==places::HighvillBronze){
            bool silver=i==places::HighvillSilver;
            rect(x+7,y+2,210,26,silver?0x655f59:0x938980);
            for(int j=0;j<8;++j){
                wchar_t letter[]={title[j],0};
                text(letter,x+43+20*j,y+2,21,0x342f2f,true,900);
                text(letter,x+42+20*j,y,21,silver?0xe0e5e9:0x935d13,true,900);
            }
        }else if(i==places::StrikeBoard){
            rect(x+5,y+2,214,26,0xe0d8c6);
            text(L"골프존의",x+51,y+4,16,0x413930,true,800);
            text(L"스트라이크존",x+147,y+1,20,0x866338,true,900);
        }else if(i==places::GrillGuide){
            rect(x+5,y+2,214,26,0xf2eee3);
            text(L"세광양대창",x+70,y+1,21,0x962325,true,900);
            text(L"입구",x+154,y+1,16,0x223254,true,800);
            line(x+138,y+22,x+197,y+22,0x223254,3);
            line(x+197,y+22,x+197,y+7,0x223254,3);
            line(x+190,y+14,x+197,y+7,0x223254,3);
            line(x+197,y+7,x+204,y+14,0x223254,3);
        }else if(i==places::HotelJ){
            rect(x+7,y+2,210,26,0x262732);
            text(L"boutique",x+97,y+1,9,0xdcc69f,true,700);
            text(L"HOTEL.",x+104,y+9,15,0xf7ead2,true,800);
            text(L"J",x+141,y,23,0xe6c390,true,900);
            text(L"7F",x+193,y+10,11,0xf7ead2,true,750);
        }else if(i==places::Jeongcheol){
            rect(x+7,y+2,210,26,0xe6dcd4);
            text(title,x+112,y+1,21,0x251f25,true,900);
        }else if(i==places::EelTown){
            rect(x+7,y+2,210,26,0x97222b);
            for(int j=0;j<4;++j){
                wchar_t glyph[]={title[j],0};
                text(glyph,x+64+32*j,y+1,21,0xffede7,true,800);
            }
        }else if(i==places::ParkShop){
            rect(x+7,y+2,210,26,0x16679c);
            rect(x+10,y+12,63,5,0x72cdeb);
            rect(x+151,y+12,63,5,0x72cdeb);
            text(L"GS",x+98,y+1,21,0xf6f8fe,true,900);
            text(L"25",x+126,y+1,21,0x70dded,true,900);
        }else if(i==places::ParkRamp||i==places::CityShop){
            bool ramp=i==places::ParkRamp;
            rect(x+7,y+2,210,26,ramp?0xe0d9be:0x1a202c);
            text(title,x+112,y+1,ramp?17:21,ramp?0x29392d:0xe3e1e0,true,800);
        }else if(i==places::GreenBar){
            rect(x+7,y+2,210,26,0xeae6db);
            text(title,x+112,y+1,20,0x802526,true,800);
        }else if(i==places::TowerNumber){
            rect(x+3,y+1,218,28,0x244473);
            int state=SaveDC(dc);
            XFORM scale{5.f,0,0,1,float(x+112),float(y)};
            if(state&&SetGraphicsMode(dc,GM_ADVANCED)&&SetWorldTransform(dc,&scale))
                text(title,0,0,22,0xf4f3e9,true,800);
            else text(title,x+112,y,22,0xf4f3e9,true,800);
            if(state)RestoreDC(dc,state);
        }else if(i==places::TowerGrille){
            // Two groups of four inset boards with a round central boss.
            rect(x+7,y+2,210,26,0x22212a);
            for(int j=0;j<8&&j<n-1;++j){
                int pos=x+23+22*j+(j>=4?24:0);
                wchar_t glyph[]={title[j],0};
                rect(pos-10,y+4,19,22,0xcfc6bc);
                text(glyph,pos,y+1,17,0x841e28,true,800);
            }
            for(int j=-10;j<=10;++j){
                int r=int(sqrtf(float(109-j*j)));
                rect(x+112-r,y+15+j,2*r+1,1,0x9d9794);
            }
        }else if(i==places::EinsteinTitle){
            rect(x+7,y+2,210,26,0x262738);
            int state=SaveDC(dc);
            XFORM scale{1.26f,0,0,1,float(x+112),float(y)};
            if(state&&SetGraphicsMode(dc,GM_ADVANCED)&&SetWorldTransform(dc,&scale))
                text(title,0,1,19,0xf3f0ec,true,800);
            else text(title,x+112,y+1,19,0xf3f0ec,true,800);
            if(state)RestoreDC(dc,state);
        }else if(i==places::LohasGarage){
            rect(x+7,y+2,210,26,0xc9b8a6);
            text(title,x+113,y+2,21,0x534435,true,800);
            text(title,x+112,y,21,0xb59a56,true,800);
        }else if(i==places::LohasFood){
            rect(x+7,y+2,210,26,0x50251f);
            text(title,x+112,y+1,21,0xfaf1df,true,800);
        }else if(i==places::IPlazaEntry){
            rect(x+7,y+2,210,26,0xb18a73);
            text(title,x+113,y+2,21,0x62463b,true,800);
            text(title,x+112,y,21,0xf0d391,true,800);
        }else if(i==places::GigaFish){
            rect(x+7,y+2,210,26,0xe6e4df);
            text(L"기가막",x+102,y-1,18,0x183680,true,800);
            text(L"회",x+138,y-1,18,0xa62b33,true,800);
            for(int j=0;j<178;j++)
                rect(x+23+j,y+24+int(1.6f*sinf(j*.14f)),1,3,0x2257a5);
        }else if(i==places::SuseongTitle||i==places::SuseongLanes){
            rect(x+7,y+2,210,26,0x161821);
            if(i==places::SuseongTitle){
                text(title,x+112,y+1,21,0xf3f0eb,true,800);
            }else{
                // Arrows point out towards the viewer on the left and
                // into the building on the right, as seen from the street.
                for(int side:{-1,1}){
                    int cx=x+(side<0?22:169);
                    rect(cx-7,y+7,15,16,0xb72639);
                    rect(cx-1,y+10,3,10,0xffeeee);
                    for(int j=0;j<5;j++){
                        int tip=y+14-side*(5-j);
                        rect(cx-j,tip,2,2,0xffeeee);
                        rect(cx+j,tip,2,2,0xffeeee);
                    }
                }
                text(L"OUT",x+48,y+4,16,0xff594f,true,800);
                text(L"제한높이 2.3M",x+112,y+5,14,0xffc441,true,800);
                text(L"IN",x+191,y+4,16,0xff594f,true,800);
            }
        }else if(i==places::JoTitle||i==places::JoRestaurant){
            // Two independently observed multi-colour signs. Keep a dark
            // field behind the restaurant characters for the wet night pass.
            if(i==places::JoTitle){
                text(L"호텔",x+80,y+3,21,0xff5880,true,800);
                text(L"애니콜",x+134,y+3,21,0xf5e9dc,true,800);
            }else{
                text(L"불티나",x+67,y+3,21,0xffedd7,true,800);
                text(L"꼬막",x+121,y+3,21,0xffbd46,true,800);
                text(L"짬뽕",x+164,y+3,21,0xff6652,true,800);
            }
        }else if(i==places::MiraeTop||i==places::MiraeLower){
            rect(x+7,y+2,210,26,0xecd092);
            text(title,x+112,y+3,21,i==places::MiraeTop?0x28243e:0x952328,true,800);
        }else if(i==places::SpesName){
            text(L"Spes",x+75,y+3,21,0xfaf0ea,true,700);
            text(L"Parking",x+149,y+3,21,0xeab65a,true,720);
        }else if(i==places::HyperOut){
            text(L"OUT",x+51,y+3,21,0xff595f,true,750);
            text(L"HYPERION",x+146,y+6,15,0xe1c48f,true,680);
        }else if(i==places::GWellP){
            text(L"OUT",x+48,y+3,21,0xd7e1f6,true,720);
            text(L"IN",x+169,y+3,21,0xe5edf7,true,720);
        }else if(i==places::HOneP){
            rect(x+7,y+2,210,26,0x863037);
            text(L"OUT",x+31,y+4,18,0xffeee2,true,720);
            text(L"나가는 곳",x+77,y+8,11,0xffeee2,true,650);
            rect(x+105,y+5,15,19,0xffeee2);
            text(L"P",x+112,y+4,17,0x802630,true,760);
            text(L"들어가는 곳",x+152,y+8,11,0xffeee2,true,650);
            text(L"IN",x+196,y+4,18,0xffeee2,true,720);
        }else{
            if(i==places::Davich)rect(x+7,y+2,210,26,0x1b3764);
            if(i==places::WillSign)rect(x+7,y+2,210,26,0x494850);
            if(i==places::PrimeHotel)rect(x+7,y+2,210,26,0x233355);
            if(i==places::HansolP||i==places::EnterP)rect(x+7,y+2,210,26,0x262d67);
            if(i==places::TaraeWarning)rect(x+7,y+2,210,26,0x292856);
            if(i==places::RedPanel)rect(x+7,y+2,210,26,0x9b2633);
            int ink=i==places::CityName||i==places::HyperIn||i==places::TownP?0xe8c086:
                    i==places::JoDigits?0xff5544:i==places::BlueParking||i==places::GwangjangGarage?0xffbe4f:
                    i==places::WonyoungNotice?0xffca45:0xffedce;
            text(title,x+112,y+(places::labelHeight-2-size)/2,size,ink,true,650);
        }
        RestoreDC(dc,saved);
    }
}
}
