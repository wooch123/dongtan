#include "north_square.hpp"

namespace village::mobility {
namespace {
// Local axes along the shopfront and out into the square. The south
// walk wraps around the corner to meet the uphill east return.
struct Walk {
    World& w;
    V corner,u,v;
    float span;
    V at(float x,float z)const{return corner+u*x+v*z;}
    static float fade(float t){
        t=clamp(t,0.f,1.f);return t*t*(3-2*t);
    }
    void grade(){
        // Anchor the two ends to the existing map. Keep the near door
        // strip on one shallow plane and taper into the wider district.
        float h=w.ground(corner);
        float slope=clamp((h-w.ground(at(-span,0)))/span,-.018f,.018f);
        auto sample=[&](int x,int z)->float&{return w.terrain[641*(320+z/2)+320+x/2];};
        int cx=int(corner.x/2)*2,cz=int(corner.z/2)*2;
        int reach=int(span/2)*2+32;
        for(int j=cz-reach;j<=cz+reach;j+=2)for(int i=cx-reach;i<=cx+reach;i+=2){
            V p{float(i),float(j)};
            float x=dot(p-corner,u),z=dot(p-corner,v);
            float weight=fade((x+span+10)/9)*fade((20-x)/11)*fade((z+26)/20)*fade((23-z)/16);
            if(weight<=0||w.pixel(p).asphalt)continue;
            float target=h+slope*x-.021f*z;
            float& height=sample(i,j);
            height+=(target-height)*weight;
        }
        // World::land has already emitted the 2 m grid. Refresh shared
        // vertices on both sides of batch boundaries as well as normals.
        for(auto& [key,b]:w.batches)if(!b.detail&&(b.center-corner).len()<reach+48){
            for(auto& vert:b.vert)if((vert.color>>24)==Ground){
                int i=int(vert.p.x),j=int(vert.p.z);
                if(abs(i-cx)>reach+2||abs(j-cz)>reach+2)continue;
                vert.p.y=sample(i,j);
                vert.n=P{sample(i-2,j)-sample(i+2,j),4,sample(i,j-2)-sample(i,j+2)}.unit();
            }
        }
    }
    void face(float x,float z,float a,float b,float lift,Paint mat){
        auto pt=[&](float l,float r){
            V p=at(l,r);return P{p,w.ground(p)+lift};
        };
        w.select(at(x,z),1);
        w.quad(pt(x,z),pt(a,z),pt(a,b),pt(x,b),mat,a-x,b-z,x,z);
    }
    void paving(){
        // Keep the path continuous even beyond the close geometry LOD.
        w.roadMask(at(-span+2,3.9f),at(4,3.9f),4.35f,3,.34f);
        w.roadMask(at(4,-11),at(4,3.9f),4.38f,3,.34f);
        // A 2:1 herringbone. Each four-cell diagonal has one horizontal
        // and one vertical start. Alternate muted red insets on the
        // plaza side, broad red frames on the east side.
        constexpr float cell=.112f;
        int first=-int(span/cell);
        for(int j=-111;j<66;++j)for(int i=first;i<70;++i){
            int phase=(i-j+2048)%4;
            if(phase!=0&&phase!=3)continue;
            int a=i+(phase==0?2:1),b=j+(phase==0?1:2);
            float x=i*cell,z=j*cell;
            if(x<0&&z<0)continue;
            V p=at(x,z);
            if(w.pixel(p).asphalt)continue;
            unsigned seed=unsigned(i)*191743u+unsigned(j)*98317u;
            seed=(seed^(seed>>13))*2246822519u;
            bool east=i>=0;
            bool red=east?((i%32<22&&(-j+160)%32<22)&&
                      !(i%32>=6&&i%32<16&&(-j+160)%32>=6&&(-j+160)%32<16)):
                      ((i+2048)%7<2&&j%7<2);
            unsigned color=red?0x986960u:(seed>>28)<2?0x797372u:0x99948bu;
            color+=((seed>>20)&15)*0x010101u;
            face(x+.002f,z+.002f,a*cell-.002f,b*cell-.002f,.014f,{color,Granite});
        }
    }
    void drain(V start,V axis,float length){
        // Short brass-coloured slotted lids parallel to the shop sill.
        V out=-axis.left();
        auto plate=[&](float a,float b,float l,float r,float h,Paint m){
            auto point=[&](float x,float z){
                V p=start+axis*x+out*z;return P{p,w.ground(p)+h};
            };
            w.select(start+axis*a,1);
            w.quad(point(a,l),point(b,l),point(b,r),point(a,r),m);
        };
        int count=int(length/.55f);
        for(int k=0;k<count;k++){
            float a=k*length/count,b=(k+1)*length/count;
            plate(a,b,.89f,1.19f,.021f,{0x63605a,Steel});
            plate(a+.006f,b-.006f,.913f,1.167f,.026f,{0xb39963,Steel});
            for(int j=0;j<8;j++){
                float z=.935f+.03f*j;
                plate(a+.04f,b-.04f,z,z+.012f,.029f,{0x403932,Plain});
            }
        }
    }
};
}
void northSquare(World& w){
    if(!w.localBuildings)return;
    const auto& a=w.find(142);
    const auto& b=w.find(151);
    if(a.name!="88-3"||b.name!="88-2"||a.pts.size()!=6||b.pts.size()!=4)return;
    V p=a.pts[5],u=(p-a.pts[4]).unit();
    Walk walk{w,p,u,-u.left(),dot(p-b.pts[2],u)};
    walk.grade();
    walk.paving();
    for(auto edge:{std::pair{a.pts[4],a.pts[5]},std::pair{b.pts[2],b.pts[3]}}){
        V d=edge.second-edge.first;
        walk.drain(edge.first,d.unit(),d.len());
    }
}
}
