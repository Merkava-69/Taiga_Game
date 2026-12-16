void pairedLine(P a,P b,F y,F width,int tint){
 P d=b-a;
 at((a.x+b.x)*.5,y,(a.z+b.z)*.5);
 turn(atan2(d.x,d.z)*360/tau);box(0,0,0,width,.05,d.len()+.015,tint);pop();
}
void renderBridge(){
 static GLuint bridgeList=0;
 if(bridgeList){glCallList(bridgeList);return;}
 bridgeList=glGenLists(1);glNewList(bridgeList,GL_COMPILE);
 F x0=bridgeX()-bridgeHalf,len=2*bridgeHalf;
 for(int i=0;i<27;i++){
  F x=x0+(i+.5)*len/27;
  at(x,bridgeHeight(x)-.085,bridgeZ);box(0,0,0,len/27-.021,.165,2.67,i%4==0?0x946c4f:0x735340);
  for(int j=0;j<7;j++){
   F q=hash2(i,j);
   box(-.138+.276*q,.084,(q-.5)*1.4,.009,.008,.57+q*.58,0x523b2b);
  }
  for(int side:{-1,1}){
   box(0,.087,side*1.03,.042,.023,.049,0x3b3935);
   glEnable(GL_LIGHTING);
   drift(0,.09,side*1.255,.446,.083+.052*sin(i*1.35),.21+.082*cos(14*i),i+side);
   glDisable(GL_LIGHTING);
  }
  pop();
 }
 for(int sign:{-1,1}){
  F z=bridgeZ+sign*1.31;
  for(int i=0;i<6;i++){
   F x=x0+len*i/5,y=bridgeHeight(x);
   box(x,y+.38,z,.125,.87,.135,0x5d4639);
   oval(x,y+.82,z,.104,.055,.109,0xeff6fa);
   for(int k=0;k<3;k++)box(x,y+.59+.03*k,z,.157,.023,.165,0xb38a55);
   if(i<5){F end=x0+len*(i+1)/5;
    branch(x,y+.72,z,end-x,bridgeHeight(end)-y,0,.052,0x725236);
    branch(x,y+.772,z,end-x,bridgeHeight(end)-y,0,.03,0xe4effc);
   }
  }
  for(F x:{bridgeX()-2.5,bridgeX()+2.5})box(x,.02,z,.23,.74,.23,0x49372d);
 }
 glEndList();glCallList(bridgeList);
}
void surfaceShaft(){
 at(shaft.x,height(shaft),shaft.z);
 box(0,1.2,-.76,3.26,2.4,.18,0x211c22);
 box(0,.95,-.62,2.10,2.14,.075,0x100f14);
 for(int j:{-1,1}){
  box(j*1.33,1.04,-.22,.27,2.17,.86,0x6a4c34);
  box(j*1.75,.32,-.52,.54,.78,1.44,0x565960);
  box(j*1.77,.75,-.62,.56,.18,1.47,0xebf0f7);
 }
 box(0,2.24,-.38,3.66,.34,1.78,0x835c3f);
 box(0,2.49,-.42,3.77,.15,1.88,0xdee9f5);
 box(0,.04,.39,2.78,.14,1.69,0x5b4840);
 box(1.36,1.34,.22,.22,.39,.18,0xf1a753);
 oval(1.33,1.37,.33,.18,.24,.15,0xffbe72);pop();
 groundLight(shaft+P{.86,.57},2.72,2.28,0xffa856,.48);
}
void trainModel(F p){
 P pos=railPoint(p),dir=railDirection(p);
 at(pos.x,height(pos)+.19,pos.z);turn(atan2(dir.x,dir.z)*360/tau);
 box(0,.27,0,1.29,.28,2.93,0x282f34);
 box(0,.62,.64,1.23,.56,1.21,0x9c4d30);
 box(0,1.03,-.58,1.34,1.08,1.05,0x9a5a34);
 for(int j:{-1,1}){
  box(j*.678,1.23,-.59,.034,.47,.43,0xa7c9c3);
  box(j*.665,1.64,-.57,.06,.10,1.26,0x473d39);
  for(F z:{-.85,.05,.91}){
   at(j*.637,.10,z);glRotated(90,0,0,1);turn(g.rideTime*206);
   oval(0,0,0,.28,.135,.28,0x22272b);oval(0,-j*.10,0,.095,.048,.095,0x97999a);
   for(int k=0;k<5;k++){turn(72);branch(0,-j*.13,0,.235,0,0,.018,0x746c5d);}
   pop();
  }
 }
 box(0,1.64,-.58,1.54,.13,1.31,0x373b3e);
 glEnable(GL_LIGHTING);
 oval(0,1.717,-.594,.85,.087,.729,0xe6eef7);
 for(int i=-3;i<=3;i++)oval(i*.202,1.718,-1.16,.157,.057,.122,0xe2e8ee);
 glDisable(GL_LIGHTING);
 for(int j:{-1,1}){
  box(j*.594,1.1,-1.121,.05,.93,.03,0x382f2a);
  box(j*.48,.64,-1.158,.22,.21,.054,0x3b352e);
  box(j*.48,.64,-1.205,.122,.121,.04,0xffdf90);
 }
 box(0,1.22,-1.113,.83,.46,.048,0x382e2a);
 box(0,1.23,-1.139,.68,.32,.043,0xb9cbc7);
 box(0,1.23,-1.17,.045,.32,.034,0x514336);
 for(int i:{-1,1})box(i*.46,.61,-1.137,.14,.14,.058,0xdcb45a);
 box(0,.36,-1.36,1.36,.139,.21,0x4e3933);
 box(0,1.45,.85,.25,.51,.25,0x2a292a);
 box(0,.77,1.278,.32,.27,.062,0xffba5d);
 box(0,.75,1.318,.19,.16,.049,0xffefbc);
 box(0,.40,1.43,1.43,.16,.14,0x4b4a48);
 if(g.velocity>.1)for(int i=0;i<9;i++){
  F q=fmod(g.time*.91+i*.113,1.);
  at(.12*sin(q*9),1.70+q*1.5,.86-q*.97);
  glScaled(.11+.20*q,.12+.25*q,.11+.23*q);color(0x697277,1,.30*(1-q));glCallList(sphere);pop();
 }
 pop();
}
void renderRail(){
 static GLuint fixed=0;
 if(!fixed){
 fixed=glGenLists(1);glNewList(fixed,GL_COMPILE);
 for(int j=0;j<76;j++){
  F t=j/76.,u=(j+1)/76.;P a=railPoint(t),b=railPoint(u),d=b-a;
  F len=d.len();P side{d.z/len,-d.x/len};F y=(height(a)+height(b))*.5;
  if(j%2==0){
   at((a.x+b.x)*.5,y+.045,(a.z+b.z)*.5);
   turn(atan2(d.x,d.z)*360/tau);box(0,0,0,1.65,.16,.24,0x54453b);pop();
  }
  for(F k:{-.44,.44}){
   P p=a+side*k,q=b+side*k;
   at(p.x,height(a)+.138,p.z);
   P w=q-p;F dy=height(b)-height(a);
   branch(0,0,0,w.x,dy,w.z,.050,0x373f46);pop();
   pairedLine(p,q,y+.182,.079,0x838f95);
  }
 }
 for(int i=0;i<2;i++){
  P p=entrances[i];F y=height(p);
  at(p.x,y,p.z);
  for(int j=-4;j<=4;j++)box(0,.072,j*.23,2.75,.16,.206,j%2?0x87654e:0x73543f);
  box(1.53,.92,-.59,.14,1.85,.16,0x4e423b);box(1.53,1.30,-.58,.87,.33,.11,i?0xaf6c42:0xb08156);
  box(1.54,1.88,-.53,.22,.31,.21,0xffbe64);pop();
  groundLight(p+P{1.21,-.35},1.6,1.48,0xffbf6a,.27);
 }
 surfaceShaft();glEndList();
 }
 glCallList(fixed);trainModel(g.trainT);
 if(g.freight||g.delivery){
  F t=g.freight?g.trainT:0;
  P q=railPoint(t),dir=railDirection(t);dir=dir*(1/dir.len());
  P p=g.freight?q-dir*2.72:entrances[0]+P{-.87,.04};
  at(p.x,height(p),p.z);turn(atan2(dir.x,dir.z)*360/tau);
  box(0,.34,0,1.17,.34,1.62,0x533a2c);
  for(int k:{-1,1}){
   box(k*.55,.68,0,.11,.41,1.62,0x8e5035);
   box(0,.68,k*.76,1.18,.41,.11,0x603a27);
   for(int j:{-1,1})oval(.52*k,.18,.58*j,.105,.195,.195,0x29282c);
  }
  if(g.freight==3||g.delivery)for(int k=0;k<12;k++)
   oval(.34*cos(k*2.4),.81+.07*cos(k),.58*sin(k*4.2),.21,.19,.22,k%2?0x86573c:0xbc7b49);
  pop();
 }
}
void renderCave(){
 // The walls, boulders and iron seams are meshes around a walkable chamber.
 glDisable(GL_FOG);
 // The chamber floor uses the snow relief texture tinted to blue slate.
 glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,ground);
 for(int j=-50;j<40;j++){
  glBegin(GL_TRIANGLE_STRIP);
  for(int i=-48;i<=48;i++)for(int k:{j,j+1}){
   F x=i*.18,z=k*.18;
   F edge=min(8.55-abs(x),min(z+9.,7.25-z));
   F light=clamp(.54+.37*noise(x*1.32,z*1.4)+.16*hash2(i,k),.4,1.)*clamp(edge,.12,1.);
   color(0x465265,light);
   glTexCoord2d(.23+x*.019,.4+z*.018);v(x,-.043,z);
  }
  glEnd();
 }
 glDisable(GL_TEXTURE_2D);
 for(int j=-6;j<=6;j++){
  at(1.47*j,.02,-9.6);turn(57*j);crag(1.67,2.7+hash2(j,6)*2.8,1.54,false);pop();
 }
 for(int j=0;j<3;j++){
  auto q=oreSites[j];groundLight(q,1.68,1.41,0x121b25,.83);
  at(q.x,0,q.z);
  if(g.veins[j]){
   glScaled(1,.79+.027*g.veins[j],1);
   crag(.81,.86,.68,false);
   glEnable(GL_LIGHTING);
   for(int i=-3;i<=3;i++){
    F a=i*2.4;
    at(.56*cos(a),.49+.23*cos(a*.68),.43*sin(a));turn(i*27);glRotated(i*17,1,0,0);
    oval(0,0,0,.231,.127,.164,i%2?0xd79055:0xa95235);pop();
   }
   glDisable(GL_LIGHTING);
  }else crag(.67,.17,.49,false);
  pop();
 }
 for(int i=-4;i<=3;i++)for(int side:{-1,1}){
  F s=hash2(i,side);
  at(side*(8.1+.3*s),.08,i*2.12);turn(39*i);crag(1.4,1.73+s,1.45,false);pop();
 }
 at(pool.x,-.058,pool.z);
 oval(0,0,0,2.38,.06,1.82,0x182e3f);
 oval(0,.032,0,2.24,.044,1.7,0x337684);
 oval(.025,.058,-.11,1.81,.025,1.37,0x245e70);
 for(int k=0;k<4;k++){
  F a=fmod(g.time*.42+k*.25,1.);
  color(0x83dfd8,1,.43*(1-a));
  glBegin(GL_LINE_LOOP);
  for(int j=0;j<50;j++){F t=j*tau/50;v(cos(t)*(a+.06)*1.75,.098,sin(t)*(a+.06)*1.25);}
  glEnd();
 }
 for(int i=0;i<21;i++){
  F t=i*tau/21;
  at(cos(t)*2.33,.066,sin(t)*1.77);
  turn(i*27);crag(.37+.08*cos(i),.21+.1*sin(i),.31,false);pop();
 }
 pop();
 for(int k:{-7,-3,2,5}){
  F z=k+.2;
  for(int j:{-1,1}){
   F x=j*4.84;box(x,1.08,z,.23,2.23,.29,0x635247);
   box(x,1.59,z+.17,.23,.31,.18,0xf4a75b);
   groundLight({x,z+.34},2.7,2.35,0xf7a058,.34);
  }
  if(k==-7)box(0,2.10,z,9.7,.28,.27,0x51463e);
 }
 at(liftDown.x,0,liftDown.z);
 box(0,.19,0,1.65,.36,1.18,0x74543c);
 for(int j:{-1,1})box(j*.45,1.25,.26,.15,2.42,.16,0x9b7753);
 for(int i=1;i<=7;i++)box(0,.25+i*.29,.27,1.0,.091,.13,0x987453);
 pop();groundLight(liftDown,2.4,2.3,0xffa953,.40);
}
