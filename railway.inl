// A manual throttle controls speed along the curved line. Freight and calls
// use the same track, acceleration and station stops without moving the player.
constexpr int loadSize=6;
constexpr F loadingTime=9.;
int oreLeft(){
 int n=0;for(int v:g.veins)n+=v;return n;
}
void setThrottle(int notch){
 if(!g.riding)return;
 g.throttle=clamp(notch,0,3);
 if(!g.throttle&&g.velocity>.5)cue(Brake);
}
void depart(int origin,bool board){
 g.rideFrom=origin;g.rideTime=0;g.railTick=0;g.velocity=0;
 g.riding=board;g.calling=!board;g.throttle=board?0:3;
 if(board){
  cancel();g.walkBlend=g.speed=0;g.pos=railPoint(g.trainT);
  g.say("In the cab. W to accelerate, S to slow down.");cue(CabDoor);
 }
}
void startRide(){
 if(g.underground||g.riding||g.calling||(g.pos-entrances[g.station]).len()>.36)return;
 depart(g.station,true);
}
void leaveCab(){
 if(!g.riding)return;
 if(g.velocity>.03||abs(g.trainT-g.station)>.0001){g.say("Stop at a platform to step off");return;}
 g.riding=false;g.throttle=0;g.pos=entrances[g.station];cue(CabDoor);
}
void usePlatform(int index){
 if(g.calling||g.riding){g.say("Line in use");return;}
 if(g.station==index){startRide();return;}
 depart(g.station,false);g.say("Train called to this station");
}
void freight(){
 if(g.riding||g.calling||g.underground){g.say("Line in use");return;}
 if(g.delivery){
  if((g.pos-entrances[0]).len()>2){g.say("Collect your iron at the forest platform");return;}
  g.iron+=g.delivery;g.say("Unloaded "+to_string(g.delivery)+" iron ore");g.delivery=0;cue(Pickup);return;
 }
 if(g.station!=0){depart(1,false);g.say("Returning empty train to forest");return;}
 if(!oreLeft()){g.say("Shaft depleted");return;}
 // Reserve a real load now, so it cannot also be mined by hand.
 int n=min(oreLeft(),loadSize);g.cargo=n;
 for(int i=2;i>=0;i--){int amount=min(n,g.veins[i]);g.veins[i]-=amount;n-=amount;}
 depart(0,false);g.freight=1;g.say("Freight dispatched to the iron shaft");cue(CabDoor);
}
void stepTrain(F dt){
 if(!g.riding&&!g.calling)return;
 if(g.freight==2){
  g.loading-=dt;
  if(g.loading<=0){g.loading=0;g.freight=3;depart(1,false);g.say("Iron loaded. Train returning.");}
  return;
 }
 F remain=abs((1-g.rideFrom)-g.trainT);
 F metres=railDirection(g.trainT).len();
 F goal=min(g.throttle*2.8,sqrt(2.*5.6*remain*metres));
 g.velocity+=clamp(goal-g.velocity,-7.8*dt,5.2*dt);
 F ds=min(remain*metres,g.velocity*dt);
 g.trainT+=ds/metres*(g.rideFrom?-1.:1.);
 g.rideTime+=ds;g.railTick+=ds;
 if(g.riding)g.pos=railPoint(g.trainT);
 if(g.railTick>=2.3){
  g.railTick-=2.3;
  if(!g.underground&&(g.riding||(g.pos-railPoint(g.trainT)).len()<17))cue(RailClack);
 }
 if(remain*metres-ds>.002)return;
 g.station=1-g.rideFrom;g.trainT=g.station;g.velocity=0;g.throttle=0;
 if(g.freight==1){g.freight=2;g.loading=loadingTime;g.say("Mine crew loading iron");return;}
 if(g.freight==3){
  g.delivery=g.cargo;g.cargo=g.freight=0;g.say("Iron ready at the forest platform");
 }else if(g.riding){
  g.pos=entrances[g.station];g.say(g.station?"Mine station. Click the shaft to descend.":"Forest station");
  kai.trail.clear();kai.refresh=0;kai.pos=g.pos+P{.65,.4};cue(Brake);
 }else g.say("Train at platform. Click to board.");
 g.riding=false;g.calling=false;
}
void mineVein(int i){
 if(!g.underground||i<0||i>=3)return;
 if(!g.veins[i]){g.say("This seam is exhausted");return;}
 queueAction(oreSites[i],SeamA-i);
}
