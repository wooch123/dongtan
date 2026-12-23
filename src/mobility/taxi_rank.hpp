#pragma once
#include "northshops.hpp"
#include "street_grade.hpp"
#include "autos.hpp"

namespace village::mobility::northshops {
// East side of Banseok-ro. Distances run north from the tangent of
// the shop corner. Positive inset is towards the shop windows.
struct TaxiRank {
    district::Axis line;
    static constexpr float spacing=5.72f,first=.12f,end=first+6*spacing;
    static constexpr float curbLine=-.37f,outer=-2.61f;
    explicit TaxiRank(const Lane& lane)
        :line{lane.turn(1.57079633f),(lane.base.u.left()-lane.base.u*.02013f).unit()}{}
    V at(float t,float inset=0)const{return line.at(t,-inset);}
    float along(V p)const{return dot(p-line.p,line.u);}
    float inset(V p)const{return dot(p-line.p,-line.u.left());}
    void grade(World& w)const{
        // The terrain grid rises sharply at the playable boundary.
        // Use a shallow crown on the road and drain the walk to the
        // same channel. Ease back onto the grid beyond both facades.
        float base=w.ground(at(4,.5f));
        auto smooth=[](float x){x=clamp(x,0.f,1.f);return x*x*(3-2*x);};
        gradeLand(w,at(23),86,[&](V p,float& h){
            float t=along(p),d=inset(p);
            float blend=smooth((t+5)/11)*smooth((87-t)/44)*
                        smooth((d+36)/20)*smooth((31-d)/21);
            if(blend<=0)return;
            float crown=clamp(-d,0.f,10.f)*.011f+max(d,0.f)*.012f;
            float target=base+.018f*(t-4)+crown;
            h+=(target-h)*blend;
        });
        // Seen from the queue, the road continues past the walk limit.
        // The old blend climbed back to the raw terrain in only 44 m.
        // Carry the crown through the crossing, then gradually recover
        // grade beyond it. Leave even the outer playable grid ring alone.
        gradeLand(w,at(106,-9),132,[&](V p,float& h){
            float t=along(p),d=inset(p);
            // Stop before the first plaza paving grid ring. The
            // east return has its own grade anchored at the shopfront.
            if(t<39||t>216||d< -58||d>31||p.len()<503)return;
            float blend=smooth((p.len()-503)/6)*smooth((t-39)/6)*smooth((216-t)/86)*
                        smooth((d+58)/36)*smooth((31-d)/23);
            float crown=clamp(-d,0.f,10.f)*.011f+max(d,0.f)*.012f;
            float rise=clamp(t-54.f,0.f,16.f);
            float recovery=.045f*(rise*rise/32+max(t-70,0.f));
            float target=base+.018f*(t-4)+recovery+crown;
            h+=blend*(target-h);
        });
    }
    // The bed ends inside the short rail. Small paving stones carry the
    // bike into the boarding area, leaving a cutout at the existing trunk.
    void railPaving(World& w)const{
        constexpr float t[]={23.4f,23.56f,23.74f,23.92f,24.10f,24.28f,
                             24.46f,24.64f,24.82f,25.f,25.2f};
        constexpr float d[]={.26f,.43f,.61f,.79f,.97f,1.14f,1.32f};
        constexpr uint32_t stone[]={0x92959a,0xabaeac,0x94989c,0x80878c,0x9a9e9e,0xaba8a3};
        auto soil=[](int i,int j){return (i<2&&j<5)||(i>=6&&i<=8&&j>=1&&j<=3);};
        auto pt=[&](float s,float x,float h){
            V p=at(s,x);
            return P{p,w.ground(p)+h};
        };
        for(int i=0;i<10;++i)for(int j=0;j<6;++j){
            float a=t[i],b=t[i+1],l=d[j],r=d[j+1];
            w.select(at(a,l),1);
            unsigned seed=(97*i+751*j+19)*2654435761u;
            auto noise=[&](){
                seed=seed*1664525u+1013904223u;
                return (seed>>16)*(1.f/65536);
            };
            if(soil(i,j)){
                // Break up bare earth toward the planting edge. No paving
                // under the exposed soil, and no gravel on the tyre line.
                w.quad(pt(a,l,.013f),pt(b,l,.013f),pt(b,r,.013f),pt(a,r,.013f),
                       {i<2?0x726052u:0x615348u,Granite});
                w.select(at(a,l),2);
                for(int k=0;k<5;++k){
                    float s=a+.012f+noise()*(b-a-.047f),x=l+.012f+noise()*(r-l-.047f);
                    float size=.009f+.021f*noise();
                    w.tri(pt(s,x,.015f),pt(s+size,x+.004f,.017f),pt(s+.003f,x+size*.64f,.016f),
                          {k%3?0x544a3du:0x9d8e7cu,Granite});
                }
                continue;
            }
            // Shared low seam, thin bevel on all four sides. Keep the
            // contact course level relative to the grade under both tyres.
            float h=j==4?.017f:.015f+.003f*noise();
            float inset=.003f+.002f*noise();
            P edge[]={pt(a,l,.013f),pt(b,l,.013f),pt(b,r,.013f),pt(a,r,.013f)};
            P face[]={pt(a+inset,l+inset,h),pt(b-inset,l+inset,h),
                      pt(b-inset,r-inset,h),pt(a+inset,r-inset,h)};
            bool worn=soil(i-1,j)||soil(i+1,j)||soil(i,j-1)||soil(i,j+1);
            auto color=worn&&noise()<.44f?0x85837cu:stone[int(6*noise())];
            w.quad(face[0],face[1],face[2],face[3],{color,Granite});
            for(int k=0;k<4;++k){
                int next=(k+1)%4;
                w.quad(edge[k],edge[next],face[next],face[k],
                       {worn?0x504d46u:0x595d60u,Granite});
            }
            if(worn){
                w.select(at(a,l),2);
                // Fine dirt carried over the joint, away from the wheel.
                for(int k=0;k<3;++k){
                    float s=a+.012f+noise()*(b-a-.039f);
                    float x=l+.008f+.016f*noise();
                    if(soil(i,j+1))x=r-.032f+.012f*noise();
                    if(soil(i-1,j))s=a+.009f+.017f*noise();
                    if(soil(i+1,j))s=b-.038f+.012f*noise();
                    w.tri(pt(s,x,h+.001f),pt(s+.018f,x+.003f,h+.001f),
                          pt(s+.005f,x+.009f,h+.001f),{0x655c52,Granite});
                }
            }
        }
    }
    // Bare strip between the lamp and the shrub, seen from the cab queue.
    // Break up the edge of the compacted soil but carry the same texture
    // coordinates through the whole bed, including the shaded corners.
    void lampBed(World& w)const{
        unsigned seed=0x2ac4d135;
        auto noise=[&](){
            seed=seed*1664525u+1013904223u;
            return (seed>>16)*(1.f/65536);
        };
        auto pt=[&](V p,float lift){
            V q=at(p.x,p.z);
            return P{q,w.ground(q)+lift};
        };
        auto track=[](V p){
            return fabsf(p.x-22.43f-.17f*(p.z-.26f)-.026f*sinf(9*p.z));
        };
        w.select(at(22.5f,.74f),1);
        V grid[11][21];
        for(int j=0;j<=10;++j)for(int i=0;i<=20;++i){
            // Finer bands where the worn centre feathers into the edges.
            constexpr float offsets[]={0,.22f,.39f,.50f,.56f,.62f,.68f,.74f,.80f,.86f,.92f,
                                        .98f,1.04f,1.10f,1.16f,1.22f,1.28f,1.35f,1.46f,1.61f,1.80f};
            float x=offsets[i],z=j*.096f;
            if(i&&i<20)x+=(noise()-.5f)*.039f;
            if(j&&j<10)z+=(noise()-.5f)*.056f;
            grid[j][i]={21.6f+x,.26f+z};
        }
        for(int j=0;j<10;++j)for(int i=0;i<20;++i){
            V a=grid[j][i],b=grid[j][i+1],c=grid[j+1][i+1],d=grid[j+1][i];
            V m=(a+b+c+d)*.25f;
            float wear=clamp(.98f-track(m)*2.55f,0.f,1.f);
            float shade=clamp(1-(m-V{22.94f,.76f}).len()*2.6f,0.f,1.f);
            int red=int(111+53*wear-15*shade+12*(noise()-.5f));
            int green=red-17,blue=green-15;
            w.quad(pt(a,.015f),pt(b,.015f),pt(c,.015f),pt(d,.015f),
                   {unsigned(red<<16|green<<8|blue),Granite});
            auto& vertices=w.active->vert;
            size_t k=vertices.size()-4;
            for(V v:{a,b,c,d})vertices[k++].uv=v-V{21.6f,.26f};
        }
        w.select(at(22.5f,.74f),2);
        // Fine grit, bits of leaf and a twig just under the shrub.
        for(int i=0;i<174;++i){
            V p{21.64f+1.72f*noise(),.30f+.88f*noise()};
            if((p-V{22.135f,.744f}).len()<.165f)continue;
            float angle=noise()*6.28f;
            V u=dir(angle)*(.004f+.012f*noise()),v=u.left()*.63f;
            unsigned col=i%5==0?0xdfd3bc:(i%3==0?0x998579:0x756353);
            w.tri(pt(p-u,.017f),pt(p+u,.018f),pt(p+v,.019f),{col,Granite});
            if(i%8==0&&track(p)>.12f)
                w.tri(pt(p-u,.017f),pt(p-v,.018f),pt(p+u,.018f),
                      {i%16?0x727032u:0xb98c4bu,Granite});
        }
        V root[]={{22.83f,.52f},{22.77f,.44f},{22.76f,.39f},{22.72f,.34f}};
        for(int k=0;k<3;++k)
            w.pole(pt(root[k],.023f),pt(root[k+1],.023f),.008f-k*.002f,{0xc2ab87,Bark},5,.76f);
        // Uneven specks on the first paving courses. Keep the guide clear.
        for(V p:{V{22.48f,1.57f},V{22.61f,1.74f},V{22.44f,1.42f},V{22.31f,1.64f}}){
            float size=.014f+.02f*noise();
            V a{size,0};
            for(int j=1;j<=8;++j){
                V b=j==8?V{size,0}:dir(j*.785398f)*(size*(.56f+.63f*noise()));
                w.tri(pt(p,.017f),pt(p+a,.017f),pt(p+b,.017f),{0x636568,Granite});
                a=b;
            }
        }
    }
    void walk(World& w,const Lane& lane)const{
        auto vertex=[&](float t,float d,float lift){
            V p=at(t,d);return P{p,w.ground(p)+lift};
        };
        // Trim the final course against the angled west facade.
        const auto& wall=w.find(116).pts;
        if(wall.size()<4)return;
        auto edge=[&](float t){
            V v=wall[2]-wall[1];
            float den=dot(v,line.u);
            if(fabsf(den)<1)return 5.f;
            return clamp(inset(wall[1]+v*((t-along(wall[1]))/den)),4.7f,6.f);
        };
        auto panel=[&](float t,float next,float left,float right,float h,Paint paint){
            float a=min(right,edge(t)),b=min(right,edge(next));
            if(a<=left||b<=left)return;
            w.quad(vertex(t,left,h),vertex(next,left,h),vertex(next,b,h),vertex(t,a,h),
                   paint,next-t,right-left,t,left);
        };
        V bend=lane.base.at(12,11.8f);
        float guide=inset(bend);
        railPaving(w);
        lampBed(w);
        for(int j=0;j<118;++j){
            float t=j*.30f,next=t+.30f;
            w.select(at(t),1);
            bool soil=(t>=.6f&&t<9.6f)||(t>=14.4f&&t<20.4f);
            panel(t,next,-.40f,-.098f,.012f,{j%13?0x96928au:0x858178u,Granite});
            panel(t,next,.098f,.26f,.015f,{0x928f8c,Granite});
            if(soil||(j>=72&&j<78))
                panel(t,next,1.22f,1.32f,.019f,{0x938e84,Granite});
            if(soil){
                panel(t,next,.26f,1.22f,.016f,{j%9?0x675547u:0x6c5544u,Granite});
                // Dirt stays darker beside the edging. Scatter loose
                // stone chips only in the recessed tree beds.
                panel(t,next,.26f,.32f,.019f,{0x483d34,Granite});
                panel(t,next,1.17f,1.22f,.019f,{0x504637,Granite});
                w.select(at(t),2);
                for(int k=0;k<4;++k){
                    unsigned hash=(unsigned(j*4+k)+119u)*2654435761u;
                    float x=t+.016f+.001f*(hash&255),d=.34f+.003f*((hash>>12)&255);
                    float size=.014f+.003f*((hash>>9)&7);
                    w.tri(vertex(x,d,.023f),vertex(x+size,d+.006f,.022f),
                          vertex(x+.004f,d+size,.025f),{hash%3?0x968675u:0x504439u,Granite});
                }
                w.select(at(t),1);
            }
            // The bend is slightly skewed relative to the rank. Take
            // both endpoints from the last tile of the cross street.
            auto rib=[&](int col,float side){
                V p=col?at(.30f*col,guide+.15f*side):bend+lane.base.u*(.15f*side);
                float lift=.021f+.012f*max(0.f,1-col/4.f);
                return P{p,w.ground(p)+lift};
            };
            P a=rib(j,-1),b=rib(j+1,-1),c=rib(j+1,1),d=rib(j,1);
            // Guide uses 30 cm in UV for one tile. Absolute station
            // offsets used to place a false longitudinal joint inside it.
            w.quad(a,b,c,d,{0xe4b43c,Guide},.30f,.30f);
            auto foot=[&](P p){return P{p.flat(),w.ground(p.flat())+.015f};};
            w.quad(foot(a),foot(b),b,a,{0xab883f,Granite});
            w.quad(foot(c),foot(d),d,c,{0xab883f,Granite});
        }
        // Pale accents on the kerb side, charcoal inserts along the shop
        // side. The warmer apron meets the bank and the neighbouring deck.
        // Stop each row at the guide instead of paving underneath it.
        constexpr uint32_t grey[]={0xa8a9ac,0xacaeb0,0xb1b1b1,0xa8a9ab,0xb5b5b6};
        constexpr uint32_t warm[]={0xb19f92,0xac9784,0xb2a394,0xc1ab96,0xab9c91};
        auto course=[&](int row,float inner,float limit,int start=0,int finish=118){
            float offset=(row&1)?.15f:0.f;
            for(int j=start;j<finish+(row&1);++j){
                float t=max(.30f*start,.30f*j-offset),next=min(.30f*finish,.30f*(j+1)-offset);
                float l=edge(t),r=edge(next);
                if(max(l,r)<=inner)continue;
                // The exterior wall can cut through the last tile. Trim
                // both ends so no wide sliver is left along the facade.
                if(l<=inner||r<=inner){
                    float split=t+(next-t)*(inner-l)/(r-l);
                    if(l<=inner){t=split;l=inner;}else{next=split;r=inner;}
                }
                if(next-t<.0001f)continue;
                float y=min(l,limit),z=min(r,limit);
                unsigned h=unsigned(j*131+row*27+73)*2654435761u;
                h^=h>>16;
                bool apron=row>=10&&t>=8.4f&&t<27.6f;
                unsigned color=(apron?warm:grey)[h%5];
                if(inner>=1.32f&&(row==1||row==3)&&(j+row*3)%8==0)color=0xd3d2ca;
                if((row==6||row==8)&&(j+row*2)%6==0)color=0x848789;
                w.select(at(t,inner),1);
                P a=vertex(t,inner,.015f),b=vertex(next,inner,.015f);
                P c=vertex(next,z,.015f),d=vertex(t,y,.015f);
                if(y<=inner||z<=inner){
                    w.tri(a,b,y<=inner?c:d,{color,Granite});
                    continue;
                }
                // One repeat of the stone joint per rectangular unit,
                // independent of the running bond and terrain gradient.
                float du=(next-t)/.90f,dv=(max(y,z)-inner)/(5*(limit-inner));
                w.quad(a,b,c,d,{color,Tile},du,dv,(j%9)/3.f,(row%5)/5.f);
            }
        };
        for(int row=0;row<6;++row){
            // Continue the same bond through the boarding openings. The
            // rail and tree cutout already have their own smaller stones.
            float l=.26f+1.06f*row/6,r=.26f+1.06f*(row+1)/6;
            course(row,l,r,0,2);
            course(row,l,r,32,48);
            course(row,l,r,68,72);
            course(row,l,r,84,118);
            float width=(guide-.15f-1.32f)/6;
            course(row,1.32f+width*row,1.32f+width*(row+1));
        }
        for(int row=6;row<26;++row){
            float x=guide+.15f+(row-6)*.17f;
            course(row,x,x+.17f);
        }
        // Two cast frames and recessed slots in the open gutter.
        for(float t:{-.81f,20.89f}){
            w.select(at(t),1);
            // Keep the outside lip inside the channel, clear of the
            // cracked white line. Seat the cross bars between two rails.
            panel(t-.429f,t+.429f,-.301f,-.111f,.017f,{0x514b40,Steel});
            panel(t-.393f,t+.393f,-.278f,-.134f,.019f,{0x242629,Steel});
            for(float d:{-.289f,-.123f}){
                panel(t-.417f,t+.417f,d-.010f,d+.010f,.026f,{0x75736b,Steel});
                for(float s:{-.402f,.402f})
                    panel(t+s-.006f,t+s+.006f,d-.006f,d+.006f,.029f,{0x393834,Steel});
            }
            for(int j=-6;j<=6;++j){
                float x=t+j*.06f;
                panel(x-.012f,x+.012f,-.279f,-.133f,.026f,{0x60605c,Steel});
                panel(x-.012f,x-.009f,-.277f,-.135f,.028f,{0x908a7f,Steel});
                if(j%3==0)panel(x-.008f,x+.011f,-.274f,-.251f,.028f,{0x805b42,Steel});
            }
        }
    }
    // Worn thermoplastic at this rank has narrow transverse fractures
    // and a broken seam along the wheel track. Split the paint itself:
    // the gaps show the same asphalt in rain and in shadow.
    static constexpr uint32_t enamel[]={0xf1efe4,0xe3e2d9,0xd5d4ce,0xf7f5ea};
    static void wornMark(World& w,V a,V b,float width,unsigned seed,bool gouge=false,
                         const uint32_t (&palette)[4]=enamel,float trackWear=1.f){
        V u=(b-a).unit(),v=u.left();
        float length=(b-a).len(),half=width*.5f;
        int count=max(1,int(length/.145f+.5f));
        auto sample=[&](){
            seed=seed*1664525u+1013904223u;
            return (seed>>16)*(1.f/65536.f);
        };
        struct Fracture {P back[4],front[4];};
        auto cut=[&](int i){
            bool end=i==0||i==count;
            bool torn=gouge&&i==4;
            float t=length*i/count+(end?0:.027f*(2*sample()-1));
            float skew=end?0:.029f*(2*sample()-1);
            float mid=.019f*(2*sample()-1);
            float split=sample()<.65f?(.001f+.004f*sample())*trackWear:0;
            float notch=.044f*(sample()-.5f);
            if(torn){skew=-.052f;notch=0;t=length*i/count;}
            float edge[]={-half+.008f*sample(),mid-split,mid+split,half-.009f*sample()};
            float offset[]={-skew,end?0:notch,end?0:notch,skew};
            // Outside the wheel track most hairline cracks stop before
            // crossing the whole stripe. Keep isolated edge chips wider.
            float breakage=trackWear<1.f&&sample()<.28f?.84f:trackWear;
            Fracture c;
            for(int k=0;k<4;++k){
                V p=a+u*(t+offset[k])+v*edge[k];
                float chip=end?0:(.0004f+.005f*sample())*breakage;
                if(!end&&(k==0||k==3)&&sample()<.22f)chip+=.012f*sample();
                if(torn)chip=(k==0||k==3)?.009f:.025f;
                V l=p-u*chip,r=p+u*chip;
                c.back[k]={l,w.ground(l)+.021f};
                c.front[k]={r,w.ground(r)+.021f};
            }
            return c;
        };
        Fracture prev=cut(0);
        for(int j=1;j<=count;++j){
            Fracture next=cut(j);
            w.select(prev.front[0].flat(),1);
            for(int k:{0,2}){
                float tone=sample();
                unsigned col=palette[tone<.11f?2:tone<.31f?1:tone<.86f?0:3];
                w.quad(prev.front[k],next.back[k],next.back[k+1],prev.front[k+1],{col,RoadPaint});
            }
            prev=next;
        }
    }
    void queue(World& w)const{
        unsigned seed=116;
        auto stripe=[&](float a,float d,float b,float e,float width,bool gouge=false){
            wornMark(w,at(a,d),at(b,e),width,seed+=971,gouge);
        };
        for(float d:{curbLine,outer})stripe(-2.64f,d,end,d,.11f);
        stripe(-2.64f,curbLine,-2.64f,outer,.11f);
        for(int i=0;i<=6;++i){
            // At the rail the transverse stroke is beneath the silver
            // taxi's nose, leaving the long strokes in the open bay.
            float t=i==4?21.69f:first+i*spacing;
            stripe(t,curbLine,t,outer,.105f);
        }
        // Long white Hangul strokes run in the direction of travel.
        for(float t:{-1.26f,10.18f,23.62f}){
            stripe(t-1.01f,-1.04f,t+1.01f,-1.04f,.12f,t>20);
            stripe(t-.96f,-1.95f,t+.89f,-1.56f,.14f);
            stripe(t-.96f,-1.32f,t+.24f,-1.69f,.14f);
            float x=t+2.69f;
            for(float r:{.1f,.53f,.96f})stripe(x+r,-1.99f,x+r,-1.61f,.113f);
            stripe(x+.09f,-1.99f,x+.96f,-1.99f,.115f);
            for(float d:{-1.42f,-1.06f})stripe(x+.04f,d,x+1.05f,d,.11f);
            stripe(x+.58f,-1.42f,x+.58f,-1.06f,.11f);
            stripe(x-.23f,-1.94f,x-.23f,-1.06f,.12f);
            stripe(x-.23f,-1.06f,x-.93f,-1.06f,.12f);
        }
        // The parked textures carry their own paint. Use the light SUV
        // and saloons for the observed white and silver queue.
        constexpr int model[]={5,2,0,3,0,0};
        constexpr CabLivery signs[]={CabLivery::White,CabLivery::Yellow,CabLivery::Yellow,
                                     CabLivery::Yellow,CabLivery::Green,CabLivery::Yellow};
        constexpr float shift[]={-.04f,.13f,-.10f,-.46f,.48f,-.13f};
        for(int j=0;j<6;++j){
            float t=first+(j+.5f)*spacing+shift[j];
            V p=at(t,-1.46f+(j%3-1)*.052f);
            auto car=cars[model[j]];
            bool clear=w.clear(p,1.13f);
            for(float sign:{-1.f,1.f})for(float side:{-1.f,1.f}){
                V q=p+line.u*(sign*car.length*.5f)+line.u.left()*(side*car.width*.5f);
                if(w.pixel(q).asphalt<128||!w.clear(q,.23f))clear=false;
            }
            constexpr uint32_t tint[]={0xffffff,0xfdfbf8,0xf9fbff,0xadb5c0,0xbabfc6,0xc9cdd3};
            if(clear)parkTaxi(w,p,line.u,model[j],tint[j],signs[j]);
        }
    }
};
}
