#include "../world.hpp"

namespace village {
// Physical spandrels and fins cast contact shadows on the recessed glazing.
// Repeated fine divisions are confined to the nearby facade batches.
void World::facadeDetail(int id,V p,V u,float w,float y,float h,int rows,int style,uint32_t color){
    const bool commercial=style==Facade,hotel=style==Hotel;
    const bool metapolis=id==90||id==100||id==122||id==159;
    int bays=max(1,int(roundf(w/(commercial?4.05f:hotel?2.4f:3.05f))));
    float pw=w/bays,ph=h/rows;
    V v=-u.left(),a=p-u*(w*.5f);
    bool close=p.len()<194,office=style==Facade&&id!=1;
    Paint shell(color,id==1&&commercial?BrickGrey:Panels);
    Paint anodized(hotel?0x484848:commercial?0x8a9499:0xc6c7c0,Steel);
    Paint reveal(0x363d40,Steel);
    auto band=[&](float height,float tall,float out,Paint mat){
        box(p+v*(out*.5f),u,w,out,height,tall,mat);
    };
    select(p);
    if(metapolis){
        for(int k=0;k<=bays;k+=2){
            V q=a+u*(k*pw);box(q+v*.25f,u,.53f,.84f,y,h,{0xdbe1dd,Panels});
        }
        for(int i=0;i<rows;i+=5)band(y+ph*i,.31f,.68f,{0xe9ebe7,Panels});
        for(int i=0;i<rows;i++)band(y+ph*i,.147f,.38f,{0xacbabd,Steel});
    }
    if(commercial||hotel){
        for(int k=0;k<=bays;k++){
            V q=a+u*(k*pw);
            float width=hotel?.32f:k==0||k==bays?.38f:pw*.088f;
            float depth=id==1?.226f:hotel?.39f:.134f;
            box(q+v*(depth*.46f),u,width,depth,y,h,shell);
            if(id==1||hotel||id%4==0){
                box(q+u*(width*.54f)+v*(depth*.68f),u,.056f,depth*.52f,y,h,reveal);
            }
        }
        for(int i=0;i<=rows;i++){
            float level=y+ph*i;
            band(level-.18f,.342f,id==1?.227f:.125f,shell);
            band(level-.258f,.071f,id==1?.27f:.165f,anodized);
            if(i<rows)band(level+.377f,.091f,.158f,anodized);
        }
    }else if(!metapolis&&w>6){
        for(int k=0;k<bays;k+=3+id%2){
            V q=a+u*((k+.5f)*pw);
            if(k+1<bays&&((k+id)%5==0||id==1)){
                box(q+v*.30f,u,pw*.86f,.81f,y,h,{id%2?0x9a9fa1u:0xb7b4a9u,Panels});
                box(q+v*.729f,u,pw*.46f,.083f,y,h,{0x65737a,Cladding});
                for(int row=0;row<rows;row++)box(q+v*.779f,u,pw*.46f,.049f,y+row*ph,.23f,shell);
            }else{
                box(q-u*(pw*.5f)+v*.21f,u,.366f,.56f,y,h,shell);
            }
        }
        if(id%4!=3)for(int i=0;i<rows;i+=3)band(y+ph*i,.251f,.409f,shell);
    }
    if(w<3.3f||p.len()>322)return;
    select(p,1);
    for(int i=0;i<min(rows,close?17:10);i++){
        float floorY=y+ph*i;
        float t0=floorY+ph*(commercial?.132f:hotel?.119f:.144f);
        float wh=ph*(commercial?.736f:hotel?.762f:.712f);
        if(!commercial&&!hotel&&!metapolis)band(t0-.086f,.126f,.19f,anodized);
        for(int j=0;j<bays;j++){
            V c=a+u*((j+.5f)*pw);
            float gl=pw*(commercial?.887f:hotel?.718f:.756f);
            if(close&&i<8){
                for(float side:{-1.f,1.f}){
                    box(c+u*(side*(gl*.5f-.025f))+v*.045f,u,.05f,.1f,t0,wh,anodized);
                }
                box(c+v*.056f,u,gl,.093f,t0+wh*.74f,.063f,anodized);
                box(c+v*.064f,u,gl,.133f,t0-.017f,.081f,reveal);
            }
            if(!commercial&&!hotel&&i<13&&(id+j)%3!=1){
                box(c+v*.254f,u,gl+.126f,.57f,t0-.231f,.19f,shell);
                box(c+v*.501f,u,gl+.12f,.053f,t0+.803f,.062f,anodized);
                if(close)for(int rail=0;rail<=10;rail++)
                    box(c+v*.50f+u*((rail-5)*gl*.1f),u,.018f,.033f,t0-.036f,.86f,anodized);
            }
            // Selected condenser racks and insulated lines on the side elevations.
            if(!office||i>6||id==2||id==4||id==8||id>44||j%4!=1||i<2||
               (fabsf(p.z-7)<35||fabsf(p.x+9)<15)||(i+j+id)%4!=0)continue;
            V unit=c+v*.454f;float base=t0+.08f;
            box(unit,u,1.05f,.54f,base,.71f,{0xd2cbbd,Panels});
            box(unit+v*.289f-u*.162f,u,.618f,.034f,base+.058f,.598f,{0x494b4a,Grate});
            for(float s:{-1.f,1.f}){
                box(unit+u*(s*.366f),v,.8f,.053f,base-.06f,.074f,{0x878680,Steel});
                pole({unit+u*(s*.366f)+v*.33f,base-.031f},{unit+u*(s*.366f)-v*.366f,base-.56f},.027f,reveal,5);
            }
            V riser=unit+u*.61f-v*.249f;
            pole({unit+u*.411f,base+.24f},{riser,base+.26f},.052f,{0xc7bebb,Cloth},6);
            pole({riser,base+.26f},{riser,base+ph},.046f,{0xc7bebb,Cloth},6);
        }
    }
}
}
