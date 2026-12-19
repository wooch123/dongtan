#include "northshops.hpp"

namespace village::mobility::northshops {
Lane::Lane(const World& w)
    :base(district::line(w.find(1082).pts.front(),w.find(1082).pts[1])){
    if(!w.localBuildings)return;
    auto add=[&](int id,V threshold,float side,float width){
        float s=along(threshold);
        V o=kerb(s,side);
        float depth=dot(threshold-o,base.u.left())*side;
        cuts.push_back({id,s,side,width*.5f,depth});
    };
    auto facade=[&](int id,int end,float t,float width,float side){
        const auto& p=w.find(id).pts;
        add(id,p[end-1]+(p[end]-p[end-1])*t,side,width);
    };
    // Two separate mouths with a narrow raised divider in between.
    facade(116,4,.845f,5.48f,1);
    facade(108,3,.127f,4.36f,1);
    // Recessed entry between Leaders and City Plus. The mouth is in
    // the setback between the two buildings rather than a shop bay.
    V gap=(w.find(108).pts[3]+w.find(103).pts[2])*.5f;
    add(103,gap+base.u.left()*2.52f,1,3.69f);
    facade(94,3,.866f,4.13f,1);
    facade(92,4,.205f,6.59f,1);
    facade(80,5,.15f,5.02f,-1);
    facade(78,2,.873f,3.85f,-1);
    facade(93,1,.139f,4.72f,-1);
    facade(85,1,.867f,4.29f,-1);
}

namespace {
constexpr Paint cream{0xb4ab9e,Granite},black{0x252629,Metal},yellow{0xe2ae3d,Metal},steel{0x787771,Steel};
struct Apron {
    World& w;
    const Lane& lane;
    const Cut& c;
    V at(float x,float t)const{return lane.kerb(c.s+x,c.side,t);}
    void tile(float l,float r,float a,float b,Paint mat,float y){
        auto pt=[&](float x,float z){
            V p=at(x,z);
            return P{p,w.ground(p)+y};
        };
        w.select(at(l,a),1);
        w.quad(pt(l,a),pt(r,a),pt(r,b),pt(l,b),mat,r-l,b-a,l,a);
    }
    void paving(){
        float d=c.depth-.042f;
        int n=max(2,int(ceilf(c.half*2/.454f)));
        for(int j=0;j<n;j++){
            float l=c.half*(2.f*j/n-1),r=c.half*(2.f*(j+1)/n-1);
            for(int i=0;i*.43f<d;i++){
                float a=i*.43f,b=min(a+.43f,d);
                bool edge=j==0||j==n-1;
                Paint paving(c.id==80?0x986e65u:c.id==116?0xb4aa95u:0xa39c91u,BrickGrey);
                if(c.id==92&&a<2.74f){
                    constexpr uint32_t palette[]={0x927067,0xaba48e,0xb18e6e,0x897e79,0xb9a596};
                    paving={palette[(i*3+j*13+i*j)%5],BrickGrey};
                }
                if(c.id==92&&a>2.74f)paving={0xa8a6a1,Granite};
                tile(l,r,a,b,edge?Paint{0x8d8376,Granite}:paving,.029f);
            }
            tile(l,r,-.11f,.19f,{0x9c998f,Granite},.031f);
        }
    }
    void grate(float start,float end,float d){
        if(d<=.18f)return;
        tile(start,end,d-.119f,d+.119f,black,.041f);
        for(float x=start;x<end-.05f;x+=.094f)
            tile(x,x+.035f,d-.124f,d+.124f,steel,.044f);
    }
    void post(float x,float t){
        V p=at(x,t);
        float h=w.ground(p);
        w.select(p,1);
        w.pole({p,h},{p,h+.783f},.073f,black,9);
        w.pole({p,h+.652f},{p,h+.702f},.074f,yellow,9);
        w.block(p,p,.073f);
    }
    void gutter(){
        // Split the water grate at the white centre channel in front
        // of Suseong. Keep the gap between its entrance and the ramp.
        if(c.id==92){
            grate(-c.half+.07f,-.23f,3.14f);
            grate(.23f,c.half-.07f,3.14f);
            tile(-.125f,.125f,3.25f,c.depth-.21f,cream,.038f);
            for(int i=0;i<12;i++){
                float d=c.depth-.25f-i*.296f;
                tile(-c.half+.098f,-c.half+.36f,d-.296f,d,i%2?black:yellow,.041f);
            }
            post(-c.half-.27f,.68f);
            post(c.half+.28f,.68f);
        }else if(c.id==94){
            // This is the separate ramp beside the larger garage.
            for(float side:{-1.f,1.f})for(int j=0;j<8;j++){
                float d=c.depth-.16f-j*.252f;
                float x=side*(c.half-.19f);
                tile(x-.135f,x+.135f,d-.252f,d,j%2?yellow:black,.042f);
            }
            grate(-c.half+.36f,c.half-.36f,c.depth-2.36f);
        }else{
            grate(-c.half+.25f,c.half-.25f,min(c.depth-.75f,2.99f));
            if(c.id==103){
                // The arm is well behind the shop line. The mirror
                // sits on the west reveal, facing the one-way lane.
                float d=c.depth-.23f;
                V a=at(-1.58f,d),b=at(1.64f,d);
                V dir=(b-a).unit();
                float h=w.ground(a);
                w.select(a,1);
                w.box(a,dir,.251f,.336f,h,1.187f,cream);
                for(int i=0;i<13;i++){
                    V p=a+(b-a)*((i+.5f)/13);
                    w.box(p,dir,.248f,.079f,h+.95f,.09f,i%2?Paint{0xbd4339,Metal}:Paint{0xf4eee6,Metal});
                }
                w.block(a,b,.091f);
                for(int j=-4;j<=4;j++)
                    tile((j-.5f)*.383f,(j+.5f)*.383f,d-.932f,d-.592f,j%2?black:yellow,.042f);
                V p=at(-1.63f,d-1.48f);
                float y=w.ground(p);
                w.pole({p,y},{p,y+2.52f},.036f,{0xd06539,Metal},8);
                w.block(p,p,.059f);
                w.pole({p,y+1.47f},{p-dir*.074f,y+1.47f},.274f,{0xf4dcb6,Steel},14);
                w.pole({p,y+1.47f},{p+dir*.04f,y+1.47f},.251f,{0x8d9292,Glass},14);
            }
        }
        // Rainwater catch basins at the edge of the travel lane.
        if(c.id==116||c.id==78||c.id==108||c.id==92){
            float d=-c.half-.61f;
            for(int i=0;i<7;i++)
                tile(d+i*.071f,d+i*.071f+.037f,-.257f,-.058f,black,.035f);
        }
    }
};
}
void thresholds(World& w,const Lane& lane){
    for(auto& c:lane.cuts){
        Apron apron{w,lane,c};
        w.roadMask(apron.at(0,.98f),apron.at(0,c.depth-.51f),c.half-.16f,3,.3f);
        apron.paving();
        apron.gutter();
    }
}
}
