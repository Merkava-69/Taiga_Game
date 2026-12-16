// A short bank of unique takes. The audio thread only reads and mixes PCM.
enum Cue {Step,TimberStep,GravelStep,Pickup,Chop,RockHit,BuildHit,CraftDone,TestTone,RailClack,Splash,Brake,CabDoor,Crack,Engine,Kindling,CueCount};
bool soundOn=true;
constexpr int soundRate=44100,takes=5;
vector<int16_t> pcm(Cue kind,int take=0){
 constexpr int ms[]={365,300,360,235,560,685,430,400,340,488,450,920,480,810,720,990};
 int n=soundRate*ms[kind]/1000;
 vector<int16_t> data(n);
 uint32_t seed=0x8465a71u+kind*71579+take*34991;
 auto random=[&](){seed=seed*1664525u+1013904223u;return F(seed>>8)/16777216.;};
 F pitch=.925+.15*random(),bass=0,mid=0,top=0,grit=0,grain=0,phase=0,warp=0;
 for(int i=0;i<n;i++){
  F t=F(i)/soundRate,noise=2*random()-1;
  bass+=.029*(noise-bass);mid+=.155*(noise-mid);top+=.55*(noise-top);
  F body=mid-bass,air=top-mid,dust=noise-top;
  auto tone=[&](F hz,F decay,F delay=0.){F s=t-delay;return s<0?0.:sin(tau*hz*pitch*s)*exp(-s*decay);};
  auto bump=[&](F pos,F span){F x=(t-pos)/span;return exp(-x*x);};
  // Fractures excite a damped random resonator. Their density falls as the boot lifts.
  if(random()<(kind==Step?.015:.005)){
   grit=random();warp=.11+.53*random();
  }
  phase+=warp;grain=grain*.81+grit*sin(phase)*.19;grit*=.973;
  F v=0;
  switch(kind){
   case Step:{
    F press=.78*bump(.033,.035)+.64*bump(.098,.058)+.36*bump(.181,.058);
    F scuff=bump(.234+.012*take,.05);
    v=(.55*body+.25*air+.48*grain+.17*dust*grit)*press+.14*air*scuff
     +.36*tone(87,31)+.48*bass*bump(.029,.035)+.14*tone(148,40,.012);
    break;}
   case TimberStep:
    v=.41*tone(103,23)+.26*tone(181,27)+.16*tone(401,42)+.64*body*exp(-41*t)
     +.17*tone(132,31,.076)+.12*air*bump(.092,.014);break;
   case GravelStep:
    v=.35*tone(112,32)+.68*body*exp(-18*t)+(.49*air+.52*grain+.32*dust)*grit*bump(.092,.1);break;
   case Chop:
    v=.57*tone(137,25)+.31*tone(314,22)+.23*tone(596,39)+.11*tone(1192,62)
     +(1.1*body+.75*air+.51*dust)*exp(-56*t)+(.43*grain+.3*air)*bump(.049,.033)
     +.22*body*bump(.122,.052)+.09*tone(178,12,.099);break;
   case RockHit:
    v=.42*tone(233,24)+.26*tone(871,17)+.16*tone(2172,9)+.08*tone(3220,13)
     +.07*tone(2161,8)+.68*noise*exp(-78*t)+.41*grain*bump(.124,.089)
     +.07*tone(1170,20,.16)+.09*air*bump(.24,.1);break;
   case BuildHit:
    v=.42*tone(176,23)+.22*tone(374,33)+.17*tone(820,35)+.49*noise*exp(-53*t)+.12*tone(214,31,.055);break;
   case RailClack:
    for(F s:{0.,.096}){
     if(t>=s)v+=(s?.65:1.)*(.47*tone(76,24,s)+.23*tone(379,35,s)+.1*tone(1204,13,s)+.53*body*exp(-27*(t-s)));
    }
    v+=.28*bass*bump(.16,.19);break;
   case Brake:
    v=.44*air*bump(.25,.23)+.36*body*bump(.195,.23)+.067*sin(10400*t+4*sin(38*t))*bump(.21,.18)
      +.19*tone(61,18,.13);break;
   case CabDoor:
    v=.54*tone(91,18)+.19*tone(429,29)+.33*noise*exp(-33*t)+.24*tone(199,28,.109)+.17*air*bump(.11,.017);break;
   case Engine:
    v=(.18*bass+.045*sin(tau*52*t)+.022*sin(tau*104*t)+.057*body)*(.69+.31*cos(tau*8*t))*bump(.331,.243);break;
   case Kindling:
    v=(.044*bass+.018*body+.011*air+.021*grain)*bump(.471,.37)
     +(.081*noise+.13*grain)*bump(.18+.082*take,.006)+.038*air*bump(.69,.03);break;
   case Crack:
    v=(.48*grain+.52*air)*bump(.13,.094)+(.41*body+.27*grain)*bump(.27,.13)
     +.42*tone(72,14,.38)+.44*bass*bump(.51,.16)+.18*air*bump(.56,.11);break;
   case Pickup:case CraftDone:
    v=.21*tone(230,33)+.36*body*bump(.053,.053)+.19*grain*bump(.098,.064)
      +(kind==CraftDone?.18*tone(1110,11,.09):.1*tone(515,30,.061));break;
   case Splash:
    v=(.48*air+.45*body)*bump(.15,.145)+.12*sin(tau*(403*t+1320*t*t))*bump(.129,.038)+.17*grain*bump(.21,.11);break;
   case TestTone:v=.51*sin(tau*660*t)*min(1.,t*40);break;
   default:break;
  }
  F env=min(1.,i/42.)*min(1.,(n-i)/1250.);
  data[i]=int16_t(tanh(v*1.36)*env*23500.);
 }
 return data;
}
F masterGain=1,stepGain=1,worldGain=1;
struct Voice {int clip;size_t cursor=0;F gain=1;};
struct SoundMix {
 array<vector<int16_t>,CueCount*takes> clips;
 array<int,CueCount> next{};
 vector<Voice> voices;
 SoundMix(){for(int i=0;i<CueCount;i++)for(int j=0;j<takes;j++)clips[i*takes+j]=pcm(Cue(i),j);}
 void add(Cue c){
  if(voices.size()>=24)voices.erase(voices.begin());
  int id=c*takes+next[c];next[c]=(next[c]+3)%takes;
  voices.push_back({id,0,masterGain*(c<=GravelStep?stepGain:c==TestTone?1.:worldGain)});
 }
 bool fill(int16_t* out,size_t n){
  bool active=!voices.empty();
  for(size_t j=0;j<n;j++){
   int sum=0;
   for(auto& v:voices){const auto& c=clips[v.clip];if(v.cursor<c.size())sum+=int(c[v.cursor++]*v.gain);}
   out[j]=int16_t(clamp(sum,-32760,32760));
  }
  voices.erase(remove_if(voices.begin(),voices.end(),[&](Voice v){return v.cursor>=clips[v.clip].size();}),voices.end());
  return active;
 }
};
bool previewSound(){
 SoundMix mix;vector<int16_t> samples;
 auto play=[&](Cue c,int ms){
  auto at=samples.size();mix.add(c);samples.resize(at+ms*soundRate/1000);mix.fill(samples.data()+at,samples.size()-at);
 };
 for(int i=0;i<6;i++)play(Step,i==5?680:362);
 play(TimberStep,376);play(TimberStep,635);play(Chop,610);play(Chop,210);play(Crack,1050);
 play(GravelStep,320);play(GravelStep,500);play(RockHit,630);play(RockHit,820);
 play(CabDoor,550);for(int i=0;i<6;i++)play(RailClack,460-36*i);play(Brake,950);
 ofstream f("Sound-Preview.wav",ios::binary);
 auto put=[&](unsigned n,int bytes=4){f.write(reinterpret_cast<char*>(&n),bytes);};
 unsigned bytes=unsigned(samples.size()*2);
 f.write("RIFF",4);put(36+bytes);f.write("WAVEfmt ",8);put(16);put(1,2);put(1,2);
 put(soundRate);put(soundRate*2);put(2,2);put(16,2);f.write("data",4);put(bytes);
 f.write((char*)samples.data(),bytes);f.close();return bool(f);
}
