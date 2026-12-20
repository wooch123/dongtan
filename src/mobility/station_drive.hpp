#pragma once
#include "jiseong.hpp"
#include "street_grade.hpp"

namespace village::mobility::jiseong {
// The narrow rear access is between the station and the bank. The
// centreline in the source layer runs into the rear wall of the station.
// Keep both building outlines and derive the way through from that wall.
struct RearDrive {
    district::Axis axis;
    static constexpr float nearEdge=.33f,farEdge=3.72f,centre=(nearEdge+farEdge)*.5f;
    static constexpr float hinge=6.47f;
    V at(float t,float d)const{return axis.at(t,d);}
    float along(V p)const{return dot(p-axis.p,axis.u);}
    float offset(V p)const{return dot(p-axis.p,axis.u.left());}
    static bool available(const World& w){
        if(!w.localBuildings)return false;
        const auto& station=w.find(86);
        if(station.pts.size()!=9||w.find(1401).pts.size()!=2)return false;
        V wall=station.pts[2]-station.pts[3];
        return wall.len()>9.8f&&wall.len()<10.6f&&wall.unit().x>.9f;
    }
    explicit RearDrive(const World& w):axis(district::line(w.find(86).pts[3],w.find(86).pts[2])){}
    bool pad(V p)const{
        return along(p)>-5.2f&&along(p)<-1.5f&&fabsf(offset(p)-centre)<2.65f;
    }
    float lip(V p)const{
        return .008f+.114f*clamp((fabsf(along(p)+4.01f)-.76f)/.74f,0.f,1.f);
    }
    void fit(World& w,const Street& st,vector<V>& curb)const{
        // Preserve the southern tangent used by the continuous west walk.
        auto turn=[&](V p,float lo,float hi){
            float s=st.along(p);
            return s>11&&s<12&&offset(p)>lo&&offset(p)<hi;
        };
        auto first=std::find_if(curb.begin(),curb.end(),[&](V p){return turn(p,2.55f,3.42f);});
        auto last=std::find_if(first,curb.end(),[&](V p){return turn(p,-5.1f,-4.17f);});
        if(first!=curb.begin()||last==curb.end()||last-first<7||
           (curb.back()-curb.front()).len()>.01f)return;
        vector<V> points;
        for(V p:{V{-5.19f,5.31f},V{-5.16f,4.56f},V{-5.04f,4.12f},V{-4.83f,3.84f},
                 V{-4.52f,farEdge},V{11.65f,farEdge},V{12.46f,3.38f},V{12.85f,2.74f},
                 V{12.85f,1.31f},V{12.46f,.66f},V{11.65f,nearEdge},V{-4.57f,nearEdge},
                 V{-4.99f,.21f},V{-5.3f,-.14f},V{-5.47f,-.62f},V{-5.49f,-1.52f}}){
            points.push_back(at(p.x,p.z));
        }
        auto pos=curb.erase(first,last);
        curb.insert(pos,points.begin(),points.end());
        // C1592 stores the closing vertex twice. Leaving the old one
        // in place would extend a full-height kerb into the driveway.
        curb.back()=curb.front();
        // The waiting area follows the foot of the shops. Ease the grade
        // into the old surface and flatten the turn across the gutter.
        float y=w.ground(at(-4,centre));
        auto ease=[](float x){x=clamp(x,0.f,1.f);return x*x*(3-2*x);};
        gradeLand(w,at(6,centre),34,[&](V p,float& h){
            float t=along(p),d=offset(p);
            float a=ease((t+5)/4)*ease((30-t)/18)*ease((d+4.2f)/4.4f)*ease((14-d)/10);
            float slope=.02f+.016f*ease(-t/5);
            h+=a*(y+.017f*max(-1.f,t+4)-slope*(d-centre)-h);
        });
        // Replace the old recessed dead end in both the material and
        // walking masks. Do not touch the concurrent main carriageway.
        constexpr float scale=maskN/1280.f;
        V base=at(3,2);
        int cx=int((base.x+640)*scale),cz=int((base.z+640)*scale),n=int(18*scale);
        if(cx<n||cz<n||cx+n>=maskN||cz+n>=maskN)return;
        for(int j=cz-n;j<=cz+n;++j)for(int i=cx-n;i<=cx+n;++i){
            V p{(i+.5f)/scale-640,(j+.5f)/scale-640};
            float t=along(p),d=offset(p);
            if(t< -6||t>13.3f||d< -4.67f||d>5.77f)continue;
            float edge=nearEdge;
            if(t< -4.57f)edge-=.92f*(t+4.57f)*(t+4.57f);
            float upper=farEdge;
            if(t< -4.52f)upper+=1.69f*(t+4.52f)*(t+4.52f);
            float dist=min(12.85f-t,min(d-edge,upper-d));
            dist=max(dist,(-5.49f+.072f*(d+1.52f))-t);
            auto& m=w.mask[j*maskN+i];
            m.asphalt=uint8_t(255*clamp(.5f+scale*dist,0.f,1.f));
            m.path=dist<.21f?255:0;
        }
    }
    void paint(World& w,V tieLeft,V tieRight)const{
        auto surface=[&](float start,float stop,float lo,float hi,float h,Paint paint){
            int rows=max(1,int(ceilf((hi-lo)/.44f)));
            auto point=[&](float t,float d){V p=at(t,d);return P{p,w.ground(p)+h};};
            for(float t=start;t<stop;t+=.43f){
                float end=min(t+.43f,stop);
                w.select(at(t,centre),1);
                for(int i=0;i<rows;++i){
                    float a=lo+(hi-lo)*i/rows,b=lo+(hi-lo)*(i+1)/rows;
                    w.quad(point(t,a),point(end,a),point(end,b),point(t,b),paint,end-t,b-a,t,a);
                }
            }
        };
        surface(-4.1f,12.39f,nearEdge+.095f,farEdge-.095f,.009f,{0x615e5b,Granite});
        for(float d:{nearEdge+.24f,farEdge-.24f}){
            surface(-3.16f,11.95f,d-.06f,d+.06f,.024f,{0xe7e4d8,RoadPaint});
        }
        // The iron inlet sits outside the station kerb beside the pole.
        // Continue the concrete gutter and the darker soil at the wall.
        auto band=[&](float t,float d,float slope,float width,float length,float lift,Paint paint){
            auto point=[&](float x,float z){
                V p=at(t+x+slope*z,d+z);
                return P{p,w.ground(p)+lift};
            };
            w.select(at(t,d),1);
            w.quad(point(0,0),point(width,0),point(width,length),point(0,length),
                   paint,width,length,t,d);
        };
        float start=offset(tieLeft);
        for(float d=start;d<-.4f;d+=.36f){
            float len=min(.36f,-.4f-d),edge=-5.49f+.093f*min(0.f,d+1.52f);
            float slope=(min(0.f,d+len+1.52f)-min(0.f,d+1.52f))*.093f/len;
            int row=int(-d*3);
            band(edge-.44f,d,slope,.334f,len,.014f,{row%3?0x898781u:0x807e77u,Granite});
            for(int j=0;j<6;++j)
                band(edge+.10f+j*.45f,d,slope,.45f,len,.015f,
                     {(row*7+j*3)%11==1?0x787f86u:0xa1a6aau,BrickGrey});
            band(edge+2.8f,d,slope,.127f,len,.016f,{0x938872,Granite});
            for(int j=0;j<6;++j){
                float t=edge+2.927f+j*.47f;
                band(t,d,slope,.47f,len,.014f,
                     {(j+row)%3?0x76674fu:0x625940u,Granite});
            }
        }
        band(-5.955f,-2.24f,.093f,.36f,.55f,.028f,{0x554f49,Steel});
        for(int j=0;j<10;++j)
            band(-5.929f+j*.031f,-2.205f,.093f,.018f,.48f,.031f,{0x292829,Metal});
        for(int j=0;j<3;++j)
            band(-5.925f+j*.011f,-2.115f+j*.119f,.093f,.3f,.014f,.034f,{0x65615c,Steel});
        // Across the drive the shop walk runs parallel to the bank,
        // with a cracked stone threshold between the tile and the glass.
        for(int i=0;i<17;++i){
            float d=4.1f+i*.4f,edge=-5.19f+.059f*(d-5.31f);
            for(int j=0;j<5;++j)
                band(edge+.195f+j*.386f,d,.059f,.386f,.4f,.014f,
                     {(i*3+j*7)%13==2?0x798087u:0xa6aaadu,BrickGrey});
            band(edge+2.125f,d,.059f,.39f,.4f,.016f,{i%4==1?0x90897fu:0xb6aea0u,Granite});
        }
        // Warning surfaces opposite each other, interrupted by the ramp.
        for(int i=0;i<5;++i){
            float t=-4.61f+.30f*i;
            surface(t,t+.3f,nearEdge-.84f,nearEdge-.24f,.027f,{0xe2b542,Tactile});
            surface(t,t+.3f,farEdge+.24f,farEdge+.84f,.027f,{0xe2b542,Tactile});
        }
        // Share the last two vertices with the west walk. Its guide
        // follows the kerb tangent, not the straight axis of the drive.
        auto join=[&](V a,V b,float f){
            V p=a+(b-a)*f;
            return P{p,w.ground(p)+.026f};
        };
        V left=at(-4.01f,nearEdge-.84f),right=at(-3.71f,nearEdge-.84f);
        for(int j=0;j<12;++j){
            float a=j/12.f,b=(j+1)/12.f;
            w.select(tieLeft,1);
            w.quad(join(tieRight,right,a),join(tieRight,right,b),join(tieLeft,left,b),join(tieLeft,left,a),
                   {0xe6b641,Guide},(right-tieRight).len()/12.f,.3f,a*(right-tieRight).len(),0);
        }
        surface(-4.01f,-3.71f,farEdge+.84f,10.9f,.026f,{0xe6b641,Guide});
        // The folded yellow drive housing is on the station side. No
        // access control or connection to a public garage was verified.
        float y=w.ground(at(hinge,.58f));
        auto box=[&](float t,float d,float length,float depth,float bottom,float height,Paint paint){
            w.box(at(t,d),axis.u,length,depth,y+bottom,height,paint);
        };
        w.select(at(hinge,.57f),1);
        box(hinge,.56f,.55f,.48f,-.063f,.182f,{0x938f83,Granite});
        box(hinge,.56f,.38f,.346f,.119f,.984f,{0xc7a232,Steel});
        box(hinge,.56f,.406f,.361f,1.103f,.038f,{0x555454,Steel});
        box(hinge-.197f,.56f,.018f,.226f,.655f,.233f,{0x3b3940,Metal});
        box(hinge-.24f,2.05f,.079f,2.943f,.866f,.101f,{0xede9dd,Steel});
        for(float d:{1.02f,1.93f,2.84f})
            box(hinge-.24f,d,.083f,.30f,.864f,.105f,{0xb64739,CarPaint});
        w.block(at(hinge,.56f),at(hinge,.56f),.234f);
        w.block(at(hinge-.24f,.56f),at(hinge-.24f,3.52f),.053f);
    }
};
}
