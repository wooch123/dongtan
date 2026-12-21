cbuffer Camera : register(b0) {
    row_major float4x4 vp;
    row_major float4x4 localLight;
    row_major float4x4 farLight;
    row_major float4x4 mobileLight;
    float4 eye,look,horiz,vert,sun,mode,viewport,probeMix,navigation;
    float4 lampsInMotion[16],feet[16],traceArea;
}
Texture2D<float> nearDepth:register(t0);
Texture2D<float> farDepth:register(t1);
Texture2D<float4> landMap:register(t2);
Texture2D<float4> signs:register(t3);
Texture2D<float> grain:register(t4);
Texture2D<float4> overlay:register(t5);
Texture2D<float4> image:register(t6);
Texture2D<float3> glare:register(t13);
Texture2DMS<float> depthMS:register(t7);
Texture2D<float> obscurance:register(t8);
TextureCube<float3> probe:register(t9);
TextureCube<float3> previousProbe:register(t12);
Texture2D<float3> mirror:register(t10);
Texture2D<float> depthSingle:register(t11);
Texture2DArray<float4> colors:register(t15);
Texture2DArray<float4> normals:register(t16);
Texture2DArray<float4> packed:register(t17);
Texture2D<float3> panorama:register(t18);
Texture2DArray<float4> foliage:register(t19);
Texture2D<float3> evening:register(t20);
Texture2D<float4> bulbs:register(t21);
Texture2DArray<float4> rooms:register(t22);
Texture2D<float4> posters:register(t23);
Texture2D<float> overhead:register(t24);
Texture3D<float4> ambientVolume:register(t25);
Texture2D<float> movingDepth:register(t26);
Texture2D<float4> portraits:register(t27);
Texture2D<float> powderMap:register(t28);
Texture2D<float> groundLevels:register(t29);
RWTexture3D<float4> horizon:register(u0);
SamplerComparisonState pcf:register(s0);
SamplerState linearClamp:register(s1);
SamplerState repeatTex:register(s2);
SamplerState aniso:register(s3);
static const float PI=3.14159265;
struct Input {float3 p:POSITION; float3 n:NORMAL; float2 uv:TEXCOORD; float4 c:COLOR;};
struct Out {float4 pos:SV_POSITION; float3 p:POSITION; float3 n:NORMAL; centroid float2 uv:TEXCOORD; nointerpolation float4 c:COLOR;
    float4 autoLocal:TEXCOORD1;float plane:SV_ClipDistance;};
Out VS(Input i){
    uint kind=round(i.c.a*255);
    if((kind>=25&&kind<=28)||kind==36||kind==37){
        float t=eye.w;
        float wave=sin(.87*t+dot(i.p.xz,float2(.43,.27)))+.33*sin(2.5*t+.92*i.p.x+1.36*i.p.y);
        float bend=(1-i.uv.y)*(1-i.uv.y);
        i.p.xz+=float2(.041,.021)*wave*bend;
    }

    Out o;o.autoLocal=0;o.pos=mul(float4(i.p,1),vp);o.p=i.p;o.n=i.n;o.uv=i.uv;o.c=i.c;o.plane=i.p.y-mode.y;return o;
}
struct ShadowOut {float4 pos:SV_POSITION;float2 uv:TEXCOORD;nointerpolation uint m:INDEX;};
ShadowOut ShadowVS(Input v){
    ShadowOut o;o.pos=mul(float4(v.p,1),vp);o.uv=v.uv;o.m=round(v.c.a*255);return o;
}
struct Basis {float4 x:BASIS0;float4 y:BASIS1;float4 z:BASIS2;float4 origin:BASIS3;};
Input transformMesh(Input i,Basis b){
    i.p=b.x.xyz*i.p.x+b.y.xyz*i.p.y+b.z.xyz*i.p.z+b.origin.xyz;
    i.n=normalize(b.x.xyz*i.n.x+b.y.xyz*i.n.y+b.z.xyz*i.n.z);
    i.c.rgb=saturate(i.c.rgb*b.x.w*float3(b.y.w,1,2-b.y.w));
    return i;
}
// Wheel spin and steering share pivots in the colour and shadow passes.
Input wheels(Input i,Basis b){
    uint model=round(i.c.a*255)-48;
    uint group=round(i.c.r*255);
    if(group<3){
        float3 axle=model==0?float3(-1.329,1.49,.339):
                    model==1?float3(-1.319,1.425,.343):
                    model==2?float3(-1.403,1.45,.36):float3(-1.367,1.439,.4);
        float2 pivot=float2(axle.z,group==2?axle.y:axle.x);
        float sn,cs;sincos(b.z.w/axle.z,sn,cs);
        float2x2 turn=float2x2(cs,-sn,sn,cs);
        i.p.yz=mul(turn,i.p.yz-pivot)+pivot;
        i.n.yz=mul(turn,i.n.yz);
        float k=b.y.w-1;
        if(group==2&&abs(k)>.0001){
            // Ackermann steering. The inner and outer tyres follow
            // different radii around the same instantaneous centre.
            float track=model==0?.742:model==1?.745:model==2?.739:.751;
            float2 hub=float2(sign(i.p.x)*track,axle.y);
            float2 r=normalize(float2(1+k*hub.x,k*(axle.y-axle.x)));
            float2x2 steer=float2x2(r.x,-r.y,r.y,r.x);
            i.p.xz=mul(steer,i.p.xz-hub)+hub;
            i.n.xz=mul(steer,i.n.xz);
        }
        i.c.r=1;
    }
    return i;
}
Out InstanceVS(Input i,Basis b){
    if(b.origin.w<.5)return VS(transformMesh(i,b));
    i=wheels(i,b);
    b.y.w=1;
    Out o=VS(transformMesh(i,b));
    o.autoLocal=float4(i.p,b.origin.w);
    return o;
}
ShadowOut InstanceDepth(Input i,Basis b){
    if(b.origin.w>.5)i=wheels(i,b);
    return ShadowVS(transformMesh(i,b));
}
void DepthMask(ShadowOut i){
    if((i.m>=25&&i.m<=28)||i.m==36||i.m==37){
        clip(foliage.SampleLevel(linearClamp,float3(i.uv,i.m>=36?i.m-32:i.m-25),3.15).a-.29);
    }
    if(i.m==9||i.m==30||i.m==64||i.m==65||i.m==69||i.m==72)discard;
}
struct Screen {float4 pos:SV_POSITION;float2 uv:TEXCOORD;};
Screen ScreenVS(uint ix:SV_VertexID){
    Screen o;o.uv=float2((ix<<1)&2,ix&2);o.pos=float4(o.uv*float2(2,-2)+float2(-1,1),1,1);return o;
}
Texture2D<float3> chart:register(t14);
float4 HudPS(Screen s):SV_TARGET{
    float4 top=navigation.y>1.5?0:overlay.SampleLevel(linearClamp,s.uv,0);
    if(!navigation.y)return top;
    float2 pixel=s.pos.xy;
    float2 span=float2(354,216);
    float2 q=float2(pixel.x,pixel.y*(1-s.uv.y)/s.uv.y)/navigation.x-float2(8,9)-.5*span;
    float2 inset=span*.5-abs(q);
    if(any(inset<=0))return top;
    // Two separate feather ramps. Their product dissolves all four corners
    // progressively without ever drawing a plate, stroke or drop shadow.
    float2 fade=smoothstep(float2(0,0),float2(49,42),inset);
    float alpha=fade.x*fade.y*.91;
    float2 p=navigation.zw+q*(1./1.83);
    float2 st=.5+p*float2(1,-1)/1280.;
    float mip=max(0,log2(3.2/(1.83*navigation.x)));
    float3 c=chart.SampleLevel(linearClamp,st,mip);
    float boundary=length(p)-500;
    c=lerp(c,c*.36,smoothstep(-.32,.63,boundary));
    c=lerp(c,float3(1,.78,.38),1-smoothstep(.25,.95,abs(boundary)));
    float2 dir=normalize(look.xz);
    float f=dot(q,dir),r=abs(dot(q,float2(dir.y,-dir.x)));
    float beam=saturate((f*.71-r+2)*.28)*saturate((62-length(q))/44);
    c=lerp(c,float3(.06,.99,.82),.42*beam);
    // Distance to a notched arrow, oriented in screen space. White inlay is
    // legible over both the light road network and dark building footprints.
    float a=max((r+f*.426-5.61)*.92,-f-r*.478-4.3);
    float aa=.68/max(navigation.x,.4);
    c=lerp(c,float3(.03,.09,.12),1-smoothstep(2.5-aa,2.5+aa,a));
    c=lerp(c,float3(.99,1,1),1-smoothstep(.99-aa,.99+aa,a));
    c=lerp(c,float3(.035,.92,.71),1-smoothstep(-.94-aa,-.94+aa,a));
    alpha=max(alpha,1-smoothstep(2,3,a));
    float opacity=top.a+alpha*(1-top.a);
    return float4(lerp(c,top.rgb,top.a/max(opacity,.0001)),opacity);
}
float hash(float2 p){
    float3 a=frac(p.xyx*float3(.1031,.103,.0973));a+=dot(a,a.yzx+33.33);return frac((a.x+a.y)*a.z);
}
float heightFromAbove(float2 xz){
    int2 uv=clamp(int2((xz*float2(1,-1)+640)*3.2),0,4095);
    return 480-560*overhead.Load(int3(uv,0));
}
// 16 horizon integrals per voxel. Each stores cosine-weighted sky visibility,
// the horizontal opening direction and the contribution from nearby occluders.
[numthreads(8,8,1)]
void HorizonCS(uint3 id:SV_DispatchThreadID){
    float2 p=((id.xy+.5)/384.-.5)*1280;
    float h=(id.z*id.z)*.258-6;
    float2 bent=0;
    float skyVis=0,near=0;
    [loop]for(int i=0;i<16;++i){
        float a=PI*(i+.397)*.125;
        float2 u=float2(cos(a),sin(a));
        float slope=0;
        [unroll]for(int j=0;j<10;++j){
            float reach=2.6*exp2(.682*j);
            float height=heightFromAbove(p+u*reach);
            slope=max(slope,(height-h-.48)/reach);
            if(j==3)near+=1/(1+slope*slope);
        }
        float k=1/(1+slope*slope);
        bent+=u*k;
        skyVis+=k;
    }
    horizon[id]=float4(skyVis/16,.5+bent/16,near/16);
}
struct Drop {float4 pos:SV_Position;float2 uv:TEXCOORD;float opacity:TEXCOORD1;};
Drop FallVS(uint id:SV_VertexID){
    uint j=id/6;
    float2 seed=float2(j%293,j/293);
    float3 raw=float3(hash(seed+19),hash(seed+61),hash(seed+92));
    float s=hash(seed+115),t=eye.w;
    bool flake=probeMix.y>1.5;
    float3 size=flake?float3(38,23,38):float3(33,19,33);
    float3 drift=flake?float3(.69,-1.14,.24):float3(1.96,-14.4,.77);
    float3 off=drift*t*(.67+.67*s);
    if(flake)off.xz+=.58*float2(sin(s*51+1.68*t),cos(t*1.15+s*85));
    float3 delta=(frac(raw+(off-eye.xyz)/size+.5)-.5)*size;
    float3 p=eye.xyz+delta;
    float d=length(delta);
    const float2 verts[6]={float2(-1,-1),float2(-1,1),float2(1,1),float2(-1,-1),float2(1,1),float2(1,-1)};
    float2 uv=verts[id%6];
    float width=flake?.009+.015*s:.005+.004*s;
    float3 a=normalize(horiz.xyz),b=flake?normalize(vert.xyz)*width:normalize(drift)*(.098+.104*s);
    p+=a*max(width,.00092*d)*uv.x+b*uv.y;
    Drop o;o.pos=mul(float4(p,1),vp);o.uv=uv;
    float freeAir=saturate((p.y-heightFromAbove(p.xz))/.28);
    o.opacity=freeAir*(1-smoothstep(size.z*.32,size.z*.5,d))*smoothstep(.41,1.34,d)*(.64+.36*s);
    return o;
}
float4 FallPS(Drop i):SV_TARGET{
    bool flake=probeMix.y>1.5;
    float fall=flake?1-smoothstep(.32,1,length(i.uv)):(1-abs(i.uv.x))*(1-.72*abs(i.uv.y));
    float3 color=flake?float3(1.72,1.85,2.06):float3(.762,.891,1.09);
    return float4(color*(sun.w>1.5?.54:1),saturate(i.opacity*fall*(flake?.93:.43)));
}
float noise(float2 p){return grain.SampleLevel(repeatTex,(p+.5)/512,0);}
float smoothNoise(float2 p){float2 f=frac(p);return noise(floor(p)+f*f*(3-2*f));}
float fbm(float2 p){return smoothNoise(p)*.51+smoothNoise(p*2.07)*.27+smoothNoise(p*4.11)*.14+smoothNoise(p*8.24)*.08;}
float luma(float3 c){return dot(c,float3(.2126,.7152,.0722));}
float3 sky(float3 v,float lod){
    float u=.599365+atan2(v.x*sun.z-v.z*sun.x,dot(v.xz,sun.xz))/(PI*2);
    float2 uv=float2(u,acos(clamp(v.y,.005,.999999))/PI);
    if(probeMix.y>.5){
        float2 p=v.xz*2.18/max(.1,v.y+.17)+eye.w*.009;
        float density=fbm(p)+.24*fbm(p*4.13);
        float3 storm=lerp(float3(.26,.324,.411),float3(.93,.993,1.05),density);
        storm*=lerp(1.16,.77,smoothstep(.07,.9,v.y));
        if(probeMix.y>1.5)storm=storm*.93+.29;
        return storm*(sun.w>1.5?float3(.106,.136,.216):sun.w>.5?float3(.69,.57,.55):float3(1,1,1));
    }
    if(sun.w>.5){
        if(sun.w>1.5)uv.x=.59+atan2(v.x*.88+v.z*.425,v.z*.88-v.x*.425)/(PI*2);
        float3 c=evening.SampleLevel(repeatTex,uv,lod);
        float f=smoothstep(.04,.52,v.y);
        if(sun.w<1.5){
            float3 grade=lerp(float3(.54,.327,.208),float3(.238,.325,.498),f);
            float halo=saturate(dot(v,sun.xyz));
            return c*grade+float3(1,.485,.129)*(.63*pow(halo,28)+3.4*pow(halo,864)+24*smoothstep(.999951,.999978,halo));
        }
        float3 col=c*lerp(float3(.11,.081,.122),float3(.014,.039,.103),f);
        float2 stars=v.xz/(1+v.y)*480;
        col+=1.14*smoothstep(.9981,1.,hash(floor(stars)))*saturate(1-length(frac(stars)-.5)*4)*f;
        return col;
    }
    float3 s=panorama.SampleLevel(repeatTex,uv,lod);
    float high=smoothstep(.05,.66,v.y);
    s=lerp(luma(s),s,1.22);
    return min(32,s*lerp(1.64,1.21,high)*float3(.945,.99,1.08));
}
float4 SkyPS(Screen s):SV_TARGET{
    float3 v=normalize(look.xyz+horiz.xyz*(2*s.uv.x-1)+vert.xyz*(1-2*s.uv.y));
    return float4(sky(v,0),1);
}
float compareShadow(float3 q,bool local){
    float2 uv=q.xy*float2(.5,-.5)+.5;
    float vis=0;
    [unroll]for(int y=-1;y<=1;y++)[unroll]for(int x=-1;x<=1;x++){
        float2 st=uv+float2(x,y)*(local?1.04:.74)/4096.;
        vis+=local?nearDepth.SampleCmpLevelZero(pcf,st,q.z):farDepth.SampleCmpLevelZero(pcf,st,q.z);
    }
    return vis/9.;
}
float visibility(float3 p,float3 n){
    float3 q=mul(float4(p+n*.022+sun.xyz*.014,1),localLight).xyz;
    float t=smoothstep(.85,.98,max(abs(q.x),abs(q.y)));
    float a=1,b=1;
    [branch]if(t<1)a=compareShadow(q,true);
    [branch]if(t>0){
        q=mul(float4(p+n*.19+sun.xyz*.12,1),farLight).xyz;
        if(max(abs(q.x),abs(q.y))<.998)b=compareShadow(q,false);
    }
    float vis=lerp(a,b,t);
    float3 mv=mul(float4(p+n*.038+sun.xyz*.022,1),mobileLight).xyz;
    float fade=1-smoothstep(.84,.99,max(abs(mv.x),abs(mv.y)));
    [branch]if(fade>0){
        float2 st=mv.xy*float2(.5,-.5)+.5;
        float s=0;
        [unroll]for(int j=0;j<4;j++)s+=movingDepth.SampleCmpLevelZero(pcf,st+float2((j&1)-.5,(j>>1)-.5)*.00062,mv.z-.00009);
        vis=min(vis,lerp(1,s*.25,fade));
    }
    return vis;
}
struct Surface {float3 c,n;float rough,occ,metal;};
Surface tex(int id,float2 uv,float2 gx,float2 gy){
    Surface t;
    float3 q=float3(uv,id);
    t.c=colors.SampleGrad(aniso,q,gx,gy).rgb;
    t.n=normals.SampleGrad(aniso,q,gx,gy).xyz*2-1;
    float3 a=packed.SampleGrad(repeatTex,q,gx,gy).xyz;
    t.rough=a.g;t.occ=a.r;t.metal=a.b;
    if(id>=12&&id!=19&&id!=21&&id!=23)t.n.y*=-1;
    return t;
}
Surface blendS(Surface a,Surface b,float t){
    a.c=lerp(a.c,b.c,t);a.n=lerp(a.n,b.n,t);a.occ=lerp(a.occ,b.occ,t);
    a.rough=lerp(a.rough,b.rough,t);a.metal=lerp(a.metal,b.metal,t);return a;
}
float3 bump(float3 N,float3 tn,float3 dp1,float3 dp2,float2 uv1,float2 uv2,float amount){
    float3 a=cross(dp2,N),b=cross(N,dp1);
    float3 T=a*uv1.x+b*uv2.x,B=a*uv1.y+b*uv2.y;
    float s=rsqrt(max(1e-18,max(dot(T,T),dot(B,B))));
    return normalize((T*tn.x+B*tn.y)*s*amount+N*max(.27,tn.z));
}
float3 atmosphere(float3 c,float d,float3 ray){
    float sunward=pow(saturate(dot(ray,sun.xyz)),6);
    float3 haze=lerp(float3(.485,.636,.779),float3(1,.906,.75),sunward);
    if(sun.w>.5)haze=sun.w>1.5?float3(.062,.071,.139):lerp(float3(.443,.277,.254),float3(1.18,.57,.265),sunward);
    float f=1-exp(-d*(sun.w>.5?.000785+.00052*sunward:.000553+.00029*sunward));
    if(probeMix.y>.5){
        bool snow=probeMix.y>1.5;
        haze=(snow?float3(.78,.852,.935):float3(.526,.61,.704))*(sun.w>1.5?float3(.085,.116,.175):sun.w>.5?float3(.66,.58,.56):float3(1,1,1));
        f=1-exp(-max(0,d-2)*(snow?.0061:.0032));
    }
    return lerp(c,haze,f);
}
// Sample the existing grain mip chain with gradients captured before
// material selection. Even hairline scratches then stay put in motion.
float grainAt(float2 p,float2 dx,float2 dy,float2 rate){
    return grain.SampleGrad(repeatTex,(p*rate+.5)/512,dx*rate/512,dy*rate/512);
}
// Same cells and diagonal as World::ground. In particular the bottom of
// a storey, door frame or wall panel is not necessarily at street level.
float streetHeight(float2 p){
    float2 grid=clamp(320+p*.5,0,639.999);
    int2 cell=int2(grid);
    float2 f=grid-cell;
    bool upper=f.x+f.y>=1;
    float h=groundLevels.Load(int3(cell+(upper?1:0),0));
    float hx=groundLevels.Load(int3(cell+int2(1,0),0));
    float hz=groundLevels.Load(int3(cell+int2(0,1),0));
    return h+dot(float2(hx,hz)-h,upper?1-f.yx:f);
}
// Local contrast and polish use the actual cavities of the source maps.
// This also works for laid mesh pavers, without imposing a second grid.
void pavingWear(inout Surface s,float2 p,float2 dx,float2 dy,float d){
    [branch]if(d<42){
        float strength=1-smoothstep(16,42,d);
        float traffic=smoothstep(.28,.76,smoothNoise(p*1.45)+.24*(noise(p*6.7)-.5));
        float grit=grainAt(p,dx,dy,163);
        float pits=smoothstep(.69,.89,grit);
        float recess=saturate(1.6*(1-s.occ)+1.35*dot(s.n.xy,s.n.xy)+.57*pits);
        float polish=traffic*(1-recess);
        s.c*=1+strength*(.17*(traffic-.5)+.21*(grit-.5)-.23*recess);
        s.c*=1-float3(.035,.055,.083)*strength*recess;
        s.rough=lerp(s.rough,clamp(max(s.rough,.77)+.16*recess-.135*polish,.67,.95),strength);
        s.n.xy*=1+strength*(.35*recess-.22*polish);
    }
}
void asphaltWear(inout Surface s,float2 p,float2 dx,float2 dy,float tone,float track){
    float aggregate=grainAt(p,dx,dy,87);
    float exposed=smoothstep(.52,.85,aggregate)*(1-.65*track);
    s.c*=.994+.158*(aggregate-.5)+.058*exposed;
    s.rough=.75+.096*tone-.074*track+.06*exposed;
    s.n.xy*=1-.17*track+.19*exposed;
}
Surface ground(float2 p,float2 dx,float2 dy,float y,float dist){
    float4 m=landMap.SampleGrad(linearClamp,p/1280+.5,dx/1280,dy/1280)*saturate((640-max(abs(p.x),abs(p.y)))*.1);
    float patches=fbm(p*.062);
    float macro=fbm(.28*p);
    float ridges=fbm(p*.0086)+.6*fbm(p*.049)+.28*noise(p*.167);
    float3 forest=lerp(float3(.122,.182,.137),float3(.354,.407,.265),smoothstep(.45,1.45,ridges));
    forest*=.73+.44*noise(p*.27)+.105*noise(p*.61);
    Surface s;
    s.c=forest;s.rough=.91;s.metal=0;s.occ=1;s.n=float3(0,0,1);
    if(dist>820)return s;
    float road=smoothstep(.18,.78,m.r+.15*(noise(p*11)-.5));
    [branch]if(road<1){
        s=tex(4,p*.22,dx*.22,dy*.22);
        Surface path=tex(11,p*.54,dx*.54,dy*.54);
        float stripe=dot(p,float2(.95,-.31));
        float crop=.5+.5*sin(stripe*9)*(1-smoothstep(28,126,dist));
        float field=hash(floor(float2(stripe,dot(p,float2(.31,.95)))/float2(21,45)));
        s.c*=float3(.97,1.23,.86)*(.88+.26*patches);
        s.c=lerp(s.c,s.c*float3(1.22,.99,.95)*(.91+crop*.139),smoothstep(.46,.8,field));
        path.c*=float3(.94,.92,.89);
        s=blendS(s,path,saturate(m.g*(.95+.38*macro)));
        if(m.a>0){
            float2 tileCoord=float2(p.x-p.y*.008,p.y+p.x*.008);
            float red=1-smoothstep(.537,.654,abs(abs(tileCoord.y-6.93)-10.64));
            float northPaving=1-smoothstep(.499,.578,abs(abs(p.x+10)-10.37));
            if(p.y>18&&p.y<54)red=max(red,northPaving);
            bool plaza=tileCoord.y< -94&&p.x< -8&&p.x> -150&&tileCoord.y> -143;
            Surface pathTile=tex(plaza?23:10,tileCoord*(plaza?.213:.415),dx*(plaza?.213:.415),dy*(plaza?.213:.415));
            pathTile.c=lerp(pathTile.c,luma(pathTile.c),.542)*float3(1.14,1.19,1.26)*(.849+.32*macro);
            pathTile.c*=lerp(float3(1,1,1),float3(.94,.632,.547),red);
            pathTile.rough=.67;
            pavingWear(pathTile,p,dx,dy,dist);
            s=blendS(s,pathTile,m.a);
        }
        s.c=lerp(s.c,forest,max(smoothstep(410,815,dist),smoothstep(8,44,y)*smoothstep(95,213,p.x)));
    }
    [branch]if(road>0){
        float2 offset=float2(fbm(p*.16),fbm(p*.2+19))*.088;
        Surface a=tex(0,p*.198+offset,dx*.198,dy*.198);
        Surface b=tex(1,p*.126+float2(.34,.52),dx*.126,dy*.126);
        a.c*=1.29;b.c*=.91;
        a=blendS(a,b,.20+.65*smoothstep(.3,.68,patches));
        a.c*=float3(.973,.994,1.023)*(.8+.32*macro+.08*patches);
        float scuff=fbm(p*.77)+noise(p*17)*.03;
        a.c*=1-.25*smoothstep(.63,.78,scuff);
        float axis=abs(p.y-7)<9?p.y-6.9+p.x*.006:p.x+10;
        float track=abs(frac((axis+patches*.19)*.264)-.5);
        float black=exp(-pow(abs(track-.21)*13,2));
        a.c*=1-.136*black-(.082+.073*macro)*(1-smoothstep(.4,1.5,abs(abs(axis)-7.88)));
        a.c*=1-.124*smoothstep(.69,.776,fbm(p*.286)+fbm(p*.95)*.245);
        asphaltWear(a,p,dx,dy,macro,black);
        s=blendS(s,a,road);
    }
    s.occ*=1-m.b*.85;
    return s;
}
// Single material set per dominant surface, instead of evaluating every
// nearby terrain layer. Preserve curb edges, road wear, pavement and normals.
Surface leanGround(float2 p,float2 dx,float2 dy,float d){
    float4 mask=landMap.SampleGrad(linearClamp,p/1280+.5,dx/1280,dy/1280);
    float patch=smoothNoise(p*.066);
    float tone=smoothNoise(p*.282);
    Surface s;
    if(d>820){
        s.c=lerp(float3(.122,.182,.137),float3(.354,.407,.265),smoothNoise(p*.014));
        s.rough=.91;s.occ=1;s.metal=0;s.n=float3(0,0,1);return s;
    }
    float road=smoothstep(.18,.78,mask.r+.15*(noise(p*11)-.5));
    [branch]if(road<1){
        bool plaza=p.y< -94&&p.x< -8&&p.x> -150&&p.y> -143;
        if(mask.a>.45){
            float rep=plaza?.213:.415;
            float2 q=float2(p.x-p.y*.008,p.y+p.x*.008);
            s=tex(plaza?23:10,q*rep,dx*rep,dy*rep);
            float red=1-smoothstep(.537,.654,abs(abs(q.y-6.93)-10.64));
            if(p.y>18&&p.y<54)red=max(red,1-smoothstep(.499,.578,abs(abs(p.x+10)-10.37)));
            s.c=lerp(s.c,luma(s.c),.542)*float3(1.14,1.19,1.26)*(.849+.32*tone);
            s.c*=lerp(float3(1,1,1),float3(.94,.632,.547),red);
            s.rough=.67;
            pavingWear(s,p,dx,dy,d);
        }else{
            bool path=mask.g>.5;
            float rep=path?.54:.22;
            s=tex(path?11:4,p*rep,dx*rep,dy*rep);
            s.c*=path?float3(.94,.92,.89):float3(.97,1.23,.86)*(.88+.26*patch);
        }
    }
    [branch]if(road>0){
        Surface a=tex(0,p*.198+float2(.07,.13),dx*.198,dy*.198);
        float3 worn=colors.SampleGrad(aniso,float3(p*.126+float2(.34,.52),1),dx*.126,dy*.126).rgb;
        a.c=lerp(a.c*1.29,worn*.91,.20+.65*smoothstep(.3,.68,patch));
        float axis=abs(p.y-7)<9?p.y-6.9+p.x*.006:p.x+10;
        float black=exp(-pow(abs(abs(frac((axis+patch*.19)*.264)-.5)-.21)*13,2));
        a.c*=float3(.973,.994,1.023)*(.82+.32*tone+.05*patch);
        a.c*=1-.136*black-.125*(1-smoothstep(.4,1.5,abs(abs(axis)-7.88)));
        asphaltWear(a,p,dx,dy,tone,black);
        if(road>=1)s=a;else s=blendS(s,a,road);
    }
    s.occ*=1-mask.b*.85;return s;
}
float3 reflectedLight(float3 r,float rough){
    if(mode.x==1)return r.y>0?sky(r,4):float3(.11,.11,.09);
    float3 c=max(probe.SampleLevel(linearClamp,r,rough*6),0);
    if(probeMix.x<1)c=lerp(max(previousProbe.SampleLevel(linearClamp,r,rough*6),0),c,smoothstep(0,1,probeMix.x));
    return c;
}
// Sample only nearby lanterns, luminaires and windows in this 8 m cell.
float3 lampsAt(float3 p,float3 n,float3 R,float rough,float distance){
    if(sun.w<.5||distance>104)return 0;
    int2 tile=int2(floor((p.xz+640)*.125));
    if(any(tile<0)||any(tile>=160))return 0;
    tile.x*=32;
    float3 lit=0;
    [loop]for(int j=0;j<16;j++){
        int3 tc=int3(tile.x+j*2,tile.y,0);
        float4 src=bulbs.Load(tc);
        if(src.w==0)break;
        float3 vec=src.xyz-p;
        float d2=dot(vec,vec);
        if(d2<src.w*src.w){
            float4 c=bulbs.Load(tc+int3(1,0,0));
            float falloff=1-d2/(src.w*src.w);
            float3 L=vec*rsqrt(max(.001,d2));
            float spot=.062+saturate(dot(n,L));
            spot+=(1-rough)*pow(saturate(dot(R,L)),lerp(128,8,rough))*1.7;
            lit+=spot*c.rgb*c.a*falloff*falloff/(.44+d2);
        }
    }
    return lit*(sun.w>1.5?1:.87)*(1-smoothstep(71,104,distance));
}
// Ray/box intersection behind the glazing. The spherical source is projected
// onto the room from its centre so neighbouring panes never drift apart.
float3 roomRay(float2 uv,float3 v,float3 n,float extent,float ht,float depth){
    float3 halfDim=float3(extent,ht,depth)*.5;
    float3 start=float3(uv*2-1,-1)*halfDim;
    float3 ray=float3(dot(v.xz,float2(n.z,-n.x)),-v.y,max(.002,dot(n,v)));
    float3 t=(halfDim-sign(ray)*start)/max(abs(ray),1.e-6);
    return start+ray*min(t.x,min(t.y,t.z));
}
float3 interior(float3 hit,int id,float rotation,float mip){
    float2 pano=float2(atan2(hit.x,hit.z)/(2*PI)+rotation,.5-atan2(hit.y,length(hit.xz))/PI);
    return rooms.SampleLevel(repeatTex,float3(pano,id),mip).rgb;
}
// Moving rivulets and pinned beads on an upright pane. Coordinates are
// metric so a small pane and a wide storefront carry the same drop sizes.
float3 beads(float2 p,float t){
    float2 st=p*float2(13,8);
    float band=floor(st.x);
    st.y+=t*(.68+1.62*hash(float2(band,2.31)))+sin(t*1.9+band)*.17;
    float h=hash(floor(st));
    float2 a=frac(st)-float2(.28+.44*h,.42+.18*h);
    a.x+=.05*sin(p.y*33+band);
    float drop=length(a*float2(1.1,1.36));
    float bead=(1-smoothstep(.044,.141,drop))*step(.47,h);
    float streak=(1-smoothstep(.003,.036,abs(a.x)))*smoothstep(.038,.124,a.y)*step(.47,h);
    float2 fine=p*74;
    float2 k=frac(fine)-.5;
    float sparkle=(1-smoothstep(.018,.236,length(k)))*step(.81,hash(floor(fine)));
    return float3((a*bead+k*sparkle)*2+float2(a.x,0)*streak,bead+.5*sparkle+.36*streak);
}
float2 splash(float2 pos,float scale,float speed){
    float2 grid=pos*scale;
    float2 cell=floor(grid);
    float seed=hash(cell);
    float cycle=frac(eye.w*speed+seed);
    float2 off=frac(grid)-float2(.38,.38)-.24*float2(seed,hash(cell+8.27));
    float dist=length(off);
    float r=dist-.387*cycle;
    float strength=(1-cycle)*(1-smoothstep(.314,.424,dist))*step(.145,hash(cell+2.1));
    return off/max(.008,dist)*strength*(sin(r*144)*exp(-abs(r)*24)+.48*sin(r*88)*exp(-abs(r+.083)*27));
}
// The family is constant at compile time. Avoid running a single large program
// for unrelated materials, particularly the indexed lighting loops on the road.
// Pixel coverage of the final 'duty' fraction of each period. Integrate
// both edges so the slats do not shimmer when seen across the street.
float2 ribs(float2 p,float2 width,float2 duty){
    width=max(.001,min(1,width));
    float2 a=frac(p-width*.5),b=a+width;
    return (floor(b)*duty+max(0,frac(b)+duty-1)-max(0,a+duty-1))/width;
}
void wallWear(inout float3 color,inout float rough,float3 p,float3 n,
              float3 dx,float3 dy,float d,float cavity,float strength){
    float2 tangent=float2(n.z,-n.x);
    float2 q=float2(dot(p.xz,tangent),p.y);
    float2 du=float2(dot(dx.xz,tangent),dx.y),dv=float2(dot(dy.xz,tangent),dy.y);
    float variation=smoothNoise(q*float2(1.8,.84));
    float run=grainAt(q,du,dv,float2(24,1.4));
    float grainValue=grainAt(q,du,dv,121);
    float height=p.y-streetHeight(p.xz);
    float foot=(1-smoothstep(.04,.62,height+.27*(variation-.5)+.12*(run-.5)))
              *smoothstep(-.65,-.08,height);
    float splash=foot*(.24+.76*smoothstep(.19,.81,.46*run+.54*grainValue));
    float streak=smoothstep(.66,.89,.68*run+.32*variation);
    float deposits=saturate(splash+.36*streak+.28*cavity);
    float amount=strength*(1-smoothstep(22,58,d));
    color*=1+amount*(.16*(variation-.5)+.17*(grainValue-.5)-float3(.24,.28,.32)*deposits);
    rough=lerp(rough,min(.96,rough+.16*deposits),amount);
}
// Fine abrasion follows local UVs even on moving props. Retain the hue
// of painted safety bands and skip the car body and sign materials.
void metalWear(inout float3 color,inout float rough,float2 uv,float2 gx,float2 gy,
               float d,float strength,float3 paint){
    float finish=dot(paint,float3(5.7,12.4,3.1));
    uv+=float2(finish,-finish*.72);
    float patch=smoothstep(.3,.81,smoothNoise(uv*5.7));
    float brushed=grainAt(uv,gx,gy,float2(7,345));
    float hairline=smoothstep(.68,.89,grainAt(uv+float2(.07,-.31),gx,gy,float2(17,190)));
    float scuff=patch*hairline;
    float amount=strength*(1-smoothstep(9,27,d));
    color*=1+amount*(.15*(brushed-.5)+.18*scuff-.043*patch);
    rough=lerp(rough,clamp(rough+.11*patch-.21*scuff+.16*(brushed-.5),.23,.84),amount);
}
static const int WALL=0, PROP=1, ROAD=2, PLANT=3;
float4 shade(Out i,int family,bool light){
    // A zero averaged normal on a reduced twig must not poison a whole
    // mip chain. Normalise with a lower bound and fall back to up.
    float lenSq=dot(i.n,i.n);
    float3 N=lenSq>1e-9?i.n*rsqrt(max(lenSq,1e-9)):float3(0,1,0),v=eye.xyz-i.p;float d=length(v);v/=max(.0001,d);
    if(dot(N,v)<0)N=-N;
    float3 geom=N;
    float2 uv=i.uv,gx=ddx(uv),gy=ddy(uv);
    float3 dx=ddx(i.p),dy=ddy(i.p);
    int kind=int(i.c.a*255+.5);
    float3 base=i.c.bgr;
    if(family==PROP&&(kind==69)){
        float facing=.5+.5*saturate(dot(N,v));
        return float4(atmosphere(pow(base,2.2)*facing*(sun.w>.5?4.16:1.68),d,-v),1);
    }
    if(family==PROP&&(kind==72)){
        uint k=round(base.b*255);
        float t=fmod(eye.w,40);
        bool ew=k>=8;
        bool green=ew?t<15:(t>=21&&t<34);
        bool amber=ew?(t>=15&&t<17):(t>=34&&t<36);
        uint lens=k%8;
        bool walk=ew?(t<14):(t>=21&&t<34);
        bool on=lens==0?!green&&!amber:lens==1?amber:lens==3?green:lens==4?!walk:lens==5?walk:false;
        float3 lamp=lens==0||lens==4?float3(.98,.025,.006):lens==1?float3(1,.43,.006):float3(.01,.86,.32);
        return float4(atmosphere(on?lamp*(sun.w>.5?5.5:2.34):float3(.015,.017,.016),d,-v),1);
    }
    float3 emission=0;
    float ao=1,rough=.78,reflectance=.032,alpha=1,metal=0,wrap=0;
    float f=fbm(uv*.81);
    float3 tint=1;
    if(family==WALL&&(kind==68)){
        // Shop packs the surveyed daylight flag in bit 7 of the room
        // byte. Keep the panorama, UV span and rotation intact at night.
        int roomData=round(base.b*255);
        int room=roomData&127;
        float sheltered=roomData>>7;
        float span=max(2.1,round(base.g*255)/16.);
        float jitter=base.r-.5;
        // Literal selection keeps the rotation table out of per-pixel indexed temporaries.
        float turn=room==0?.85:room==1?.36:room==2?.066:room==3?.047:room==4?.638:
                   room==5?.116:room==6?.773:room==7?.825:room==8?.14:room==9?.09:.5;
        float rotation=turn+jitter*(room==10?.034:room==0||room==6?.09:.25);
        float2 paneUV=uv;
        if(probeMix.y==1&&d<16){
            float3 wetPane=beads(uv*float2(span,3.18),eye.w)*(1-smoothstep(4,16,d));
            N=normalize(N+float3(N.z,0,-N.x)*wetPane.x+float3(0,wetPane.y,0));
            paneUV+=wetPane.xy*.035;

        }
        float3 hit=roomRay(paneUV,v,N,span,3.18,clamp(span*.866,4.15,7.48));
        float mip=clamp(log2(max(.83,d*.196)),0.,5.);
        if(room==10){
            hit.y=hit.y*1.38+.23;
            hit.z+=1.13;
            hit.x*=1.18;
        }
        float3 scene=interior(hit,room,rotation,mip);
        float facing=saturate(dot(v,N));
        float ft=min(uv.x,1-uv.x)*span;
        float vignette=smoothstep(.015,.33,ft)*smoothstep(0.,.069,min(uv.y,1-uv.y));
        float3 inside=scene*(.44+.53*vignette)*(room==10?float3(1.06,1.1,1.14):room==6?float3(.89,1.08,1.17):room==1?float3(1.13,.91,.71):float3(.99,1.,.989));
        float3 hot=smoothstep(.55,1.,scene)*(.4+.6*step(.63,uv.y));
        float3 tintGlass=lerp(float3(.63,.88,.86),float3(.96,.987,.99),facing);
        float smudge=fbm(uv*float2(47,7))*.17+.083*noise(uv*420);
        float3 ambient=(room==6||room==0?float3(1.02,1.06,1.09):float3(1.08,1.01,.91));
        float power=sun.w>1.5?.72:sun.w>.5?.62:.41;
        emission=(inside*power+hot*(sun.w>.5?.82:.32))*tintGlass*ambient*(.36+.62*facing);
        float3 visible=lerp(float3(.80,.93,1.)*(.113+.064*facing),
                            float3(1.,1.,1.),saturate(sun.w*.5));
        emission*=lerp(float3(1.,1.,1.),visible,sheltered);
        base=float3(.065,.088,.092)+smudge*.144;
        rough=.055+smudge*.24;
        reflectance=.15+smudge*.115;
        if(uv.y<.02||uv.y>.986||ft<.025){rough=.35;emission=0;base=.15;metal=.47;}
    }else if(family==WALL&&(kind>=66)){
        // The frame, glass, spandrel and recessed shop interiors share one wall draw.
        float2 p=frac(uv),cell=floor(uv);
        float seed=hash(cell+round(abs(N.xz)*9)*.517+round(dot(i.p.xz,N.xz)*.17+.193));
        float2 e=min(p,1-p);
        float band=kind==68?.022:kind==67?.144:kind==71?.119:.132;
        float jamb=kind==68?.019:kind==67?.118:kind==71?.139:.055;
        float2 pane=(p-float2(jamb,band))/float2(1-2*jamb,1-2*band);
        float3 cladding=base;
        float2 plane=float2(dot(v.xz,float2(N.z,-N.x)),v.y)/max(.26,dot(N,v));
        float2 view=pane-plane*.24;
        float surfaceNoise=grainAt(uv,gx,gy,float2(213,12));
        float attenuation=1-smoothstep(73,240,d);
        if(kind==70){
            float2 rep=float2(.9,1.6);
            float2 joints=ribs(uv*rep+.015,(abs(gx)+abs(gy))*rep,.03);
            float seam=max(joints.x,joints.y);
            float panel=(hash(floor(uv*rep))-.5)*attenuation;
            rough=.51+.095*panel+.063*seam;
            if(d<92){
                float2 tm=uv*.37;
                Surface slab=tex(19,tm,gx*.37,gy*.37);
                float fade=1-smoothstep(64,92,d);
                base*=lerp(1,lerp(.76,1.12,saturate(luma(slab.c)*2.48)),fade);
                N=bump(N,slab.n,dx,dy,gx*.37,gy*.37,.49*fade);
                if(abs(geom.y)<.35&&d<58)
                    wallWear(base,rough,i.p,geom,dx,dy,d,seam,.29);
            }
            base*=(.964+.049*surfaceNoise+.071*panel)*(1-.105*attenuation*seam);
        }else if(e.y<band||e.x<jamb){
            float2 g=ribs(-uv*float2(3,5),(abs(gx)+abs(gy))*float2(3,5),.014);
            float joint=max(g.x,g.y);
            base*=.959+.078*surfaceNoise-.226*joint*attenuation;
            base*=.74+.26*smoothstep(.0,.055,min(abs(e.x-jamb),abs(e.y-band)));
            rough=.52;
            if(abs(geom.y)<.35&&d<58)wallWear(base,rough,i.p,geom,dx,dy,d,joint,.38);
        }else {
            float panes=kind==67?3:kind==68?2:4;
            float edge=min(1-pane.x,pane.x);
            float across=min(pane.y,1-pane.y);
            float strut=min(frac(pane.x*panes),1-frac(pane.x*panes));
            float frame=max(max(step(edge,.023),step(across,.03)),max(step(strut,.027),step(abs(pane.y-.747),.012)));
            float blind=step(.49,seed)*step(view.y,frac(.198+seed*2.57));
            float slats=lerp(.94,.82+.17*step(.52,frac(view.y*36)),attenuation);
            float3 glass=lerp(float3(.148,.235,.244),float3(.294,.46,.478),seed);
            if(kind==67)glass*=float3(1.08,.97,.99);
            if(kind==66)glass*=lerp(float3(.92,1,1.06),float3(.86,.97,1.33),saturate(cladding.b-cladding.r+.16));
            if(kind==71)glass*=.68;
            base=lerp(glass,float3(.56,.575,.539)*slats,blind*.74);
            if(d<205){
                float3 hit=roomRay(pane,v,N,kind==66?3.59:2.48,kind==66?2.64:2.02,4.14);
                int room=kind==67||kind==71?7:(seed>.72?9:seed>.32?1:8);
                float3 roomColor=interior(hit,room,seed*.33+.731,clamp(log2(d*.173),.5,5));
                base=lerp(base,sqrt(roomColor)*float3(.38,.48,.51),.51*(1-.7*blind));
                if(sun.w>.5&&seed>(kind==66?.53:.7))
                    emission=(roomColor+.015)*lerp(float3(.863,.576,.33),float3(.65,.74,.839),step(.86,seed))*(1-blind*.58)*(.48+.32*seed);
            }else if(sun.w>.5&&seed>.7)emission=float3(.151,.093,.049);

            float border=1-smoothstep(.01,.12,min(across,edge));
            float3 trim=kind==68?float3(.143,.164,.168):kind==67?float3(.84,.862,.848):float3(.66,.704,.719);
            base=lerp(base,trim,frame);emission*=1-frame;
            rough=lerp(.098,.52,frame);reflectance=lerp(kind==68?.107:.151,.037,frame);
            ao=1-.35*border;N=normalize(N+float3(.007*(seed-.5),.008*(seed-.5),0));
        }
    }else if(family==PLANT&&((kind>=25&&kind<=28)||kind==36||kind==37)){
        float4 spray=foliage.SampleGrad(linearClamp,float3(uv,kind>=36?kind-32:kind-25),gx*.82,gy*.82);
        alpha=kind>=36?saturate((spray.a-.072)*1.72):saturate((spray.a-.112)*1.91);
        clip(alpha-(mode.x==0?(probeMix.w>.5?.32:.022):.44));
        base=saturate((spray.rgb/max(spray.a,.12))*base*1.105);
        base=lerp(base,luma(base)*float3(1.08,1,.95),kind==28?.27:.219);
        wrap=.57;
        ao=.93;
        rough=.82;
        N=kind>=36?normalize(i.n+float3(0,.48,0)):normalize(N*.53+float3(0,.72,0));
        if(kind>=36){
            base=saturate(lerp(base,luma(base)*float3(1.26,1.11,1.07),.13)*float3(1.06,1.2,1.17));
            ao=saturate(.93+N.y*.13);
        }
    }else if(family==ROAD&&(kind==1)){
        Surface s;
        if(light)s=leanGround(i.p.xz,dx.xz,dy.xz,d);
        else s=ground(i.p.xz,dx.xz,dy.xz,i.p.y,d);
        base=s.c;ao=s.occ;rough=s.rough;
        N=bump(N,s.n,dx,dy,dx.xz,dy.xz,.54);
    }else if(family==PROP&&(kind==31||kind==61)){
        float rib=kind==31?1-.186*pow(abs(cos(uv.y*17)),13):1;
        base*=rib;
        rough=.78;wrap=.35;
        if(sun.w>.5){
            float emission=(kind==61?6.9:1.81)*(.22+.78*saturate(dot(N,v)));
            float3 glow=pow(base,2.58)*float3(1.35,.762,.428)*emission;
            return float4(atmosphere(glow,d,-v),1);
        }
    }else if(family==PROP&&(kind==60||kind==63)){
        float thread=.86+.15*noise(uv*220)+.06*f;
        base*=thread;
        wrap=.32;
    }else if(family==PROP&&(kind==62||kind==64)){
        wrap=.5;rough=.745;
        base*=.926+.135*noise(i.p.xz*26);
    }else if(family==PROP&&(kind>=48)){
        Surface s=tex(kind-36,uv,gx,gy);
        N=bump(N,s.n,dx,dy,gx,gy,.35);
        base=s.c;ao=lerp(.6,1,s.occ);
        metal=s.metal*.65;rough=clamp(s.rough*.77+.085,.19,.79);
        reflectance=.058;
        if(kind==50&&i.c.r<.42)base*=float3(.42,.49,.54);
        if(kind==48)base*=.9;
        uint lights=uint(i.autoLocal.w*.25);
        if(i.autoLocal.w>.5&&!(lights&8)){
            float brake=saturate(i.autoLocal.w-4*lights-1);
            float3 q=i.autoLocal.xyz;
            float x=abs(q.x);
            bool suv=kind==50||kind==53;
            float high=suv?.814:.664;
            float strip=(1-smoothstep(.043,.066,abs(q.y-high-.116*(x-.55))))*
                        smoothstep(.385,.443,x)*(1-smoothstep(.732,.8,x));
            float bulb=1-smoothstep(.054,.113,length(float2(x-.607,q.y-high+.027)));
            if(q.z>1.92)emission+=float3(.77,.875,1.)*(strip*.61+bulb)*(sun.w>1.5?10:sun.w>.5||probeMix.y>.5?4.2:.49);
            float tail=(1-smoothstep(.041,.081,abs(q.y-(suv?.951:.818)-.068*(x-.51))))*
                       smoothstep(.311,.422,x)*(1-smoothstep(.69,.84,x));
            if(q.z< -1.945){
                float reverse=(lights&1)?1-smoothstep(.054,.092,abs(x-.458)):0;
                emission+=tail*lerp(float3(1,.017,.003)*((sun.w>.5?1.84:.31)+5*brake),
                                    float3(4.4,4.62,4.78),reverse);
            }
            if((lights&(q.x>0?2:4))&&frac(eye.w*1.43)<.51&&abs(q.z)>1.935){
                float h=q.z>0?high+.015:(suv?.951:.818)+.012;
                float lens=(1-smoothstep(.048,.069,abs(q.y-h)))*
                           smoothstep(.615,.674,x)*(1-smoothstep(.782,.825,x));
                emission+=float3(6.4,1.52,.022)*lens;
            }
        }
    }else if(family==PROP&&(kind==5)){
        float2 parallax=uv-.115*float2(dot(v.xz,float2(N.z,-N.x)),v.y)/max(.32,dot(N,v));
        float shade=.51+.142*sin(parallax.x*49+.5*sin(uv.y*3))+.09*sin(parallax.x*98);
        float curtain=.37+.4*smoothstep(.23,.4,base.x-.04*parallax.y);
        float drips=fbm(uv*float2(34,4));
        base=base*lerp(.25,shade,curtain)*float3(1.04,1.01,.961)*(.74+.49*f);
        base+=.116*smoothstep(.58,.81,drips)*(1-smoothstep(0,.21,uv.y));
        rough=.078+drips*.057;reflectance=.138;

    }else if(family==ROAD&&(kind==30)){
        float r=length(uv);
        clip(1-r);
        float2 grid=frac(float2(uv.x-uv.y,uv.x+uv.y)*6.52)-.5;
        float tread=smoothstep(.36,.42,max(abs(grid.x),abs(grid.y)))*step(.23,r)*step(r,.796);
        float rings=step(.79,r)*step(r,.827)+step(.17,r)*step(r,.207)+step(.889,r)*step(r,.928);
        float pits=step(length(float2(abs(uv.x)-.713,uv.y)),.057);
        float t=noise(uv*199);
        float roughness=fbm(uv*19);
        base*=.60+.52*roughness+.36*t;
        base*=1+.37*tread+.28*rings-.77*pits;
        base*=1-.82*step(.845,r)*step(r,.884);
        base=lerp(base,float3(.205,.169,.131),smoothstep(.928,1,r));
        rough=.67-.23*tread;metal=.59;
        N=normalize(N+float3(grid.x,0,grid.y)*tread*.49);
    }else if(family==PROP&&(kind==29)){
        float radius=saturate(uv.x+uv.y);
        float rib=exp(-max(0,min(uv.x,uv.y))*58)*saturate(8*radius);
        float shade=fbm(i.p.xz*24);
        base*=.72+.24*shade+.135*radius+.122*noise(i.p.xz*72);
        base+=.108*rib+.12*exp(-radius*20);
        rough=.722;wrap=.19;reflectance=.027;ao=.82;
    }else if(family==PROP&&(kind==10)){
        wrap=.42;rough=.9;ao=.87;
        base*=.8+.30*noise(i.p.xz*27+i.p.y*6)+.11*f;
    }else if(family==ROAD&&(kind==11)){
        float2 pos=i.p.xz;
        float scratches=fbm(pos*5.47)+.18*noise(pos*54);
        float ink=smoothstep(.24,.422,scratches);
        base*=lerp(float3(.37,.38,.4),float3(.97,.965,.95),ink)*(.768+.25*f+.16*noise(pos*62));
        rough=.63;
    }else if(family==PROP&&(kind==16)){
        base*=lerp(.115,1,step(.49,frac(uv.y*3-uv.x*2.1)));
    }else if(family==PROP&&(kind==21||kind==39)){
        float2 bars=ribs(uv*float2(57,30),(abs(gx)+abs(gy))*float2(57,30),float2(.60,.50));
        float contact=kind==39?smoothstep(.7,.95,geom.y)*(1-smoothstep(.06,.51,abs(uv.x)))
                      *(.52+.48*smoothNoise(uv*8))*bars.x:0;
        base*=.34+.50*bars.x+.18*bars.y+.23*contact;
        metal=.48;rough=.67-.24*contact;
        if(d<27)metalWear(base,rough,uv,gx,gy,d,.43+contact,i.c.bgr);
    }else if(family==PROP&&(kind==38)){
        uint id=round(base.b*255);
        float2 st=(float2(id%2,id/2)+clamp(uv,.016,.984))*.5;
        float3 complexion=portraits.SampleGrad(aniso,st,gx*.5,gy*.5).rgb;
        float blend=(1-smoothstep(.32,.44,abs(uv.x-.5)))*(1-smoothstep(.929,1.,uv.y));
        base=lerp(float3(.822,.618,.49),complexion,blend);
        wrap=.31;rough=.68;
    }else if(family==ROAD&&(kind==34||kind==35)){
        float2 tile=frac(uv/.3);
        float2 edge=min(tile,1-tile);
        float2 disk=frac(tile*(kind==34?6:4))-.5;
        if(kind==35)disk.x=max(0,.058-edge.x)*9;
        float h=length(disk);
        float reduce=1-smoothstep(.009,.055,max(length(gx),length(gy)));
        float raised=(1-smoothstep(.21,.32,h))*reduce;
        float joint=(1-smoothstep(.003,.019,min(edge.x,edge.y)))*reduce;
        float2 slope=disk*(kind==34?1:float2(0,1))*raised*3.3;
        N=bump(N,normalize(float3(slope,1)),dx,dy,gx,gy,.92);
        base*=clamp(.81+.16*noise(i.p.xz*91)+.17*f+.1*raised-.47*joint,.33,1.2);
        rough=.58;
    }else if(family==PROP&&(kind==33)){
        uint tile=round(base.b*255);
        float2 st=(float2(tile%4,tile/4)+lerp(.018,.982,float2(uv.x,1-uv.y)))/float2(4,2);
        base=posters.SampleGrad(aniso,st,gx*float2(.25,-.5),gy*float2(.25,-.5)).rgb;
        emission=pow(base,2.2)*(sun.w>.5?.35:.04);
        rough=.32;reflectance=.032;
    }else if(family==PROP&&(kind==32)){
        uint label=round(base.b*255);
        float2 st=(float2(label%4,label/4)+clamp(float2(uv.x,1-uv.y),.013,.987))/float2(4,16);
        base=signs.SampleGrad(aniso,st,gx*float2(.25,-.0625),gy*float2(.25,-.0625)).rgb;
        float letters=smoothstep(.48,.92,max(base.r,max(base.g,base.b)));
        emission=pow(base,2.2)*(sun.w>.5?.69+1.42*letters:.108);
        if(label==16||label==13||label==12||label==15||label==61)emission*=.452;
        rough=.37;reflectance=.047;
    }else if(family==PROP&&(kind==13||kind==22||kind==0||kind==23)){
        base*=.9+.152*f;
        if(kind==13||kind==23){rough=.33;metal=.31;}
        if(kind==13&&d<27)metalWear(base,rough,uv,gx,gy,d,.62,i.c.bgr);
        if(kind==22){rough=.25;reflectance=.105;}
    }else if(family==PLANT){
        // The instanced tree buffers contain bark as well as leaf cards.
        float2 rep=float2(.48,-.48);
        Surface bark=tex(9,uv*rep,gx*rep,gy*rep);
        N=bump(N,bark.n,dx,dy,gx*rep,gy*rep,.85);
        base=bark.c*float3(.55,.49,.44);
        rough=clamp(bark.rough,.34,.94);ao=lerp(.31,1,bark.occ);
    }else if(family==PROP){
        int id=7;
        float2 rep=float2(.56,.56);
        float amount=.85;
        if(kind==2||kind==20){id=2;rep=.70;}
        if(kind==4||kind==15||kind==19){id=8;rep=kind==15?.18:.32;}
        if(kind==6||kind==14||kind==24){id=5;rep=kind==14?float2(.455,.79):float2(.675,.94);}
        if(kind==7||kind==18){id=6;rep=.62;}
        if(kind==8){id=3;rep=.53;amount=1.28;}
        if(kind==12){id=10;rep=.49;}
        if(kind==17){id=9;rep=.48;}
        if(kind==24){uv=i.p.xz;gx=dx.xz;gy=dy.xz;}
        rep.y=-rep.y;
        Surface s=tex(id,uv*rep,gx*rep,gy*rep);
        bool masonry=kind==2||kind==3||kind==7||kind==8||kind==18||kind==20;
        if(masonry&&geom.y>.7)pavingWear(s,i.p.xz,dx.xz,dy.xz,d);
        N=bump(N,s.n,dx,dy,gx*rep,gy*rep,amount);
        rough=clamp(s.rough,.34,.94);
        ao=lerp(.31,1,s.occ);
        if(kind==2){
            base=s.c*lerp(float3(.97,.98,1.06),base/float3(.66,.36,.29),.52);
            base=lerp(base,luma(base)*float3(1,.983,.99),.17);
        }else if(kind==20)base=base*(luma(s.c)*2.09);
        else if(kind==8)base=s.c*float3(.85,.87,.92);
        else if(kind==14||kind==6||kind==24){
            float3 stain=kind==6?clamp(base/float3(.40,.245,.175),.62,1.4):1;
            base=s.c*float3(1.08,1.04,1.07)*lerp(1,stain,.49);
            if(d<32){
                float fiber=grainAt(uv,gx,gy,float2(4.3,188));
                float dry=smoothstep(.34,.78,.62*fiber+.38*smoothNoise(uv*float2(1.7,23)));
                float wear=(1-smoothstep(12,32,d))*(1-saturate(3*(1-s.occ)));
                base=lerp(base,base*float3(1.14,1.18,1.24)+.026,wear*dry);
                rough=lerp(rough,.48+.27*dry,wear*.67);
            }
        }
        else if(kind==17)base=s.c*float3(.55,.49,.44);
        else if(kind==12)base=lerp(s.c*base*2.35,base,.42);
        else if(kind==4||kind==19||kind==15){
            float t=frac((kind==19?uv.y:uv.x)*(kind==19?9.4:2.82));
            base*=.48+luma(s.c)*1.04;
            base*=1-.16*exp(-t*37);metal=.18;rough=.51;
            if(d<27)metalWear(base,rough,uv,gx,gy,d,kind==4?1:.58,i.c.bgr);
        }else{
            base*=kind==3?.46+s.c*.72:.34+s.c*.87;
            if(kind==7)base*=.86+.12*step(.043,frac(uv.x*3))*step(.08,frac(uv.y*5));
        }
        if(d<58&&abs(geom.y)<.35&&(masonry||kind==6||kind==19))
            wallWear(base,rough,i.p,geom,dx,dy,d,saturate(3*(1-s.occ)),masonry?1:kind==6?.72:.36);
    }
    float wet=0;
    if(probeMix.y>1.5){
        float2 p=i.p.xz;
        float powder=fbm(p*1.34)+.19*noise(p*58);
        float amount=smoothstep(.37,.86,geom.y+.42*(powder-.5));
        if(family==PLANT&&((kind>=25&&kind<=28)||kind==36||kind==37))amount=.72*smoothstep(.47,.904,N.y+.94*(powder-.52));
        if(kind==38||kind==60)amount*=.032;
        if(family==PROP&&kind>=48&&kind<60){
            if(i.autoLocal.w>.5){
                float height=i.autoLocal.y;
                float roof=(kind==50||kind==53)?1.53:1.31;
                float top=smoothstep(roof,roof+.115,height)*smoothstep(.79,.986,geom.y);
                amount*=.013+.41*top;
            }else amount*=smoothstep(.6,.97,geom.y);
        }
        if(family==ROAD){
            float road=landMap.SampleLevel(linearClamp,p/1280+.5,0).r;
            float axis=abs(p.y-7)<9?p.y-6.9+p.x*.006:(p.x>60?p.x-77:p.x+10-max(p.y-54,0)*.142);
            float tracks=abs(frac((axis+.063*powder)*.282)-.5);
            float clear=.303+.444*smoothstep(.32,.72,powder)-.242*exp(-abs(tracks-.239)*46);
            amount*=lerp(.941,clear,road);
            if(kind==11)amount*=.439;
            if(kind==34||kind==35)amount*=.42;
            [branch]if(d<73){
                Surface frozen=tex(21,p*.27,dx.xz*.27,dy.xz*.27);
                float grains=luma(frozen.c);
                base=lerp(base,base*.58+frozen.c*float3(.51,.57,.62),.79*road);
                float fade=1-smoothstep(36,73,d);
                amount=saturate(amount*(.746+.746*grains*fade+.254*(1-fade)));
                N=bump(N,frozen.n,dx,dy,dx.xz,dy.xz,.69*fade);
                float2 st=(p-traceArea.xy)*traceArea.z+.5;
                float2 border=min(st,1-st);
                if(min(border.x,border.y)>.005){
                    float k=powderMap.SampleLevel(linearClamp,st,0);
                    float2 gradient=float2(powderMap.SampleLevel(linearClamp,st,0,int2(1,0))-powderMap.SampleLevel(linearClamp,st,0,int2(-1,0)),
                                             powderMap.SampleLevel(linearClamp,st,0,int2(0,1))-powderMap.SampleLevel(linearClamp,st,0,int2(0,-1)));
                    float w=smoothstep(.006,.109,min(border.x,border.y));
                    N=normalize(N+float3(gradient.x,0,gradient.y)*(.31*w));
                    amount*=1-.87*k*w;ao*=1-.22*k*w;
                }
            }
        }
        base=lerp(base,float3(.899,.94,.99)*(.957+.093*powder),amount);
        rough=lerp(rough,.83,amount);metal*=1-amount;
    }else if(probeMix.y>.5){
        if(family==ROAD){
            float2 p=i.p.xz;
            float pool=fbm(p*.39)+.103*noise(p*15)+.06*noise(p*.79);
            float road=landMap.SampleLevel(linearClamp,p/1280+.5,0).r;
            float2 jitter=(noise(p*16+eye.w*2.5)-.5)*.012;
            if(d<21){
                float2 waves=splash(p,2.31,1.85)+.66*splash(p+17.18,3.992,2.48);
                float tremor=1-smoothstep(10,21,d);
                jitter+=waves*(.175*tremor);
                emission+=float3(.085,.106,.131)*length(waves)*tremor*(sun.w>1.5?.42:1);
            }
            wet=smoothstep(.41,.721,pool)*lerp(.379,1.,road);
            N=normalize(lerp(N,geom,.513+.399*wet)+float3(jitter.x,0,jitter.y));
            base*=.659;rough=lerp(.455,.093,wet);reflectance=.064;
        }else if(family==PLANT&&((kind>=25&&kind<=28)||kind==36||kind==37))base*=.81;
        else if(family==PROP&&kind>=48&&kind<60)rough*=.713;
    }
    float3 r=reflect(-v,N);
    float3 l=sun.xyz,H=normalize(l+v);
    float nl=dot(l,N),nv=saturate(dot(v,N)),nh=saturate(dot(H,N));
    float sunlit;
    if(light){
        float3 q=mul(float4(i.p+geom*.022+sun.xyz*.014,1),localLight).xyz;
        bool close=max(abs(q.x),abs(q.y))<.96;
        if(!close)q=mul(float4(i.p+geom*.19+sun.xyz*.12,1),farLight).xyz;
        float2 st=q.xy*float2(.5,-.5)+.5;
        sunlit=close?nearDepth.SampleCmpLevelZero(pcf,st,q.z):farDepth.SampleCmpLevelZero(pcf,st,q.z);
        float3 m=mul(float4(i.p+geom*.038+sun.xyz*.022,1),mobileLight).xyz;
        if(max(abs(m.x),abs(m.y))<.96)
            sunlit=min(sunlit,movingDepth.SampleCmpLevelZero(pcf,m.xy*float2(.5,-.5)+.5,m.z-.00009));
    }else sunlit=visibility(i.p,geom);
    float diffuse=lerp(saturate(nl),.36+.64*abs(nl),wrap);
    float3 albedo=pow(max(0,base),2.2);
    float3 indirect=lerp(float3(.19,.172,.148),float3(.354,.426,.568),saturate(N.y*.57+.59));
    indirect+=float3(.061,.047,.039)*saturate(dot(-l,N));
    float3 key=float3(1.412,1.247,1.036)*sunlit;
    if(sun.w>.5){
        indirect*=sun.w<1.5?float3(.748,.591,.596):float3(.155,.197,.31);
        key=sunlit*(sun.w<1.5?float3(2.26,1.128,.508):float3(.046,.064,.122));
    }
    if(probeMix.y>.5){
        indirect=lerp(float3(.279,.293,.315),float3(.569,.633,.704),saturate(N.y*.54+.53))*(sun.w>1.5?.213:sun.w>.5?.61:1);
        key*=.132;
    }
    float3 samplePos=i.p+geom*1.46;
    float4 opening=ambientVolume.SampleLevel(linearClamp,float3(samplePos.xz/1280+.5,(sqrt(max(0,(samplePos.y+6)/.258))+.5)/24),0);
    float2 bent=opening.gb-.5;
    float openSky=saturate(opening.r+dot(bent,N.xz)*.88);
    float broadAO=lerp(.53,1.237,sqrt(openSky))*(.675+.325*opening.a);
    float bounce=dot(-sun.xz,bent)*.5+.095;
    indirect*=lerp(float3(1.08,.95,.89),float3(.97,1.02,1.07),openSky)*broadAO;
    if(sun.w<1.5&&probeMix.y<.5)indirect+=float3(.132,.087,.049)*saturate(bounce)*(1-sunlit*.7);
    float3 F0=lerp(reflectance.xxx,albedo,metal);
    float3 F=F0+(1-F0)*pow(1-nv,5);
    float3 col=albedo*(indirect*ao+key*diffuse*lerp(.48,1,ao))*(1-metal*.76);
    float a=max(.0025,rough*rough*rough*rough);
    float D=a/(PI*pow(max(.002,nh*nh*(a-1)+1),2));
    float k=(rough+1)*(rough+1)*.125;
    col+=key*D*(F0+(1-F0)*pow(1-saturate(dot(v,H)),5))*saturate(nl)/(4*lerp(nv,1,k)*lerp(saturate(nl),1,k));
    if(rough<.66||metal>.15){
        float3 env=reflectedLight(r,rough);
        // Let variable finishes fade out before the environment lookup
        // threshold. A hard cutoff produces sparks on fine wood fibres.
        float gloss=metal<=.15&&(family==WALL||(family==PROP&&kind<25&&kind!=5))
                   ?1-smoothstep(.59,.66,rough):1;
        col+=min(3,env)*F*ao*(1-.67*rough)*gloss;
    }
    if(family==PROP&&(kind==5||(kind>=48&&kind<60))){
        float3 env=reflectedLight(r,kind==5?.112:.227);
        col+=min(2,env)*(.035+.081*pow(1-nv,2))*ao*(kind==5?1:saturate((.87-rough)*1.49));
    }
    if(family==PLANT&&(kind==36||kind==37)){
        float transmission=.32+.68*pow(saturate(dot(-v,l)),2.5);
        col+=albedo*float3(.206,.265,.102)*transmission*(sun.w>1.5?.137:1.);
    }
    if(kind==10||wrap>.5)col+=albedo*float3(.19,.17,.05)*sunlit*pow(saturate(dot(-v,l)),3)*(sun.w>1.5?.13:1);
    [branch]if(sun.w>.5){
        col+=(albedo+.041)*ao*lampsAt(i.p,N,r,rough,d);
        if(kind==5&&hash(floor(float2(i.p.y*.28+.24, dot(i.p.xz,float2(.131,.107)))))>.442)
            col+=float3(.84,.341,.086)*(.265+base.g*2.3)*(.5+.5*smoothstep(.0,.5,uv.y));
        if(family==PLANT&&(kind==36||kind==37))col+=albedo*.052;
    }
    [branch]if(family==ROAD&&d<69&&mode.x!=1){
        float carAO=1;
        float3 headlights=0;
        [loop]for(int j=0;j<8;j++){
            float4 src=lampsInMotion[j*2];
            if(!src.w)break;
            float4 matrixRow=lampsInMotion[j*2+1];
            float2 relative=i.p.xz-src.xz;
            float x=dot(relative,matrixRow.xy);
            float z=abs(dot(relative,float2(matrixRow.y,-matrixRow.x)));
            float2 edge=max(0,float2(abs(x)-1.62,z-.49));
            carAO*=1-.854*(1-smoothstep(.32,.94,length(edge)));
            uint lights=uint(src.w*.25);
            if(sun.w>.5&&!(lights&8)){
                float t=x-2.1;
                if(t>.05&&t<19){
                    float width=1.+.205*t;
                    float beam=exp2(-2.64*pow(abs(z-.6)/width,2))*(1-smoothstep(12,19,t));
                    headlights+=beam*smoothstep(.1,1.65,t)*float3(.64,.79,1.02)*(.21+.23*wet)/(1+.039*t*t);
                }
                if(x< -1.8&&x> -6){
                    float range=pow(abs(x+2.75)*.6,2)+pow(abs(z-.52)*1.73,2);
                    float3 red=float3(.166,.005,.003)*(src.w-4*lights);
                    float3 reverse=(lights&1)?float3(.135,.154,.175):0;
                    headlights+=exp2(-range)*(red+reverse)*(.18+.86*wet);
                }
            }
        }
        if(d<28){
            [loop]for(int foot=0;foot<16;foot++){
                float4 boot=feet[foot];
                if(boot.z<=0)break;
                float2 diff=i.p.xz-boot.xy;
                float sq=dot(diff,diff);
                carAO*=1-saturate(boot.w)*boot.z*(.62*exp2(-56*sq)+.182*exp2(-7*sq));
            }
        }
        col=(col+headlights*(.225+albedo*1.72)*(.56+.58*noise(i.p.xz*36)))*carAO;
    }
    if(family==ROAD&&wet>0&&mode.x==0&&probeMix.z>0&&d<92){
        float2 st=i.pos.xy*viewport.xy;
        float2 wobble=N.xz*float2(.095,.074)+(noise(i.p.xz*12)-.5)*.002;
        float3 pool=mirror.SampleLevel(linearClamp,float2(st.x,1-st.y)+wobble,0);
        float k=wet*(.22+.52*pow(1-nv,3))*(1-smoothstep(48,92,d));
        col=lerp(col,min(4,pool),k);
    }
    // Clamp before filtering the packed HDR reflection and bloom targets.
    // Isolated invalid values would otherwise spread through coarse mip levels.
    float3 rgb=atmosphere(col+emission,d,-v);
    rgb=max(rgb,0.);
    rgb=min(rgb,16.);
    return float4(rgb,alpha);
}
[earlydepthstencil] float4 WallPS(Out i):SV_TARGET{return shade(i,WALL,false);}
[earlydepthstencil] float4 ObjectPS(Out i):SV_TARGET{return shade(i,PROP,false);}
float4 StreetPS(Out i):SV_TARGET{return shade(i,ROAD,false);}
float4 StreetLitePS(Out i):SV_TARGET{return shade(i,ROAD,true);}
float4 PlantPS(Out i):SV_TARGET{return shade(i,PLANT,false);}

// Reconstruct a metric view-space position. Pick the nearest tangent on each axis
// to avoid generating false normals at silhouettes.
float3 positionAt(int2 p,bool ms){
    p=clamp(p,0,int2(viewport.zw)-1);
    float r=ms?depthMS.Load(p,0):depthSingle.Load(int3(p,0));
    float z=.065/(1-r*(1-.065/8200.));
    return float3(((float2(p)+.5)*viewport.xy*2-1)*mode.zw,1)*z;
}
float3 smallDelta(float3 a,float3 b){return dot(a,a)<dot(b,b)?a:b;}
float aoAt(int2 p,bool ms){
    float3 q=positionAt(p,ms);
    if(q.z>105)return 1;
    float3 x=smallDelta(positionAt(p+int2(1,0),ms)-q,q-positionAt(p-int2(1,0),ms));
    float3 y=smallDelta(positionAt(p+int2(0,1),ms)-q,q-positionAt(p-int2(0,1),ms));
    float3 n=cross(y,x);
    n*=rsqrt(max(1e-22,dot(n,n)));
    float a=hash(p)*6.283185;
    float2 w=float2(cos(a),sin(a));
    float radius=min(215.,viewport.w*.68/(mode.w*q.z));
    float occ=0;
    int taps=ms?22:10;
    [unroll]for(int i=0;i<taps;i++){
        float t=(i+.45)/taps;
        int2 b=int2(round(w*(1.65+radius*t*t)));
        float3 d=positionAt(p+b,ms)-q;
        float dist2=dot(d,d);
        occ+=saturate((dot(n,d)-.0028)*rsqrt(.00005+dist2)-.092)*saturate(1-dist2*.445);
        w=float2(-.737369*w.x-.67549*w.y,.67549*w.x-.737369*w.y);
    }
    return max(.24,1-occ*(2.508/taps)*(1-smoothstep(48,105,q.z)));
}
float Occlude(Screen s):SV_Target{return aoAt(int2(s.pos.xy),true);}
float OccludeSingle(Screen s):SV_Target{return aoAt(int2(s.pos.xy),false);}
// The half-resolution threshold is filtered over a mip pyramid so specular
// glints and lit windows produce continuous halos instead of isolated points.
float4 Bright(Screen frag):SV_Target{
    float2 uv=frag.uv,t=viewport.xy*.51;
    float3 c=image.SampleLevel(linearClamp,uv+t,0).rgb+image.SampleLevel(linearClamp,uv-t,0).rgb;
    c+=image.SampleLevel(linearClamp,uv+t*float2(1,-1),0).rgb+image.SampleLevel(linearClamp,uv+t*float2(-1,1),0).rgb;
    c*=.25;
    float peak=max(c.x,max(c.y,c.z));
    float knee=sun.w>1.5?.379:sun.w>.5?.62:1.14;
    return float4(min(c,8.)*smoothstep(.31*knee,2*knee,peak),1);
}
float3 haloAt(float2 st,float lod){
    float2 t=viewport.xy*exp2(lod)*.921;
    float3 c=glare.SampleLevel(linearClamp,st+t,lod)+glare.SampleLevel(linearClamp,st-t,lod);
    c+=glare.SampleLevel(linearClamp,st+t*float2(1,-1),lod)+glare.SampleLevel(linearClamp,st+t*float2(-1,1),lod);
    return c*.25;
}
float3 film(float3 x){
    x=max(0,x*.877);
    float3 y=saturate((x*(2.51*x+.031))/(x*(2.43*x+.59)+.14));
    return lerp(y,luma(y),.141*smoothstep(.65,1,luma(y)));
}
float4 Finish(Screen s):SV_Target{
    float2 t=viewport.xy,p=s.uv;
    float3 color=image.SampleLevel(linearClamp,p,0).rgb;
    float3 mid=film(color);
    float3 av=0;
    float oc=obscurance.SampleLevel(linearClamp,p,0)*4;
    [unroll]for(int i=0;i<8;i++){
        float a=i*PI*.25;
        float2 dir=float2(cos(a),sin(a));
        oc+=obscurance.SampleLevel(linearClamp,p+t*dir*1.32,0);
        if(i%2==0)av+=film(image.SampleLevel(linearClamp,p+t*dir,0).rgb);
    }
    float2 edge=2*p-1;
    float lod=clamp(log2(viewport.w/1080.),-.75,1.5);
    float3 bloom=haloAt(p,1+lod)*.371+haloAt(p,2.6+lod)*.326+haloAt(p,4.1+lod)*.187+haloAt(p,5.9+lod)*.116;
    float density=sun.w>1.5?.191:sun.w>.5?.134:.061;
    density+=probeMix.y>.5?.043:0;
    float3 expColor=color*pow(oc/12,1.12)*(1-.079*dot(edge,edge));
    float3 outColor=film(expColor+bloom*density);
    outColor+=clamp(mid-av*.25,-.091,.091)*.218;
    outColor=lerp(luma(outColor),outColor,sun.w>1.5?.957:.913);
    float dark=1-smoothstep(.02,.32,luma(outColor));
    outColor*=lerp(float3(1.032,1.01,.98),float3(.948,.994,1.041),dark);
    outColor=pow(saturate(outColor+.0018),1/2.2);
    return float4(outColor+(hash(s.pos.xy)-.5)*.0066,1);
}
