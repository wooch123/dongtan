#include "sections.hpp"

namespace village::mobility::levels {
namespace {
constexpr Paint wall{0xc5c7bc,Plain}, kerb{0xe1a22c,Plain}, iron{0x434b50,Steel},
    enamel{0xf2efe3,Metal}, white{0xf6f1db,Plain}, blue{0x237199,Plain},
    teal{0x227871,Plain}, amber{0x984627,CarPaint}, lamp{0xfff4cf,Bulb};
const V u=-daeun::east,v=-daeun::north;

// Split the terrain triangles along all four edges. Keep their original
// normals, height and UV interpolation outside the shaft. No changes to
// World::ground, which is also sampled by road traffic and the minimap.
void excavate(World& w){
    for(auto& [id,b]:w.batches){
        if(b.detail|| (b.center-ramp(cut*.5f,0)).len()>61)continue;
        vector<uint32_t> out;out.reserve(b.idx.size()+330);
        for(size_t i=0;i<b.idx.size();i+=3){
            auto first=b.idx.begin()+i;
            auto vertex=b.vert[*first];
            if(vertex.color!=Paint(0xffffff,Ground).code()||
               (vertex.p.flat()-ramp(cut*.5f,0)).len()>16){
                out.insert(out.end(),first,first+3);continue;
            }
            vector<uint32_t> poly(first,first+3);
            for(int face=0;face<4&&!poly.empty();face++){
                auto dist=[&](uint32_t j){
                    V a=garageLocal(b.vert[j].p.flat());
                    return face==0?a.x:face==1?cut-a.x:face==2?half+.07f-a.z:half+.07f+a.z;
                };
                vector<uint32_t> keep,inside;
                auto last=poly.back();
                for(auto j:poly){
                    float x=dist(last),y=dist(j);
                    if((x<0)!=(y<0)){
                        float t=x/(x-y);
                        Vertex a=b.vert[last],r=b.vert[j];
                        a.p=a.p+(r.p-a.p)*t;a.n=a.n+(r.n-a.n)*t;a.uv=a.uv+(r.uv-a.uv)*t;
                        auto k=uint32_t(b.vert.size());b.vert.push_back(a);
                        keep.push_back(k);inside.push_back(k);
                    }
                    (y<0?keep:inside).push_back(j);
                    last=j;
                }
                for(size_t n=2;n<keep.size();n++)out.insert(out.end(),{keep[0],keep[n-1],keep[n]});
                poly.swap(inside);
            }
        }
        b.idx.swap(out);
    }
}
void arrow(World& w,float x,float z,float side,float y){
    V a=ramp(x,z),dir=u*side;
    w.box(a,dir,2.35f,.136f,y,.006f,white);
    for(float s:{-1.f,1.f}){
        V line=dir*.78f+v*(s*.46f);
        w.box(a+dir*1.18f-line*.5f,line.unit(),line.len()+.06f,.15f,y,.006f,white);
    }
}
void sign(World& w,V q,float y,float size,bool parking,float facing=-1.f){
    auto stroke=[&](float x,float h,float dx,float dh){
        V a=q+v*(facing*size*x),b=a+v*(facing*size*dx);
        w.pole({a,y+h*size},{b,y+(h+dh)*size},size*.065f,white,6);
    };
    stroke(-.36f,0,0,1);stroke(-.36f,1,.47f,0);stroke(.11f,1,.12f,-.12f);
    stroke(.23f,.88f,0,-.27f);stroke(.23f,.61f,-.12f,-.11f);stroke(.11f,.5f,-.47f,0);
    if(!parking){
        stroke(.11f,.5f,.13f,-.11f);stroke(.24f,.39f,0,-.29f);
        stroke(.24f,.1f,-.13f,-.1f);stroke(.11f,0,-.47f,0);
        stroke(.74f,0,0,1);stroke(.74f,1,-.2f,-.2f);
    }
}
void entrance(World& w){
    w.roadMask(ramp(-4.9f,0),ramp(-.04f,0),half+.24f,0,.26f);
    w.select(ramp(10,0));
    const float datum=w.ground(ramp(0,0));
    // Fill the mouth with sloping concrete and three contrasting curbs.
    for(int i=0;i<58;i++){
        float x=i*.5f;
        auto p=[&](float a,float b,float h=0){return P{ramp(a,b),rampHeight(w,a,b)+h};};
        w.quad(p(x,-half),p(x,half),p(x+.5f,half),p(x+.5f,-half),{0x626261,Plain});
        for(float side:{-1.f,1.f}){
            float z=half*side;
            float high=x<cut?datum+.52f:slab(w)+3.39f;
            w.quad(p(x,z,-.11f),p(x+.5f,z,-.11f),{ramp(x+.5f,z),high},{ramp(x,z),high},wall);
            float band=(half-.012f)*side;
            w.quad(p(x,band,.76f),p(x+.5f,band,.76f),p(x+.5f,band,.95f),p(x,band,.95f),teal);
            for(float d:{.13f,half-.09f}){
                float b=d*side;
                w.box(ramp(x+.25f,b),u,.506f,.18f,rampHeight(w,x+.25f,b)-.09f,.238f,i%2?iron:kerb);
            }
        }
        w.box(ramp(x+.25f,0),u,.505f,.32f,rampHeight(w,x+.25f,0)-.11f,.26f,wall);
        if(i%4==1)for(float s:{-1.f,1.f}){
            float b=s*1.75f;
            w.quad(p(x,b-1.33f,.009f),p(x,b+1.33f,.009f),
                   p(x+.072f,b+1.33f,.009f),p(x+.072f,b-1.33f,.009f),iron);
        }
    }
    // The pavement collision grid seals both sides of the cut. Only the
    // active walker's ramp layer traverses the throat past the ticket island.
    w.solid(ramp((cut+.58f)*.5f,0),u,cut-.58f,half*2+.33f);
    w.block(ramp(0,0),ramp(.8f,0),divider);
    for(float s:{-1.f,1.f}){
        float z=s*(half+.12f);
        w.block(ramp(0,z),ramp(cut,z),.14f);
        w.box(ramp(cut*.5f,z),u,cut+.02f,.28f,datum-1.3f,1.89f,wall);
        w.box(ramp(cut*.5f,z),u,cut+.02f,.31f,datum+.59f,.08f,iron);
    }
    w.box(ramp(cut,0),v,7.46f,.32f,datum-1.39f,2.01f,wall);
    // Amber shelter with paired ribs and a raised central arch.
    auto roof=[&](float a,float t){
        return P{ramp(a,t*3.74f),datum+3.21f+.89f*(1-t*t)-.028f*a};
    };
    for(int j=0;j<=10;j++){
        float x=cut*j/10;
        for(float s:{-1.f,1.f}){
            V post=ramp(x,s*3.52f);
            w.pole({post,datum+.33f},roof(x,s*.94f),.081f,amber);
            if(j%2==0){
                float y=rampHeight(w,x,s*2)+2.42f;
                w.box(ramp(x,s*3.25f),u,1.07f,.069f,y,.083f,lamp);
            }
        }
        for(int k=-10;k<10;k++){
            float a=k*.1f,b=(k+1)*.1f;
            P p=roof(x,a),q=roof(x,b);
            w.pole(p,q,.068f,enamel,6);
            if(j==10)continue;
            float end=cut*(j+1)/10;
            w.quad(p,q,roof(end,b),roof(end,a),{0x985734,Metal});
            if(k%2==0)w.pole(p,roof(end,a),.034f,iron,5);
        }
    }
    for(float s:{-1.f,1.f}){
        w.box(ramp(.05f,s*1.75f),v,2.78f,.17f,datum+2.58f,.56f,iron);
        w.box(ramp(-.05f,s*1.75f),v,2.61f,.04f,datum+2.61f,.044f,s>0?Paint(0xff5141,Bulb):Paint(0x51eaab,Bulb));
        sign(w,ramp(-.08f,s*1.75f+.37f),datum+2.73f,.308f,true);
        sign(w,ramp(-.08f,s*1.75f-.14f),datum+2.73f,.308f,false);
    }
    for(float x:{1.53f,3.47f}){
        float y=rampHeight(w,x,0);
        w.box(ramp(x,0),u,.78f,.394f,y+.09f,1.3f,iron);
        w.box(ramp(x,0),u,.81f,.41f,y+1.38f,.74f,enamel);
        for(float s:{-1.f,1.f}){
            w.box(ramp(x,s*.211f),u,.59f,.025f,y+1.54f,.43f,{0x1c333c,Glass});
            w.box(ramp(x,s*.213f),u,.33f,.037f,y+1.14f,.079f,kerb);
        }
        for(int i=0;i<7;i++)w.box(ramp(x,0),u,.104f,.08f,y+2.12f+i*.17f,.17f,i%2?white:Paint(0xb63125));
    }
    // Keep a clear passage beneath the tail as it meets the concrete slab.
    const float ceiling=slab(w)+3.13f;
    w.box(ramp((run+cut)*.5f,0),u,run-cut,half*2,ceiling,.3f,wall);
    w.box(ramp(cut,0),v,half*2,.17f,ceiling,datum+2.8f-ceiling,iron);
    w.box(ramp(cut-.13f,0),v,half*2,.18f,ceiling-.07f,.12f,kerb);
    for(int i=-6;i<=6;i++)
        w.box(ramp(cut-.224f,.51f*i),v,.22f,.015f,ceiling-.07f,.122f,iron);
    for(float s:{-1.f,1.f}){
        V p=ramp(cut-2.1f,s*2.93f);
        w.light({p,ceiling-.54f},4.28f,12.3f,{.99f,.81f,.52f});
        V a=ramp(-.28f,s*(half+.15f)),b=ramp(-3.6f,s*(half+.15f));
        w.marking(a,b,.08f,0xe2b045);
        for(int j=0;j<4;j++){
            V q=ramp(-.29f-.85f*j,s*(half+.34f));
            float h=w.ground(q);
            w.pole({q,h-.06f},{q,h+.82f},.062f,iron,8);
            w.pole({q,h+.64f},{q,h+.74f},.064f,kerb,8);
            w.block(q,q,.069f);
        }
    }
}
void hall(World& w){
    const float y=slab(w),m=(room+back)*.5f,z=(farWall-half)*.5f;
    auto section=[&](float x){
        int k=clamp(int((x-run)/12),0,8);
        auto& b=w.batches[garageBegin+k];
        b.detail=1;b.center=ramp(run+6+12.f*k,z);w.active=&b;
    };
    section(run);
    w.box(ramp(m,z),u,back-room+.22f,farWall+half,y-.22f,.22f,{0x869b8d,Plain});
    w.box(ramp(m,z),u,back-room+.23f,farWall+half,y+3.13f,.25f,wall);
    auto border=[&](V p,V axis,float width){
        w.box(p,axis,width,.16f,y,3.14f,wall);
        w.box(p,axis,width,.185f,y+.74f,.49f,teal);
        w.box(p,axis,width,.19f,y+.08f,.11f,iron);
    };
    border(ramp(m,-half),u,back-room+.22f);
    border(ramp(m,farWall),u,back-room+.22f);
    border(ramp(back,z),v,farWall+half);
    border(ramp(room,(farWall+half)*.5f),v,farWall-half);
    for(float r:{0.f,16.05f}){
        w.box(ramp(m,r),u,back-room,.074f,y+.002f,.006f,{0xd1d6c4});
        for(int k=0;k<6;k++){
            float x=38+k*15.f;
            for(float side:{-1.f,1.f})arrow(w,x,r-1.54f*side,side,y+.012f);
        }
        for(float s:{-1.f,1.f}){
            float a=r+s*1.52f;
            float h=y+2.96f;
            w.pole({ramp(room,a),h},{ramp(back,a),h},.076f,s>0?Paint(0xa04130,Metal):iron,6);
        }
    }
    for(int i=0;i<=30;i++){
        float x=37.975f+i*2.65f;
        section(x);
        for(float a:{5.57f,10.79f})w.box(ramp(x,a),v,5.14f,.075f,y,.013f,white);
        if(!column(i))continue;
        for(float a:{.06f,15.93f}){
            V p=ramp(x,a);
            w.box(p,u,.4f,6.55f,y+2.77f,.375f,wall);
            w.box(p,u,.194f,3.4f,y+2.698f,.08f,iron);
            w.box(p,u,.143f,3.33f,y+2.683f,.023f,lamp);
            w.light({p,y+2.60f},4.8f,13.7f,{.86f,.95f,1.f});
        }
        V p=ramp(x,8.18f);
        w.box(p,u,.68f,.68f,y,3.14f,wall);
        w.box(p,u,.706f,.706f,y+.93f,1.11f,i<15?teal:blue);
        for(int k=0;k<4;k++)w.box(p,u,.73f,.73f,y+k*.205f,.205f,k%2?iron:kerb);
        for(float s:{-1.f,1.f})sign(w,p+u*(s*.38f)-v*(s*.08f),y+1.30f,.42f,false,s);
        w.box(p,u,.39f,farWall+half-.9f,y+2.81f,.32f,wall);
    }
    spaces([&](Bay b){
        section(b.x);
        for(float s:{-1.f,1.f}){
            V p=ramp(b.x+s*.57f,b.row?8.47f:7.89f);
            w.box(p,u,.63f,.144f,y,.113f,iron);
            w.box(p,u,.23f,.15f,y+.084f,.035f,kerb);
        }
        if(occupied(b.row,b.col))
            indoorCar(w,ramp(b.x,b.z),v*(b.row?1.f:-1.f),y,b.col+2*b.row);
    });
}
}
void buildGarage(World& w){
    excavate(w);
    entrance(w);
    hall(w);
}
}
