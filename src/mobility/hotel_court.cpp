#include "frontage.hpp"

namespace village::mobility::frontage {
namespace {
constexpr uint32_t ivory=0xe2dfd2,gold=0xdaa739;

// Ramps and the bus drop-off share the forecourt at the hotel. Positive
// along the facade points north. The boulevard kerb is not parallel to it.
struct Court {
    World& w;
    const Drive& d;
    V at(float x,float y)const{return d.door+d.u*x+d.out*y;}
    P h(V p,float dy)const{return P{p,w.ground(p)+dy};}
    void line(float x,float y,float xx,float yy,float width=.113f,uint32_t c=ivory)const{
        w.marking(at(x,y),at(xx,yy),width,c);
    }
    void curb(V a,V b)const{
        if((a-b).len()<.01f)return;
        int n=int(ceilf((b-a).len()/1.1f));
        for(int j=0;j<n;j++){
            V p=a+(b-a)*((j+.5f)/n);
            w.select(p,1);
            w.box(p,(b-a).unit(),(b-a).len()/n-.006f,.171f,w.ground(p)-.04f,.154f,{0xc1beba,Granite});
        }
    }
    void post(V p,bool soft=false)const{
        if(!w.clear(p,.32f))return;
        w.select(p,1);
        float r=soft?.044f:.074f;
        Paint body(soft?0xb34a27:0x202124,Metal);
        w.pole(h(p,.002f),h(p,.071f),r+.051f,body,8);
        w.pole(h(p,.052f),h(p,.745f),r,body,8);
        for(float z:{.46f,.605f})
            w.pole(h(p,z),h(p,z+.065f),r+.003f,{soft?0xd6c8b3u:0xc8a741u,CarPaint},8);
        w.block(p,p,r);
    }
    // Kerb ramp across the footway at the street. The sidewalk colour
    // returns on the other side, with separate tactile landings.
    void crossing(float origin,float radius,bool inbound)const{
        auto strip=[&](float a,float b,float s,float t,Paint m,float y){
            auto p=[&](float x,float z){return h(d.at(origin+x,z),y);};
            w.select(d.at(origin+a,s),1);
            w.quad(p(a,s),p(b,s),p(b,t),p(a,t),m,b-a,t-s,a,s);
        };
        for(int j=-4;j<4;j++){
            float a=radius*(j*.25f),b=a+radius*.25f;
            for(int k=0;k<6;k++){
                float s=.104f+k*.923f;
                strip(a,b,s,s+.923f,{0x716e6a,Granite},.018f);
                if(k<4)strip(a+.12f,b-.16f,s+.15f,s+1.073f,{ivory,RoadPaint},.034f);
            }
        }
        for(float sign:{-1.f,1.f}){
            float x=sign*(radius+.82f);
            for(int j=0;j<6;j++)
                strip(x-.29f,x+.29f,.354f+j*.59f,.94f+j*.59f,{0xe2b842,Tactile},.029f);
            for(float s:{.53f,4.33f})post(d.at(origin+x+sign*.48f,s));
            V a=d.at(origin+sign*radius,4.12f);
            V b=at(origin+sign*radius,13.3f);
            curb(a,b);
        }
        float z=d.distance(origin)-6.58f;
        line(origin-radius+.25f,z,origin+radius-.25f,z,.255f);
        if(inbound){
            for(float y:{4.73f,6.28f,7.83f})post(at(0,y),true);
            line(1.58f,12.06f,1.58f,8.6f,.14f);
            for(float s:{-1.f,1.f})line(1.58f,8.6f,1.58f+.37f*s,9.25f,.16f);
            line(-1.53f,6.62f,-1.53f,8.48f,.16f);
            line(-1.53f,8.48f,-2.64f,9.57f,.16f);
            line(-2.64f,9.57f,-2.54f,8.83f,.16f);
            line(-2.64f,9.57f,-1.90f,9.51f,.16f);
        }
    }
    void greenery()const{
        // Clip the existing hedge material to the forecourt planter.
        // Keep both the ring sculpture and the waiting area unobstructed.
        auto saved=w.rng;
        w.rng.seed(63177);
        for(float y:{11.79f,16.03f}){
            w.landscaping(at(-25.6f,y),at(-16.58f,y),.43f,.49f,true);
            w.landscaping(at(-11.82f,y),at(-5.21f,y),.43f,.49f,true);
        }
        for(float x:{-25.74f,-22.f,-17.1f,-11.49f,-5.45f})
            w.landscaping(at(x,12.1f),at(x,15.77f),.43f,.48f,true);
        w.rng=saved;
        // Matt stone pads beneath the low foliage are outside both lanes.
        for(float x:{-23.6f,-20.8f,-18.9f,-9.7f,-7.35f}){
            V p=at(x,13.13f);
            w.select(p,1);
            w.pole(h(p,-.035f),h(p,.175f),.39f,{0x888683,Granite},12);
        }
    }
    void dropOff()const{
        // White lettering reads BUS / DROP / ZONE on approach from
        // the north. Each stroke is oriented with the lane itself.
        static const char* strokes[]={
            "00040010102121121202122323141404", // B
            "000404242420",             // U
            "20000002022222242404",     // S
            "000400101021212323141404", // D
            "00040020202222021224",     // R
            "0004002020242404",         // O
            "0004002020222202",         // P
            "002020040424",             // Z
            "040000242420",             // N
            "2000000402220424"          // E
        };
        auto print=[&](float centre,float start,int rows){
          for(int j=0;j<rows;j++){
            const char* words[]={"012","3456","7589"};
            int n=j?4:3;
            for(int k=0;k<n;k++){
                float y=centre-(k-(n-1)*.5f)*.653f;
                auto p=[&](const char* s){
                    return at(start-j*1.39f+.242f*(s[1]-'0'),y-(s[0]-'1')*.213f);
                };
                for(auto s=strokes[words[j][k]-'0'];*s;s+=4)
                    w.marking(p(s),p(s+2),.079f,ivory);
            }
          }
        };
        print(1.73f,-17.51f,3);
        print(5.95f,-11.92f,2);
        line(-10.04f,5.83f,-10.04f,6.48f,.156f);
        line(-10.04f,5.83f,-10.67f,5.28f,.156f);
        line(-10.67f,5.28f,-10.6f,5.99f,.125f);
        line(-10.67f,5.28f,-9.99f,5.29f,.125f);
        for(float x:{-21.06f,-15.95f})line(x,.15f,x,3.27f);
        for(float y:{.15f,3.27f})line(-21.06f,y,-15.95f,y);
        for(float y:{3.35f,4.22f})line(-21.06f,y,-15.95f,y,.088f,gold);
        for(int i=0;i<6;i++){
            float x=-20.91f+i*.865f;
            line(x,3.35f,x+.5f,4.22f,.126f,gold);
        }
    }
    void forecourt()const{
        // Split the two-way aisle at the lobby. The through lane leads
        // to the south exit and has a second crossing close to the ramp.
        line(-8.91f,7.68f,-26.1f,7.68f,.109f,gold);
        line(-8.92f,7.6f,-8.92f,4.52f,.28f);
        for(int j=0;j<7;j++){
            float y=4.76f+j*.953f;
            line(-7.91f,y,-5.55f,y,.44f);
        }
        line(-9.72f,9.33f,-13.02f,9.33f,.16f);
        for(float s:{-1.f,1.f})line(-13.02f,9.33f,-12.23f,9.33f+s*.41f,.154f);
        // Pale end of the pedestrian path runs into the lobby.
        for(int i=-1;i<=9;i++){
            float x=-22.9f+i*.86f;
            V a=at(x,-6.7f),b=at(x,0);
            w.roadMask(a,b,.48f,3,.19f);
        }
        curb(at(-26.2f,11.22f),at(-4.9f,11.22f));
        for(auto edge:{-26.2f,-4.9f})curb(at(edge,11.22f),at(edge,16.57f));
        curb(at(-26.2f,16.57f),at(-4.9f,16.57f));
        for(float x:{-25.87f,-4.45f}){
            for(float y:{11.72f,15.8f}){
                V q=at(x,y);
                w.select(q,1);
                w.box(q,d.u,.608f,.294f,w.ground(q)-.014f,.049f,{0x4d4845,Grate});
            }
        }
        greenery();
        dropOff();
    }
    void path()const{
        // The old painted path crossed the service lane. Run it between
        // the shelter and a line of tactile tiles, outside both ramp fans.
        for(int j=0;j<23;j++){
            float x=-26.8f+j*.96f;
            auto strip=[&](float z,float width,float level,Paint type){
                auto p=[&](float a,float b){return h(at(x+a,z+b),level);};
                w.select(at(x,z),1);
                w.quad(p(0,0),p(.96f,0),p(.96f,width),p(0,width),type,.96f,width,x,z);
            };
            strip(19.31f,1.83f,.025f,{0x934e4b,BrickGrey});
            strip(21.14f,.124f,.026f,{0xd4d0c4,Stone});
            strip(22.07f,.30f,.027f,{0xe2b753,Guide});
        }
    }
    void paving()const{
        // Fit the two curb cuts to the existing frontage and avoid
        // replacing planting in the middle of the traffic island.
        constexpr float scale=maskN/1280.f;
        auto ix=[](float v){return clamp(int((v+640)*(maskN/1280.f)),0,maskN-1);};
        V mid=at(-15,13);
        for(int j=ix(mid.z-28);j<=ix(mid.z+28);j++)
            for(int i=ix(mid.x-28);i<=ix(mid.x+28);i++){
                V q={(i+.5f)/scale-640.f,(j+.5f)/scale-640.f};
                float x=dot(q-d.door,d.u),z=dot(q-d.door,d.out),inset=d.distance(x)-z;
                if(x<hotelExit-6.f||x>5.64f||z<.03f||inset<.1f)continue;
                auto& m=w.mask[j*maskN+i];
                float island=min(min(x+26.2f,-4.9f-x),min(z-11.22f,16.57f-z));
                m.path=uint8_t(255*clamp(.5f-scale*island,0.f,1.f));
                float street=min(min(x-hotelExit+2.84f,3.02f-x),min(z-4.27f,11.14f-z));
                float north=min(d.half-fabsf(x),inset-4.56f);
                float south=min(2.84f-fabsf(x-hotelExit),min(inset-4.56f,z-4.27f));
                if(z<4.37f&&x<-14.06f&&x>-22.42f)street=max(street,min(-14.06f-x,x+22.42f));
                for(float c:{-4.96f,-26.18f}){
                    float dx=x-c,dz=z-13.04f;
                    if(dz<0&&dx*(c<-10?-1:1)>0)street=max(street,1.82f-sqrtf(dx*dx+dz*dz));
                }
                float road=max(street,max(north,south));
                if(road>-.25f)m.asphalt=uint8_t(255*clamp(.5f+scale*road,0.f,1.f));
            }
    }
};
}
void hotelCourt(World& w,const Drive& d){
    Court c{w,d};
    c.paving();
    c.path();
    c.crossing(0,d.half,true);
    c.crossing(hotelExit,2.84f,false);
    c.forecourt();
}
}
