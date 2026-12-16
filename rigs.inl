#include "pelt.inl"
void bone(F x,F y,F z,F bx,F by,F bz,F w,F r,int tint){
 F dx=bx-x,dy=by-y,dz=bz-z,d=sqrt(dx*dx+dy*dy+dz*dz);
 if(d<.0001)return;
 at(x,y,z);turn(atan2(dx,dz)*360/tau);glRotated(acos(clamp(dy/d,-1.,1.))*360/tau,1,0,0);
 glBegin(GL_TRIANGLE_STRIP);
 for(int i=0;i<=10;i++){
  F c=cos(i*tau/10),s=sin(i*tau/10);glNormal3d(c,(w-r)/d,s);color(tint);
  v(c*w,0,s*w);v(c*r,d,s*r);
 }
 glEnd();pop();
}
void critter(P p,int species,F yaw,F phase,F gait,F id){
 bool deer=species==0,fox=species==1,dog=species==2;
 F size=deer?1.37:fox?.745:.948,clock=g.time+id;
 F speed=gait*5.,move=ease(speed/.74),run=ease((speed-1.24)/2.91);
 F bound=ease((speed-3.28)/1.41),trot=ease((speed-.94)/1.22)*(1.-bound);
 F legs=deer?.74:.466;
 F wave=sin(phase-.87),compression=cos(phase*2-1.02);
 F bob=move*mix(-(.016+.021*trot)*compression,(deer?.098:.072)*wave+.019,bound);
 F breath=.009*sin(clock*3.7)*(1-move),back=legs+.11+bob+breath;
 F pitch=move*(2.1*sin(phase*2-.28)+bound*10*cos(phase-.75));
 F sway=move*(1.-bound)*.026*sin(phase);
 int coat=dog?0x636866:fox?0xb25929:0x916747;
 int belly=dog?0xfcfff4:fox?0xfde2ba:0xd4b085;
 int dark=dog?0x242830:fox?0x39281f:0x473426;
 F floor=worldFloor(p);
 groundLight(p,.67*size,.73*size,0x1b334b,.48);
 at(p.x,floor,p.z);turn(yaw);glScaled(size,size,size);glEnable(GL_LIGHTING);material(flecks);
 at(sway,back,0);glRotated(pitch,1,0,0);
 loft({{-.55,.014,.034,.062},{-.51,.007,.121,.14},{-.443,.006,.165,.194},
       {-.337,0,.181,.221},{-.221,.026,.171,.19},{-.107,.015,.167,.185},
       {.006,-.01,.177,.218},{.131,.004,.179,.235},{.242,.01,.192,.259},
       {.323,.019,.183,.243},{.389,.038,.15,.224},{.461,.065,.121,.163},{.511,.084,.051,.08}},coat,belly,true);
 if(dog)loft({{-.525,.079,.041,.06},{-.401,.109,.142,.128},{-.27,.134,.158,.101},
  {-.113,.135,.154,.091},{.076,.126,.169,.107},{.242,.154,.161,.13},{.398,.155,.11,.106},{.44,.16,.023,.046}},dark,coat,true);
 pop();
 for(int side:{-1,1})for(int row:{-1,1}){
  bool front=row==1;
  F x=side*(front?.103:.117),z=row*.313;
  // Four-beat walk, diagonal trot, then gathered and extended suspension.
  F offset=(side==1?.5:0)+(front?0:.738-.238*ease((speed-.91)/1.23));
  F gallop=(side==1?.082:0)+(front?0:.473);
  F t=cycle(phase/tau+mix(offset,gallop,bound));
  F contact=.668-.20*ease((speed-.86)/1.52)-.178*bound;
  F u=clamp((t-contact)/(1-contact),0.,1.),arc=sin(u*tau*.5);
  F stride=gaitCycle(species,speed)/size;
  F swing=stride*(contact*.5-t+ease(u));
  F foot=z+swing*move;
  F lift=(.086+.177*run)*arc*arc*(1.+.31*cos(u*tau*.5))*move;
  F top=back-pitch*tau/360*z;
  F rad=yaw*tau/360;
  P global=p+P{x*cos(rad)+foot*sin(rad),-x*sin(rad)+foot*cos(rad)}*size;
  F sole=.047+lift+clamp((worldFloor(global)-floor)/size,-.115,.145);
  F jointZ=z+(front?-.073:.125)+.42*(foot-z)+(front?.115:.086)*arc*move;
  F jointY=mix(sole,top,.54)+.12*lift;
  F ankleZ=foot+(front?.012:-.075)-(front?.117:.068)*arc*move;
  F ankleY=sole+(deer?.19:.11)+lift*.12;
  F bulk=front?.085:.096;
  int sock=fox?dark:dog?belly:coat;
  limb(x,{{top+.137,z,.035,.055,coat},{top+.048,z,bulk,.116,coat},
     {top-.063,z,bulk*1.11,front?.109:.152,coat},
     {mix(top,jointY,.57),mix(z,jointZ,.62),bulk*.91,front?.081:.108,coat},
     {jointY+.043,jointZ,.054,.064,coat},{jointY,jointZ,.048,.055,dog?belly:coat},
     {mix(jointY,ankleY,.37),mix(jointZ,ankleZ,.39),.037,.042,sock},
     {ankleY+.036,ankleZ,.027,.034,sock},{ankleY,ankleZ,.033,.044,sock},
     {sole+.032,foot-.013,.031,.039,dog?belly:dark},{sole,foot,.036,.033,dog?belly:dark}});
  int hoof=dog?belly:0x282426;
  oval(x,sole-.009,foot+.019,deer?.036:.052,.038,deer?.054:.066,hoof);
  if(!deer)for(int j=-1;j<=1;j++)oval(x+j*.029,sole-.021,foot+.066,.021,.025,.037,hoof);
 }
 // Idle animals scan the trail and periodically lower their heads to graze.
 F graze=pow(max(0.,sin(clock*(deer?.91:.74))),3.)*(1-move)*(deer?1.:dog?.32:.46);
 F watch=(1-move)*sin(clock*1.33);
 at(sway,back+.041-pitch*.0048,.274);turn(watch*16);
 glRotated((deer?13:10)*run+graze*125+sin(phase*2)*move*3+pitch*.47+watch*3,1,0,0);
 F neck=deer?.491:.248;
 at(0,0,0);glRotated(-90,1,0,0);
 loft({{-.138,-.018,.104,.127},{-.027,-.087,.189,.188},{.086,-.137,.185,.191},
       {neck*.68,-.168,deer?.127:.153,deer?.151:.181},{neck,-.217,deer?.094:.123,.129},
       {neck+.062,-.229,.067,.072}},coat,belly,true);
 pop();
 if(dog){
  bone(0,.125,.136,0,.164,.155,.187,.18,0x813628);
  oval(0,.089,.329,.032,.042,.014,0xe3af52);
 }
 at(0,neck,.235);turn(watch*12);
 glRotated(6+8*sin(clock*1.85)*(1-gait)-graze*51,1,0,0);
 F w=deer?.112:fox?.136:.148,nose=deer?.333:fox?.317:.286;
 loft({{-.159,.004,.027,.042},{-.111,.018,w*.79,.109},{-.052,.032,w*.944,.133},
       {.024,.028,w,.144},{.081,.012,w*.955,.129},{.135,.004,w*.763,.1},
       {.175,-.017,w*.58,.084},{nose-.065,-.039,.062,.063},{nose-.022,-.045,.054,.049},
       {nose,-.039,.039,.034}},dog?dark:coat,belly,true);
 if(dog){
  loft({{.073,.086,.019,.061},{.135,.042,.044,.071},{.184,-.008,.086,.076},{.261,-.039,.061,.061},{.287,-.041,.052,.028}},belly,belly,true);
 }
 for(int j:{-1,1}){
  at(j*w*.682,.109,-.027);glRotated(-j*(deer?52:17)+4*sin(clock*4+j)+9*pow(max(0.,cos(clock*2.41+j)),12.),0,0,1);
  turn(j*19);ear(deer,deer?coat:dark);pop();
  if(!deer){
   at(j*w*.695,-.041,.074);turn(-j*36);
   oval(0,0,0,.046,.066,.115,belly);pop();
  }
  oval(j*w*.685,.047,.124,.019,.013,.018,0x141413);
  oval(j*w*.724,.052,.137,.005,.004,.004,0xf2f8fd);
  if(dog)oval(j*.084,.083,.112,.029,.015,.024,0xe4dfca);
  bone(.056*j,-.067,nose-.012,j*w*.58,-.062,.149,.006,.004,dark);
  if(deer){
   bone(j*.072,.146,0,j*.183,.415,-.096,.026,.017,0xa88e6e);
   bone(j*.183,.415,-.096,j*.231,.561,-.171,.017,.003,0xe2d5b9);
   for(int k=0;k<3;k++)bone(j*(.101+.034*k),.227+.087*k,-.027-.031*k,
    j*(.167+.062*k),.326+.103*k,.091,.013,.002,0xd6c09e);
  }
 }
 material(0);oval(0,-.035,nose,.047,.029,.032,0x1f1d1b);
 pop();pop();
 at(sway,back+.045+pitch*.007,-.424);glRotated(pitch-13*run,1,0,0);
 turn(sin(clock*(dog?5:2)+move*sin(phase-.72))*(dog?(kai.fed>0?38:23):12)*(1.-.63*run));
 material(flecks);
 if(deer)bone(0,.052,0,0,-.166,-.149,.072,.028,0xe6d4b5);
 else brushTail(dog,phase,gait,coat,belly);
 material(0);
 pop();glDisable(GL_LIGHTING);pop();
}
void drawWildlife(P cam){
 for(auto& a:wildlife)if((a.pos-cam).len()<g.zoom*3)
  critter(a.pos,a.kind,a.yaw,a.phase,a.blend,a.home.x);
}
void drawDog(){if(!g.riding)critter(kai.pos,2,kai.yaw,kai.phase,kai.pace,1);}
