// Transform wrist targets into the jacket's frame, undoing lean, roll and twist.
V3 toChest(V3 p,F pitch,F roll,F yaw){
 F a=-pitch*tau/360,b=-roll*tau/360,c=-yaw*tau/360;
 p={p.x,p.y*cos(a)-p.z*sin(a),p.y*sin(a)+p.z*cos(a)};
 p={p.x*cos(b)-p.y*sin(b),p.x*sin(b)+p.y*cos(b),p.z};
 return {p.x*cos(c)+p.z*sin(c),p.y,p.z*cos(c)-p.x*sin(c)};
}
V3 solveElbow(V3 shoulder,V3 wrist,int side){
 V3 ray=wrist-shoulder,dir=ray.unit(),pole={side*.793,-.44,-.81};
 V3 bend=(pole-dir*pole.dot(dir)).unit();
 F d=ray.length(),offset=sqrt(max(.0009,.327*.327-d*d*.25));
 return (shoulder+wrist)*.5+bend*offset;
}
void heldTool(const ActionPose& action){
 if(!isStrike()||action.intensity<.008)return;
 V3 a=action.axis,b=action.blade,p=action.grip;
 V3 side={a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};
 GLdouble axes[]={side.x,side.y,side.z,0,-b.x,-b.y,-b.z,0,a.x,a.y,a.z,0,0,0,0,1};
 at(p.x,p.y,p.z);glMultMatrixd(axes);
 F k=action.intensity;glScaled(k,k,k);
 glEnable(GL_LIGHTING);material(grain);
 branch(0,0,-.172,0,0,.88,.027,0xab7139);
 material(0);branch(0,0,-.175,0,0,.102,.029,0x533327);
 if(mining()){
  for(int j:{-1,1}){
   bone(0,0,.667,0,.126*j,.693,.052,.032,0x858d91);
   bone(0,.126*j,.693,0,.225*j,.667,.032,.005,0xb4bec6);
  }
 }else if(chopping()){
  glDisable(GL_LIGHTING);
  box(0,.023,.667,.079,.094,.098,0x686c70);
  glBegin(GL_QUADS);
  for(int s:{-1,1}){
   color(s==1?0x8b9599:0x525960);
   v(.039*s,-.01,.621);v(.039*s,-.01,.713);v(.008*s,-.116,.769);v(.008*s,-.116,.583);
   color(0xcad2d4);v(.008*s,-.116,.583);v(.008*s,-.116,.769);v(0,-.122,.771);v(0,-.122,.581);
   color(0x6a7379);v(.039,-.01,.667+s*.046);v(-.039,-.01,.667+s*.046);
   v(-.008,-.116,.676+s*.093);v(.008,-.116,.676+s*.093);
  }
  glEnd();
 }else branch(0,-.084,.667,0,.18,0,.071,0x725339);
 glDisable(GL_LIGHTING);pop();
}
void debris(){
 if(g.effect<=0)return;
 F t=1.-g.effect/.42;
 bool stone=g.effectColor==0xffb351;
 at(g.effectAt.x,g.effectY,g.effectAt.z);
 for(int j=0;j<17;j++){
  F a=j*2.398,r=t*(.13+hash2(j,0)*.64);
  F y=t*(.41+.72*hash2(j,8))-t*t*1.13;
  at(cos(a)*r,y,sin(a)*r);turn(j*29+t*325);glRotated(j*17+t*391,1,0,0);
  F s=(1.-t)*(.028+.038*hash2(j,3));
  box(0,0,0,s,.31*s,s*(stone?.48:1.43),stone&&j%2?0x7f8287:g.effectColor);pop();
 }
 pop();
}
