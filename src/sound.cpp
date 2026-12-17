#include "sound.hpp"
#pragma comment(lib,"winmm.lib")
namespace village {
namespace {
constexpr float tau=pi*2;
float sat(float v){return clamp(v,0.f,1.f);}
float bell(float x){x=sat(x);return 4*x*(1-x);}
float wave(float turns){return sinf(tau*turns);}
float noiseBand(float& y,float x,float k){return y+=(x-y)*k;}
}
float Sound::random(){
    seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;
    return int32_t(seed)*(1.f/2147483648.f);
}
float Sound::Wind::step(float x,float strength){
    noiseBand(low,x,.014f);noiseBand(mid,x,.075f);
    noiseBand(high,x,.34f);noiseBand(dc,low,.005f);
    return (low-dc)*.129f+(mid-low)*.027f+(high-mid)*.009f*strength;
}
void Sound::mix(const World& world,const Player& pl,bool audible,int16_t* out,int count){
    auto p=pl.p;
    const float rain=pl.weather==1?1.f:0.f;
    float field=sat((p.x-87)/82)*(pl.weather==0);
    float street=sat(1-(fabsf(p.z-7)-7)/89);
    float stride=pl.stride-lastStride;lastStride=pl.stride;
    if(stride<0||stride>3.5f){leg=0;impactAge=10;}
    else if(audible){
        leg+=stride*(pl.speed>2.1f?.54f:.64f);
        if(leg>=pi){
            leg-=pi;impactAge=0;leftFoot=!leftFoot;
            pitch=1+.114f*random();hit=(.404f+.036f*pl.speed)*(1+.122f*random());
            auto s=world.pixel(p);floor=world.foot(p)>world.ground(p)+.04f?1:(s.asphalt>135||s.path>120?0:2);
        }
    }
    if(!audible&&volume<.0001f){std::fill_n(out,count*2,int16_t(0));return;}
    motors.resize(world.fleet.size());
    vector<Engine*> sources;
    for(auto& car:world.fleet){
        auto& e=motors[car.id];
        V separation=car.center()-p;
        float d=separation.len();
        e.targetL=e.targetR=0;
        if(d<45&&world.live&&!car.hidden&&!car.parked()){
            V u=separation.unit();
            float pan=clamp(dot(u,-pl.forward().left()),-.94f,.94f);
            float facing=dot(u,pl.forward());
            float radial=dot(u,car.forward()*(car.reversing()?-car.speed:car.speed)-pl.velocity);
            float doppler=343.f/(343.f+radial);
            float gain=(.054f+.012f*float(car.model==2))*(1-d/45)/(1+d*.195f);
            gain*=.865f+.135f*facing;
            e.targetL=gain*sqrtf(.5f-.46f*pan);e.targetR=gain*sqrtf(.5f+.46f*pan);
            e.speed=clamp(car.speed*.137f,0.f,1.27f);
            float rpm=820.f+car.speed*153.f+42.f*sinf(4.97f*car.id);
            e.pitch=doppler*rpm/(30.f*hz);
        }
        if(e.left+e.right+e.targetL+e.targetR>.00004f)sources.push_back(&e);
    }
    for(int i=0;i<count;i++,cursor++){
        float t=float(cursor%(hz*1800))/hz;
        noiseBand(volume,audible?1.f:0.f,.003f);
        noiseBand(water,rain,.000124f);noiseBand(meadow,field,.00011f);
        noiseBand(evening,pl.seasonLight*.5f,.000122f);noiseBand(chime,street,.000088f);
        float gust=.76f+.15f*wave(.14f*t)+.16f*wave(.271f*t+1.57f)+.058f*wave(.94f*t);
        float wind=(.8f+.36f*meadow)*gust;
        float left=breeze[0].step(random(),1+meadow)*wind;
        float right=breeze[1].step(random(),1+meadow)*wind;
        float air=random(),lilt=wave(.732f*t+.14f*wave(.34f*t));
        float wash=noiseBand(knock,air,.12f)*water*(.027f+.017f*lilt);
        float rainGain=.0136f*water*(1+.12f*wave(.53f*t));
        left+=wash+random()*rainGain;right+=wash+random()*rainGain;
        if(pl.weather==2){left*=.57f;right*=.57f;}
        for(auto* e:sources){
            noiseBand(e->left,e->targetL,.00192f);noiseBand(e->right,e->targetR,.00192f);
            noiseBand(e->freq,e->pitch,.00069f);noiseBand(e->rubber,e->speed,.0015f);
            e->phase+=e->freq;if(e->phase>=1)e->phase-=1;
            float t=e->phase;
            float hum=.34f*wave(t)+.216f*wave(t*2)+.097f*wave(t*3)+.058f*wave(t*6);
            float a=random();
            float low=noiseBand(e->low,a,.021f),mid=noiseBand(e->mid,a,.143f);
            float roll=noiseBand(e->rush,a,.61f);
            float hiss=low*2.2f+mid*1.04f+(roll-mid)*(.29f+water*.92f);
            float signal=hum*(.54f+.35f*e->rubber)+hiss*e->rubber*(pl.weather==2?.64f:1.f);
            left+=e->left*signal;right+=e->right*signal;
        }
        if(water>.021f){
            // Independent short resonances from rain striking nearby hard surfaces.
            if(random()>.99826f){
                auto& d=taps[(nextTap++)%taps.size()];
                d.phase=0;d.frequency=(1822+1141*random())/hz;
                d.pan=.5f+.42f*random();d.gain=water*(.009f+.008f*random());
            }
            for(auto& d:taps)if(d.gain>.00006f){
                d.phase+=d.frequency;d.frequency*=1.00048f;
                float drop=d.gain*(wave(d.phase)+.68f*random());d.gain*=.9941f;
                left+=drop*d.pan;right+=drop*(1-d.pan);
            }
        }
        // Short frequency sweeps, with asymmetric calls across the stereo field.
        for(int k=0;k<2;k++){
            float now=fmodf(t+(k?3.19f:6.74f),k?10.926f:7.512f);
            if(now<1.127f){
                float n=floorf(now/.274f),a=now-n*.274f-.046f*fabsf(wave(n*.227f));
                if(a<=0||n>2.1f+(k?.99f:0.f))continue;
                float f=(k?2023:2710)+97*n+118*wave(.38f*n);
                float call=wave(a*(f+1725*a)+1.91f*wave(a*7.92f));
                float env=bell(a/(.109f+.038f*wave(.379f*n)));
                float g=env*env*call*.017f*(1-evening)*(.21f+.79f*meadow)*(1-water)*(pl.weather==2?.03f:1.f);
                left+=g*(k?1:.34f);right+=g*(k?.43f:1);
            }
        }
        // Pulsed cricket calls and the occasional decaying metal wind chime.
        if(evening>.015f&&pl.weather==0&&field>.5f){
            float chirp=bell(fmodf(t,.0428f)/.034f)*bell(fmodf(t,.915f)/.298f);
            float phase=float(cursor%hz)/hz;
            float high=chirp*wave(phase*3867+.34f*wave(phase*76))*evening*.009f;
            left+=high;right+=high*.46f;
            right+=(wave(3236*phase)+.42f*air)*evening*bell(fmodf(t,.328f)/.248f)*.0031f;
        }
        if(chime>.001f){
            float u=fmodf(t,13.59f),level=expf(-.46f*(u-5)*(u-5))*chime;
            float hum=(wave(103*u-u*u*2.38f)+.33f*wave(206*u-u*u*4.76f)+.18f*air)*.0076f*level;
            left+=hum*sat(1.46f-.171f*u);right+=hum*sat(.17f*u-.18f);
        }
        if(impactAge<.282f){
            float a=impactAge*pitch;impactAge+=1.f/hz;
            float filtered=noiseBand(shoe,air,.037f);
            float gritNoise=noiseBand(grit,air,.263f)-filtered;
            float heel=sat(a*140)*expf(-36*a);
            float toe=sat((a-.062f)*94)*expf(-21*max(0.f,a-.062f));
            float scrape=(heel*.32f+toe*.783f)*(.156f*gritNoise+.469f*filtered);
            float foot=heel*(wave(109*a-261*a*a)*.119f+filtered*.388f)+toe*wave(73*a)*.044f;
            if(floor==1)foot+=.078f*sat(321*a)*expf(-25*a)*(wave(a*162)+.438f*wave(a*256)+.231f*wave(a*387));
            if(floor==2)foot+=toe*.056f*(.5f+.5f*wave(a*61))*air;
            foot=hit*(foot+scrape*(floor==1?.5f:floor==2?1.28f:1));
            if(pl.weather==1)foot+=.041f*toe*gritNoise;
            if(pl.weather==2)foot=.63f*foot+.053f*(heel+toe)*gritNoise;
            left+=foot*(leftFoot?1.f:.674f);right+=foot*(leftFoot?.674f:1.f);
        }
        out[2*i]=int16_t(clamp(left*volume*1.78f,-.96f,.96f)*29800);
        out[2*i+1]=int16_t(clamp(right*volume*1.78f,-.96f,.96f)*29800);
    }
}
bool Sound::start(){
    WAVEFORMATEX fmt{WAVE_FORMAT_PCM,2,hz,hz*4,4,16,0};
    if(waveOutOpen(&device,WAVE_MAPPER,&fmt,0,0,CALLBACK_NULL)!=MMSYSERR_NOERROR){device=nullptr;return false;}
    for(auto& q:queue){
        auto& h=q.header;
        h.lpData=(char*)q.samples;h.dwBufferLength=sizeof(q.samples);
        if(waveOutPrepareHeader(device,&h,sizeof(h))!=MMSYSERR_NOERROR){close();return false;}
    }
    return true;
}
void Sound::stream(const World& w,const Player& p,bool on){
    if(!device)return;
    for(int n=0;n<5;n++){
        auto& q=queue[next];
        if(q.header.dwFlags&WHDR_INQUEUE)break;
        mix(w,p,on,q.samples,chunk);
        if(waveOutWrite(device,&q.header,sizeof(q.header))!=MMSYSERR_NOERROR){close();return;}
        next=(next+1)%5;
    }
}
void Sound::close(){
    if(!device)return;
    waveOutReset(device);
    for(auto& q:queue)if(q.header.dwFlags&WHDR_PREPARED)waveOutUnprepareHeader(device,&q.header,sizeof(q.header));
    waveOutClose(device);device=nullptr;
}
}
