#include "survey.hpp"
#include "streetwall.hpp"
#include "portals.hpp"
#include "south.hpp"
#include "../buildings.hpp"
#include <charconv>
#include <set>
#include <sstream>

namespace village::places {
namespace {
using std::string;

int number(const string& text){
    int n=0;
    auto end=text.data()+text.size();
    auto result=std::from_chars(text.data(),end,n);
    return result.ec==std::errc{}&&result.ptr==end?n:0;
}

bool exterior(Listing& shop,const vector<string>& r){
    // The photograph can establish a fascia without establishing a doorway.
    shop.signOnly=r[13]=="sign";
    if(r[0]=="107-2"){
        if(!shop.signOnly||shop.floor!=1||r[4]!="N"||r[5]!="-"||r[7]!="checked")return false;
        if(r[6]=="1F:46"&&r[3]=="104"&&r[1]=="남광장대박수산")shop.art=Seafood;
        else if(r[6]=="1F:47"&&r[3]=="105"&&r[1]=="놀부포차")shop.art=Pub;
        else return false;
        const auto sources="+"+r[8]+"+";
        if(sources.find("+NV2+")==string::npos||sources.find("+WV"+r[3]+"+")==string::npos)return false;
        shop.outward={0,1};
        return true;
    }
    // These labels only sample the narrow header. Never send a directory
    // tile to wallPanel, or derive an entrance from an upper floor notice.
    if(r[0]=="106-6"&&r[7]=="checked"){
        static const std::map<string,Header> fronts={
            {"1F:32",Fire},{"1F:33",Agency},{"1F:34",Grill},{"2F:35",Brunch},
            {"1F:36",Hair},{"1F:38",Chicken},{"1F:39",Port},{"1F:40",Puff},
            {"1F:41",Noodles},{"2F:42",Dance},{"2F:43",Art}};
        auto it=fronts.find(r[6]);
        if(it==fronts.end())return false;
        int tile=it->second;
        const bool west=tile<=Brunch;
        if(r[4]!=(west?"W":"E")||shop.floor!=r[6][0]-'0'||shop.signOnly!=(tile>Grill)||
           (r[5]=="-")!=shop.signOnly||r[8].find(west?"+NW":"+NE")==string::npos)return false;
        shop.art=tile;
        shop.outward={west?-1.f:1.f,0};
        return true;
    }
    if(shop.floor==2&&shop.signOnly&&r[0]=="104-6"&&r[3]=="202"&&r[4]=="E"&&
       r[5]=="-"&&r[6]=="2F:55.7"&&r[7]=="checked"&&r[8].find("+V27")!=string::npos){
        shop.art=55; // Product strip cell 7, distinct from the first-floor header.
        shop.outward={1,0};
        return true;
    }
    if(shop.floor!=1||r[7]!="checked"||(r[5]=="-")!=shop.signOnly||r[8].find("+V")==string::npos||
       !r[6].starts_with("1F:"))return false;
    int tile=number(r[6].substr(3));
    if(r[6]!="1F:"+std::to_string(tile))return false;
    // These are the full-size shop panels in signs.cpp. Road, transit and
    // directory tiles must never be treated as a shop identity.
    if(!((tile>=0&&tile<=11)||(tile>=18&&tile<=25)||(tile>=53&&tile<=55)))return false;
    if(tile==0&&(r[0]!="92-7"||r[4]!="SW"))return false;
    if(tile==1&&(r[0]!="106-1"||r[4]!="NW"))return false;
    if(tile==53&&(r[0]!="103-7"||r[4]!="N"||shop.signOnly))return false;
    if((tile==54||tile==55)&&(r[0]!="104-6"||r[4]!="E"||shop.signOnly!=(tile==55)))return false;
    static const std::map<string,V> normals={
        {"N",{0,1}},{"NE",{1,1}},{"E",{1,0}},{"SE",{1,-1}},
        {"S",{0,-1}},{"SW",{-1,-1}},{"W",{-1,0}},{"NW",{-1,1}}};
    auto it=normals.find(r[4]);
    if(it==normals.end())return false;
    shop.art=tile;
    shop.outward=it->second.unit();
    return true;
}

template<class F>
void table(Survey& out,const char* path,size_t columns,F accept){
    std::ifstream input(path);
    string line;
    if(!std::getline(input,line)){++out.rejected;return;}
    while(std::getline(input,line)){
        std::istringstream row(line);
        vector<string> fields;
        for(string field;std::getline(row,field,'\t');)fields.push_back(field);
        if(fields.size()!=columns||!accept(fields))++out.rejected;
    }
}

Survey readSurvey(){
    Survey data;
    // Keep the seven existing captions in 497..503 even if tenant rows
    // are appended. Their art IDs are independent of directory sorting.
    constexpr int firstCaption=497;
    static_assert(firstCaption+std::size(streetNames)==legacyLabels);
    auto captions=[&]{
        if(data.labels.size()==firstCaption){
            data.streetText=firstCaption;
            for(auto name:streetNames)data.labels.emplace_back(name);
            for(auto name:portalNames)data.labels.emplace_back(name);
        }
        if(data.labels.size()==JoTitle)
            for(auto name:wallNames)data.labels.emplace_back(name);
    };
    auto add=[&](const string& text){
        captions();
        if(data.labels.size()>=labelCount)return -1;
        data.labels.push_back(text);
        return int(data.labels.size()-1);
    };
    table(data,"assets/places/blocks.tsv",14,[&](const vector<string>& r){
        if(r[6]=="hold")return true;
        Block b;
        b.south=r[1].starts_with("동탄중심상가1길 ");
        if(r[6]=="mixed")b.form=Form::Mixed;
        else if(r[6]=="office")b.form=Form::Office;
        else if(r[6]=="hotel")b.form=Form::Hotel;
        else if(r[6]=="facility")b.form=Form::Facility;
        else if(r[6]=="mall")b.form=Form::Mall;
        else if(r[6]!="plaza")return false;
        b.levels=number(r[4]);b.retail=number(r[7]);b.base=number(r[8]);
        if((b.form!=Form::Mall&&b.form!=Form::Facility&&(r[9]!="record"||b.levels<1||b.levels>80))||
            b.retail<0||b.base<b.retail||b.base>b.levels||data.blocks.count(r[0]))return false;
        b.title=add(r[2]=="-"||r[2].find("입점")!=string::npos?r[1]:r[2]);
        b.address=add(r[1]);
        if(b.address<0)return false;
        data.blocks.emplace(r[0],std::move(b));
        return true;
    });
    table(data,"assets/places/tenants.tsv",15,[&](const vector<string>& r){
        if(r[13]=="-")return true;
        auto it=data.blocks.find(r[0]);
        if(it==data.blocks.end()||(r[7]!="checked"&&r[7]!="listed")||r[8]=="-")return false;
        Block& b=it->second;
        const int floor=r[2].starts_with('B')?-number(r[2].substr(1)):number(r[2]);
        if(!floor||floor< -8||(b.levels&&floor>b.levels))return false;
        const int through=r[14]=="-"?floor:number(r[14]);
        if(through<floor||through==0||(b.levels&&through>b.levels))return false;
        Listing shop{floor,through,-1};
        if(r[13]=="entry"||r[13]=="sign"){
            if(!exterior(shop,r))return false;
        }else if(r[13]!="index")return false;
        string caption=r[2];
        if(through!=floor)caption+="~"+r[14];
        caption+="F   "+r[1];
        // Count visible characters for long south-street unit lists.
        // The separators in 206-1·206-2·207 occupy two UTF-8 bytes each.
        auto fits=[&]{
            if(r[3].size()<=12)return true;
            if(!b.south)return false;
            auto glyphs=[](const string& s){
                return std::count_if(s.begin(),s.end(),[](unsigned char c){return (c&0xc0)!=0x80;});
            };
            return glyphs(r[3])<=15&&glyphs(caption)+2+glyphs(r[3])<=29;
        };
        if(r[3]!="-"&&r[3].find('/')==string::npos&&fits())caption+="  "+r[3];
        shop.label=add(caption);
        if(shop.label<0)return false;
        b.directory.push_back(shop);
        return true;
    });
    for(auto& [key,b]:data.blocks)
        std::stable_sort(b.directory.begin(),b.directory.end(),
            [](auto& a,auto& b){return a.floor>b.floor;});
    captions();
    if(data.streetText<0)++data.rejected;
    return data;
}

struct Link {string key; int levels,use;};
std::map<int,Link> privateLinks(){
    // The local crosswalk must match the exact map it was reviewed against.
    // FNV is a version check only. A stale or ambiguous crosswalk is ignored.
    std::ifstream input("local/places-links.tsv");
    uint32_t expected=0;
    if(!(input>>expected))return {};
    std::ifstream map("assets/dongtan.map",std::ios::binary);
    uint32_t hash=2166136261u;
    for(char ch;map.get(ch);)hash=(hash^uint8_t(ch))*16777619u;
    if(!map.eof()||hash!=expected)return {};
    std::map<int,Link> links;
    std::set<string> seen;
    int id;
    Link link;
    while(input>>id){
        if(!(input>>link.key>>link.levels>>link.use)||!seen.insert(link.key).second||
            !links.emplace(id,link).second)return {};
    }
    return links;
}
}

const Survey& survey(){
    static const Survey data=readSurvey();
    return data;
}
const Block* record(const Feature& f){
    const auto& data=survey().blocks;
    auto it=data.find(f.name);
    return it==data.end()?nullptr:&it->second;
}
void applySurvey(World& w){
    auto links=w.localBuildings?privateLinks():std::map<int,Link>{};
    for(auto& f:w.data){
        if(f.type!='B'||buildings::role(f)==buildings::Role::Apartment)continue;
        if(w.localBuildings){
            auto it=links.find(f.id);
            if(it==links.end()||it->second.levels!=f.levels||it->second.use!=f.use)continue;
            f.name=it->second.key;
        }
        auto b=record(f);
        if(!b||(buildings::role(f)==buildings::Role::Mixed)!=(b->form==Form::Mixed)){
            f.name.clear();continue;
        }
        if(b->levels&&b->form!=Form::Mixed)f.levels=b->levels;
    }
}

void plaque(World& w,V at,V u,float width,float base,float height,int label){
    if(label<0||label>=labelCount)return;
    const auto r=labelRect(label);
    V a=at-u*(width*.5f),b=at+u*(width*.5f);
    w.quad({a,base},{b,base},{b,base+height},{a,base+height},{uint32_t(r.tile),Sign},
           (labelWidth-8)/896.f,(labelHeight-4)/256.f,(r.x+4)/896.f,1-(r.y+labelHeight-2)/256.f);
}
}
