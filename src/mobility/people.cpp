#include "../draw.hpp"
#include "crowd.hpp"
namespace village {
namespace {
const P up{0,1,0},right{1,0,0},front{0,0,1};
struct Sweep {P center;float width,depth;};
struct Tailor {
    Batch& mesh;
    int sides;
    bool close;
    P heels[2];
    const World& world;
    V origin,acrossPath,forward;
    float scale;
    const mobility::ShopperPose* driver=nullptr;
    float lift=0;
    void surface(std::initializer_list<Sweep> rows,Paint fabric,P across=right,P facing=front,int segments=0,float crease=0){
        int m=segments?segments:sides;
        auto& v=mesh.vert;
        uint32_t start=uint32_t(v.size());
        auto data=rows.begin();
        int l=int(rows.size());
        float length=0;
        for(int i=0;i<l;++i){
            auto a=data[i];
            if(i>0)length+=(a.center-data[i-1].center).len();
            auto prev=data[max(i-1,0)],next=data[min(i+1,l-1)];
            P along=(next.center-prev.center).unit();
            float vertical=-(next.width-prev.width)/max(.015f,(next.center-prev.center).len());
            for(int j=0;j<m;++j){
                float t=j*(2*pi/m),c=cosf(t),s=sinf(t);
                P radial=across*c+facing*s;
                P normal=(radial+along*vertical).unit();
                P shape=across*(c*a.width)+facing*(s*a.depth);
                if(crease>0)shape=shape*(1+crease*sinf(6*t+.43f*i));
                v.push_back({a.center+shape,normal,{t*.103f,length},fabric.code()});
                if(i==l-1)continue;
                uint32_t x=start+i*m+j,y=start+i*m+(j+1)%m;
                mesh.idx.insert(mesh.idx.end(),{x,y,x+m,x+m,y,y+m});
            }
        }
    }
    void oval(P o,float x,float y,float z,Paint c,int m=0){
        surface({{o-up*y,.001f,.001f},{o-up*(y*.68f),x*.74f,z*.74f},
                 {o,x,z},{o+up*(y*.68f),x*.74f,z*.74f},{o+up*y,.001f,.001f}},c,right,front,m);
    }
    void pipe(P a,P b,float width,Paint c,float end=1){
        P u=(b-a).unit(),v=cross(u,fabsf(u.y)<.94f?up:front).unit();
        surface({{a,width,width},{b,width*end,width*end}},c,v,cross(u,v),close?7:5);
    }
    void cap(P root,Paint color,int id){
        int n=close?60:30;
        int M=5;
        auto start=uint32_t(mesh.vert.size());
        for(int band=0;band<=M;band++){
            float s=band/float(M),r=.572f*s;
            for(int j=0;j<n;j++){
                float t=j*2*pi/n;
                float fold=cosf(10*t);
                P dir{cosf(t),0,sinf(t)};
                P q=root+dir*(r*(1+.024f*fold))+up*(.309f-.273f*s*s-.025f*s-.016f*fold*s);
                P normal=(up+dir*(s*.91f)).unit();
                mesh.vert.push_back({q,normal,{r,t},color.code()});
                if(band==M)continue;
                uint32_t a=start+band*n+j,b=start+band*n+(j+1)%n;
                mesh.idx.insert(mesh.idx.end(),{a,b,a+n,b,b+n,a+n});
            }
        }
        Paint wire(0x403d3b,Steel);
        for(int i=0;i<10;i++){
            float t=i*(2*pi/10);P v{cosf(t),0,sinf(t)};
            pipe(root+up*.083f,root+v*.37f+up*.171f,.0047f,wire);
            pipe(root+v*.37f+up*.171f,root+v*.586f-up*.005f,.0047f,wire);
        }
        pipe(root+up*.294f,root+up*.36f,.011f,wire);
    }
    // Fit the front of an open jacket over the chest, including a shirt,
    // folded lapels and tie. Avoid extra draw calls for accessories.
    void patch(P a,P b,P c,Paint fabric){
        uint32_t i=uint32_t(mesh.vert.size());
        P n=cross(b-a,c-a).unit();
        if(n.z<0)n=n*(-1);
        for(P q:{a,b,c})mesh.vert.push_back({q,n,{q.x,q.y},fabric.code()});
        mesh.idx.insert(mesh.idx.end(),{i,i+1,i+2});
    }
    void phone(P hand){
        P top=hand+P{0,.123f,.045f},w=right*.037f;
        Paint shell(0x212328,Steel);
        for(float s:{-1.f,1.f})pipe(hand+w*s,top+w*s,.005f,shell);
        patch(hand-w,hand+w,top+w,shell);patch(top+w,top-w,hand-w,shell);
        oval(top+P{.019f,-.016f,.002f},.011f,.011f,.006f,{0x434f56,Glass},7);
    }
    void tote(P hand,float sign,float swing){
        Paint canvas(0xcdba99,Cloth),leather(0x6d4937,Cloth);
        P q=hand+P{sign*.041f,-.161f,.043f*swing};
        for(float s:{1.f,-1.f})pipe(hand,q+front*(s*.094f),.009f,leather);
        surface({{q-up*.317f,.052f,.154f},{q-up*.282f,.069f,.182f},
                {q-up*.078f,.07f,.177f},{q,.046f,.161f}},canvas,right,front,10,.073f);
        surface({{q-up*.023f,.055f,.173f},{q,.049f,.165f},{q+up*.001f,.001f,.001f}},leather,right,front,10);
    }
    void person(int id,float cycle,float moving,int weather,float time,float glance,float lookUp){
        bool coat=weather==2,umbrella=!driver&&(weather==1||(!weather&&id%12==9));
        bool slim=(id%5==0||id%5==3);
        bool formal=!coat&&(id%6==1||id%6==5),tee=!weather&&id%6==2;
        bool hood=!coat&&!formal&&!tee&&id%3==0;
        bool phoneOn=!driver&&!umbrella&&id%5==2,shopping=!driver&&(id%6==3||id%7==5);
        float width=(slim?.914f:1.013f)+.024f*(id%4-1);
        float idle=sinf(time*1.63f+id*4.31f);
        const uint32_t fabric[]={0xd6d0c2,0x414b58,0xa68b60,0xd8a5a4,0x61706a,0x262d35,0xf1eaea,
            0x31475b,0x957373,0x719099,0xad6a3b,0x989a8c,0xe4ded2,0x384b5a};
        const uint32_t trousers[]={0x303237,0x35485d,0x372b2c,0xa89a81,0x293843,0x706758,0x2c323a};
        const uint32_t shades[]={0x1f3448,0x9b4641,0x566471,0x293340,0xe4d295,0x7c94a1,0x557564,0x44444c};
        Paint jacket(coat&&id%2?0x3b4148:formal?(id%2&&id%6==1?0x384555:0x4b4540):fabric[id%14],Cloth),pants(trousers[id%7],Cloth);
        Paint skin(id%3==0?0xdbab92:id%3==1?0xcc9979:0xe7b49b);
        Paint hair(id%7==4?0x615450:id%4==1?0x49302a:0x231f21),cover(shades[id%8],Cloth),shoe(id%3==1?0x332b26:0xe2ded7);
        Paint black(0x28262a),sole(0xd3d0c8),pack(0x383a3b,Cloth);
        float phase=cycle*2*pi;
        float sway=.019f*sinf(phase)*moving+.019f*(1-moving)*(id%2?1:-1);
        float bounce=(-.024f*cosf(2*phase))*moving;
        P hip{sway,.891f+bounce+.042f*(1-moving),.013f};
        float sitting=driver?driver->seat:0,duck=driver?driver->duck:0;
        hip.y-=(.476f-lift)*sitting+.037f*duck;
        for(float sign:{1.f,-1.f}){
            float t=cycle+(sign<0?.5f:0);t-=floorf(t);
            float swing=clamp((t-.565f)/.435f,0.f,1.f);
            float lift=sinf(swing*pi);
            float local=t<=.565f?(.338f-t*1.305f):(-.032f-.368f*cosf(pi*swing));
            P a=hip+right*(.091f*sign)+front*(sign*.022f*cosf(phase)*moving);
            P ankle{sign*(.096f+.023f*(1-moving)),.092f+moving*lift*(.1f+.04f*cosf(pi*swing)),local*moving+.052f*sign*(1-moving)};
            if(driver){
                float fold=clamp(sitting-duck*(sign<0?.69f:.16f),0.f,1.f);
                ankle.z+=.408f*fold+.063f*duck;
                ankle.y+=(.264f+lift)*fold+.102f*duck;
            }
            // Ground the supporting leg before solving the knee, including on
            // sloped walkways. Keep the hips at the path's centre height.
            V soleAt=origin+(acrossPath*ankle.x+forward*(ankle.z+.047f))*scale;
            ankle.y+=clamp((world.foot(soleAt)-world.foot(origin))/scale,-.085f,.085f);
            P span=ankle-a;
            P knee=(ankle+a)*.5f+P{.051f*sign,span.z,-span.y}.unit()*sqrtf(max(.002f,.441f*.441f-.25f*span.len()*span.len()));
            if(driver){
                // A folded leg lies forward on the cushion. Place the
                // outside sole first and bring the other around the sill.
                float tucked=sitting*(1-duck*(sign<0?.68f:.32f));
                knee=knee+(a+P{.033f*sign,.033f,.404f}-knee)*tucked;
            }
            P thigh=knee-a,shin=ankle-knee;
            float w=slim?.91f:1;
            surface({{a+up*.037f,.062f*w,.081f},{a,.082f*w,.09f},{a+thigh*.34f,.09f*w,.102f},
                    {a+thigh*.84f,.069f*w,.074f},{knee,.067f*w,.074f},
                    {knee+shin*.19f-front*.012f,.068f*w,.079f},{knee+shin*.47f-front*.014f,.064f*w,.072f},
                    {knee+shin*.85f,.053f*w,.057f},{ankle+up*.012f,.057f*w,.062f},
                    {ankle,.043f,.052f}},pants,right,front,0,.052f);
            float roll=-lift*(.31f+.14f*cosf(pi*swing))*moving;
            P direction{0,sinf(roll),cosf(roll)};
            P base=ankle+direction*.047f;
            heels[sign>0?0:1]=base;
            surface({{base-up*.09f,.053f,.134f},{base-up*.071f,.059f,.141f},
                    {base-up*.06f,.061f,.14f}},sole,right,direction);
            surface({{base-up*.063f,.059f,.141f},{base-up*.039f,.058f,.135f},
                    {ankle,.054f,.09f},{ankle+up*.024f,.042f,.064f}},shoe,right,direction);
            if(close)for(int j=0;j<3;j++)
                pipe(ankle+front*(.065f+.014f*j)-right*.032f-up*(.012f*j),ankle+front*(.064f+.014f*j)+right*.032f-up*(.012f*j),.0033f,sole);
        }
        // Tip the torso forward under the door rail as the outside foot lands.
        auto topStart=mesh.vert.size();
        P chest=hip+P{sway*.44f,.402f+.004f*idle,.025f+.019f*moving};
        P neck=chest+P{0,.129f,.029f};
        float w=width*(coat?1.13f:1.f);
        P hem=hip+up*(coat?-.211f:formal?-.093f:tee?-.027f:-.057f);
        surface({{hem,.212f*w,.165f},{hem+up*.03f,.214f*w,.155f},{hip+up*.049f,.206f*w,.144f},
            {hip+P{0,.182f,.013f},.163f*w,.123f},{chest-up*.095f,.194f*w,.132f},
            {chest,.206f*w,.133f},{chest+up*.071f,.214f*w,.103f},
            {chest+up*.101f,.166f*w,.092f},{neck,.079f,.073f}},
            jacket,right,front,0,.037f);
        if(hood){
            oval(neck-P{0,.052f,.098f},.166f,.103f,.123f,jacket);
            for(float s:{-1.f,1.f}){
                P lapel=neck+P{s*.075f,-.025f,.014f};
                oval(lapel,.053f,.042f,.076f,jacket);
                if(close)pipe(lapel+front*.067f,chest+P{s*.051f,-.092f,.146f},.004f,sole);
            }
        }else if(formal){
            P tip=chest+P{0,-.145f,.142f};
            Paint shirt(0xe7e6dd,Cloth),lapel(0x2c3039,Cloth),tie(id%6==1?0x732e32:0x263848,Cloth);
            for(float s:{-1.f,1.f}){
                P a=neck+P{.073f*s,-.015f,.052f};
                P b=chest+P{.09f*s,.014f,.124f};
                P mid=chest+front*.15f;
                patch(a,b,mid,shirt);patch(mid,b,tip,shirt);patch(a,mid,neck+front*.072f,shirt);
                patch(a,b,chest+P{s*.145f,.042f,.094f},lapel);
                patch(b,tip,chest+P{s*.136f,-.019f,.117f},lapel);
                if(close)patch(neck+front*.077f,a,chest+P{s*.049f,.026f,.15f},sole);
            }
            pipe(neck+P{0,-.024f,.079f},chest+front*.154f,.012f,tie,1.45f);
            pipe(chest+front*.154f,tip,.017f,tie,.87f);
        }else if(tee){
            surface({{neck-up*.033f,.106f,.091f},{neck,.084f,.078f},{neck+up*.004f,.059f,.059f}},sole);
        }
        if(close&&!tee&&!hood&&!formal){
            Paint line(id%2?0x6a6360:0x897f72,Steel);
            pipe(hem+front*.164f,hip+P{0,.193f,.145f},.004f,line);
            pipe(hip+P{0,.193f,.145f},chest+front*.136f,.004f,line);
            pipe(chest+front*.136f,neck+front*.074f,.004f,line);
        }
        bool packOn=!driver&&!formal&&(id%3==1||id%7==3);
        if(packOn){
            P bag=chest-P{0,.079f,.174f};
            surface({{bag-up*.229f,.125f,.051f},{bag-up*.188f,.164f,.085f},
                {bag+up*.043f,.159f,.087f},{bag+up*.158f,.117f,.061f},{bag+up*.187f,.024f,.021f}},pack);
            oval(bag-P{0,.117f,.075f},.131f,.088f,.046f,{0x48494c,Cloth});
            for(float s:{-1.f,1.f}){
                P q=chest+right*(.136f*s);pipe(q-front*.168f,q+up*.088f,.024f,pack);
                pipe(q+up*.088f,q+front*.115f,.024f,pack);
                pipe(q+front*.115f,q-up*.203f+right*(.037f*s),.022f,pack);
            }
        }
        for(float sign:{-1.f,1.f}){
            bool rain=umbrella&&sign>0,carry=shopping&&sign<0,read=phoneOn&&sign>0;
            float gait=cosf(phase-.137f)*moving*sign*(carry?.42f:1.f);
            P shoulder=chest+P{sign*.193f*w,.029f,-.036f*gait};
            P elbow=shoulder+P{sign*.051f,-.272f,-.067f-.095f*gait};
            P wrist=elbow+P{-sign*.02f,-.226f,.084f-.093f*gait};
            if(carry){
                elbow=elbow+right*(sign*.031f);
                wrist=wrist+right*(sign*.081f)+front*.029f;
            }
            if(read){
                elbow=shoulder+P{.033f,-.259f,.073f};
                wrist=chest+P{.128f,-.114f-.16f*lookUp,.269f-.1f*lookUp};
            }
            if(rain){
                elbow=shoulder+P{.054f,-.268f,.047f};
                wrist=chest+P{.183f,-.045f+.007f*idle,.234f+.018f*gait};
            }
            if(driver){
                // Reach for the inside pull when seated and the outer latch
                // after stepping out. Solve the elbow between the two links.
                P rest=shoulder+P{.025f*sign,-.237f,.386f};
                wrist=wrist+(rest-wrist)*sitting;
                float mix=sign<0?sitting:1-sitting;
                V handle=driver->edge+(driver->hinge-driver->edge)*(.14f+.36f*sitting)-origin;
                V inward=-(driver->hinge-driver->edge).left().unit();
                handle=handle+inward*(.235f*sitting-.081f*(1-sitting));
                P target{dot(handle,acrossPath)/scale,.856f+lift,dot(handle,forward)/scale};
                wrist=wrist+(target-wrist)*(driver->reach*mix);
                if(sign<0&&sitting>.85f)wrist.x=max(wrist.x,-.252f);
                P d=wrist-shoulder;
                if(d.len()>.552f)wrist=shoulder+d.unit()*.552f;
                d=wrist-shoulder;
                P bend=cross(cross(d,P{.39f*sign,-1,-.71f}),d).unit();
                elbow=(shoulder+wrist)*.5f+bend*sqrtf(max(.0001f,.28f*.28f-.25f*d.len()*d.len()));
            }
            P arm=elbow-shoulder,lower=wrist-elbow;
            if(tee){
                surface({{shoulder+up*.065f,.021f,.021f},{shoulder+up*.022f,.071f*w,.078f},
                        {shoulder+arm*.68f,.073f*w,.076f},{shoulder+arm*.73f,.065f*w,.069f}},jacket);
                pipe(shoulder+arm*.697f,elbow,.052f,skin,.86f);
                oval(elbow,.045f,.049f,.045f,skin,8);
                pipe(elbow,wrist,.046f,skin,.65f);
            }else surface({{shoulder+up*.067f,.022f,.024f},{shoulder+up*.031f,.068f*w,.068f},
                     {shoulder,.076f*w,.081f},{shoulder+arm*.5f,.065f*w,.066f},{elbow,.058f*w,.064f},
                     {elbow+lower*.48f,.053f*w,.056f},{wrist,.046f*w,.043f},{wrist+lower*.033f,.033f,.036f}},
                    jacket,right,(front+up*(rain?.57f:.125f)).unit(),0,.056f);
            if(close){
                P axis=lower.unit();
                if(!tee)pipe(wrist-axis*.035f,wrist+axis*.012f,.048f,formal?sole:jacket,.94f);
                if(sign<0&&id%2==0)pipe(wrist-axis*.012f,wrist+axis*.019f,tee?.035f:.05f,black);
            }
            P hand=wrist+lower.unit()*.063f;
            if(read)phone(hand);
            if(carry)tote(hand,sign,gait);
            oval(hand,.033f,rain||read?.056f:.074f,.042f,skin,8);
            if(close)oval(hand+P{-.024f*sign,.017f,.022f},.023f,.04f,.02f,skin,7);
            if(rain){
                // Keep the canopy over the walker, including during a pivot.
                P top{.009f*idle,hand.y+.515f+.009f*gait,.012f};
                pipe(hand-up*.122f,hand+up*.018f,.015f,black);
                pipe(hand,top+up*.31f,.0075f,{0x8c9093,Steel});
                cap(top,cover,id);
            }
        }
        P head=neck+P{0,.158f,.021f};
        pipe(neck-up*.043f,head-up*.026f,.059f,skin);
        uint32_t tile=(slim?0:2)+(id/2)%2;
        auto faceStart=mesh.vert.size();
        surface({{head+P{0,-.114f,.056f},.025f,.033f},{head+P{0,-.093f,.039f},.052f,.063f},
                 {head+P{0,-.072f,.022f},.069f,.081f},{head+P{0,-.055f,.013f},.079f,.092f},
                 {head+P{0,-.036f,.006f},.081f,.099f},{head+P{0,-.027f,.002f},.084f,.102f},
                 {head+P{0,.001f,0},.085f,.103f},{head+up*.018f,.085f,.107f},{head+up*.045f,.084f,.105f},
                 {head+up*.092f,.071f,.072f},{head+up*.119f,.011f,.028f}},{tile,38},right,front,close?32:12);
        for(size_t j=faceStart;j<mesh.vert.size();j++){
            auto& v=mesh.vert[j];auto q=v.p-head;
            float u=(q.z>0?1.f:-1.f);
            float s=fabsf(q.x)*5.14f;
            if(q.z<.017f)s+=max(0.f,.017f-q.z)*9.28f;
            v.uv={.5f+copysignf(s,-q.x),.348f-5.65f*q.y};
            if(u>0&&q.z>.049f){
                float ridge=expf(-q.x*q.x*5900.f-(q.y+.026f)*(q.y+.026f)*1199.f);
                v.p.z+=ridge*.019f;
                v.n=(v.n+P{q.x*43*ridge,(q.y+.026f)*20*ridge,0}).unit();
            }
        }
        bool bun=slim&&id%3==0;
        P scalp=head+P{0,.009f,-.023f};
        surface({{scalp-up*(slim&&!bun?.224f:.067f)-front*(slim?.054f:.032f),slim?.103f:.062f,.048f},
             {scalp-P{0,.048f,.022f},.088f,.072f},{scalp+up*.025f,.098f,.113f},
             {scalp+P{0,.057f,.02f},.098f,.123f},{scalp+up*.109f,.081f,.09f},
             {scalp+up*.137f,.039f,.04f},{scalp+up*.141f,.003f,.004f}},hair,right,front,0,.027f);
        if(close){

            for(float s:{1.f,-1.f}){
                oval(head+right*(s*.083f)-up*.019f,.018f,.027f,.018f,skin,8);
                P eye=head+right*(s*.035f)+front*.0965f;
                if(id%4==2){
                    oval(eye+front*.005f,.029f,.019f,.008f,{0x25292e,Steel},10);
                    pipe(eye+right*(s*.024f),head+right*(s*.091f),.0033f,black);
                }
            }
            if(id%4==2)pipe(head+P{-.026f,0,.101f},head+P{.026f,0,.101f},.003f,black);

        }
        if(bun)oval(head+P{0,.056f,-.121f},.069f,.066f,.074f,hair,11);
        if(slim&&id%4!=0&&!bun){
            for(float s:{-1.f,1.f})oval(scalp+P{s*.079f,-.081f,-.012f},.018f,.155f,.047f,hair,9);
        }
        if(id%4==0&&!bun){
            oval(head+up*.099f,.101f,.064f,.123f,cover,14);
            oval(head+P{0,.06f,.094f},.092f,.012f,.099f,cover,14);
        }
        else if(close){
            float part=id%2?1.f:-1.f;
            for(int i=0;i<5;i++){
                P root=head+P{part*(.023f-.008f*i),.085f,.067f};
                P tip=head+P{-part*(.072f-.009f*i),.014f+.008f*i,.068f+.007f*i};
                P mid=(root+tip)*.5f+P{-.014f*part,.008f,.031f};
                pipe(root,mid,.014f,hair,.87f);pipe(mid,tip,.012f,hair,.2f);
            }
        }
        float yaw=glance+.083f*idle+.024f*moving*cosf(phase);
        float nod=(phoneOn?.285f:.016f*sinf(phase)*moving)*(1-lookUp)-.27f*lookUp;
        float c=cosf(yaw),s=sinf(yaw),cp=cosf(nod),sp=sinf(nod);
        auto look=[&](P v){
            float z=v.z*cp+v.y*sp;
            return P{v.x*c+z*s,v.y*cp-v.z*sp,z*c-v.x*s};
        };
        for(size_t j=faceStart;j<mesh.vert.size();j++){
            auto& v=mesh.vert[j];
            v.p=head+look(v.p-head);v.n=look(v.n);
        }
        if(coat){
            oval(neck,.114f,.08f,.104f,cover,14);
            oval(hip+P{.064f,.384f,.165f},.047f,.182f,.028f,cover,10);
        }
        if(duck>.001f){
            float c=cosf(duck*.54f),s=sinf(duck*.54f);
            auto lean=[&](P v){return P{v.x,c*v.y-s*v.z,s*v.y+c*v.z};};
            for(size_t j=topStart;j<mesh.vert.size();j++){
                auto& v=mesh.vert[j];
                v.p=hip+lean(v.p-hip);v.n=lean(v.n);
            }
        }
    }
};
}
void Renderer::pedestrians(const World& w,const Player& pl,float time,FrameMarks* trace){
    steps.clear();
    walkerMesh.vert.clear();walkerMesh.idx.clear();
    std::fill_n(frame.feet,16,XMFLOAT4{});
    int shoe=0;
    if(!w.live)return;
    auto& shopper=w.crowd->aisle.shopper;
    auto& pose=shopper.pose;
    for(size_t i=0;i<=w.crowd->count;i++){
        bool driving=i==w.crowd->count;
        if(driving&&(shopper.id<0||!pose.visible()||w.fleet[shopper.id].hidden))continue;
        int id=driving?40+shopper.id:mobility::walks[i].id;
        auto person=driving?mobility::Pedestrian{pose.p,pose.dir,pose.metres,pose.motion,pose.glance,pose.lookUp}
                           :w.crowd->people[i];
        V p=person.p,dir=person.dir;
        float d=(p-pl.p).len();
        if(d>(economy?61:94))continue;
        V across=-dir.left();
        float size=driving?.936f+((id*7)%8)*.008f:.92f+((id*19+7)%14)*.009f;
        float cycles=person.distance/(1.305f*size);
        auto start=walkerMesh.vert.size();
        Tailor tailor{walkerMesh,d<13?14:d<38?9:6,d<14,{},w,p,across,dir,size};
        if(driving){
            tailor.driver=&pose;
            tailor.lift=w.fleet[shopper.id].model>=2?.102f:0;
        }
        tailor.person(id,cycles-floorf(cycles),person.motion,pl.weather,time,person.glance,person.lookUp);
        float base=w.foot(p)+.002f;
        if(d<26&&shoe<16)for(P foot:tailor.heels){
            if(shoe>=16||(driving&&pose.seat>.18f))break;
            V q=p+(across*foot.x+dir*foot.z)*size;
            if(foot.y<.114f&&pl.weather==2)steps.push_back({q,dir,1});
            frame.feet[shoe++]={q.x,q.z,clamp(1-(foot.y-.09f)*6.8f,.14f,1.f),(26-d)*.19f};
        }
        for(size_t j=start;j<walkerMesh.vert.size();j++){
            Vertex& v=walkerMesh.vert[j];
            v.p=P(p+(across*v.p.x+dir*v.p.z)*size,base+v.p.y*size);
            v.n=P(across*v.n.x+dir*v.n.z,v.n.y);
        }
    }
    if(trace)trace->finish(FrameMarks::Tailoring);
    if(walkerMesh.idx.empty())return;
    auto stream=[&](ComPtr<ID3D11Buffer>& gpu,size_t& capacity,auto& src,UINT type){
        size_t bytes=sizeof(src[0])*src.size();
        if(bytes>capacity){
            D3D11_BUFFER_DESC d{};d.ByteWidth=UINT(max(size_t(65536),bytes*2));
            d.BindFlags=type;d.Usage=D3D11_USAGE_DYNAMIC;d.CPUAccessFlags=D3D11_CPU_ACCESS_WRITE;
            if(FAILED(device->CreateBuffer(&d,nullptr,gpu.ReleaseAndGetAddressOf())))throw std::runtime_error("Pedestrian buffer creation failed");
            capacity=d.ByteWidth;
        }
        D3D11_MAPPED_SUBRESOURCE dst{};
        if(FAILED(ctx->Map(gpu.Get(),0,D3D11_MAP_WRITE_DISCARD,0,&dst)))throw std::runtime_error("Pedestrian update failed");
        memcpy(dst.pData,src.data(),bytes);ctx->Unmap(gpu.Get(),0);
    };
    stream(walkerVB,walkerVertices,walkerMesh.vert,D3D11_BIND_VERTEX_BUFFER);
    stream(walkerIB,walkerIndices,walkerMesh.idx,D3D11_BIND_INDEX_BUFFER);
}
void Renderer::drawWalkers(){
    if(walkerMesh.idx.empty())return;
    UINT stride=sizeof(Vertex),offset=0;
    ctx->IASetVertexBuffers(0,1,walkerVB.GetAddressOf(),&stride,&offset);
    ctx->IASetIndexBuffer(walkerIB.Get(),DXGI_FORMAT_R32_UINT,0);
    ctx->DrawIndexed(UINT(walkerMesh.idx.size()),0,0);
    ctx->IASetVertexBuffers(0,1,vb.GetAddressOf(),&stride,&offset);
    ctx->IASetIndexBuffer(ib.Get(),DXGI_FORMAT_R32_UINT,0);
}
}
