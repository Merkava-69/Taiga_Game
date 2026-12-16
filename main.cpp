#define NOMINMAX
#ifndef TAIGA_LOGIC_TEST
#include <windows.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <gdiplus.h>
#include <filesystem>
#include <mmsystem.h>
#include <GL/gl.h>
#include <GL/glu.h>
#endif
#include <array>
#include <queue>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <thread>
#include <mutex>
#include <atomic>
#include <algorithm>
#include <cmath>
#include <vector>
#include <random>
#include <string>
#include <fstream>
#include <chrono>
using namespace std;
using F=double;
constexpr F tau=6.283185307;
struct P {
 F x=0,z=0;
 P operator+(P b)const{return {x+b.x,z+b.z};}
 P operator-(P b)const{return {x-b.x,z-b.z};}
 P operator*(F k)const{return {x*k,z*k};}
 F len()const{return hypot(x,z);}
};
F river(F z){return 8+3*sin(.22*z)+1.4*cos(.34*z);}
F bank(P p){return abs(p.x-river(p.z))-1.95;}
F height(P p){
 F f=clamp(bank(p)*.67,0.,1.);f=f*f*(3-2*f);
 return -.32+f*(.44+.14*sin(.47*p.x+.22*p.z)+.08*cos(.89*p.z)+.06*sin(p.x*1.32)+.058*sin(2*p.x+.7*p.z)*sin(1.83*p.z)+.019*cos(4*p.z+p.x*3)
 +min(49.,max(0.,p.len()-9))*(.065+.05*sin(.27*p.x)*cos(.36*p.z)));
}
mt19937 rng;
F rnd(F a=0,F b=1){return a+(b-a)*generate_canonical<F,32>(rng);}
constexpr F mapEdge=78, stormStart=220, stormEnd=317, dawn=360, day=430;
enum Kind {Tree,Stone,Berries,Wood,Cache,Iron,Gold,Gem};
enum Work {Nothing,Gather,Construct,Recipe,Refill,Extract};
enum Intent {MoveOnly=-1,BuildIntent=-2,RefillIntent=-3,BoardIntent=-4,DescendIntent=-5,AscendIntent=-6,PoolIntent=-7,ForestPlatform=-8,MinePlatform=-9,SeamA=-10,SeamB=-11,SeamC=-12,CollectOre=-13};
struct Item {P p;Kind kind;F size;bool gone=false;};
vector<Item> items;
struct Print {P pos; F yaw; int side;};
vector<Print> prints;
struct Plant {P pos;bool locked=false;};
#include "audio.inl"
constexpr F bridgeZ=6,bridgeHalf=4.6,bridgeWidth=1.17;
constexpr P railA{-9,-9},railB{-33,-32},railControl{-14,-30},shaft{-36.4,-35.4};
constexpr P entrances[2]={{-9.05,-6.7},{-33.1,-29.7}};
constexpr P liftDown{-.2,5.5},pool{2.45,-5.05},poolShore{.72,-3.62};
constexpr P oreSites[]={{-3.33,-5.6},{3.64,-.94},{-3.25,1.69}};
constexpr P leanTo{-3.12,-2.59};
F bridgeX(){return river(bridgeZ);}
bool deck(P p){return abs(p.x-bridgeX())<=bridgeHalf&&abs(p.z-bridgeZ)<=bridgeWidth;}
bool dry(P p){return bank(p)>=.08||deck(p);}
F bridgeHeight(F x){
 F off=abs(x-bridgeX());F e=clamp((off-2.30)/(bridgeHalf-2.3),0.,1.);
 P endpoint{bridgeX()+(x>=bridgeX()?bridgeHalf:-bridgeHalf),bridgeZ};
 return .32*(1-e)+height(endpoint)*e;
}
P railPoint(F t){F a=1-t;return railA*(a*a)+railControl*(2*a*t)+railB*(t*t);}
P railDirection(F t){return (railControl-railA)*(2*(1-t))+(railB-railControl)*(2*t);}
struct Animal {P home,pos,goal;F yaw,phase=0,blend=0,wait=0;int kind=0;F speed=0;};
vector<Animal> wildlife;
struct Game {
 P pos,home,fire,pan,pathTarget,workAt,effectAt;
 vector<P> path;
 size_t pathIndex=0;
 F life=100,hunger=85,water=83,heat=85,time=0,fuel=0,zoom=9,angle=-29,walk=0,walkBlend=0,speed=0,notice=0;
 F trainT=0,rideTime=0,railTick=0,fade=0;
 int station=0,rideFrom=0,throttle=0,freight=0,cargo=0,delivery=0;
 array<int,3> veins{12,12,12};
 F velocity=0,loading=0,heading=0,viewGoal=0;
 bool oldSite=false;
 int falling=-1;F drop=0,fallYaw=0;
 P camp()const{return oldSite?P{3.7,2.98}:leanTo;}
 bool inHut(P p)const{return !underground&&abs(p.x-camp().x)<1.56&&abs(p.z-camp().z)<1.09;}
 bool onBoards(P p)const{
  if(underground)return false;
  if(inHut(p)||deck(p)||(stage&&abs(p.x-home.x)<2&&abs(p.z-home.z)<1.65))return true;
  for(P q:entrances)if(abs(p.x-q.x)<1.38&&abs(p.z-q.z)<1.04)return true;
  return false;
 }
 bool riding=false,calling=false,underground=false;
 Plant plant[2];
 bool sprint=false;
 F run=0,turnFrom=0,turnTo=0,effectY=0;
 F workTime=0,workDuration=0,effect=0,reveal=1;
 int logs=0,rocks=0,food=1,flask=0,iron=0,goldOre=0,gems=0,stage=0,pending=MoveOnly,workId=0,effectColor=0xffffff;
 bool cabin=false,paused=false,won=false,moving=false,returnedAtDawn=false;
 array<bool,3> crafted{};
 Work work=Nothing;
 string msg;
 void say(string s){msg=s;notice=2.7;}
 F clock()const{return fmod(time,day);}
 bool over()const{return life<=0||won;}
 bool beneath()const{return !underground&&stage>=2&&abs(pos.x-home.x)<1.84&&abs(pos.z-home.z)<1.44;}
 bool sheltered()const{return cabin&&beneath();}
 bool warm()const{return !underground&&fuel>0&&(pos-fire).len()<3.5;}
 bool storm()const{return !underground&&clock()>=stormStart&&clock()<stormEnd;}
}g;
F worldFloor(P p){
 if(g.underground)return 0;
 if(deck(p))return bridgeHeight(p.x);
 if(g.inHut(p))return height(g.camp())+.26;
 if(g.stage&&abs(p.x-g.home.x)<2&&abs(p.z-g.home.z)<1.65)return height(g.home)+.28;
 for(P q:entrances)if(abs(p.x-q.x)<1.38&&abs(p.z-q.z)<1.04)return height(q)+.15;
 return height(p);
}
bool inPool(P p){F x=(p.x-pool.x)/2.25,z=(p.z-pool.z)/1.72;return x*x+z*z<1.;}
bool inCave(P p){return abs(p.x)<7.2&&p.z>-8.4&&p.z<6.6&&!inPool(p);}
bool nearRail(P p,F r){
 if((p-shaft).len()<4.3||(p-entrances[0]).len()<2.3||(p-entrances[1]).len()<2.3)return true;
 for(int i=0;i<=30;i++)if((p-railPoint(i/30.)).len()<r)return true;
 return false;
}
bool inMap(P p){return max(abs(p.x),abs(p.z))<=mapEdge;}
#include "tree_index.inl"
void reset(){
 g=Game{};prints.clear();items.clear();wildlife.clear();rng.seed(204);
 for(int i=0;i<12;i++){
  static const P sites[]={{-7,8},{4,11},{18,13},{-19,6},{-22,-19},{31,4},{-32,23},{33,-23},{-43,-16},{51,38},{-56,36},{-38,-43}};
  P p=sites[i];wildlife.push_back({p,p,p,10.+i*53.,0,0,1.2+.25*i,i%2});
 }
 items={{{-2,-1},Wood,1},{{2,1},Stone,1},{{-3,2},Berries,1},{{3,-3},Wood,1},
 {{-5,-4},Tree,1.15},{{1,-6},Tree,.94},{{-5,3},Stone,.88},{{-10,3},Iron,1.20},
 {{-12,10},Cache,1},{{18,-14},Cache,1},{{-31,-16},Iron,1.14},{{25,-7},Iron,1.06},
 {{-28,25},Gold,1.30},{{31,18},Gold,1.25},{{-57,46},Gold,1.3},{{52,-38},Gold,1.2},
 {{-58,-50},Gem,1.37},{{56,48},Gem,1.40},{{40,-59},Gem,1.19},{{-53,-50},Cache,1.12},
 {{42,38},Cache,1.12},{{-39,36},Iron,1.24},{{54,23},Iron,1.24},{{46,-30},Iron,1.2},
 {{-70,6},Cache,1.18},{{19,62},Cache,1.18}};
 for(int i=0;i<6200;i++){
  P p{rnd(-81,81),rnd(-81,81)};
  if(p.len()<6.5||bank(p)<.45||nearRail(p,1.75)
    ||(abs(p.z-bridgeZ)<2.25&&abs(p.x-bridgeX())<bridgeHalf+2.2))continue;
  F r=rnd();Kind k=r<.69?Tree:r<.835?Stone:r<.925?Berries:Wood;
  if(k==Tree&&sin(.37*p.x)*cos(.3*p.z)<-.53)continue;
  bool clear=true;
  for(const auto& a:items){F x=p.x-a.p.x,z=p.z-a.p.z,space=k==Tree&&a.kind==Tree?2.3:1.7;
   if(x*x+z*z<space*space){clear=false;break;}}
  if(clear)items.push_back({p,k,rnd(.68,1.34)});
 }
 forest::rebuild();
}
bool valid(P p){
 if(g.underground){
  for(P q:oreSites)if((p-q).len()<.64)return false;
  return inCave(p);
 }
 if(!inMap(p)||!dry(p))return false;
 P hut=p-g.camp();
 if((abs(hut.x)<1.98&&abs(hut.z+1.07)<.25)||
    (abs(abs(hut.x)-1.69)<.22&&abs(hut.z)<1.22))return false;
 if(g.stage>=2){
  P d=p-g.home;F x=abs(d.x);
  if((x>1.71&&x<2.19&&abs(d.z)<1.9)||(x<2.17&&abs(d.z+1.63)<.24)
    ||(x>.47&&x<2.17&&abs(d.z-1.61)<.24))return false;
 }
 return forest::clear(p,p);
}
#include "motion.inl"
#include "expedition.inl"
// Continuous slab and circle tests prevent a smoothed route from clipping
// a corner that fell between two of the original terrain samples.
bool segmentClear(P a,P b){
 P d=b-a;
 auto boxCrossed=[&](P c,F w,F h){
  F lo=0,hi=1;
  auto slab=[&](F start,F velocity,F radius){
   if(abs(velocity)<1e-10)return abs(start)<radius;
   F first=(-radius-start)/velocity,last=(radius-start)/velocity;
   if(first>last)swap(first,last);
   lo=max(lo,first);hi=min(hi,last);return lo<hi;
  };
  return slab(a.x-c.x,d.x,w)&&slab(a.z-c.z,d.z,h);
 };
 if(!g.underground){
  if(boxCrossed(g.camp()+P{0,-1.07},1.98,.25))return false;
  for(F side:{-1.,1.})if(boxCrossed(g.camp()+P{1.69*side,0},.22,1.22))return false;
  if(g.stage>=2){
   if(boxCrossed(g.home+P{0,-1.63},2.17,.24))return false;
   for(F side:{-1.,1.})if(boxCrossed(g.home+P{1.95*side,0},.24,1.9)||
     boxCrossed(g.home+P{1.32*side,1.61},.85,.24))return false;
  }
  if(!forest::clear(a,b))return false;
 }
 int n=max(1,int(ceil(d.len()/.16)));
 for(int i=1;i<=n;i++){
  P p=a+d*(F(i)/n);
  if(g.underground?!valid(p):(!inMap(p)||!dry(p)))return false;
 }
 return true;
}
P approach(P target,F range){
 if(abs((target-g.pos).len()-range)<.054)return g.pos;
 P delta=g.pos-target;P best=target;F cost=1e9,heading=atan2(delta.z,delta.x);
 for(int i=0;i<16;i++){F t=heading+i*tau/16;P p=target+P{cos(t),sin(t)}*range;
  if(valid(p)){F d=(g.pos-p).len();if(d<cost){cost=d;best=p;}}}
 return best;
}
vector<P> route(P from,P to){
 if(segmentClear(from,to))return {to};
 constexpr int N=157;
 auto coord=[=](int a){return P{F(a%N)-78,F(a/N)-78};};
 auto index=[=](P p){return (clamp(int(lround(p.z))+78,0,N-1))*N+clamp(int(lround(p.x))+78,0,N-1);};
 vector<int> parent(N*N,-1);vector<float> costs(N*N,1e9f);
 vector<signed char> pass(N*N,-1);
 auto open=[&](int i){if(pass[i]<0)pass[i]=valid(coord(i));return pass[i]!=0;};
 auto closest=[&](P p,bool start){
  int center=index(p),bx=center%N,bz=center/N,best=-1;F dist=1e9;
  for(int z=max(0,bz-3);z<=min(N-1,bz+3);z++)for(int x=max(0,bx-3);x<=min(N-1,bx+3);x++){
   int i=z*N+x;F d=(p-coord(i)).len();if(d<dist&&open(i)&&
    (start?segmentClear(p,coord(i)):segmentClear(coord(i),p))){dist=d;best=i;}}
  return best;
 };
 int a=closest(from,true),b=closest(to,false);if(a<0||b<0)return {};
 using Pair=pair<F,int>;priority_queue<Pair,vector<Pair>,greater<Pair>> q;
 costs[a]=0;parent[a]=a;q.push({(coord(a)-to).len(),a});
 for(int tried=0;!q.empty()&&tried<15000;tried++){
  auto [f,id]=q.top();q.pop();P at=coord(id);
  if(f>costs[id]+(at-to).len()+.001)continue;
  if(id==b)break;
  for(int dz=-1;dz<=1;dz++)for(int dx=-1;dx<=1;dx++){
   int x=id%N+dx,z=id/N+dz,j=z*N+x;
   if((!dx&&!dz)||x<0||x>=N||z<0||z>=N||!open(j))continue;
   F c=costs[id]+(dx&&dz?1.414214f:1.f);if(c>=costs[j]||!segmentClear(at,coord(j)))continue;
   costs[j]=float(c);parent[j]=id;q.push({c+(coord(j)-to).len(),j});
  }
 }
 if(parent[b]<0)return {};
 vector<P> raw{to};for(int j=b;;j=parent[j]){raw.push_back(coord(j));if(j==a)break;}
 reverse(raw.begin(),raw.end());
 vector<P> result;P p=from;
 for(size_t i=0;i<raw.size();){size_t j=i+1;while(j<raw.size()&&segmentClear(p,raw[j]))j++;
  p=raw[j-1];result.push_back(p);i=j;}
 return result;
}
void cancel(){g.path.clear();g.pathIndex=0;g.speed=0;g.pending=MoveOnly;g.work=Nothing;g.workTime=0;}
bool oresBlocked(int id){return (items[id].kind==Gold||items[id].kind==Gem)&&!g.crafted[0];}
P waterApproach(P target){
 F side=g.pos.x>=river(g.pos.z)?1.:-1.;
 F best=1e9;P dest=target;
 for(int j=-6;j<=6;j++){
  F z=target.z+j*.18;
  for(F k:{side,-side}){
   P p{river(z)+k*2.18,z};
   if(!valid(p)||deck(p)||bank(p)<.08)continue;
   F cost=(p-g.pos).len()+(p-target).len()*.8+(k!=side?35:0);
   if(cost<best){best=cost;dest=p;}
  }
 }
 return dest;
}
bool canPlace(P p){
 if(abs(p.x-g.camp().x)<4.1&&abs(p.z-g.camp().z)<3.39)return false;
 if(g.underground||max(abs(p.x),abs(p.z))>mapEdge-3||nearRail(p,3.4)||(abs(p.z-bridgeZ)<4&&abs(p.x-bridgeX())<bridgeHalf+3))return false;
 for(F x:{-2.3,0.,2.3})for(F z:{-2.,0.,2.})if(bank(p+P{x,z})<.65)return false;
 if(g.fuel>0&&(p-g.fire).len()<3.15)return false;
 for(const auto& a:items)if(!a.gone&&a.kind!=Tree&&abs(a.p.x-p.x)<2.4&&abs(a.p.z-p.z)<1.95)return false;
 return true;
}
int woodCost(){return g.stage<2?3:2;}
int stoneCost(){return g.stage<2?2:0;}
const char* stageName(){return g.stage==0?"Foundation":g.stage==1?"Walls":g.stage==2?"Roof":"Cabin complete";}
const char* recipeNames[]={"Iron pickaxe","Trail lantern","Reinforced pick"};
const char* recipeCosts[]={"3 iron + 2 wood","2 gold + 2 wood","2 diamond + 2 iron + 1 wood"};
bool canCraft(int r){
 if(g.crafted[r])return false;
 if(r==0)return g.iron>=3&&g.logs>=2;
 if(r==1)return g.goldOre>=2&&g.logs>=2;
 return g.gems>=2&&g.iron>=2&&g.logs>=1&&g.crafted[0];
}
void begin(Work w,int id,P p,F time){
 cancel();g.work=w;g.workId=id;g.workAt=p;g.workDuration=time;
 P d=p-g.pos;
 g.turnFrom=g.angle;g.turnTo=g.angle;
 if(d.len()>.05)g.turnTo+=remainder(atan2(d.x,d.z)*360/tau-g.angle,360.);
}
void immediate(int action){
 switch(action){
 case 0:if(g.food>0){g.food--;g.hunger=min(100.,g.hunger+38);g.say("Ate a ration");}else g.say("Find red berries");break;
 case 1:if(g.flask>0){g.flask--;g.water=min(100.,g.water+48);g.say("Drank water");}else g.say("Click the river to fill your flask");break;
 case 2:{
  if(g.fuel>0&&!g.warm()){g.say("Return to your burning fire");break;}
  int cost=g.fuel>0?1:2;
  if(g.logs<cost){g.say("Need "+to_string(cost)+" wood");break;}
  if(g.fuel<=0){if(g.underground||bank(g.pos)<.8||g.beneath()||g.inHut(g.pos)||deck(g.pos)){g.say("Light a fire outside on dry ground");break;}g.fire=g.pos;}
  g.logs-=cost;g.fuel+=30+prefs[FireTime]*.6;g.say("Campfire lit");cue(BuildHit);break;}
 }
}
void queueAction(P p,int goal){
 cancel();g.pending=goal;g.pathTarget=p;P to=p;
 if(goal>=0){if(oresBlocked(goal)){g.say("Craft an iron pickaxe first");cancel();return;}auto& a=items[goal];
  F distance=a.kind==Tree?1.17+.106*a.size:a.kind>=Iron?.96+.353*a.size:a.kind==Stone?.66+.43*a.size:a.kind==Cache?.98:.746;
  to=approach(p,distance);}
 if(goal<=SeamA&&goal>=SeamC)to=approach(p,1.32);
 if(goal==RefillIntent)to=waterApproach(p);
 if(goal==PoolIntent)to=poolShore;
 if(goal==DescendIntent)to=shaft+P{0,1.36};
 if(goal==AscendIntent)to=liftDown+P{0,-.95};
 if(goal==BoardIntent||goal==ForestPlatform||goal==MinePlatform)to=entrances[goal==BoardIntent?g.station:goal==MinePlatform];
 if(goal==BuildIntent){
  if(g.stage>=3){g.say("Cabin is complete");cancel();return;}
  if(g.logs<woodCost()||g.rocks<stoneCost()){g.say("Need "+to_string(woodCost())+" wood + "+to_string(stoneCost())+" stone");cancel();return;}
  if(g.stage==0&&!canPlace(p)){g.say("Choose a clear, dry patch away from fire");cancel();return;}
  P door=p+P{0,1.15};to=valid(door)?door:approach(p,2.3);
 }
 if(goal==MoveOnly&&!valid(to)){g.say("That spot is blocked");cancel();return;}
 if(!valid(to)|| (g.path=route(g.pos,to)).empty()){g.say("Can't find a route");cancel();}
}
bool isStrike(){return g.work==Extract||g.work==Construct||(g.work==Gather&&(items[g.workId].kind==Tree||items[g.workId].kind>=Iron));}
#include "interaction.inl"
void impact(P p,int tint,Cue c){g.effectY=worldFloor(p)+.17;g.effectAt=p;g.effectColor=tint;g.effect=.42;cue(c);}
void finishWork(){
 auto w=g.work;int id=g.workId;P p=g.workAt;g.work=Nothing;
 if(w==Extract&&g.underground&&id>=0&&id<3){
  int amount=min(g.veins[id],g.crafted[0]?4:2);
  g.iron+=amount;g.veins[id]-=amount;
  g.say("+"+to_string(amount)+" iron ore");cue(Pickup);
 }
 if(w==Gather){
  auto& a=items[id];if(a.gone||oresBlocked(id))return;a.gone=true;
  switch(a.kind){
   case Tree:
    g.falling=id;g.drop=0;g.fallYaw=g.angle;
    g.logs+=yieldAmount(3);g.say("+"+to_string(yieldAmount(3))+" wood");break;
   case Stone:g.rocks+=yieldAmount(2);g.say("+"+to_string(yieldAmount(2))+" stone");break;
   case Berries:g.food+=yieldAmount(2);g.say("+"+to_string(yieldAmount(2))+" food");break;
   case Wood:g.logs+=yieldAmount(2);g.say("+"+to_string(yieldAmount(2))+" wood");break;
   case Cache:g.flask+=2;g.food+=3;g.logs+=4;g.say("Ranger cache: +2 water, +3 food, +4 wood");break;
   case Iron:g.iron+=3;g.say("+3 iron ore");break;
   case Gold:g.goldOre+=2;g.say("+2 gold");break;
   case Gem:g.gems+=2;g.say("+2 diamonds");break;
  }
  if(a.kind==Tree||a.kind>=Iron)cue(a.kind==Tree?Crack:Pickup);
  else impact(a.p,0xc69d65,Pickup);
 }
 if(w==Refill){g.flask=max(g.flask,3);g.say(g.underground?"Groundwater collected: 3 rations":"Flask filled from shore: 3 rations");cue(Splash);}
 if(w==Construct&&g.stage<3&&g.logs>=woodCost()&&g.rocks>=stoneCost()&&(g.stage||canPlace(p))){
  g.logs-=woodCost();g.rocks-=stoneCost();g.home=p;g.stage++;g.reveal=0;g.cabin=g.stage==3;
  if(g.stage==1)for(auto& a:items)if(a.kind==Tree&&abs(a.p.x-p.x)<2.65&&abs(a.p.z-p.z)<2.2)a.gone=true;
  g.say(g.stage==1?"Foundation placed":g.stage==2?"Walls built: wind protection":"Roof finished: cabin complete");
  impact(p,0xd8b988,BuildHit);
 }
 if(w==Recipe&&canCraft(id)){
  if(id==0){g.iron-=3;g.logs-=2;}
  if(id==1){g.goldOre-=2;g.logs-=2;}
  if(id==2){g.gems-=2;g.iron-=2;g.logs--;}
  g.crafted[id]=true;g.say(string("Crafted: ")+recipeNames[id]);impact(g.pos,0xf3c975,CraftDone);
 }
}
void transit(bool down){
 cancel();g.underground=down;g.pan={};g.speed=0;g.walkBlend=0;g.zoom=down?8.9:cameraDistance();g.fade=1.;
 g.pos=down?liftDown+P{0,-1.25}:shaft+P{0,1.4};
 g.say(down?"Groundwater shaft: walk to the blue pool":"Back at the mine station");
}
#include "railway.inl"
void updateAnimals(F dt){
 if(g.underground)return;
 for(int i=0;i<int(wildlife.size());i++){
  auto& a=wildlife[i];P away=a.pos-g.pos;F d=away.len(),targetSpeed=a.kind?1.15:.96;
  a.wait-=dt;
  if(d<5.4&&d>.03){
   targetSpeed=a.kind?5.5:4.9;
   if(a.wait<=0||(a.goal-a.pos).len()<.5){
    a.wait=.72;P u=away*(1/d);
    for(int j=0;j<6;j++){F t=(j/2+1)*.51*(j%2?-1:1);
     P u2{u.x*cos(t)-u.z*sin(t),u.z*cos(t)+u.x*sin(t)};
     P v=a.pos+u2*4.5;
     if(valid(v)&&segmentClear(a.pos,v)){a.goal=v;break;}
    }
   }
  }else if(a.wait<=0){
   a.wait=2.4+.62*(i%4);F q=g.time*.42+i*3.25;
   P v=a.home+P{sin(q), cos(q*.8)}*(a.kind?4.:3.2);
   a.goal=valid(v)&&segmentClear(a.pos,v)?v:a.pos;
  }
  P delta=a.goal-a.pos;F len=delta.len(),travel=0;
  if(len>.015){
   F error=remainder(atan2(delta.x,delta.z)*360/tau-a.yaw,360.);
   a.yaw+=error*(1-exp(-dt*(d<5.4?10.:7.)));
   targetSpeed*=1.-ease((abs(error)-12.)/91.);
   a.speed=accelerate(a.speed,min(targetSpeed,sqrt(21.*len)),dt,d<5.4?12.:3.5,16.);
   travel=min(len,a.speed*dt);
   P p=a.pos+delta*(travel/len);
   if(segmentClear(a.pos,p)){
    a.pos=p;a.phase+=tau*travel/gaitCycle(a.kind,a.speed);
   }else{a.goal=a.pos;travel=0;a.speed=0;}
  }else a.speed=0;
  F amount=travel>0?clamp(a.speed/5.,.13,1.1):0;
  a.blend+=(amount-a.blend)*(1-exp(-dt*14));
 }
}
void update(F dt){
 if(g.paused||g.over())return;
 g.heading+=remainder(g.viewGoal-g.heading,360.)*(prefs[Still]?1.:1-exp(-dt*8));
 F before=g.clock();g.time+=dt;g.fade=max(0.,g.fade-dt*3.4);g.notice-=dt;g.fuel=max(0.,g.fuel-dt);g.effect=max(0.,g.effect-dt);g.reveal=min(1.,g.reveal+dt*2.5);
 if(prefs[Alerts]&&before<stormStart-30&&g.clock()>=stormStart-30)g.say("Wind is rising. Blizzard in 30 seconds.");
 updateAnimals(dt);kai.step(dt);
 if(g.falling>=0){
  g.drop+=dt;
  if(g.drop>=1.17||prefs[Still])g.falling=-1;
 }
 if(g.riding||g.calling)stepTrain(dt);
 if(g.warm()&&int(before*1.33)!=int(g.clock()*1.33))cue(Kindling);
 if(!g.underground&&g.velocity>.3&&(g.pos-railPoint(g.trainT)).len()<14&&int(before*2)!=int(g.clock()*2))cue(Engine);
 P origin=g.pos;
 if(!g.riding&&g.pathIndex<g.path.size()){
  P dir=g.path[g.pathIndex]-g.pos;F distance=dir.len();
  F desired=distance>.001?atan2(dir.x,dir.z)*360/tau:g.angle;
  F delta=remainder(desired-g.angle,360.);
  g.angle+=delta*(1-exp(-dt*14));
  F remaining=distance;
  for(size_t j=g.pathIndex+1;j<g.path.size()&&remaining<4;j++)remaining+=(g.path[j]-g.path[j-1]).len();
  F target=g.sprint?4.52:g.onBoards(g.pos)?2.44:1.61+1.51*ease((remaining-.65)/1.85);
  target*=1.-.94*ease((abs(delta)-24)/98.);
  target=min(target,sqrt(17.6*distance)+(g.pathIndex+1==g.path.size()?0.:1.05));
  g.speed=accelerate(g.speed,target,dt,9.,11.);
  if(distance>.0001){
   P next=g.pos+dir*(min(distance,g.speed*dt)/distance);
   if(segmentClear(g.pos,next))g.pos=next;
   else{cancel();g.speed=0;g.say("Route blocked");}
  }
  if(g.pathIndex>=g.path.size())return;
  if((g.path[g.pathIndex]-g.pos).len()<.00011)g.pathIndex++;
  if(g.pathIndex>=g.path.size()){
   int goal=g.pending;P p=g.pathTarget;cancel();g.speed=0;
   if(goal>=0&&!items[goal].gone&&!oresBlocked(goal)&&(items[goal].p-g.pos).len()<1.9){
    Kind k=items[goal].kind;begin(Gather,goal,p,k==Tree?1.46:k>=Iron?(g.crafted[2]?.93:1.52):.73);
   }else if(goal<=SeamA&&goal>=SeamC&&g.underground&&g.veins[SeamA-goal]>0){
    begin(Extract,SeamA-goal,p,g.crafted[2]?1.08:1.68);
   }else if(goal==BuildIntent)begin(Construct,g.stage,p,1.03);
   else if(goal==RefillIntent&&!g.underground&&!deck(g.pos)&&bank(g.pos)<.65)begin(Refill,0,{river(g.pos.z),g.pos.z},.80);
   else if(goal==PoolIntent&&g.underground&&(g.pos-poolShore).len()<.36)begin(Refill,0,p,.83);
   else if(goal==CollectOre&&g.delivery)freight();
   else if(goal==BoardIntent)usePlatform(g.station);
   else if(goal==ForestPlatform||goal==MinePlatform)usePlatform(goal==MinePlatform);
   else if(goal==DescendIntent&&!g.underground&&(g.pos-shaft).len()<1.65)transit(true);
   else if(goal==AscendIntent&&g.underground&&(g.pos-liftDown).len()<1.2)transit(false);
  }
 }
 F distance=(g.pos-origin).len();g.moving=distance>1e-6;
 trackSteps(dt,distance);
 if(g.work!=Nothing){
  F previous=g.workTime;g.workTime+=dt;
  g.angle=blendF(g.turnFrom,g.turnTo,ease(g.workTime/(g.workDuration*.211)));
  if(isStrike())for(F hit:{firstHit,secondHit})
   if(previous<hit*g.workDuration&&g.workTime>=hit*g.workDuration)strikeEvent();
  if(g.workTime>=g.workDuration)finishWork();
 }
 g.hunger=max(0.,g.hunger-dt*.34*(.5+prefs[Metabolism]*.01)*exposure());g.water=max(0.,g.water-dt*.45*(.5+prefs[Thirst]*.01)*exposure());
 g.heat=clamp(g.heat+dt*(g.sheltered()?2.:g.warm()?3.:g.underground?-.07:(g.storm()?((g.beneath()||g.inHut(g.pos))?-.42:-2.05):g.inHut(g.pos)?-.09:-.25)*(.5+prefs[Chill]*.01)*exposure()),0.,100.);
 g.life=clamp(g.life+dt*((g.hunger<=0?-1.:0)+(g.water<=0?-2.:0)+(g.heat<=0?-3.:0)
  +(g.sheltered()&&min({g.hunger,g.water,g.heat})>30?.6:0)),0.,100.);
 if(g.time>=dawn&&!g.riding&&!g.underground&&g.life>0&&g.cabin&&!g.returnedAtDawn)g.won=true;
}

#ifndef TAIGA_LOGIC_TEST
#include "storage.inl"
// World units are metres, Y points up.
HWND window; HDC dc; int W=1344,H=756;GLuint land,models;
void color(int c,F k=1,F a=1){glColor4d((c>>16)*k/255,((c>>8)&255)*k/255,(c&255)*k/255,a);}
void at(F x,F y,F z){glPushMatrix();glTranslated(x,y,z);}
void pop(){glPopMatrix();}
void turn(F a){glRotated(a,0,1,0);}
void v(F x,F y,F z){glVertex3d(x,y,z);}
void box(F x,F y,F z,F w,F h,F d,int c){
 at(x,y,z);glScaled(w*.5,h*.5,d*.5);
 glBegin(GL_QUADS);
 color(c);v(-1,1,-1);v(1,1,-1);v(1,1,1);v(-1,1,1);
 for(int i=0;i<4;i++){
  color(c,i==1?.61:i==2?.83:.72);
  for(int j:{0,1,3,2}){int n=(i+j%2)%4;v(n==1||n==2?1:-1,j<2?1:-1,n>1?1:-1);}
 }
 color(c,.5);v(-1,-1,-1);v(1,-1,-1);v(1,-1,1);v(-1,-1,1);
 glEnd();pop();
}
#include "artwork.inl"
#include "landscape.inl"
#include "display.inl"
#include "materials.inl"
#include "models.inl"

void rect(F x,F y,F w,F h,int c,F a=1){
 color(c,1,a);glBegin(GL_QUADS);v(x,y,0);v(x+w,y,0);v(x+w,y+h,0);v(x,y+h,0);glEnd();
}
constexpr int ink=0x102331,gold=0xffc16b,white=0xf4fbff,blue=0xa7d6eb;
string num(F n){return to_string(int(ceil(n)));}
#include "controls.inl"
const char* itemNames[]={"Chop pine","Gather stone","Pick berries","Collect wood","Open ranger cache","Mine iron","Mine gold","Mine diamond"};
void pointer(){
 hoverItem=-1;hoverAction=MoveOnly;hasGround=false;
 if(!cameraReady||mouseX<0||mouseY<0||mouseX>=W||mouseY>=H||g.paused||g.over()||g.riding||g.fade>.58)return;
 if(page!=Play||drawer!=Closed||overUI(mouseX,mouseY))return;
 F py=H-1-mouseY;
 GLdouble ax,ay,az,bx,by,bz;
 if(!gluUnProject(mouseX,py,0,view,proj,viewport,&ax,&ay,&az)||
    !gluUnProject(mouseX,py,1,view,proj,viewport,&bx,&by,&bz))return;
 auto diff=[&](F t){return ay+(by-ay)*t-worldFloor({ax+(bx-ax)*t,az+(bz-az)*t});};
 F lo=0,hi=1;
 if(diff(lo)>0&&diff(hi)<0){
  for(int j=0;j<25;j++){ F m=(lo+hi)*.5;if(diff(m)>0)lo=m;else hi=m;}
  hoverGround={ax+(bx-ax)*hi,az+(bz-az)*hi};hasGround=g.underground?(inCave(hoverGround)||inPool(hoverGround)):inMap(hoverGround);
 }
 if(placeOpen)return;
 F best=1e9;
 auto hotspot=[&](P p,F h,int action,F radius){
  GLdouble x,y,z;
  if(!gluProject(p.x,worldFloor(p)+h,p.z,view,proj,viewport,&x,&y,&z)||z<=0||z>=1)return;
  F d=hypot(x-mouseX,y-py)/radius;
  if(d<1&&d<best){best=d;hoverAction=action;}
 };
 if(g.underground){for(int i=0;i<3;i++)if(g.veins[i])hotspot(oreSites[i],.56,SeamA-i,38*scale);hotspot(liftDown,1.04,AscendIntent,43);hotspot(pool,.12,PoolIntent,48);return;}
 hotspot(entrances[0],.46,ForestPlatform,36);
 hotspot(entrances[1],.46,MinePlatform,36);
 if(!g.calling)hotspot(railPoint(g.trainT),1.08,BoardIntent,44);
 hotspot(shaft,1.15,DescendIntent,42);
 if(hoverAction!=MoveOnly)return;
 best=1e9;
 for(int j=0;j<int(items.size());j++){
  const auto& a=items[j];if(a.gone||(a.p-g.pos).len()>g.zoom*4)continue;
  F tall=(a.kind==Tree?.84:a.kind==Cache?.58:.4)*a.size;
  GLdouble ox,oy,oz;
  if(!gluProject(a.p.x,worldFloor(a.p)+tall,a.p.z,view,proj,viewport,&ox,&oy,&oz)||oz<=0||oz>=1)continue;
  F dx=ox-mouseX,dy=oy-py;
  F rad=clamp(H/g.zoom*.32*a.size,12.,55.);
  F score=hypot(dx,dy)/rad+oz*.12;
  if(hypot(dx,dy)<rad&&score<best){best=score;hoverItem=j;}
 }
}
#include "timber.inl"
#include "rails_render.inl"
#include "winter.inl"
#include "screens.inl"
#include "hud.inl"
#include "daylight.inl"
vector<const Item*> foregroundTrees;
void nearBranches(){
 if(foregroundTrees.empty())return;
 // Let just the front-most surface of a blocking tree blend over the scene.
 // The depth pass avoids accumulating opacity from hidden layers of needles.
 glEnable(GL_FOG);
 for(auto a:foregroundTrees){
  at(a->p.x,height(a->p),a->p.z);
  if(daylightFX::ready){
   glColorMask(0,0,0,0);winterPine(a->p,a->size);glColorMask(1,1,1,1);
   glDepthFunc(GL_EQUAL);daylightFX::BlendColor(0,0,0,.215f);glBlendFunc(0x8003,0x8004);
   winterPine(a->p,a->size);
   glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthFunc(GL_LESS);
  }else{
   glEnable(GL_POLYGON_STIPPLE);winterPine(a->p,a->size);glDisable(GL_POLYGON_STIPPLE);
  }
  pop();
 }
 glDisable(GL_FOG);
}
void scenery(P cam,F yaw,F extent,bool casting){
 const F cs=cos(yaw),sn=sin(yaw),base=height(g.pos);
 const F fog=(g.storm()?10:17)+prefs[Sight]*.28;
 for(auto& a:items){
  P d=a.p-cam;
  F side=d.x*cs+d.z*sn,depth=-d.x*sn+d.z*cs;
  bool tree=a.kind==Tree;
  F margin=casting&&tree?8.:0.;
  if(casting&&(abs(d.x)>g.zoom*3.12+14||abs(d.z)>g.zoom*3.12+14))continue;
  if(depth>2.42*g.zoom+margin+3||depth< -fog-10-margin||abs(side)>extent*2.1+margin+4)continue;
  F y=height(a.p),elev=y-base,eyeZ=.9063*depth+.4226*elev;
  F halfH=g.zoom-eyeZ/3.43,cy=.9063*elev-.4226*depth;
  F h=tree?9.2*a.size:1.8;
  if(abs(side)>halfH*W/H+3+margin||cy>halfH+2+margin||cy+h< -halfH-2-margin||
     -eyeZ>fog+.43*h+3+margin)continue;
  at(a.p.x,y,a.p.z);
  P delta=a.p-g.pos;
  if(!casting&&a.kind!=Tree&&abs(sin(a.p.x*14))>.53&&a.p.len()>5){
   at(.94,height(a.p+P{.94,-.3})-height(a.p),-.3);turn(a.p.z*131);glCallList(models+5);pop();
  }
  if(a.gone){
   if(a.kind==Tree)glCallList(models);
   if(g.falling>=0 && &a==&items[g.falling]){
    F q=min(1.,g.drop/.89),settle=clamp((g.drop-.89)/.28,0.,1.);
    glTranslated(0,.41,0);
    turn(g.fallYaw);glRotated(89*q*q-5*sin(settle*3.14159),1,0,0);turn(-g.fallYaw);
    glTranslated(0,-.41,0);
    glScaled(1-settle,1-settle,1-settle);winterPine(a.p,a.size);
   }
  }
  else{
   if(a.kind==Tree){
    F lineOfSight=delta.x*cos(yaw)+delta.z*sin(yaw);
    F ahead=delta.z*cos(yaw)-delta.x*sin(yaw);
    bool sapling=a.p.z>4&&a.p.z<18&&abs(a.p.x)<4;
    bool foreground=!casting&&abs(lineOfSight)<a.size*(sapling?.69:1.13)+(g.riding?.85:0)&&ahead>0&&ahead<(sapling?4.1:13.)*a.size;
    if(chopping()&& &a==&items[g.workId]){
     F phase=g.workTime/g.workDuration;
     if(phase>=firstHit){
      F age=phase-(phase>=secondHit?secondHit:firstHit);
      F notch=phase>=secondHit?.094:.054;
      at(0,.89,0);turn(g.angle);glEnable(GL_LIGHTING);
      oval(0,0,-.099*a.size,.108*a.size,notch,.052*a.size,0xd8ad71);
      glDisable(GL_LIGHTING);pop();
      turn(g.angle);glRotated(1.62*sin(age*42)*exp(-age*13),1,0,0);turn(-g.angle);
     }
    }
    if(foreground)foregroundTrees.push_back(&a);
    else winterPine(a.p,a.size,casting);
    pop();continue;
   }
   if(g.work==Gather&& &a==&items[g.workId]&&!isStrike()){
    F q=g.workTime/g.workDuration;
    if(a.kind==Wood||a.kind==Stone){
     F k=ease((q-.508)/.405);
     glTranslated((g.pos.x-a.p.x)*.28*k,.36*k,(g.pos.z-a.p.z)*.28*k);
     glScaled(1.-.64*k,1.-.64*k,1.-.64*k);
    }else if(a.kind==Berries){
     glRotated(8*sin(q*15)*ease((q-.37)*6),1,0,0);
    }else if(a.kind==Cache){
     at(0,.73,-.43);glRotated(-74*ease((q-.36)*5),1,0,0);
     box(0,0,.41,1.226,.07,.848,0x71432a);pop();
    }
   }
   glScaled(a.size,a.size,a.size);turn(a.p.x*131);
   if(casting&&a.kind==Berries){
    for(int j=0;j<9;j++){turn(137);branch(0,0,0,.51,.499+.164*sin(j*4),.11,.026,0x504439);}
   }else glCallList(models+a.kind+(a.kind>=Iron));
  }
  pop();
 }
 riverBanks(cam);
 if(g.stage){at(g.home.x,height(g.home),g.home.z);static GLuint house=0;
  if(g.stage==3&&g.reveal>=.999){
   if(!house){house=glGenLists(1);glNewList(house,GL_COMPILE);cabin();glEndList();}
   glCallList(house);
  }else cabin();
  cabinDoor();material(0);pop();}
 }
void draw(){
 glViewport(0,0,W,H);
 layout();
 if(page!=Play){
  glClearColor(.057f,.105f,.15f,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
  menu();return;
 }
 F yaw=g.heading*tau/360;
 P cam=g.pos+g.pan+P{sin(yaw),-cos(yaw)}*((g.underground?.22:.48)*g.zoom);
 cam.x=clamp(cam.x,-84.,84.);cam.z=clamp(cam.z,-88.,84.);
 F extent=g.zoom*W/H;
 glViewport(0,0,W,H);if(g.underground)glClearColor(.043f,.074f,.113f,1);else glClearColor(.79f,.855f,.91f,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
 glEnable(GL_DEPTH_TEST);glMatrixMode(GL_PROJECTION);glLoadIdentity();
 F distance=(g.underground?3.95:3.43)*g.zoom;
 glFrustum(-extent/distance,extent/distance,-g.zoom/distance,g.zoom/distance,1,180);
 glMatrixMode(GL_MODELVIEW);glLoadIdentity();glTranslated(0,0,-distance);glRotated(g.underground?29:25,1,0,0);turn(g.heading);glTranslated(-cam.x,g.underground?0.:-height(g.pos),-cam.z);
 glGetDoublev(GL_PROJECTION_MATRIX,proj);glGetDoublev(GL_MODELVIEW_MATRIX,view);glGetIntegerv(GL_VIEWPORT,viewport);cameraReady=true;
 pointer();
 GLfloat sun[]={-.86f,1,.51f,0};glLightfv(GL_LIGHT0,GL_POSITION,sun);
 GLfloat mist[]={.79f,.855f,.91f,1};glFogfv(GL_FOG_COLOR,mist);
 glFogi(GL_FOG_MODE,GL_LINEAR);glFogf(GL_FOG_START,float(distance+1));glFogf(GL_FOG_END,float(distance+(g.storm()?10:17)+prefs[Sight]*.28));glEnable(GL_FOG);
 if(g.underground){
  renderCave();
  groundLight(g.pos,.52,.44,0x151b22,.51);
  if(!g.path.empty()){auto p=g.path.back();oval(p.x,.03,p.z,.25,.023,.25,0xf4bf77);}
  if(g.work==Refill)groundLight(pool,1.8,1.3,0x74d7d2,.34);
  debris();
  at(g.pos.x,0,g.pos.z);survivor();pop();hud();
  if(g.fade>0)rect(0,0,X,Y,0x10141b,g.fade);
  return;
 }
 if(daylightFX::ready){
  daylightFX::begin(cam);
  if(g.fuel>0){at(g.fire.x,height(g.fire),g.fire.z);firepit();pop();}
  renderBridge();renderRail();baseCamp();scenery(cam,yaw,extent,true);
  drawWildlife(cam);drawDog();
  if(!g.riding){at(g.pos.x,worldFloor(g.pos),g.pos.z);survivor();pop();}
  daylightFX::finish();
 }
 drawTerrain(cam,yaw);riverIce(cam);renderBridge();renderRail();baseCamp();
 if(g.stage&&!daylightFX::ready)groundLight(g.home+P{1.12,-.74},4.9,3.6,0x364f70,.62);
 if(!g.riding){
 if(!daylightFX::ready)groundLight(g.pos+P{.56,-.34},1.28,.6,0x293951,.42);
 groundLight(g.pos,.5,.42,0x2a3a4b,.55);
 }
 if(g.fuel>0)groundLight(g.fire,2.4,2.4,0xffa549,.48+.04*sin(g.time*11));
 if(g.crafted[1])groundLight(g.pos,2.2,2.2,0xffab52,.40);
 if(!g.path.empty()){auto p=g.path.back();oval(p.x,worldFloor(p)+.02,p.z,.32,.026,.32,0xffca76);}
 if(hoverItem>=0){auto p=items[hoverItem].p;oval(p.x,height(p)+.034,p.z,.54,.027,.44,0xc6f6fb);}
 if(placeOpen&&hasGround){auto p=hoverGround;bool ok=canPlace(p);int tint=ok?0x8fe1bb:0xee8470;
  at(p.x,height(p)+.035,p.z);box(0,0,-1.72,4.4,.04,.08,tint);box(0,0,1.72,4.4,.04,.08,tint);
  for(int k:{-1,1})box(k*2.2,0,0,.08,.04,3.45,tint);
  pop();}
 for(auto mark:prints){
  auto p=mark.pos;if((p-cam).len()>g.zoom*3.3)continue;
  at(p.x,height(p)+.004,p.z);turn(mark.yaw+mark.side*6);
  oval(0,0,.065,.078,.023,.106,0x93a8bc);oval(0,0,-.075,.062,.019,.061,0x9aadc1);pop();
 }
 foregroundTrees.clear();scenery(cam,yaw,extent,false);
 debris();
 if(g.fuel>0)firelight();
 drawWildlife(cam);drawDog();
 if(!g.riding){
  at(g.pos.x,worldFloor(g.pos),g.pos.z);
  // Render a frosted silhouette only where the survivor is occluded.
  if((g.pos-g.camp()).len()<3.65||(g.stage&&(g.pos-g.home).len()<4.6)){
  glDepthRange(0,.99996);glDepthFunc(GL_GREATER);glDepthMask(GL_FALSE);
  glFogf(GL_FOG_START,0);glFogf(GL_FOG_END,float(distance*1.58));
  GLfloat ghost[]={.38f,.69f,.84f,1};glFogfv(GL_FOG_COLOR,ghost);
  glPushMatrix();survivor();glPopMatrix();glDepthRange(0,1);glDepthFunc(GL_LESS);glDepthMask(GL_TRUE);
  }
  glDisable(GL_FOG);survivor();pop();
 }
 glDisable(GL_FOG);
 daylightFX::resolve(distance);
 glFogfv(GL_FOG_COLOR,mist);glFogf(GL_FOG_START,float(distance+1));glFogf(GL_FOG_END,float(distance+17+prefs[Sight]*.28));
 nearBranches();
 hud();
 if(g.fade>0)rect(0,0,X,Y,0x10141b,g.fade);
}
#include "input.inl"
#include "reel.inl"
#include "benchmark.inl"
void handleLeftClick(int x,int y){
  mouseX=x;mouseY=y;
  if(uiClick(x,y)||g.paused||g.over()||g.riding||g.fade>.58)return;
  pointer();
  if(placeOpen&&hasGround){if(canPlace(hoverGround)){queueAction(hoverGround,BuildIntent);placeOpen=false;}
    else g.say("Choose a clear, dry patch away from fire");}
  else if(hoverAction==BoardIntent)queueAction(entrances[g.station],BoardIntent);
  else if(hoverAction==ForestPlatform||hoverAction==MinePlatform)queueAction(entrances[hoverAction==MinePlatform],hoverAction);
  else if(hoverAction==DescendIntent){drawer=Closed;queueAction(shaft,DescendIntent);}
  else if(hoverAction==AscendIntent)queueAction(liftDown,AscendIntent);
  else if(hoverAction<=SeamA&&hoverAction>=SeamC)mineVein(SeamA-hoverAction);
  else if(hoverAction==PoolIntent)queueAction(pool,PoolIntent);
  else if(hoverItem>=0)queueAction(items[hoverItem].p,hoverItem);
  else if(hasGround){
   if(g.underground&&inPool(hoverGround))queueAction(pool,PoolIntent);
   else if(!g.underground&&!deck(hoverGround)&&bank(hoverGround)<.08)queueAction(hoverGround,RefillIntent);
   else queueAction(hoverGround,MoveOnly);
  }
  return;
}
LRESULT CALLBACK events(HWND w,UINT m,WPARAM k,LPARAM l){
 int x=short(LOWORD(l)),y=short(HIWORD(l));
 switch(m){
 case WM_SIZE:W=max(1,int(LOWORD(l)));H=max(1,int(HIWORD(l)));cameraReady=false;return 0;
 case WM_GETMINMAXINFO:((MINMAXINFO*)l)->ptMinTrackSize={815,625};return 0;
 case WM_KEYUP:if(k==VK_SHIFT)g.sprint=false;return 0;
 case WM_KILLFOCUS:g.sprint=false;if(page==Play||(page==Config&&previous==Play)){g.paused=true;buttons.clear();}stopDrag();return 0;
 case WM_MOUSEWHEEL:
  if(page==Play&&!g.paused&&!g.over())zoomBy(short(HIWORD(k))/120.*(prefs[Reverse]?-1:1));
  return 0;
 case WM_RBUTTONDOWN:
  if(page!=Play||drawer!=Closed||g.paused)back();
  else if(!g.over()&&!g.riding&&prefs[CancelRight]){cancel();placeOpen=false;g.say("Action canceled");}
  return 0;
 case WM_MOUSEMOVE:{
  TRACKMOUSEEVENT track{sizeof(track),TME_LEAVE,w,0};TrackMouseEvent(&track);
  mouseX=x;mouseY=y;if(drag>=0)adjust(x,y);
  if(page==Title)for(auto& b:buttons)if(b.x==70&&b.w==275&&b.contains(ux(x),uy(y)))menuFocus=int(round((b.y-328)/49));
  return 0;}
 case WM_LBUTTONUP:stopDrag();return 0;
 case WM_CAPTURECHANGED:drag=-1;return 0;
 case WM_MOUSELEAVE:mouseX=mouseY=-1;return 0;
 case WM_LBUTTONDOWN: handleLeftClick(x,y);return 0;
 case WM_KEYDOWN:if(k==VK_SHIFT)g.sprint=true;if(!(l&(1L<<30)))keyPress(int(k));return 0;
 case WM_CLOSE:PostQuitMessage(0);return 0;
 }
 return DefWindowProcW(w,m,k,l);
}
#include "checks.inl"
int WINAPI WinMain(HINSTANCE inst,HINSTANCE,LPSTR arg,int){
 string mode(arg);
 if(mode=="--test")return testGame()?0:1;
 if(mode=="--sound-preview")return previewSound()?0:8;
 if(mode=="--audio-check")return verifyDevice();
 reset();SetProcessDPIAware();
 if(mode.empty()){
  RECT area{};SystemParametersInfoW(SPI_GETWORKAREA,0,&area,0);
  W=min(1536,min(int(area.right-area.left)-40,(int(area.bottom-area.top)-65)*16/9));H=W*9/16;
  storage::init();audioLevels(prefs);
 }
 WNDCLASSW wc{};wc.style=CS_OWNDC;wc.lpfnWndProc=events;wc.hInstance=inst;
 wc.lpszClassName=L"TaigaWindow";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);RegisterClassW(&wc);
 RECT r{0,0,W,H};AdjustWindowRect(&r,WS_OVERLAPPEDWINDOW,FALSE);
 window=CreateWindowW(wc.lpszClassName,L"TAIGA   /   The Lonely White   -   Rails Below",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,r.right-r.left,r.bottom-r.top,nullptr,nullptr,inst,nullptr);
 dc=GetDC(window);PIXELFORMATDESCRIPTOR pf{};pf.nSize=sizeof(pf);pf.nVersion=1;
 pf.dwFlags=PFD_DRAW_TO_WINDOW|PFD_SUPPORT_OPENGL|PFD_DOUBLEBUFFER;pf.iPixelType=PFD_TYPE_RGBA;pf.cColorBits=32;pf.cDepthBits=24;
 int format=smoothFormat(inst,pf);SetPixelFormat(dc,format,&pf);
 HGLRC ctx=wglCreateContext(dc);if(!wglMakeCurrent(dc,ctx))return 2;
 GLubyte foliage[128];
 for(int i=0;i<128;i++)foliage[i]=(i/4)%2?0x11:0x44;
 glPolygonStipple(foliage);
 glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 if(!paintings())return 4;
 letters[0].make(false);letters[1].make(true);createGeometry();land=glGenLists(144);models=glGenLists(9);
 surfaceMaps();buildGrove();
 for(int i:{0,1,2,3,4,6,7,8}){glNewList(models+i,GL_COMPILE);model(i>5?i-1:i);glEndList();}
 glNewList(models+5,GL_COMPILE);
 glEnable(GL_LIGHTING);
 drift(0,-.06,0,.83,.195,.62,5);
 glDisable(GL_LIGHTING);
 glBegin(GL_LINES);
 for(int i=0;i<32;i++){
  F a=i*2.4,w=rnd(.16,.65),y=rnd(.14,.79);
  F x=w*cos(a),z=w*sin(a);
  color(0x655448,1,.66);v(0,-.29,0);v(.28*x,.27*y,.28*z);
  v(.28*x,.27*y,.28*z);v(x,y,z);
  for(int n=0;n<4;n++){
   F t=.51+.113*n,b=t+.226;
   v(x*t,y*t,z*t);v(b*x+.097*cos(n+i),y*b,z*b+.12*sin(n*2+i));
  }
  color(0x948474,1,.69);v(x*.6,y*.6,z*.6);v(x*.51,y*.9,z*.51);
 }
 glEnd();glEndList();
 daylightFX::init();

 terrain(daylightFX::ready);
 if(mode=="--benchmark")return benchmark();
 if(mode=="--reel")return captureReel()?0:9;
 if(mode=="--swing"||mode=="--chop"||mode=="--pick"||mode=="--grab"||mode=="--run"||mode=="--door"||mode=="--hut"||mode=="--cab"||mode=="--turn"||mode=="--herd"||mode=="--audio"||mode=="--title"||mode=="--settings"||mode=="--check-ui"||mode=="--map"||mode=="--bag"||mode=="--pause"||mode=="--preview"||mode=="--camp"||mode=="--close"||mode=="--storm"||mode=="--shaft"||mode=="--rail"||mode=="--bridge"){
  if(mode=="--check-ui")return checkInterface()?0:7;
  startExpedition(0);
  if(mode=="--title")page=Title;
  if(mode=="--settings")page=Config;
  if(mode=="--audio"){page=Config;tabIndex=1;}
  if(mode=="--map")drawer=Map;
  if(mode=="--bag")drawer=Bag;
  if(mode=="--pause")g.paused=true;
  if(mode=="--hut"){g.pos=leanTo;g.zoom=4.5;g.heading=-24;}
  if(mode=="--turn"){g.heading=93;g.zoom=8.5;}
  if(mode=="--cab"){g.pos=entrances[0];startRide();setThrottle(2);for(int j=0;j<68;j++)update(.04);g.zoom=5.8;}
  if(mode=="--herd"){wildlife[0].pos={1.96,-.4};wildlife[0].yaw=-54;wildlife[1].pos={-1.69,-.32};wildlife[1].yaw=54;g.zoom=4.28;}
  if(mode=="--shaft"){g.underground=true;g.pos={0,1.45};g.zoom=7.5;g.pan={0,-.6};}
  if(mode=="--rail"){g.pos=entrances[0]+P{.65,1.2};g.zoom=7.1;g.pan={-1,-1.8};}
  if(mode=="--bridge"){g.pos={bridgeX()-1.17,bridgeZ};g.zoom=6.85;g.pan={1.,.7};}
  if(mode=="--close"){g.zoom=4.6;g.angle=-30;}
  if(mode=="--storm"){g.time=235;g.zoom=14;g.pos={-4,0};}

  if(mode=="--camp"||mode=="--door"){g.stage=3;g.cabin=true;g.home={1.6,3.7};g.fire={4.4,6};g.fuel=47;g.pos={4.89,5.7};kai.pos={3.2,6.4};g.angle=-55;g.zoom=9.8;g.pan={-2,-3.3};g.time=55;g.notice=0;}
  if(mode=="--door"){g.pos=g.home+P{0,2.09};g.heading=22;g.zoom=4.71;g.pan={0,1.37};}
  if(mode=="--swing"||mode=="--chop"||mode=="--pick"||mode=="--grab"||mode=="--run"){
   bool mine=mode=="--pick",grab=mode=="--grab";
   int id=grab?0:5;
   g.zoom=4.04;g.angle=-90;g.heading=g.viewGoal=15;
   if(mode=="--run"){g.sprint=true;queueAction({-4,1},MoveOnly);for(int i=0;i<74;i++)update(1./120);}
   else{
    g.underground=mine;
    g.pos=mine?oreSites[2]+P{1.32,0}:items[id].p+P{grab?.746:1.27,0};
    if(mine)mineVein(2);else queueAction(items[id].p,id);
    for(int i=0;g.work==Nothing&&i<600;i++)update(1./120);
    if(g.work==Nothing)return 12;
    F stop=g.workDuration*(grab?.516:mode=="--swing"?.207:.366);
    while(g.workTime<stop&&g.work!=Nothing)update(1./240);
   }
  }
  draw();vector<unsigned char> data(W*H*3);
  glPixelStorei(GL_PACK_ALIGNMENT,1);glReadPixels(0,0,W,H,GL_RGB,GL_UNSIGNED_BYTE,data.data());
  ofstream out("view.ppm",ios::binary);out<<"P6\n"<<W<<" "<<H<<"\n255\n";
  for(int y=H-1;y>=0;y--)out.write((char*)data.data()+3*W*y,3*W);
  return glGetError()==GL_NO_ERROR?0:3;
 }
 ShowWindow(window,SW_SHOW);
 audio.start();
 using Clock=chrono::steady_clock;auto prev=Clock::now();

 MSG msg{};
 for(;;){
  while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){
   if(msg.message==WM_QUIT){if(storage::active>=0)storage::save();audio.stop();return 0;}TranslateMessage(&msg);DispatchMessageW(&msg);
  }
  auto now=Clock::now();F dt=min(.1,chrono::duration<F>(now-prev).count());prev=now;
  if(!IsIconic(window)){
   uiTime+=dt;
   if(page==Play&&!g.paused&&!g.over()&&drawer==Closed){
    int substeps=max(1,int(ceil(dt*90)));
    for(int i=0;i<rate*substeps;i++)update(dt/substeps);
    if(g.life>0&&g.time-storage::savedTime>=30){
     if(!storage::save()){g.say("Autosave unavailable");storage::savedTime=g.time;}
    }
   }
   draw();SwapBuffers(dc);
  }
  if(IsIconic(window))Sleep(60);
  else if(page!=Play||g.paused)Sleep(16);
  else{
   F cost=chrono::duration<F>(Clock::now()-prev).count();
   if(cost<.009)Sleep(DWORD((.010-cost)*1000));
  }
 }
}


#else
#include "checks.inl"
int main(){return testGame()?0:1;}
#endif

