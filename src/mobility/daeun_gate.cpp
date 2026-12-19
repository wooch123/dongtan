#include "daeun.hpp"
#include "streets.hpp"
#include <string_view>

namespace village::mobility::daeun {
namespace {
constexpr Paint dark{0x20232a},metal{0x81847f,Steel},silver{0xbcc1bd,Steel},
                gold{0xffc337,CarPaint},white{0xf5f6ef},glass{0x2e4147,Glass};

// Small vector lettering on the two real signs. It has no font dependency
// and leaves the shared shop atlas and its directory numbers untouched.
struct Letter {
    World& w;
    V p,right;
    float top,size;
    Paint color;
    void line(float x,float y,float xx,float yy){
        V a{x,y},b{xx,yy},d=(b-a).unit(),r=d.left()*.49f;
        a=a-d*.32f;b=b+d*.32f;
        auto pt=[&](V q){return P{p+right*((q.x-5)*size*.1f),top-q.z*size*.1f};};
        w.quad(pt(a-r),pt(b-r),pt(b+r),pt(a+r),color);
    }
    void ring(float x,float y,float rx,float ry){
        for(int i=0;i<12;i++){
            float a=pi*i/6,b=pi*(i+1)/6;
            line(x+rx*cosf(a),y+ry*sinf(a),x+rx*cosf(b),y+ry*sinf(b));
        }
    }
    void glyph(wchar_t c){
        auto vowel=[&](float h){line(7.6f,.4f,7.6f,h);line(7.6f,h*.51f,9.4f,h*.51f);};
        auto jieut=[&](float x,float y,float width,float h){
            line(x,y,x+width,y);line(x+width*.54f,y,x,y+h);
            line(x+width*.36f,y+h*.35f,x+width,y+h);
        };
        switch(c){
        case L'다':line(1,1,5.4f,1);line(1,1,1,8);line(1,8,5.5f,8);vowel(9.6f);break;
        case L'은':ring(5,2.2f,2.94f,1.68f);line(.6f,5.45f,9.4f,5.45f);line(2,7,2,9.4f);line(2,9.4f,8.6f,9.4f);break;
        case L'공':line(1.7f,.6f,8,.6f);line(8,.6f,7.8f,3.4f);line(4.5f,2.3f,4.5f,4.7f);
            line(.5f,4.7f,9.5f,4.7f);ring(5,7.93f,2.98f,1.61f);break;
        case L'영':ring(2.85f,2.95f,2.14f,2.28f);line(8.4f,.4f,8.4f,5.86f);
            for(float y:{1.7f,4.1f})line(6.2f,y,8.4f,y);ring(5.2f,7.97f,3.02f,1.65f);break;
        case L'주':jieut(1.4f,.94f,7.2f,3.3f);line(.5f,6,9.5f,6);line(5,6,5,9.7f);break;
        case L'차':line(2,.8f,4,.8f);jieut(.7f,2.6f,4.93f,5.56f);vowel(9.6f);break;
        case L'장':jieut(.7f,.9f,4.95f,4.35f);vowel(5.7f);ring(5,8,3.05f,1.62f);break;
        case L'제':jieut(.3f,1.46f,4.25f,6.4f);line(4.6f,4.1f,6.3f,4.1f);
            line(6.3f,.91f,6.3f,8.7f);line(9,.25f,9,9.5f);break;
        case L'한':line(2,.5f,4,.5f);line(.4f,2,5.65f,2);ring(3,4.47f,1.95f,1.44f);
            vowel(7);line(2,7.3f,2,9.35f);line(2,9.35f,8.5f,9.35f);break;
        case L'높':line(2,.36f,2,2.56f);line(2,2.56f,8,2.56f);line(5,2.56f,5,4.58f);
            line(.45f,4.58f,9.55f,4.58f);for(float y:{6.46f,9.4f})line(1.55f,y,8.45f,y);
            for(float x:{3.29f,6.71f})line(x,6.46f,x,9.4f);break;
        case L'이':ring(3.55f,4.6f,2.43f,3.62f);line(8.65f,.33f,8.65f,9.63f);break;
        case L'2':line(2,2.3f,3,1);line(3,1,7,1);line(7,1,8,3.7f);line(8,3.7f,2,9);line(2,9,8,9);break;
        case L'.':line(4.5f,8.9f,5.5f,8.9f);break;
        case L'4':line(7,1,1,6.5f);line(1,6.5f,8.85f,6.5f);line(7,1,7,9.45f);break;
        case L'M':line(1,9,1,1);line(1,1,5,6);line(5,6,9,1);line(9,1,9,9);break;
        case L'P':line(2,9,2,1);line(2,1,7,1);line(7,1,8,2);line(8,2,8,4.5f);line(8,4.5f,7,5.5f);line(7,5.5f,2,5.5f);break;
        }
    }
};

void pylon(World& w){
    V p=at(-8.45f,gate-4.71f);
    w.select(p);
    float y=w.ground(p);
    w.box(p,east,.475f,.475f,y-.025f,3.64f,dark);
    w.solid(p,east,.475f,.475f);
    for(V n:{east,north,-east,-north}){
        V q=p+n*.242f;
        w.box(q,n.left(),.337f,.013f,y+3.109f,.35f,gold);
        w.select(p,1);
        Letter{w,q+n*.011f,n.left(),y+3.43f,.294f,dark}.glyph(L'P');
        float h=y+2.93f;
        for(auto c:std::wstring_view(L"다은공영주차장")){
            Letter{w,q,n.left(),h,.242f,white}.glyph(c);h-=.309f;
        }
    }
}

void island(World& w,float x,float z,float length,float width){
    V p=at(x,z);
    int n=int(ceilf(length/.436f));
    w.select(p);
    w.solid(p,east,length,width);
    for(int i=0;i<n;i++){
        V q=p+east*(length*((i+.5f)/n-.5f));
        w.box(q,east,length/n,width,w.ground(q)-.027f,.208f,i%2?dark:gold);
    }
    w.roadMask(p-east*(length*.48f),p+east*(length*.48f),width*.55f,2,.7f);
}
void canopy(World& w,float y){
    // The two barrel roofs meet along the centre island; ribs follow
    // the same arc as the panels so the edges stay joined at a distance.
    constexpr float length=5.33f,mid=-5.85f;
    Paint skylight{0x74b5ac,CarPaint};
    for(float s:{-1.f,1.f}){
        auto roof=[&](float x,int j){
            float a=j*(1.f/6)-1;
            return P{at(x,gate+s*2.04f+a*2.035f),y+3.38f+.73f*(1-a*a)};
        };
        w.select(at(mid,gate));
        for(int j=0;j<12;++j){
            float a=mid-length*.5f,b=mid+length*.5f;
            w.quad(roof(a,j),roof(b,j),roof(b,j+1),roof(a,j+1),skylight);
            for(int i=0;i<=5;i++){
                float x=a+i*length/5;
                w.pole(roof(x,j),roof(x,j+1),i==0||i==5?.066f:.034f,metal,6);
            }
        }
        for(int j:{0,6,12})w.pole(roof(mid-length*.5f,j),roof(mid+length*.5f,j),.044f,silver);
        for(float x:{-7.94f,-3.8f}){
            V foot=at(x,gate+s*.46f);
            w.pole({foot,y+.13f},{foot,y+3.63f},.086f,metal,9);
            w.pole({foot,y+2.96f},roof(x,s>0?8:4),.047f,silver);
        }
        w.box(at(mid,gate+s*1.69f),east,1.67f,.13f,y+3.64f,.056f,{0xb8c6b8,Lantern});
    }
    V bar=at(-8.16f,gate-2.37f);
    w.box(bar,north,2.84f,.113f,y+2.40f,.36f,dark);
    for(float d:{-1.18f,1.18f})
        w.pole({bar+north*d,y+2.74f},{bar+north*d,y+3.66f},.022f,silver);
    w.select(bar,1);
    int k=0;
    for(auto c:std::wstring_view(L"제한높이 2.4M")){
        Letter{w,bar-east*.061f+north*((4-k)*.277f),-north,y+2.695f,.232f,gold}.glyph(c);
        ++k;
    }
}
void cabin(World& w,V p,float base,bool attendant){
    float l=attendant?1.84f:2.22f,d=attendant?1.2f:2.14f;
    w.select(p);
    w.box(p,east,l,d,base,.878f,metal);
    w.box(p,east,l-.056f,d-.056f,base+.875f,1.15f,glass);
    w.box(p,east,l+.21f,d+.21f,base+2.02f,.234f,silver);
    w.box(p,east,l+.24f,d+.24f,base+2.24f,.049f,dark);
    w.box(p,east,.65f,.5f,base+2.29f,.38f,metal);
    w.select(p,1);
    for(float s:{-1.f,1.f}){
        for(float t:{-1.f,1.f})
            w.box(p+east*(s*(l-.047f)*.5f)+north*(t*(d-.047f)*.5f),east,.061f,.061f,base+.87f,1.15f,silver);
        w.box(p+east*(s*l*.5f),north,.044f,.05f,base+.86f,1.18f,silver);
        V window=p+north*(s*d*.5f);
        w.box(window,east,.055f,.053f,base+.87f,1.18f,silver);
        w.box(window,east,l-.04f,.17f,base+.85f,.057f,silver);
        w.box(window,east,l*.62f,.028f,base+.18f,.53f,{0x205661,Metal});
        for(int i=0;i<4;++i)w.box(window+north*(s*.02f),east,l*(i?.41f:.54f),.012f,base+.586f-i*.094f,i?.013f:.035f,white);
    }
}
void reader(World& w,float side,float y){
    // Raised barrier and camera. The access lanes remain passable.
    V q=at(-5.89f+side*1.61f,gate+side*.32f);
    w.select(q);
    w.box(q,east,.422f,.498f,y+.17f,1.06f,silver);
    w.box(q,east,.47f,.516f,y+1.16f,.13f,dark);
    V arm=q+north*(side*.29f);
    w.box(arm,east,.087f,.078f,y+1.05f,2.32f,white);
    for(int i=0;i<5;i++)w.box(arm,east,.093f,.086f,y+1.22f+i*.43f,.19f,{0xca3928,CarPaint});
    V post=q+east*(side*.63f);
    w.box(post,north,.34f,.224f,y+.18f,1.31f,dark);
    w.box(post,north,.396f,.31f,y+1.45f,.37f,metal);
    V lens=post+east*(side*.17f);
    w.box(lens,north,.31f,.04f,y+1.5f,.229f,dark);
    w.pole({lens,y+1.609f},{lens+east*(side*.058f),y+1.609f},.066f,glass,10);
    w.select(q,1);
    V screen=q+north*(side*.256f);
    w.box(screen,east,.29f,.02f,y+.83f,.212f,glass);
    w.box(screen+north*(side*.014f),east,.2f,.017f,y+.905f,.044f,{0x4edb9a,Bulb});
    for(float x:{-9.04f,-3.06f}){
        V pin=at(x,gate+side*.36f);
        w.pole({pin,w.ground(pin)},{pin,w.ground(pin)+.77f},.046f,{0xcb4e28,CarPaint},8);
        for(float h:{.49f,.61f})w.pole({pin,w.ground(pin)+h},{pin,w.ground(pin)+h+.056f},.049f,white,8);
        w.block(pin,pin,.048f);
    }
    if(side<0){
        // Driver-facing status strip above the reader.
        V hood=post-east*.22f+north*.29f;
        w.box(hood,north,1.04f,.14f,y+1.95f,.252f,dark);
        w.pole({post,y+1.79f},{hood,y+1.96f},.034f,silver);
        for(int i=0;i<17;i++){
            V lamp=hood-east*.076f+north*((i-8)*.053f);
            w.box(lamp,north,.032f,.014f,y+2.054f,.034f,{i<5?0x4abf80u:0xd23322u,Bulb});
        }
    }
}
}
void control(World& w){
    V p=at(-5.84f,gate);
    float y=w.ground(p);
    island(w,-5.89f,gate,5.51f,1.52f);
    for(float s:{-1.f,1.f})island(w,-5.84f,gate+s*4.48f,4.62f,.48f);
    cabin(w,p,y+.18f,true);
    canopy(w,y);
    for(float s:{-1.f,1.f})reader(w,s,y);
    pylon(w);
    // Diverging arrow at entry, outward arrow at the payment lane.
    V tail=at(-5.23f,gate-2.47f);
    w.marking(tail-east*1.49f,tail+east*.48f,.165f);
    for(float s:{-1.f,1.f}){
        V a=tail+east*.46f,b=a+north*s;
        w.marking(a,b,.157f);
        w.tri({b+north*(s*.27f),w.ground(b)+.022f},{b-east*.34f-north*(s*.27f),w.ground(b)+.022f},
              {b+east*.34f-north*(s*.27f),w.ground(b)+.022f},{0xf4f0e1,RoadPaint});
    }
    arrow(w,at(-5.92f,gate+2.48f),-east,0,true,.62f);
    V booth=at(6.97f,-10.43f);
    cabin(w,booth,w.ground(booth)-.013f,false);
    w.solid(booth,east,2.22f,2.14f);
    for(auto q:{at(-8.78f,-6.83f),at(-8.78f,-10.43f),at(8.72f,-17.83f)}){
        float h=w.ground(q);
        w.select(q,1);
        w.pole({q,h},{q,h+1.92f},.035f,metal);
        w.block(q,q,.042f);
        float s=local(q).x>0?-1.f:1.f;
        w.box(q,north,.656f,.057f,h+1.41f,.64f,silver);
        w.box(q+east*(s*.03f),north,.629f,.013f,h+1.42f,.62f,{0x235da2,CarPaint});
        V face=q+east*(s*.042f);
        Letter{w,face-north*(s*.157f),north*s,h+1.98f,.288f,white}.glyph(L'P');
        Letter icon{w,face+north*(s*.135f),north*s,h+1.98f,.283f,white};
        icon.ring(3,1,.82f,.8f); icon.ring(3.3f,6.95f,2.54f,2.47f);
        icon.line(3,2.3f,3.8f,5.35f);icon.line(3.5f,3.4f,6.9f,3.4f);
        icon.line(3.8f,5.35f,7,5.35f);icon.line(7,5.35f,8.6f,8.9f);
        for(int i=0;i<3;i++)w.box(face,north,i?.42f:.54f,.013f,h+1.49f+i*.066f,.021f,white);
    }
}
}
