#include "hanbitarch.hpp"
#include "parking_sign.hpp"

namespace village::mobility::hanbitarch {
Entry::Entry(const World& w){
    const auto& axis=w.find(1190).pts;
    road=district::line(axis.front(),axis.back());
    if(!w.localBuildings)return;
    // Match the close end of the existing vaulted outline, not a separate
    // building location. Leave the shared structure and its perimeter intact.
    const auto& vault=w.find(114).pts;
    float best=1e5f;
    V last=vault.back();
    for(auto p:vault){
        V mid=(p+last)*.5f;
        if(along(mid)<best){end=best=along(mid);offset=across(mid);}
        last=p;
    }
}
float Entry::centre(float s)const{
    return offset*clamp((s-7.6f)/(end-7.6f),0.f,1.f);
}
float Entry::half(float s)const{
    return 3.24f+1.04f*clamp((s-5.9f)/6.3f,0.f,1.f);
}
namespace {
// The coarse hill model falls diagonally through the roof of the
// northern arcade. Level only the parking pad and feather it into
// the cross street and the two shopfronts before placing fixtures.
void terrace(World& w,const Entry& e){
    const float datum=w.ground(e.at(13));
    auto ground=[&](int x,int z)->float&{return w.terrain[(320+z/2)*641+320+x/2];};
    auto margin=[&](V p){
        float s=e.along(p),z=e.across(p);
        return min(min((s-.56f)/14.4f,(76-s)/18.f),min((z+28)/16,(23-z)/16));
    };
    V mid=e.road.at(35,-3);
    int x0=int(mid.x/2)*2,z0=int(mid.z/2)*2;
    for(int z=z0-52;z<=z0+52;z+=2)for(int x=x0-52;x<=x0+52;x+=2){
        V p{float(x),float(z)};
        float t=clamp(margin(p),0.f,1.f);
        float grade=datum-.021f*(e.along(p)-13)-.013f*e.across(p);
        ground(x,z)+=(grade-ground(x,z))*t*t*(3-2*t);
    }
    for(auto& [key,b]:w.batches){
        if(b.detail||fabsf(b.center.x-mid.x)>96||fabsf(b.center.z-mid.z)>96)continue;
        for(auto& a:b.vert){
            if((a.color>>24)!=Ground||margin(a.p.flat())<-.18f)continue;
            int x=int(a.p.x),z=int(a.p.z);
            a.p.y=ground(x,z);
            a.n=P{ground(x-2,z)-ground(x+2,z),4,ground(x,z-2)-ground(x,z+2)}.unit();
        }
    }
}
}
void fit(World& w){
    if(!w.localBuildings)return;
    Entry e(w);
    terrace(w,e);
    // Replace the closed bulb in the public road layer with two returns
    // that extend all the way up to the original parking structure.
    for(auto& f:w.data)if(f.type=='C'&&f.id==1585){
        auto inside=[&](V p){return e.along(p)>3.52f&&e.along(p)<14.8f&&fabsf(e.across(p))<3.2f;};
        auto a=std::find_if(f.pts.begin(),f.pts.end(),inside);
        if(a==f.pts.end())break;
        auto b=std::find_if_not(a,f.pts.end(),inside);
        float side=e.across(*a)>0?1.f:-1.f;
        vector<V> outline;
        for(float s:{4.18f,5.9f,7.6f,12.2f,railEnd})outline.push_back(e.kerb(s,side));
        for(float s:{railEnd,12.2f,7.6f,5.9f,4.18f})outline.push_back(e.kerb(s,-side));
        f.pts.insert(f.pts.erase(a,b),outline.begin(),outline.end());
        break;
    }
    constexpr float scale=maskN/1280.f;
    auto px=[](float x){return clamp(int((x+640)*(maskN/1280.f)),0,maskN-1);};
    V a=e.road.at(0),b=e.road.at(54);
    for(int j=px(a.z-22);j<=px(b.z+22);j++)for(int i=px(b.x-22);i<=px(a.x+22);i++){
        V p={(i+.5f)/scale-640,(j+.5f)/scale-640};
        float s=e.along(p),z=e.across(p);
        if(s<3.56f||s>53.1f||z< -20.9f||z>14.04f)continue;
        auto& m=w.mask[j*maskN+i];
        if(s<e.end+.61f){
            float gap=e.half(s)-fabsf(z-e.centre(s));
            if(s>4.33f||fabsf(z)<3.31f)m.asphalt=uint8_t(255*clamp(.5f+scale*gap,0.f,1.f));
            if(gap<.39f&&s>4.02f)m.path=255;
        }else if(z>3.69f||z< -8.81f)m.path=255;
    }
}
namespace {
constexpr Paint steel(0x42413e,Steel),light(0xb2b1a9,Steel),bronze(0x604337,Metal),
               ochre(0xe7b937,Metal),red(0xbd4937,Metal),ivory(0xeeeae0,Metal);

struct Structure {
    World& w;
    const Entry& e;
    V u,v;
    float base,vault;
    Structure(World& world,const Entry& entry)
        :w(world),e(entry),u((e.at(e.end)-e.at(7.6f)).unit()),v(u.left()),base(w.ground(e.at(roofStart))),vault(0){
        const auto& wall=w.find(114).pts;
        for(V p:wall)vault+=w.ground(p)/wall.size();
    }
    P rib(float s,float x,float rise=0)const{
        // The metal arch flares out towards the masonry side walls.
        float a=clamp((s-roofStart)/(e.end-roofStart),0.f,1.f);
        // Follow the change in grade to the height datum used by
        // the whole vaulted building. Match its skew at the joint.
        const auto& wall=w.find(114).pts;
        V seam=wall.front()+(wall.back()-wall.front())*(.5f+.5f*x);
        V xy=e.at(roofStart,4.82f*x)*(1-a)+seam*a;
        float apex=(1-a)*(base+4.49f)+a*(vault+4.43f);
        return {xy,apex-1.68f*x*x+rise};
    }
    void arch(){
        constexpr int cuts=24;
        for(int n=0;n<4;n++){
            float s=roofStart+(e.end+.71f-roofStart)*n/3;
            w.select(e.at(s));
            for(int i=0;i<cuts;i++){
                float l=i/12.f-1,r=(i+1)/12.f-1;
                P a=rib(s,l),b=rib(s,r),down{0,.235f,0};
                w.pole(a,b,.061f,light,6);
                w.pole(a-down,b-down,.043f,light,6);
                if(n>0){
                    float t=s-(e.end+.71f-roofStart)/3;
                    w.quad(a,b,rib(t,r),rib(t,l),{0x825d4e,Cladding});
                    if(i%2==0)w.pole(rib(t,l),a,.036f,bronze,5);
                }
                if(n==0){
                    for(int j=0;j<2;j++){
                        P centre=a+(b-a)*(.25f+.5f*j)-down*.5f;
                        auto edge=[&](int k){
                            float t=k*pi/5;
                            return centre+(b-a).unit()*(.093f*cosf(t))+P{0,.092f*sinf(t),0};
                        };
                        for(int k=0;k<10;k++)w.pole(edge(k),edge(k+1),.012f,light,5);
                    }
                }
            }
            for(float side:{-1.f,1.f}){
                auto shoulder=rib(s,side);
                V p=e.at(s,side*(e.half(s)+.17f));
                w.pole({p,w.ground(p)},{p,base+1.91f},.093f,bronze,9);
                w.pole({p,base+1.91f},shoulder,.092f,bronze,9);
                w.block(p,p,.107f);
                w.pole({p,base+1.95f},rib(s,.78f*side,-.19f),.043f,bronze,6);
                if(n){
                    float a=s-(e.end+.71f-roofStart)/3;
                    P top=rib(a,side);
                    w.pole(shoulder,top,.074f,bronze,6);
                    P dy{0,.371f,0};
                    w.quad(top,top-dy,shoulder-dy,shoulder,{0x6c4a39,Panels});
                    w.pole(shoulder-dy,top-dy,.056f,bronze,6);
                    for(float t:{.33f,.5f,.67f})w.pole(rib(s+(a-s)*t,-.976f*side),
                                                        rib(s+(a-s)*t,-.976f*side,-.32f),.026f,bronze,5);
                }
            }
        }
        // Light strips are under the arch. Keep the original dark end
        // of the inactive ramp behind the second set of gate mechanisms.
        for(float k:{-1.f,1.f})for(float s:{15.f,19.35f,21.7f}){
            V p=e.at(s,k*2.77f);w.select(p,1);
            float h=rib(s,.57f).y-.34f;
            w.box(p,u,1.38f,.159f,h,.115f,steel);
            w.box(p,u,1.29f,.133f,h-.03f,.034f,{0xe9e2c9,Bulb});
        }
    }
    void deck(float side){
        // Light green paired rain shields are much lower and shorter
        // than the copper-coloured barrel roof.
        for(float s:{9.65f,12.14f,14.63f}){
            V p=e.at(s,side*.116f);
            w.select(p,1);
            w.pole({p,base+.125f},{p,base+2.92f},.058f,light,8);
            auto at=[&](int j,float d){
                float x=j/6.f-1;
                return P{e.at(d,side*(.1f+1.58f*(x+1))),base+3.21f-.308f*x*x};
            };
            w.pole({p,base+2.21f},at(8,s),.041f,light,6);
            for(int j=0;j<12;j++){
                P a=at(j,s),b=at(j+1,s);
                w.pole(a,b,.042f,light,7);
                if(s>10){
                    w.quad(a,b,at(j+1,s-2.49f),at(j,s-2.49f),{0x76927b,Glass});
                    if(j%3==0)w.pole(a,at(j,s-2.49f),.025f,light,6);
                }
            }
        }
    }
    void rail(float side){
        auto at=[&](float s){return e.at(s,side*(e.half(s)+.171f));};
        V a=at(railStart);
        for(float s:{10.25f,12.2f,14.84f,17.14f,19.41f,railEnd}){
            V b=at(s);
            w.select(a,1);
            float h=w.ground(a),k=w.ground(b);
            auto post=[&](V p,float y){
                w.pole({p,y},{p,y+1.116f},.069f,steel);
                w.pole({p,y+1.073f},{p,y+1.147f},.082f,light);
            };
            post(a,h);
            if(s==railEnd)post(b,k);
            w.block(a,b,.073f);
            for(float t:{.18f,.942f,1.076f})
                w.pole({a,h+t},{b,k+t},t>1?.046f:.032f,steel,6);
            for(int j=1;j<13;j++){
                V p=a+(b-a)*(j/13.f);
                float y=h+(k-h)*j/13;
                w.pole({p,y+.18f},{p,y+.96f},.018f,steel,5);
            }
            if(s>=17.14f){
                P gap{0,.97f,0};
                P l{a,h+.919f},r{b,k+.919f};
                w.quad(l,r,r+gap,l+gap,{0x473b32,Panels});
                w.pole(l+gap,r+gap,.033f,bronze,6);
            }
            a=b;
        }
    }
    void median(){
        V first=e.at(island),last=e.at(16.3f);
        float length=(last-first).len();
        w.select(first,1);
        w.box((first+last)*.5f,u,length,1.37f,base-.187f,.356f,{0x84817a,Granite});
        w.block(first+u*.38f,last-u*.38f,.65f);
        const Paint dark(0x272923,Metal);
        for(float sign:{-1.f,1.f}){
            for(int i=0;i<26;i++)
                w.box(first+u*((i+.5f)*length/26)+v*(.674f*sign),u,length/26,.072f,
                      base-.12f,.31f,i%2?dark:ochre);
            for(int j=-2;j<=2;j++)
                w.box((sign<0?first:last)+u*(sign*.019f)+v*(j*.28f),u,.065f,.28f,base-.081f,.26f,j%2?dark:ochre);
            float s=barrier(sign);
            V pivot=e.at(s,.459f*sign);
            w.box(pivot,u,.52f,.37f,base+.14f,.916f,steel);
            w.box(pivot,u,.565f,.39f,base+1.02f,.15f,ivory);
            w.pole({pivot,base+1.12f},{pivot,base+1.265f},.064f,red);
            V end=e.at(s,(e.half(s)-.12f)*sign);
            w.block(pivot,end,.052f);
            for(int j=0;j<13;j++){
                auto at=[&](float i){return pivot+(end-pivot)*(i/13);};
                w.box(at(j+.5f),(end-pivot).unit(),(end-pivot).len()/13,.084f,
                      base+.972f,.09f,j%2==1?red:ivory);
            }
            V p=(end+pivot)*.5f;
            w.box(p,v,1.88f,.032f,base+.63f,.31f,ochre);
            w.box(p,v,1.9f,.043f,base+.623f,.063f,red);
            for(float d:{-1.f,1.f})
                w.box(p+v*(d*.77f),v,.022f,.025f,base+.9f,.103f,steel);
            int j=0;
            for(auto c:std::wstring_view(L"신용카드 결제전용 주차장")){
                V q=p-u*.027f+v*((6-j)*.14f);
                parking_sign::Letter{w,q,-v,base+.899f,.139f,j<4?red:dark}.glyph(c);
                ++j;
            }
            V payment=e.at(s+sign*1.36f,sign*.369f);
            w.box(payment,u,.696f,.469f,base+.15f,1.31f,{0xd0cdbf,Steel});
            w.box(payment+v*(.233f*sign),u,.55f,.04f,base+1,.379f,dark);
            w.box(payment+v*(.26f*sign),u,.321f,.027f,base+1.14f,.189f,{0x547476,Glass});
            w.box(payment+v*(.263f*sign),u,.251f,.03f,base+.892f,.054f,dark);
            w.box(payment,u,.75f,.506f,base+1.4f,.093f,steel);
        }
        V back=e.at(railEnd-.12f);
        float low=w.ground(back)+2.27f;
        w.select(back,1);
        w.box(back,v,8.42f,.15f,low,.716f,{0xb87937,Panels});
        w.box(back-u*.09f,v,.93f,.101f,low,.716f,{0x2f4774,Metal});
        parking_sign::Letter{w,back-u*.15f,-v,low+.666f,.61f,ivory}.glyph(L'P');
        for(float side:{-1.f,1.f}){
            V pole=back+v*(side*3.95f);
            w.pole({pole,w.ground(pole)},{pole,low+.18f},.074f,steel);
            w.block(pole,pole,.078f);
        }
        // The small black panel at the nose faces approaching traffic.
        V panel=first+u*.165f;
        w.box(panel,u,.13f,.74f,base+.17f,1.12f,light);
        w.box(panel-u*.046f,u,.078f,.688f,base+.20f,1.065f,{0x171a22,Glass});
        auto stroke=[&](float x,float z,float width,float height){
            w.box(panel-u*.093f+v*x,u,.014f,width,base+z,height,ivory);
        };
        stroke(.07f,.84f,.029f,.24f);
        for(float y:{.952f,1.05f})stroke(0,y,.15f,.03f);
        stroke(-.069f,.957f,.028f,.114f);
        for(float k:{-.176f,.176f})stroke(k,.484f,.144f,.036f);
        // The three flexible posts are narrower than their rubber bases.
        for(float s:{6.16f,7.22f,7.94f}){
            auto p=e.at(s,-.20f);
            float h=w.ground(p);
            w.pole({p,h},{p,h+.048f},.156f,red,9);
            w.pole({p,h+.042f},{p,h+.688f},.057f,{0xeb612c,Metal},8,.68f);
            for(float y:{.47f,.57f})w.pole({p,h+y},{p,h+y+.051f},.047f,ivory,8);
            w.block(p,p,.068f);
        }
    }
    void paving(float side){
        // Flush warm brick squares at the shop edges and on both
        // approaches. Keep the tactile strip along the cross street.
        for(int i=0;i<75;i++){
            float s=6.15f+.626f*i;
            float begin=side>0?3.42f:-4.18f;
            for(int j=0;j<(side>0?18:27);j++){
                float a=begin+.626f*side*j,b=a+.626f*side;
                auto limitAt=[&](float t){
                    float limit=side>0?4.22f+.049f*(t-e.end):-10.44f+.055f*(t-e.end);
                    if(t<e.end-.2f)limit=e.centre(t)+side*(e.half(t)+.122f);
                    return limit;
                };
                float t=s+.626f;
                if(side*b<=max(side*limitAt(s),side*limitAt(t))+.003f)continue;
                auto pt=[&](float x,float z){
                    V p=e.road.at(x,side*max(z*side,limitAt(x)*side));
                    return P{p,w.ground(p)+.019f};
                };
                w.select(e.road.at(s,a),1);
                uint32_t tile=(i+2*j)%5==0?0xac7763u:(i+j)%3?0xb9aba0u:0xb6a599u;
                float l=min(a,b),r=max(a,b);
                w.quad(pt(s,l),pt(t,l),pt(t,r),pt(s,r),{tile,BrickGrey},.626f,.626f,s,a);
            }
        }
    }
    void hoops(){
        for(float t:{-16.18f,-13.23f,-10.28f,-7.33f}){
            V a=e.road.at(6.81f,t-.84f),b=e.road.at(6.81f,t+.84f);
            float h=w.ground(a),k=w.ground(b);
            w.select(a,1);
            auto pt=[&](float f,float y){return P{a+(b-a)*f,h+(k-h)*f+y};};
            for(float f:{0.f,1.f}){
                w.pole(pt(f,0),pt(f,.574f),.048f,steel,8);
                w.pole(pt(f,.431f),pt(f,.501f),.052f,ivory,8);
            }
            w.pole(pt(0,.569f),pt(1,.569f),.05f,steel);
            for(int j=0;j<12;j++){
                auto point=[&](float f){return pt(f,.24f+.185f*sinf(f*pi));};
                w.pole(point(j/12.f),point((j+1)/12.f),.035f,steel,6);
            }
            w.block(a,b,.045f);
        }
    }
};
}
void furnish(World& w){
    if(!w.localBuildings)return;
    Entry e(w);
    Structure cover(w,e);
    cover.arch();
    cover.median();
    cover.hoops();
    for(float side:{1.f,-1.f}){
        cover.deck(side);
        cover.rail(side);
        cover.paving(side);
    }
}
}
