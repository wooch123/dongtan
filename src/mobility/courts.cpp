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
    // June 2026 street views. The three adjacent entrances have
    // different laying patterns even where their kerbs are continuous.
    void approach(){
        const bool park=c.id==94,city=c.id==103;
        const float length=c.depth-.042f;
        const float seam=min(length,city?3.48f:park?3.18f:2.76f);
        auto shade=[&](int row,int column){
            unsigned key=(unsigned(row)*139057u+unsigned(column)*65267u)^unsigned(c.id);
            key=(key^(key>>12))*2654435761u;
            unsigned k=key>>24;
            unsigned tone=city?0xb5b1a7u:park?0x655d5au:0x766e68u;
            if(park&&k<13)tone=k<7?0x9b958bu:0x976f61u;
            if(!city&&!park){
                // Muted grey by the road, ochre and brown around the
                // repair towards the parking entrance.
                if(k<32||k<unsigned(row*6))tone=k%2?0x9b7667u:0xa68a6eu;
                else if(k>206)tone=0x807973u;
            }
            return tone+((key>>16)&15u)*0x010101u;
        };
        // A narrow joint exposes the bedding course. Follow the terrain
        // at all corners, including the two rounded curb returns.
        float step=city?.158f:.112f;
        int row=0;
        for(float a=.16f;a<length-.001f;++row){
            bool street=a<seam;
            float end=street?seam:length;
            float b=a+(street?step:park?.62f:.19f);
            if(b>end-.012f)b=end;
            float pitch=street?step*2:park?.87f:.19f;
            float shift=street&&row%2?pitch*.5f:0;
            float edge=c.half-.082f;
            for(int col=0;;++col){
                float l=-edge+col*pitch-shift,r=min(edge,l+pitch);
                if(l>=edge)break;
                l=max(l,-edge);
                if(r-l<.009f)continue;
                unsigned color=street?shade(row,col):park?0xafa99fu:city?0x938d84u:0x999999u;
                tile(l+.0025f,r-.0025f,a+.0025f,b-.0025f,{color,Granite},.029f);
            }
            for(float side:{-1.f,1.f}){
                float x=side*(c.half-.041f);
                tile(x-.041f,x+.041f,a,b,{0x888580,Granite},.031f);
            }
            a=b;
        }
        int n=int(ceilf(c.half*2/.91f));
        for(int j=0;j<n;++j){
            float l=c.half*(2.f*j/n-1),r=c.half*(2.f*(j+1)/n-1);
            tile(l+.003f,r-.003f,-.108f,.16f,{0x989690,Granite},.031f);
            tile(l+.003f,r-.003f,-.12f,-.085f,{0x777571,Granite},.032f);
        }
        if(park)tile(-c.half,c.half,seam-.082f,seam+.082f,{0xd6d2c9,Granite},.036f);
        if(city||park){
            // Short arcs on the footway side, not new physical obstacles
            // in the car turning envelope.
            for(float side:{-1.f,1.f}){
                auto pt=[&](int i,float radius){
                    float theta=(pi*.5f)*i/12;
                    V p=at(side*(c.half+.67f-radius*sinf(theta)),.84f-radius*cosf(theta));
                    return P{p,w.ground(p)+.035f};
                };
                for(int i=0;i<12;++i){
                    w.select(pt(i,.70f).flat(),1);
                    w.quad(pt(i,.61f),pt(i+1,.61f),pt(i+1,.74f),pt(i,.74f),{0x928e85,Granite});
                }
            }
            float x=city?-c.half-.49f:c.half+.56f;
            // Cover clips a unit disc from a signed UV square. Sample the
            // slope at all four corners instead of leaving an open rim.
            auto lid=[&](float s,float t){
                V p=at(x+s*.253f,1.11f+t*.253f);
                return P{p,w.ground(p)+.024f};
            };
            w.select(at(x,1.11f),1);
            w.quad(lid(-1,-1),lid(1,-1),lid(1,1),lid(-1,1),{0x554c45,Cover},2,2,-1,-1);
        }
    }
    void passage(){
        // The two neighbouring drives have different depths and brick
        // patterns. Keep the raised separator between them open to view.
        bool low=c.id==78;
        float edge=c.half-.084f;
        float landing=c.depth-(low?1.29f:4.55f);
        for(int j=0;;++j){
            float a=.18f+j*.128f;
            if(a>=landing-.006f)break;
            float b=min(landing,a+.128f);
            for(int i=0;;++i){
                float l=-edge+(i-.5f*(j%2))*.242f,r=min(edge,l+.242f);
                if(l>=edge)break;
                l=max(l,-edge);
                unsigned k=(i*1171u+j*2843u)*2654435761u;
                k=(k^(k>>13))*2246822519u;
                unsigned shade=low?0x7a6e69u:0x8a6360u;
                if(low&&(k>>24)<59)shade=k%2?0x988469u:0x896b60u;
                if((k>>24)>227)shade=low?0x665a54u:0x78575au;
                tile(l+.003f,r-.003f,a+.003f,b-.003f,{shade+((k>>16)&15)*0x010101u,Granite},.029f);
            }
        }
        Paint mix{low?0xa39c91u:0x986e65u,BrickGrey};
        for(float a=landing;a<c.depth-.044f;a+=.294f)
            for(float x=-edge;x<edge-.003f;x+=.342f)
                tile(x,min(edge,x+.342f),a,min(c.depth-.04f,a+.294f),mix,.029f);
        for(float sign:{-1.f,1.f}){
            float x=sign*(c.half-.042f);
            for(float d=.18f;d<c.depth-.044f;d+=.48f)
                tile(x-.042f,x+.042f,d,min(d+.48f,c.depth-.04f),{0x928f89,Granite},.032f);
        }
        for(int j=0;j<6;++j){
            float x=c.half*(j/3.f-1.f);
            tile(x+.004f,x+c.half/3-.004f,-.115f,.18f,{0x97948d,Granite},.032f);
        }
        float side=low?1.f:-1.f;
        auto guide=[&](float x,float end,float a,float b,Paint p){tile(min(x,end),max(x,end),a,b,p,.038f);};
        float offset=c.half+.42f;
        guide(side*offset,side*(offset+5.68f),1.94f,2.24f,{0xcaaa64,Guide});
        for(int j=0;j<6;++j)
            guide(side*(offset-.297f),side*offset,1.19f+j*.3f,1.486f+j*.3f,{0xc5a159,Tactile});
        if(low){
            // The yellow bands fade as they cross the patched pavers.
            for(int j=0;j<3;++j)for(int i=0;i<13;++i){
                float x=(i-6)*.266f,d=1.985f+j*.097f;
                tile(x-.128f,x+.128f,d,d+.044f,{i%4?0xa68b60u:0x927e69u,Granite},.036f);
            }
            auto lid=[&](float x,float d){
                V p=at(c.half+1.96f+.262f*x,1.03f+.262f*d);
                return P{p,w.ground(p)+.038f};
            };
            w.select(lid(0,0).flat(),1);
            w.quad(lid(-1,-1),lid(1,-1),lid(1,1),lid(-1,1),{0x665953,Cover},2,2,-1,-1);
            // Two shallow stone steps under the timber storefront.
            // Align the treads with the actual facade, not the road.
            const auto& wall=w.find(78).pts;
            V u=(wall[2]-wall[1]).unit(),v=-u.left(),p=at(0,c.depth)-u*3.814f;
            float h=w.ground(p+v*.038f);
            for(int i=0;i<2;++i)for(int j=-2;j<2;++j){
                V q=p+u*((j+.5f)*.728f)+v*(.72f-.34f*i);
                float top=h+.087f+i*.084f;
                w.select(q,1);
                w.box(q,u,.723f,.356f,top-.327f,.327f,{0x8c8174,Granite});
                w.box(q+v*.165f,u,.723f,.031f,top-.031f,.032f,{0x645950,Granite});
            }
        }else{
            for(int j=0;j<12;++j){
                float d=c.depth-.22f-j*.286f;
                tile(edge-.233f,edge,d-.286f,d,j%2?black:yellow,.045f);
            }
            for(int j=0;j<6;++j)tile(-1.24f+.066f*j,-1.209f+.066f*j,-.368f,-.119f,black,.037f);
        }
    }
    // North-facing pair next to the western crossing. The warning
    // blocks stop before each cut, outside the width used by a car.
    void northPair(){
        bool glass=c.id==93;
        float side=glass?-1.f:1.f;
        float margin=c.half+.12f;
        float end=glass?9.28f:13.84f;
        auto pad=[&](float l,float r,float a,float b,Paint m,float h){
            tile(glass?-r:l,glass?-l:r,a,b,m,h);
        };
        // Staggered pavement with scattered darker replacement blocks.
        for(int j=0;j<26;++j){
            float d=.176f+j*.146f;
            for(int i=0;;++i){
                float l=margin+.283f*(i-(j%2)*.5f);
                if(l>=end)break;
                float r=min(end,l+.283f);
                l=max(margin,l);
                if(r-l<.009f)continue;
                unsigned k=(i*8609u+j*7907u)*2654435761u;
                k=(k^(k>>12))*2246822519u;
                unsigned tone=(k>>24)<25?0x797777u:(k>>24)>234?0xb1ada6u:0x989797u;
                pad(l+.003f,r-.003f,d,d+.141f,{tone+((k>>17)&15u)*0x010101u,Granite},.022f);
            }
        }
        for(float d=.15f;d<c.depth-.04f;){
            float b=min(c.depth-.04f,d+(glass?.63f:.17f));
            float pitch=glass?.77f:.322f;
            for(float x=-c.half;x<c.half-.008f;x+=pitch){
                float r=min(c.half,x+pitch);
                float gap=glass?.0004f:.003f;
                if(b-d>gap*2)tile(x+gap,r-gap,d+gap,b-gap,{glass?0x999790u:0x9d968au,Granite},.029f);
            }
            d=b;
        }
        // The rounded return is level with the driveway throat.
        for(int j=0;j<10;++j){
            auto pt=[&](int i,float rad){
                float t=i*pi/20;
                V p=at(side*(c.half+.90f-rad*sinf(t)),1.04f-rad*cosf(t));
                return P{p,w.ground(p)+.034f};
            };
            w.select(pt(j,.9f).flat(),1);
            w.quad(pt(j,.8f),pt(j+1,.8f),pt(j+1,.915f),pt(j,.915f),{0x868480,Granite});
        }
        tile(-c.half,c.half,-.08f,.15f,{0x85817b,Granite},.031f);
        pad(c.half,c.half+.11f,1.04f,c.depth-.14f,{0x8c8a85,Granite},.033f);
        pad(margin+.62f,end,1.93f,2.23f,{0xbda054,Guide},.036f);
        for(int i=0;i<2;++i)for(int j=0;j<5;++j)
            pad(margin+.30f*i,margin+.30f*i+.296f,1.33f+j*.3f,1.626f+j*.3f,{0xc8a959,Tactile},.036f);
        if(!glass)return;
        // Two different lids. The red one sits in front of the glass
        // return, the darker one has a square frame in the grey walk.
        const auto& wall=w.find(93).pts;
        V u=(wall[1]-wall[0]).unit();
        V door=at(0,c.depth)+u*5.05f-u.left()*.655f;
        auto lid=[&](V p,float size,Paint color,Paint edging){
            auto pt=[&](float x,float z,float scale,float h){
                V q=p+(u*x+u.left()*z)*(scale*size);
                return P{q,w.ground(q)+h};
            };
            w.select(p,1);
            auto square=[&](float r,float h,Paint m){
                w.quad(pt(-1,-1,r,h),pt(-1,1,r,h),pt(1,1,r,h),pt(1,-1,r,h),m,2,2,-1,-1);
            };
            square(1.22f,.035f,edging);
            square(1,.041f,color);
        };
        lid(door-u.left()*.58f,.297f,{0xb5453f,Cover},{0xafaaa2,Granite});
        lid(at(-c.half-5.9f,1.38f),.321f,{0x765b52,Cover},{0x806861,Steel});
        // Hairline repairs run across the poured apron, clear of the grate.
        for(int i=0;i<3;++i)for(int j=0;j<9;++j){
            auto pt=[&](int k,float t){
                float x=-1.64f+i*1.47f+.069f*k+.089f*sinf(i+2.6f*k);
                V p=at(x+t,.45f+.219f*k+.043f*sinf(5.f*i+k));
                return P{p,w.ground(p)+.034f};
            };
            w.select(pt(j,0).flat(),2);
            w.quad(pt(j,0),pt(j+1,0),pt(j+1,.009f),pt(j,.009f),{0x6e6c68,Plain});
        }
    }
    // I Plaza and Leaders open onto the same street but have distinct
    // aprons. The grey island between them is continuous at the back.
    void plazaPair(){
        bool west=c.id==116;
        float length=c.depth-.05f;
        float pitch=west?.87f:.308f,step=west?.88f:.148f;
        for(int row=0;;++row){
            float z=.17f+row*step;
            if(z>=length-.004f)break;
            float end=min(z+step,length);
            for(int col=0;;++col){
                float l=-c.half+(col-(!west&&row%2?.5f:0.f))*pitch;
                if(l>=c.half)break;
                float r=min(l+pitch,c.half);
                l=max(-c.half,l);
                if(r-l<.009f)continue;
                unsigned hash=(col*7523u+row*3769u)*2654435761u;
                float wheel=fabsf(fabsf((l+r)*.5f)-.83f);
                int tone=west?int(hash>>30):int(hash>>28)-(wheel<.25f?10:0);
                float gap=west?.0006f:.003f;
                tile(l+gap,r-gap,z+.002f,end-.002f,
                     {(west?0xb4aba0u:0x958e86u)+tone*0x010101u,Granite},.029f);
            }
        }
        for(int i=0;i<6;i++){
            float l=c.half*(i/3.f-1);
            tile(l+.003f,l+c.half/3-.003f,-.114f,.17f,{0x969492,Granite},.032f);
        }
        // Curve the corners back from the road. Terminate the guidance
        // strip on the shop side of each drive, clear of the wheel path.
        for(float side:{-1.f,1.f}){
            auto pt=[&](int i,float radius){
                float angle=i*pi/24;
                V p=at(side*(c.half+.82f-radius*sinf(angle)),.951f-radius*cosf(angle));
                return P{p,w.ground(p)+.038f};
            };
            for(int j=0;j<12;++j){
                w.select(pt(j,.82f).flat(),1);
                w.quad(pt(j,.721f),pt(j+1,.721f),pt(j+1,.848f),pt(j,.848f),{0x777578,Granite});
            }
            float x=side*(c.half+.046f);
            for(float a=.95f;a<length-.01f;a+=.62f)
                tile(x-.056f,x+.056f,a,min(a+.618f,length),{0x787574,Granite},.034f);
        }
        float outside=west?-1.f:1.f;
        for(int i=0;i<2;++i)for(int j=0;j<5;++j){
            float x=outside*(c.half+.27f+i*.30f),z=1.44f+j*.30f;
            tile(x-.148f,x+.148f,z,z+.296f,{0xc8a95c,Tactile},.036f);
        }
        for(int i=0;i<12;++i){
            float x=outside*(c.half+1.02f+i*.60f);
            tile(x-.299f,x+.299f,2.04f,2.34f,{0xbca05a,Guide},.035f);
        }
        if(!west)return;
        for(auto& next:lane.cuts)if(next.id==108){
            float left=c.half,right=next.s-c.s-next.half;
            if(right-left<1.8f)return;
            for(int j=0;j<12;++j)for(int i=0;i<9;++i){
                float l=left+(right-left)*i/9,r=left+(right-left)*(i+1)/9;
                float a=.138f+j*.319f;
                unsigned shade=(i*71u+j*43u+i*j*19u)%31u;
                tile(l+.003f,r-.003f,a,a+.314f,{0x706e6du+shade*0x010101u,Granite},.026f);
            }
            auto cover=[&](float x,float z,float size){
                auto point=[&](float u,float v){
                    V p=at(x+u*size,z+v*size);
                    return P{p,w.ground(p)+.043f};
                };
                w.select(at(x,z),1);
                w.quad(point(-1,-1),point(1,-1),point(1,1),point(-1,1),{0x604f43,Cover},2,2,-1,-1);
            };
            cover(left+.97f,1.37f,.238f);
            cover(right+.26f,2.77f,.117f);
        }
    }
    void paving(){
        if(c.id==93||c.id==85){northPair();return;}
        if(c.id==78||c.id==80){passage();return;}
        if(c.id==92||c.id==94||c.id==103){approach();return;}
        if(c.id==116||c.id==108)plazaPair();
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
        if(c.id==116){
            grate(-c.half+.06f,c.half-.06f,c.depth-.34f);
        }else if(c.id==92){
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
        }else if(c.id!=108){
            float drain=c.id==103?c.depth-1.29f:c.id==78?c.depth-.46f:min(c.depth-.75f,2.99f);
            grate(-c.half+.25f,c.half-.25f,drain);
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
        if(c.id==116||c.id==78||c.id==108||c.id==92||c.id==103){
            float d=c.id==103?c.half-.40f:-c.half-.61f;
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
