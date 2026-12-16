// Landmarks in the survivor's local frame. The animation and impact events
// sample the same surface position, including slope and shrinking ore seams.
struct V3 {
 F x=0,y=0,z=0;
 V3 operator+(V3 b)const{return {x+b.x,y+b.y,z+b.z};}
 V3 operator-(V3 b)const{return {x-b.x,y-b.y,z-b.z};}
 V3 operator*(F k)const{return {x*k,y*k,z*k};}
 F dot(V3 b)const{return x*b.x+y*b.y+z*b.z;}
 F length()const{return sqrt(dot(*this));}
 V3 unit()const{return *this*(1./max(.0001,length()));}
};
V3 interpolate(V3 a,V3 b,F t){return a+(b-a)*t;}
bool chopping(){return g.work==Gather&&items[g.workId].kind==Tree;}
bool mining(){return g.work==Extract||(g.work==Gather&&items[g.workId].kind>=Iron);}
constexpr F firstHit=.36,secondHit=.79;
V3 contactPoint(){
 F d=(g.workAt-g.pos).len(),alt=worldFloor(g.workAt)-worldFloor(g.pos);
 if(g.work==Extract)return {0,.69*(.79+.027*g.veins[g.workId]),d-.356};
 if(g.work==Construct)return {0,g.stage==0?.12:.29,.81};
 if(g.work==Refill)return {0,g.underground?.025:-.31-worldFloor(g.pos),g.underground?.54:.365};
 if(g.work!=Gather)return {0,.958,.37};
 auto& a=items[g.workId];F s=a.size;
 switch(a.kind){
 case Tree:return {0,.89+alt,d-.097*s};
 case Stone:return {0,alt+.52*s,d-.424*s};
 case Berries:return {0,alt+.504*s,d-.234*s};
 case Wood:return {0,alt+.23*s,d-.094*s};
 case Cache:return {0,alt+.66*s,d-.41*s};
 default:return {0,alt+.533*s,d-.374*s};
 }
}
struct ActionPose {
 F intensity=0,windup=0,hit=0,reach=0;
 V3 grip,axis,blade,tip,target;
 ActionPose(F q){
  if(g.work==Nothing)return;
  target=contactPoint();
  intensity=ease(q/.16)*ease((1.-q)/.16);
  reach=ease(q/.49)*ease((1.-q)/.42);
  if(!isStrike())return;
  bool chop=chopping();
  // Deliberate preparation, quick downswing, short compression and recovery.
  F t=q-(q>.483?secondHit:firstHit);
  windup=ease((t+.306)/.149)*ease(-t/.154);
  hit=ease((t+.151)/.151)*ease((.18-t)/.157);
  F recoil=sin(max(0.,t)*34)*exp(-max(t,0.)*22)*hit;
  F pitch=blendF(1.08,1.98,windup);
  F endPitch=chop?-.135:mining()?-.575:-.942;
  pitch=blendF(pitch,endPitch,hit)+.19*recoil;
  F swivel=(chop?.964:.27)*windup+.216*(1.-hit);
  axis={sin(swivel)*cos(pitch),sin(pitch),cos(swivel)*cos(pitch)};
  blade={sin(swivel)*sin(pitch),-cos(pitch),cos(swivel)*sin(pitch)};
  F edge=mining()?.225:chop?.116:.084;
  V3 lowered={.172,.99,.404},raised={chop?.385:.186,chop?1.49:1.699,chop?.192:.293};
  V3 endAxis={0,sin(endPitch),cos(endPitch)},endEdge={0,-cos(endPitch),sin(endPitch)};
  grip=interpolate(interpolate(lowered,raised,windup),target-endAxis*.667-endEdge*edge,hit);
  tip=grip+axis*.667+blade*edge;
 }
 V3 hand(int side)const{
  if(isStrike())return grip+axis*(side==1?.153+.068*windup:-.049);
  if(g.work==Recipe)return {side*.065,1.12+.048*side*sin(g.workTime*24),.402};
  if(g.work==Gather&&items[g.workId].kind==Wood)
   return target+V3{side*.185,.275*ease((g.workTime/g.workDuration-.52)/.31),-.055};
  if(side==-1)return {-.224,.53,.24};
  return target+V3{0,.23*ease((g.workTime/g.workDuration-.54)/.24),0};
 }
};
void strikeEvent(){
 auto local=contactPoint();auto forward=facing(g.turnTo);
 g.effectAt=g.pos+forward*local.z;g.effectY=worldFloor(g.pos)+local.y;
 g.effectColor=chopping()?0xd49a53:mining()?0xffb351:0xd4b078;
 g.effect=.42;cue(chopping()?Chop:mining()?RockHit:BuildHit);
}
