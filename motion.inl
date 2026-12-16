F ease(F x){x=clamp(x,0.,1.);return x*x*(3-2*x);}
F blendF(F a,F b,F t){return a+(b-a)*t;}
P facing(F yaw){F r=yaw*tau/360;return {sin(r),cos(r)};}
P across(P dir){return {dir.z,-dir.x};}
F cycle(F t){return t-floor(t);}
struct FootPose {F x,y,z,roll;};
F stance(){return .638-.265*g.run;}
F strideM(){return .583+.417*g.run;}
F heelPhase(int j){return cycle(g.walk/tau+(j==1?.5:0));}
FootPose boot(int j){
 F s=heelPhase(j),contact=stance(),u=clamp((s-contact)/(1-contact),0.,1.);
 F weight=g.walkBlend;
 F arc=sin(u*tau*.5),reach=strideM()*contact;
 F x=j*(.106-.032*g.run+.024*arc);
 F z=reach*(1-2*s/contact)+2*strideM()*ease(u);
 // Plant the support boot in world space. Blend out the anchor on toe-off.
 P forward=facing(g.angle),right=across(forward);
 auto& plant=g.plant[j>0];
 P flat=g.pos+forward*z+right*x;
 if(plant.locked&&s<contact&&(flat-plant.pos).len()<.38){
  P d=plant.pos-g.pos;
  z=d.x*forward.x+d.z*forward.z;x=d.x*right.x+d.z*right.z;
 }
 F lift=(.102+.16*g.run)*arc*arc*(1+.44*cos(u*tau*.5));
 F roll=(19+27*g.run)*sin(tau*u)*arc-8*arc*arc;
 return {blendF(j*.111,x,weight),lift*weight,z*weight,roll*weight};
}
void trackSteps(F dt,F distance){
 bool moving=g.moving&&!g.riding&&distance<.68;
 g.run+=(ease((g.speed-1.62)/1.62)-g.run)*(1-exp(-dt*11));
 g.walkBlend+=((moving?1.:0.)-g.walkBlend)*(1-exp(-dt*(moving?14:17)));
 if(!moving){
  for(auto& f:g.plant)f.locked=false;
  return;
 }
 F last=g.walk;
 g.walk+=tau*.5*distance/strideM();
 P forward=facing(g.angle);
 for(int j:{-1,1}){
  F t=heelPhase(j);
  auto& plant=g.plant[j>0];
  if(t>=stance()){plant.locked=false;continue;}
  bool landing=t<cycle(last/tau+(j>0?.5:0));
  if(!plant.locked||landing){
   plant.pos=g.pos+forward*(strideM()*(stance()-2*t))+across(forward)*(j*(.106-.032*g.run));
   plant.locked=true;
  }
  if(landing){
   cue(g.underground?GravelStep:g.onBoards(plant.pos)?TimberStep:Step);
   if(!g.underground&&!g.onBoards(plant.pos)&&bank(plant.pos)>0){
    prints.push_back({plant.pos,g.angle,j});if(prints.size()>110)prints.erase(prints.begin());
   }
  }
 }
}
F gaitCycle(int species,F speed){
 F run=ease((speed-1.15)/3.35);
 return species==0?1.37+1.23*run:species==1?.86+.99*run:1.06+1.08*run;
}
F accelerate(F speed,F target,F dt,F up,F down){
 return speed+clamp(target-speed,-down*dt,up*dt);
}

