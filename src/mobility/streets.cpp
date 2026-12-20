#include "estate.hpp"
#include "streets.hpp"
#include "levels.hpp"
#include "frontage.hpp"
#include "market.hpp"
#include "culture.hpp"
#include "boulevard.hpp"
#include "northshops.hpp"
#include "tower_walk.hpp"
#include "west_apron.hpp"
#include "hanbitlot.hpp"
#include "hanbitarch.hpp"
#include "platinum.hpp"
#include "jiseong.hpp"
#include "nojak.hpp"
#include "metagate.hpp"
#include "mallramp.hpp"
#include "mallnorth.hpp"
#include "mirae.hpp"
#include "whitearch.hpp"
#include "daeun.hpp"
#include "district.hpp"
#include "north_square.hpp"
namespace village {
void World::marking(V a,V b,float width,uint32_t color,float gap){
    float len=(b-a).len(); V u=(b-a).unit(),v=u.left()*(width*.5f);
    for(float t=0;t<len;t+=gap>0?gap:len+1){
        float end=min(len,t+(gap>0?gap*.46f:len));
        for(float x=t;x<end;x+=1.92f){
            V p=a+u*x,q=a+u*min(end,x+1.92f);
            select(p,1);
            auto at=[&](V l){return P{l,ground(l)+.021f};};
            quad(at(p-v),at(q-v),at(q+v),at(p+v),{color,RoadPaint});
        }
    }
}
void World::roads(){
    constexpr uint32_t white=0xfffdf1,yellow=0xefae2e;
    mobility::northshops::gradeStreet(*this);
    mobility::prepareEstates(*this);
    mobility::daeun::pave(*this);
    mobility::district::artsPaving(*this);
    mobility::market::adjust(*this);
    mobility::frontage::serviceCorner(*this);
    mobility::culture::align(*this);
    mobility::northshops::fit(*this);
    mobility::hanbitlot::fit(*this);
    mobility::hanbitarch::fit(*this);
    mobility::platinum::pave(*this);
    mobility::jiseong::gradeStreet(*this);
    mobility::jiseong::fit(*this);
    mobility::nojak::prepare(*this);
    mobility::metagate::fit(*this);
    mobility::mallramp::fit(*this);
    mobility::mallnorth::fit(*this);
    mobility::mirae::fit(*this);
    mobility::whitearch::fit(*this);
    mobility::frontage::fitBandal(*this);
    // Finish the plaza after all nearby grade blends and before the
    // kerbs. Otherwise the overlay and the walking surface can diverge.
    mobility::northSquare(*this);
    if(localBuildings){
        mobility::northshops::Lane lane(*this);
        for(auto& c:lane.cuts)if(c.id==93)mobility::northshops::TowerWalk(*this,lane,c).grade(*this);
        mobility::northshops::TaxiRank rank(lane);
        rank.grade(*this);
        for(auto& f:data)if(f.type=='C'&&f.id==1533)
            mobility::northshops::WestApron(rank).fit(*this,f.pts);
    }
    mobility::curbs(*this);
    auto aprons=mobility::frontage::locate(*this);
    mobility::boulevard::Row shops(*this);
    auto edgeLine=[&](V a,V b,float width){
        V u=(b-a).unit();float length=(b-a).len();
        vector<std::pair<float,float>> cuts;
        // The pair of narrow parking drives shares one broken yellow
        // edge line. Keep the double line on the opposite carriageway.
        if(shops.end>shops.start&&dot(shops.kerb.u,u)<-.98f&&
           fabsf(shops.across(a))<.87f&&fabsf(shops.across(b))<.87f){
            float mid=shops.along(a),rate=-dot(u,shops.kerb.u);
            float start=(mid-shops.resume)/rate,end=(mid-shops.breakAt)/rate;
            if(end>0&&start<length)cuts.emplace_back(max(0.f,start),min(length,end));
        }
        for(int id:mobility::entries){
            auto e=mobility::entrance(*this,id);
            float t=dot(e.start-a,u);
            if(t>0&&t<length&&e.contains(a+u*t))cuts.emplace_back(t-4.7f,t+4.7f);
        }
        mobility::frontage::edgeLine(*this,aprons,a,b,width,yellow,std::move(cuts));
    };
    auto avenue=[&](V a,V b,float half,float median,int count,bool driveway=false){
        V u=(b-a).unit(),v=u.left();
        for(float s:{-1.f,1.f}){
            for(int j=0;j<=count;j++){
                V offset=v*(s*(median+(half-median)*j/count));
                if(j==count&&driveway&&s<0){
                    // West edge of the south approach opens into the parking lot.
                    if(localBuildings){
                        for(auto edge:{offset,offset-v*(s*.21f)}){
                            marking(a+edge,a+edge+u*(mobility::mirae::enter-8.44f),.107f,yellow);
                            marking(a+edge+u*(mobility::mirae::leave-5.49f),b+edge,.107f,yellow);
                        }
                        continue;
                    }
                    for(auto edge:{offset,offset-v*(s*.21f)}){
                        marking(a+edge,a+edge+u*7.4f,.107f,yellow);
                        marking(a+edge+u*16.14f,b+edge,.107f,yellow);
                    }
                    continue;
                }
                if(j==count){
                    edgeLine(a+offset,b+offset,.116f);
                    edgeLine(a+offset-v*(s*.21f),b+offset-v*(s*.21f),.077f);
                }else marking(a+offset,b+offset,.14f,j?white:yellow,j?6.4f:0);
            }
        }
    };
    if(localBuildings){
        V a{-465,9.8f},b{-191,8.1f},u=(b-a).unit();
        V p=nearest(find(1105).pts.front(),a,b);
        avenue(a,p-u*21.47f,7.56f,.18f,2);
        avenue(p+u*16.44f,b,7.56f,.18f,2);
        // Keep the two yellow edge stripes right up to the returns,
        // but leave the opposed driveways and turning box unpainted.
        for(float d:{7.56f,7.35f}){
            float width=d>7.4f?.116f:.077f;
            marking(p-u*21.47f+u.left()*d,p-u*8.31f+u.left()*d,width,yellow);
            marking(p+u*8.31f+u.left()*d,p+u*16.44f+u.left()*d,width,yellow);
            marking(p-u*12.67f-u.left()*d,p+u*16.44f-u.left()*d,width,yellow);
        }
        marking(p+u*15.8f+u.left()*.38f,p+u*15.8f+u.left()*7.12f,.34f,white);
    }else avenue({-465,9.8f},{-191,8.1f},7.56f,.18f,2);
    avenue({-153,7.9f},{-132,7.68f},8.48f,.19f,2);
    avenue({-130,7.68f},{-30,7.1f},8.48f,1.78f,2);
    avenue({7.83f,6.79f},{54,6.2f},8.44f,.17f,2);
    avenue({-10,24},{-10,54},7.94f,.17f,2);
    avenue({-10,54},{0,123},7.94f,.17f,2);
    avenue({0,123},{8,189},7.01f,.17f,2);
    avenue({-8.96f,-6.94f},{-8.1f,-53},3.98f,.1f,1,true);
    // Double yellow stripes stop for the plaza crossing. The eastern
    // pair also bends into the parking entrance (see daeun::pave).
    const V start{-7,-66},end{1,-146},south=(end-start).unit();
    for(float side:{-1.f,1.f}){
        V v=south.left()*side;
        for(float x:{.1f,3.98f,3.77f}){
            V a=start+v*x,b=end+v*x;
            float width=x<1?.14f:x>3.9f?.116f:.077f;
            float z=mobility::daeun::local(a).z;
            V crossing=a+south*(z-mobility::daeun::walk);
            if(side>0&&x>1){
                V middle=a+south*(z-mobility::daeun::gate);
                marking(a,middle-south*6.7f,width,yellow);
                a=middle+south*6.7f;
            }
            if(side<0&&x>1){
                V middle=a+south*(z-7.85f);
                marking(a,middle-south*4.5f,width,yellow);
                a=middle+south*4.5f;
            }
            marking(a,crossing-south*1.9f,width,yellow);
            marking(crossing+south*1.9f,b-south*2.82f,width,yellow);
        }
    }
    avenue({-163,-123},{-168,-66},9.3f,.16f,3);
    avenue({-168,-66},{-171,-9},9.3f,.16f,3);
    avenue({-171,25},{-169,82},9.3f,.16f,3);
    avenue({-169,82},{-161,147},9.3f,.16f,3);
    for(auto& f:data)if(f.type=='R'&&f.width>8&&f.name!="동탄반석로"&&f.name!="메타폴리스로"&&f.name!="동탄중심상가1길"&&f.name!="만남교"&&f.name!="동탄지성로"){
        if(localBuildings&&f.id==1069)continue;
        if((f.id>=1254&&f.id<=1258)||f.id==1375||f.id==1316)continue;
        for(size_t j=1;j<f.pts.size();j++){
            V a=f.pts[j-1],b=f.pts[j],u=(b-a).unit(),v=u.left();float len=(b-a).len();
            if(f.width>15){
                mobility::district::laneRuns(a,b,localBuildings,[&](V p,V q){avenue(p,q,9.04f,.14f,3);});
                continue;
            }
            // Split carriageways at the school junction end before each stop line.
            if(f.id==1351||f.id==1353){
                if(a.z>-14.6f)a=a+u*((-14.6f-a.z)/u.z);
                if(b.z>-14.6f)b=b+u*((-14.6f-b.z)/u.z);
            }
            if(f.id==1091||f.id==1354){
                if(a.z<25.85f)a=a+u*((25.85f-a.z)/u.z);
                if(b.z<25.85f)b=b+u*((25.85f-b.z)/u.z);
            }
            if(dot(b-a,u)<.25f)continue;
            mobility::district::laneRuns(a,b,localBuildings,[&](V p,V q){
                for(float s:{-1.f,1.f}){
                    marking(p+v*(s*1.73f),q+v*(s*1.73f),.128f,white,6.2f);
                    marking(p+v*(s*5.07f),q+v*(s*5.07f),.139f,yellow);
                }
            });
        }
    }
    for(const auto& c:mobility::crossings){
        auto stripes=[&](float lo,float hi){
            int n=max(1,int((hi-lo-.42f)/.9f));
            for(int j=0;j<n;j++){
                V q=c.at((lo+hi)*.5f+.9f*(j-(n-1)*.5f));
                for(float s:{-1.f,1.f})
                    marking(q+c.u*(s*.115f),q+c.u*(s*c.width*.5f),.44f);
            }
        };
        if(c.islandHi){
            stripes(c.lo,c.islandLo);
            stripes(c.islandHi,c.hi);
        }else stripes(c.lo,c.hi);
        V v=c.u.left();
        marking(c.stop()+v*(c.islandHi+.18f),c.stop()+v*(c.hi-.4f),.36f);
    }
    for(float x:{-14.13f,-5.85f})marking({x,16.63f},{x,.14f},.13f,white,3.3f);
    for(float z:{2.9f,10.66f})marking({-21,z},{-.7f,z-.15f},.14f,white,3.5f);
    mobility::laneDetails(*this);
    mobility::alleys(*this);
    mobility::district::routes(*this);
    mobility::culture::paving(*this);
    mobility::district::bridges(*this);
    mobility::levels::buildGarage(*this);
    for(V p:vector<V>{{-14,2},{-3,8},{-8,-12},{7,10},{23,1},{-34,12},{-10,44},{-175,4},{-91,3},{69,-2},{79,6}}){
        V u{.36f,0},v=u.left();select(p,1);
        auto at=[&](V q){return P{q,ground(q)+.014f};};
        quad(at(p-u-v),at(p+u-v),at(p+u+v),at(p-u+v),{0x5f5652,Cover},2,2,-1,-1);
    }
}
void World::median(){
    for(float x=-130;x<-31;x+=1.98f){
        V p{x,6.94f-x*.006f};float y=ground(p);select(p,1);
        box(p,{1,0},2,3.21f,y-.14f,.399f,{0x655c4f,Stone});
        for(float s:{-1.f,1.f})box(p+V{0,1.63f*s},{1,0},1.96f,.17f,y,.256f,{0xaaa49b,Granite});
    }
    block({-130,7.73f},{-31,7.12f},1.62f);
}
}
