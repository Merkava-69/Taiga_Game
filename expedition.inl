// Persistent preferences are indexed in the same order as the settings widgets.
enum Preference {
 Snow,Frost,Sight,Ember,Glint,Metabolism,Chill,Autonomy,Scarcity,Steps,ZoomStep,
 Master,Effects,Sound,Camera,Alerts,Reverse,CancelRight,Shortcuts,Contrast,LargeText,
 Still,ShowHints,FireTime,Thirst,CountPrefs
};
using Preferences=array<int,CountPrefs>;
constexpr Preferences defaults={55,55,65,75,100,50,50,50,50,75,50,
 85,85,100,54,100,0,100,100,0,0,0,100,50,50};
Preferences prefs=defaults,draft=defaults;
bool segmentClear(P a,P b);
vector<P> route(P from,P to);
struct TrailDog {
 vector<P> trail;
 F refresh=0,velocity=0;
 P pos={-1.84,1.18};
 F yaw=51,phase=0,pace=0,fed=0;
 void step(F dt){
  fed=max(0.,fed-dt);
  if(g.underground||g.riding)return;
  refresh-=dt;
  if(!valid(pos)){pos=g.pos;trail.clear();}
  F gap=(g.pos-pos).len(),follow=2.45-prefs[Autonomy]*.015;
  if(gap>follow&&refresh<=0){
   trail=route(pos,g.pos);refresh=.47;
  }
  if(gap<=follow)trail.clear();
  // Step aside if the survivor's current path crosses Kai's resting spot.
  P lead=g.pos+facing(g.angle)*min(.81,g.speed*.24);
  if((pos-lead).len()<1.05||gap<.89){
   P away=pos-lead;
   if(away.len()<.01)away=across(facing(g.angle));
   away=away*(1./away.len());
   for(F angle:{0.,.79,-.79,1.57,-1.57}){
    P safe=lead+(away*cos(angle)+across(away)*sin(angle))*1.37;
    if((safe-g.pos).len()>1.08&&segmentClear(pos,safe)){
     trail={safe};refresh=.13;break;
    }
   }
  }
  bool yield=!trail.empty()&&gap<=follow;
  while(!trail.empty()&&(trail.front()-pos).len()<.002)trail.erase(trail.begin());
  P d=(trail.empty()?g.pos:trail.front())-pos;
  F distance=d.len();
  F desired=trail.empty()?0.:clamp((gap-follow)*3.5,0.,6.2);
  if(yield)desired=min(3.35,distance*6);
  if(distance>.015){
   F error=remainder(atan2(d.x,d.z)*360/tau-yaw,360.);
   yaw+=error*(1-exp(-dt*(trail.empty()?4.5:11.)));
   desired*=1.-ease((abs(error)-18.)/91.);
  }
  velocity=accelerate(velocity,desired,dt,10.4,15.);
  if(velocity>.001&&distance>.001&&(yield||gap>follow*.92)){
   F stride=min(distance,velocity*dt);
   P next=pos+d*(stride/distance);
   if(segmentClear(pos,next)){phase+=tau*stride/gaitCycle(2,velocity);pos=next;}
   else{velocity=0;trail.clear();}
  }else if(gap<=follow*.92||distance<=.001)velocity=0;
  pace+=(velocity/5.-pace)*(1-exp(-dt*13));
 }
} kai;
int challenge=0;
F exposure(){return challenge==1?1.42:1.;}
F cameraDistance(){return 6+prefs[Camera]*.10;}
int yieldAmount(int amount){return prefs[Scarcity]<25?amount+1:prefs[Scarcity]>75?max(1,amount-1):amount;}
