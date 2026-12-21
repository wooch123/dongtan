#pragma once
#include "northshops.hpp"
#include "mallramp.hpp"

namespace village::mobility::northshops {
// The side entrance of City Plus is a separate parking ramp. Its red
// arm remains down. Everything here is measured from the road cut.
struct CityEntry {
    World& w;
    const Lane& lane;
    const Cut& c;
    V u=lane.base.u,in=u.left();
    V at(float x,float d)const{return lane.kerb(c.s+x,c.side,d);}
    float stop=c.depth-.23f;
    float datum=w.ground(at(0,stop));
    static constexpr Paint yellow{0xe0b138,Metal},black{0x232329,Metal},alloy{0x989697,Steel};
    void mirror(){
        // June shows the pressed back and the oblique bracket. The
        // glass faces the vehicle climbing out.
        V p=at(-1.736f,cityMirrorDepth);
        float h=w.ground(p)+.025f;
        w.select(p,1);
        auto post=[&](float a,float b,float r,Paint m){w.pole({p,h+a},{p,h+b},r,m,10);};
        post(-.027f,2.31f,.038f,{0xc66635,Metal});
        post(0,.047f,.075f,{0x754630,Metal});
        post(2.306f,2.344f,.042f,black);
        w.oval({p,h+2.34f},.041f,.012f,.041f,black);
        post(1.85f,1.967f,.039f,{0xe1dbcf,Plain});
        post(1.156f,1.246f,.047f,alloy);
        w.block(p,p,.057f);
        V n=u*.69f+in*.72381f,t=u*.72381f-in*.69f;
        V centre=p+n*.133f;
        auto pt=[&](float x,float y,float z){return P{centre+t*x+n*z,h+1.2f+y};};
        w.pole({p,h+1.2f},pt(0,0,-.034f),.043f,alloy,9);
        w.block(centre-t*.323f,centre+t*.323f,.04f);
        const Paint edge{0xa54930,Metal},rear{0x898684,Steel};
        auto ring=[&](float angle,float r,float z){return pt(cosf(angle)*r,sinf(angle)*r,z);};
        for(int i=0;i<28;i++){
            float a=2*pi*i/28,b=2*pi*(i+1)/28;
            w.tri(pt(0,0,-.023f),ring(a,.365f,-.023f),ring(b,.365f,-.023f),rear);
            w.quad(ring(a,.366f,-.024f),ring(b,.366f,-.024f),ring(b,.366f,.026f),ring(a,.366f,.026f),edge);
            w.quad(ring(a,.366f,.026f),ring(b,.366f,.026f),ring(b,.343f,.027f),ring(a,.343f,.027f),edge);
            if(i%4==0)w.pole(ring(a,.146f,-.028f),ring(a,.333f,-.028f),.011f,alloy,5);
        }
        // Shared normals across the convex face keep the highlight
        // continuous. Use the clear coat without a second scene pass.
        auto& mesh=*w.active;
        unsigned first=unsigned(mesh.vert.size());
        auto lens=[&](float x,float y){
            P normal=P{n+t*(.94f*x),.94f*y}.unit();
            // The shader reads paint per triangle. Vary the reflected
            // light with the surface normal only.
            mesh.vert.push_back({pt(x,y,.083f-.47f*(x*x+y*y)),normal,{x,y},Paint{0xbac8cf,CarPaint}.code()});
        };
        lens(0,0);
        for(unsigned j=0;j<5;j++)for(unsigned i=0;i<28;i++){
            float a=2*pi*i/28,r=(j+1)*.0688f;
            lens(r*cosf(a),r*sinf(a));
            unsigned b=first+1+j*28,k=b+i,l=b+(i+1)%28;
            if(j==0)mesh.idx.insert(mesh.idx.end(),{first,k,l});
            else mesh.idx.insert(mesh.idx.end(),{k-28,k,l,k-28,l,l-28});
        }
        w.box(centre-n*.041f,t,.202f,.031f,h+1.116f,.169f,alloy);
        for(float s:{-1.f,1.f}){
            w.box(centre+t*(s*.089f)-n*.046f,t,.033f,.022f,h+.988f,.426f,{0x635f59,Steel});
            for(float sign:{-1.f,1.f})
                w.pole(pt(.09f*s,.146f*sign,-.054f),pt(.09f*s,.146f*sign,-.073f),.014f,alloy,6);
        }
    }

    // The coping belongs to the left ramp return. It starts behind
    // the two existing bins and carries the vertical warning light.
    void returnWall(){
        V p=at(-1.923f,6.78f);
        w.select(p,1);
        float y=w.ground(p);
        w.solid(p,u,.504f,2.932f);
        w.box(p,u,.504f,2.932f,y-.066f,1.541f,{0x684d46,Granite});
        for(int i=0;i<6;i++){
            auto q=p+in*((i-2.5f)*.488f);
            for(int j=0;j<3;j++)
                w.box(q+u*.255f,u,.014f,.481f,y+.046f+.458f*j,.45f,
                      {(i+j)%3?0x916b5du:0x8a6157u,Granite});
        }
        V toe=p-in*1.47f;
        w.box(toe,u,.478f,.016f,y+.156f,1.055f,{0xac8373,Granite});
        for(float side:{-1.f,1.f}){
            w.box(toe+u*(side*.122f),u,.236f,.017f,y+1.22f,.184f,{0xbca390,Stone});
            w.box(toe+u*(side*.207f)-in*.009f,u,.064f,.008f,y+.152f,1.056f,{0xb59484,Granite});
        }
        w.box(toe-in*.009f,u,.497f,.016f,y+.027f,.116f,{0x493a33,Granite});
        w.box(toe-in*.009f,u,.506f,.022f,y+1.412f,.039f,{0x5a423b,Granite});
        w.box(p,u,.571f,3.006f,y+1.449f,.091f,{0xa18d7f,Granite});
        for(int i=0;i<9;i++){
            float x=.034f*sinf(i*1.63f);
            w.box(p+u*(.061f*(i-4))-in*1.504f,u,.013f+.007f*(i%3),.003f,
                  y+1.484f+x,.017f+fabsf(x)*.54f,{i%3?0x786b58u:0xc6ad97u,Granite});
        }
        w.box(p,u,.426f,2.888f,y+1.537f,.023f,{0x3f382b,Plain});
        for(int j=0;j<7;j++){
            // Train the crowns along the narrow bed. Keep low branches
            // behind the beacon and clear of the adjacent shop corner.
            V q=p+in*(.35f*j-1.036f);
            w.pole({q,y+1.54f},{q+u*.053f,y+2.42f},.022f,{0x645447,Bark},5,.38f);
            for(int k=0;k<9;k++){
                float f=j*2.9f+k*2.4f;
                float h=y+1.705f+.143f*k+.069f*sinf(j*5.f)+.074f*cosf(f);
                bool high=h>y+2.62f;
                float reach=high?.32f:.254f;
                V a=q+u*((high?.238f:.119f)*(1+sinf(f)))+in*(.147f*cosf(f));
                if(!j&&high)a=a-in*.33f;
                w.pole({q,y+1.62f+.092f*k},{a,h},.011f,{0x71624a,Bark},5,.24f);
                // Small crossed sprays keep the silhouette porous. Fixed
                // phase avoids changing the random stream for other lots.
                for(int l=0;l<21;l++){
                    V d=u*cosf(f+l*2.4f)+in*sinf(f+l*2.4f);
                    float length=reach*(.61f+.077f*(l%6));
                    V tip=a+d*length;
                    tip=tip+u*max(0.f,-.114f-dot(tip-p,u));
                    if(!high)tip=tip+in*max(0.f,-1.239f-dot(tip-p,in));
                    P b{tip,h+.012f*l+.047f*sinf(f+l)};
                    float roll=f+l*1.77f;
                    P r=P{d.left()*cosf(roll),sinf(roll)}*(.075f+.009f*(l%4));
                    unsigned tint=k<2?0x91a47cu:k<6?0xadb57du:0xc5ce8du;
                    w.quad(b-r,b+r,P{a,h}+r,P{a,h}-r,{tint,Sprig},1,1);
                }
            }
        }
        V lamp=at(-1.852f,5.319f);
        w.pole({lamp,y+1.476f},{lamp,y+1.732f},.031f,alloy);
        w.box(lamp,u,.194f,.163f,y+1.654f,.686f,{0x585652,Steel});
        w.face(lamp-in*.083f,u,.153f,y+1.681f,.63f,{0x27538b,Plain});
        int k=0;
        for(auto ch:std::wstring_view(L"출차주의"))
            mallramp::lettering(w,lamp-in*.086f,u,y+2.266f-.142f*k++,.106f,{&ch,1},{0xdce4e5});
        w.pole({lamp,y+2.34f},{lamp,y+2.386f},.079f,black,10);
        w.oval({lamp,y+2.409f},.066f,.077f,.066f,{0xbc2224,Bulb},10,5);
        // Two pipes return around the leading corner of the wall.
        for(float a:{.41f,.692f}){
            for(int j=0;j<8;j++){
                float d=5.229f+j*.226f;
                w.pole({at(-1.603f,d),y+a},{at(-1.603f,d+.226f),y+a},.031f,j%2?black:yellow,8);
            }
            w.pole({at(-1.603f,5.229f),y+a},{at(-1.956f,5.229f),y+a},.031f,black,8);
            w.oval({at(-1.603f,5.229f),y+a},.037f,.037f,.037f,yellow,7,4);
            for(float d:{5.46f,6.79f})
                w.pole({at(-1.603f,d),y+a},{at(-1.692f,d),y+a},.021f,alloy);
        }
        w.block(at(-1.603f,5.229f),at(-1.603f,7.036f),.035f);
    }
    void edge(){
        // Kerbs continue behind the transverse drain. The painted
        // bands get darker in the shadow, including the inner face.
        for(float side:{-1.f,1.f}){
            float x=side*1.598f;
            for(int i=0;i<10;i++){
                float d=5.71f+.265f*i;
                float h=w.ground(at(x,d));
                Paint band=i%2?Paint{0x302e2b,Granite}:Paint{0xbc913d,Granite};
                w.box(at(x,d),u,.159f,.264f,h-.012f,.157f,band);
                w.box(at(x,d),u,.16f,.264f,h+.145f,.017f,{0x797474,Granite});
                if(i%3==0)
                    w.box(at(x-side*.08f,d-.044f),in,.064f,.004f,h+.085f,.019f,{0x927f6b,Granite});
            }
            w.block(at(x,5.657f),at(x,8.095f),.08f);
        }
        // Worn, shallow speed hump behind the grate, flush at both toes.
        for(int j=-4;j<=4;j++){
            auto pt=[&](float t,float z,float h){
                V p=at((j+t)*.337f,stop+z);
                return P{p,w.ground(p)+h};
            };
            for(int k=0;k<6;k++){
                auto row=[&](float t,int step){
                    return pt(t,-.932f+step*.056f,.034f+.036f*sinf(pi*step/6));
                };
                w.quad(row(-.5f,k),row(.5f,k),row(.5f,k+1),row(-.5f,k+1),j%2?black:yellow);
            }
        }
    }
    void control(){
        float h=datum;
        V a=at(-1.58f,stop),b=at(1.64f,stop),axis=(b-a).unit();
        V base=a+in*.256f;
        w.select(base,1);
        w.box(base,u,.339f,.491f,h-.018f,.161f,{0x605951,Granite});
        w.box(base,u,.289f,.425f,h+.14f,1.026f,{0xb2aba4,Metal});
        w.box(base,u,.314f,.449f,h+1.16f,.052f,{0x4c5051,Steel});
        w.box(base-in*.219f,u,.253f,.018f,h+.26f,.674f,{0x918c83,Steel});
        for(int i=0;i<6;i++)w.face(base-in*.232f,u,.18f,h+.37f+i*.03f,.012f,black);
        w.solid(base,u,.332f,.468f);
        w.pole({base,h+1.033f},{base-in*.288f,h+1.033f},.093f,alloy,12);
        // A single red light strip runs along the closed arm.
        V arm=(a+b)*.5f;
        float length=(b-a).len();
        w.box(arm,axis,length,.056f,h+.995f,.081f,{0xa4a09b,Steel});
        w.face(arm-axis.left()*.032f,axis,length-.18f,h+1.002f,.062f,{0x90262b,Plain});
        w.face(arm-axis.left()*.034f,axis,length-.19f,h+1.018f,.029f,{0xfd423c,Bulb});
        w.block(a,b,.091f);
    }
    void portal(){
        // The camera cannot see past the dark part below the sign.
        // Close the visible entrance beyond the arm, with a short
        // shaded return to hide the open passage behind it.
        float z=stop+.508f,h=datum;
        V p=at(0,z);
        w.select(p,0);
        w.solid(at(0,stop+1.719f),u,3.924f,2.896f);
        w.box(p+in*1.291f,u,3.981f,2.604f,h+2.294f,.572f,{0x65524c,Granite});
        w.box(p-in*.044f,u,3.847f,.094f,h+2.347f,.413f,{0x3d2d30,Metal});
        w.box(p-in*.076f,u,3.919f,.136f,h+2.803f,.068f,{0x9b897b,Granite});
        w.box(p+in*2.592f,u,3.987f,.182f,h-.105f,2.401f,{0x0d141c,Plain});
        for(float side:{-1.f,1.f}){
            w.box(p+in*1.292f+u*(1.855f*side),u,.274f,2.606f,h-.09f,2.387f,{0x302e30,Granite});
            w.box(p+u*(1.848f*side),u,.304f,.241f,h-.088f,2.407f,{0x6f574e,Granite});
        }
        w.select(p,1);
        mallramp::lettering(w,p-in*.096f-u*.075f,u,h+2.712f,.287f,L"씨티플러스 주차장",{0xe4b841,Plain});
        w.oval({p-in*.106f+u*1.585f,h+2.548f},.209f,.033f,.046f,{0xaa3838,Bulb},10,4);
        for(float x:{-1.175f,.976f}){
            w.box(at(x,z+1.509f),u,.54f,.128f,h+2.21f,.09f,{0x252933,Metal});
            w.face(at(x,z+1.441f),u,.439f,h+2.213f,.045f,{0x79afba,Illuminated});
        }
        for(int k=0;k<14;k++){
            float d=stop+.213f*k;
            unsigned col=0x474346u-min(12,k)*0x050504u;
            w.box(at(0,d+.106f),u,3.429f,.214f,h-.097f,.172f,{col,Granite});
        }
        for(float s:{-1.f,1.f}){
            for(int j=0;j<7;j++){
                V q=at(s*1.695f,z+.19f+.336f*j);
                w.box(q,in,.325f,.025f,h+.183f,1.931f,{0x302a2b-j*0x030202u,Granite});
                w.box(q,in,.328f,.037f,h+.114f,.076f,{j%2?0x282528u:0x594323u,Metal});
            }
        }
    }
    void build(){
        mirror();
        returnWall();
        edge();
        control();
        portal();
    }
};
}
