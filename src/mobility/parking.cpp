#include "autos.hpp"
#include "estate.hpp"
#include "streets.hpp"
#include "daeun.hpp"
#include "trim.hpp"
#include "northshops.hpp"
#include "nojak.hpp"
#include "hanbitlot.hpp"
#include "hanbitarch.hpp"
#include "station_drive.hpp"
namespace village {
void mobility::parkCar(World& w,V p,V u,int i){
    auto a=cars[i];
    w.vehicle(p,u,i,a.length,a.width,a.height);
}

void World::parkedVehicles(){
    V east{1,0},north{0,1};
    const int row[]={3,5,0,3,1,4};
    for(int j=0;j<6;j++)mobility::parkCar(*this,{12.5f+j*6.3f,13.83f-.05f*j},-east,row[j]);
    mobility::parkCar(*this,{-32.7f,.49f},east,0);
    for(int j=0;j<5;j++)mobility::parkCar(*this,{-38.f-j*6.8f,14.76f},-east,(3*j+4)%5);
    // Keep the red shoulder and the adjoining vehicle entrances clear.
    if(!localBuildings){
        mobility::parkCar(*this,{-44.1f,1.19f},east,1);mobility::parkCar(*this,{-56.6f,.61f},east,3);
        mobility::parkCar(*this,{-68.f,1.31f},east,4);mobility::parkCar(*this,{-75.f,1.39f},east,3);
    }
    mobility::parkCar(*this,{-2.92f,27.9f},north,1);mobility::parkCar(*this,{-2.93f,33.81f},north,0);mobility::parkCar(*this,{-2.88f,39.41f},north,3);
    mobility::parkCar(*this,{-16.82f,32},-north,1);
    // Keep the original preview positions but free the Spes turning path.
    mobility::parkCar(*this,{-16.82f,localBuildings?38.55f:45.f},-north,2);

    mobility::parkingLot(*this);
    mobility::parkCar(*this,{-17.46f,-10.75f},north,1);mobility::parkCar(*this,{-25.49f,-27.16f},-north,4);
    mobility::parkCar(*this,{-36.1f,-27.16f},-north,3);
    auto truck=[&](V p,V u,bool bus){
        V v=u.left();float y=ground(p);select(p,1);
        auto start=active->vert.size();
        float length=bus?10.8f:5.22f;
        Paint body(bus?0xda8122:0xf4f3ee,CarPaint),ink(0x232729,Plain);
        box(p,u,length,2.24f,y+.36f,1.01f,body);
        if(!bus)box(p-u*.86f,u,3.62f,2.25f,y+1.36f,1.45f,{0xe3e4e1,Cladding});
        V cab=p+u*(bus?0:1.79f);
        box(cab,u,bus?length-.08f:1.47f,2.18f,y+1.36f,bus?1.33f:.88f,{0x233034,Glass});
        box(cab,u,bus?length:1.58f,2.24f,y+(bus?2.69f:2.24f),bus?.38f:.11f,body);
        for(float s:{-1.f,1.f}){
            for(float t:{-1.f,1.f}){
                V c=p+u*(length*.329f*t)+v*(.95f*s);
                pole({c-v*.24f,y+.43f},{c+v*.24f,y+.43f},.43f,ink,14);

                box(p+u*(t*length*.5f)+v*(s*.78f),u,.084f,.36f,y+.74f,.17f,{t>0?0xffedbau:0xb63025u,Steel});
            }
            if(bus)for(int i=-3;i<=3;i++)box(p+u*(i*1.43f)+v*(s*1.095f),u,.09f,.085f,y+1.35f,1.38f,ink);
        }
        // Recessed wheel hubs, rain rubber, mud flaps and axle caps.
        Paint alloy(0xb0b2ae,Steel),gasket(0x202225,Plain),tread(0x292b29,Plain);
        for(float s:{-1.f,1.f}){
            V outside=v*s;
            for(float t:{-1.f,1.f}){
                V hub=p+u*(length*.329f*t)+outside*1.199f;
                auto disc=[&](float r,float x,Paint col){
                    for(int j=0;j<22;j++){
                        auto rim=[&](int k){
                            float a=k*(pi/11);
                            return P{hub+outside*x+u*(r*cosf(a)),y+.43f+r*sinf(a)};
                        };
                        tri({hub+outside*x,y+.43f},rim(j),rim(j+1),col);
                    }
                };
                disc(.428f,.001f,tread);disc(.316f,.028f,gasket);
                disc(.274f,.043f,alloy);disc(.191f,.049f,{0x666663,Metal});
                disc(.112f,.061f,alloy);
                for(int j=0;j<8;j++){
                    float a=j*pi*.25f;
                    V q=hub+u*(.152f*cosf(a))+outside*.061f;
                    oval({q,y+.43f+.152f*sinf(a)},.026f,.026f,.027f,gasket,6,3);
                }
                box(hub-u*.447f-outside*.108f,u,.029f,.247f,y+.12f,.54f,gasket);
                for(int j=0;j<12;j++){
                    auto arc=[&](int k){
                        float a=k*(pi/12);
                        return P{hub-outside*.057f+u*(.506f*cosf(a)),y+.43f+.506f*sinf(a)};
                    };
                    pole(arc(j),arc(j+1),.031f,gasket,5);
                }
            }
            V side=p+outside*1.131f;
            V front=p+u*(length*.5f);
            float span=bus?length:1.49f;
            box(cab+outside*1.101f,u,span,.061f,y+1.325f,.089f,gasket);
            box(cab+outside*1.101f,u,span,.061f,y+(bus?2.646f:2.194f),.091f,gasket);
            box(cab+outside*1.11f,u,.079f,.072f,y+1.38f,bus?1.28f:.849f,gasket);
            box(p+outside*1.125f,u,length-.08f,.036f,y+1.07f,.053f,alloy);
            box(p+outside*1.13f,u,length*.5f,.037f,y+.41f,.048f,gasket);
            for(int j=0;j<4;j++)
                box(side+u*((j-1.5f)*length*.229f),u,.148f,.021f,y+.993f,.042f,{0xf2bc49,CarPaint});
            V mirror=front+outside*1.34f;
            pole({front-u*.32f+outside*1.047f,y+2.11f},{mirror,y+1.94f},.023f,gasket);
            box(mirror,u,.116f,.198f,y+1.69f,.366f,gasket);
            box(mirror-u*.061f,u,.023f,.174f,y+1.71f,.315f,{0x647078,Glass});
            if(bus){
                box(side,u,length,.036f,y+1.16f,.162f,{0xf6ddad,CarPaint});
                box(side,u,length,.054f,y+1.312f,.042f,{0x833420,CarPaint});
                box(side,u,length,.031f,y+2.718f,.063f,{0x833420});
                for(int k=-4;k<=4;k++)
                    box(side+u*(k*1.158f),u,.033f,.028f,y+.52f,.478f,{0x874929});
                face(side+outside*.024f-u*1.62f,u*(-s),1.886f,y+1.982f,.59f,{62,Sign});
                if(s<0)for(float offset:mobility::busBay::doors){
                    V portal=side+u*offset+outside*.042f;
                    box(portal,u,1.21f,.039f,y+.292f,2.39f,gasket);
                    for(float j:{-.292f,.292f}){
                        box(portal+u*j+outside*.031f,u,.53f,.032f,y+.465f,2.08f,{0x2a373a,Glass});
                        box(portal+u*j+outside*.045f,u,.523f,.034f,y+1.16f,.072f,{0xd99042});
                    }
                }
                box(side-u*4.17f,u,1.72f,.09f,y+.524f,.457f,{0x523428,Grate});
            }else{
                V cargo=side-u*.86f;
                for(float k:{-1.f,1.f}){
                    box(cargo+u*(1.778f*k),u,.069f,.093f,y+1.36f,1.482f,alloy);
                    box(cargo,u,3.58f,.083f,y+2.055f+k*.69f,.061f,alloy);
                }
                box(cab+outside*1.142f-u*.29f,u,.227f,.037f,y+1.19f,.049f,gasket);
                box(cab+outside*1.124f-u*.599f,u,.019f,.057f,y+.71f,.667f,gasket);
            }
            // Front and rear fascia.
            V q=p+u*(length*.5f*s+.024f*s);
            box(q,u,.077f,2.228f,y+.34f,.184f,bus?gasket:alloy);
            mobility::plate(*this,q+u*(.053f*s),u*s,y+.536f,900+unsigned(fabsf(p.x)),true);
            for(float k:{-1.f,1.f}){
                V corner=q+v*(k*.859f);
                box(corner,u,.078f,.361f,y+.607f,.28f,gasket);
                box(corner+u*(.051f*s),u,.036f,.301f,y+.728f,.126f,{s>0?0xfcf2d1u:0x952216u,CarPaint});
                box(corner+u*(.051f*s),u,.036f,.301f,y+.643f,.066f,{0xf9a941,CarPaint});
                if(bus)box(corner,u,.074f,.129f,y+2.882f,.078f,{0xc02b1e,CarPaint});
            }
            if(s>0||bus){
                box(q,u,.062f,1.2f,y+.706f,.283f,{0x383c3a,Grate});
                for(float j:{.739f,.861f,.98f})box(q+u*(.04f*s),u,.017f,1.2f,y+j,.02f,alloy);
                for(float j:{-.47f,.47f}){
                    P root(q+v*j,y+1.351f);
                    pole(root,root+P{v*.217f,.39f},.017f,gasket,5);
                    pole(root+P{v*.026f,.267f},root+P{v*.693f,.386f},.021f,gasket,5);
                }
                box(q,u,.056f,2.24f,y+1.29f,.085f,gasket);
                box(q,u,.051f,2.24f,y+(bus?2.604f:2.194f),.103f,gasket);
                if(bus)face(q+u*(s*.056f),v*s,1.831f,y+2.216f,.541f,{62,Sign});
            }else{
                q=q-u*.062f;
                box(q,u,.051f,.04f,y+1.361f,1.44f,alloy);
                for(float k:{-.71f,.71f}){
                    box(q+v*k,u,.08f,.055f,y+1.364f,1.411f,alloy);
                    for(float j:{1.48f,2.58f})box(q+v*k,u,.091f,.25f,y+j,.059f,alloy);
                }
            }
        }
        if(bus){
            box(p,u,5.5f,1.677f,y+3.061f,.22f,{0xeee9da,Metal});
            box(p,u,4.84f,1.51f,y+3.28f,.073f,{0x757772,Grate});
        }
        mobility::coachwork(*this,p,u,length,y,bus);
        mobility::seatOnGround(*this,start,p,u,length*.329f,.96f);
        solid(p,u,length,2.25f);roadMask(p-u*(length*.39f),p+u*(length*.39f),1.1f,2,1.31f);
    };
    truck({-33.41f,-10.99f},north,false);truck(mobility::busBay::center,-north,true);
    truck({-72,14.43f},-east,false);
    if(localBuildings)truck(mobility::daeun::streetBay(1),mobility::daeun::east,false);
    for(int j=0;j<8;j++){
        float z=-53.f-j*13.1f;mobility::parkCar(*this,{68.95f+z*z*.00057f,z},-north,(j+1)%6);
        mobility::parkCar(*this,{-161.f+.14f*j,-16.f-j*6.4f},north,(j+2)%6);
    }
    for(int j=0;j<5;j++){
        if(!localBuildings)mobility::parkCar(*this,{-92.f-j*12.4f,1.48f},east,(j+2)%6);
        mobility::parkCar(*this,{-108.f-j*9.21f,14.68f},-east,(j+3)%6);
        mobility::parkCar(*this,{j==2?-268.f:-208.f-j*25,1.87f+.158f*j},east,j);
        mobility::parkCar(*this,{-2.97f+j*1.16f,67.f+j*8.16f},north,j);
    }
    vehicle({59,-8},north,8,1.84f,.71f,1.28f);vehicle({4,21.6f},east,10,2,.81f,1.39f);
    for(int j=0;j<3;j++)vehicle({-36.1f-j*.8f,18.03f},north,6,1.77f,.62f,1.11f);
}

void World::entranceParking(){
    mobility::estateGates(*this);
    mobility::parkBays(*this);
    mobility::parkingDetails(*this);
    mobility::residentialParking(*this);
    mobility::gardenEdges(*this);
    mobility::daeun::furnish(*this);
    mobility::district::artsParking(*this);
    mobility::district::plazaBays(*this);
    mobility::northshops::bays(*this);
    mobility::nojak::cycles(*this);
    mobility::hanbitlot::park(*this);
    mobility::hanbitarch::furnish(*this);
    // Preserve the plate seeds of all the vehicles already in the lots.
    mobility::northshops::civicBike(*this);
    // Northbound at the rice shop. Leave the tactile strip free and the
    // wider box on the road side of the kerb, just inside the yellow line.
    if(mobility::jiseong::RearDrive::available(*this)){
        const mobility::jiseong::RearDrive road(*this);
        V p=road.bank(17.36f,-.568f),u=(road.bank(18.36f,-.568f)-p).unit();
        if(clear(p,.432f)&&clear(p-u*.8f,.432f)&&clear(p+u*.8f,.432f)&&pixel(p).asphalt>=128)
            mobility::parkRedCourier(*this,p,u);
    }
}
}
