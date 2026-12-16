GLuint sphere,rod;
void createGeometry(){
 sphere=glGenLists(2);rod=sphere+1;
 glNewList(sphere,GL_COMPILE);
 for(int i=0;i<10;i++){
  glBegin(GL_TRIANGLE_STRIP);
  for(int j=0;j<=16;j++)for(int k:{i,i+1}){
   F a=tau*j/16,b=tau*(k-5)/20;
   F x=cos(a)*cos(b),y=sin(b),z=sin(a)*cos(b);
   glNormal3d(x,y,z);v(x,y,z);
  }glEnd();
 }
 glEndList();
 glNewList(rod,GL_COMPILE);
 glBegin(GL_TRIANGLE_STRIP);
 for(int j=0;j<=16;j++){
  F a=tau*j/16;glNormal3d(cos(a),0,sin(a));v(cos(a),0,sin(a));v(cos(a),1,sin(a));
 }glEnd();
 for(int i:{0,1}){
  glNormal3d(0,i*2-1,0);glBegin(GL_TRIANGLE_FAN);v(0,i,0);
  for(int j=0;j<=16;j++)v(cos(j*tau/16),i,sin(j*tau/16));glEnd();
 }glEndList();
 glEnable(GL_COLOR_MATERIAL);glEnable(GL_NORMALIZE);glEnable(GL_LIGHT0);
 GLfloat ambient[]={.51f,.59f,.7f,1},sun[]={.68f,.61f,.52f,1};
 glLightModelfv(GL_LIGHT_MODEL_AMBIENT,ambient);glLightfv(GL_LIGHT0,GL_DIFFUSE,sun);
}
void oval(F x,F y,F z,F w,F h,F d,int c){
 at(x,y,z);glScaled(w,h,d);color(c);glCallList(sphere);pop();
}
void branch(F x,F y,F z,F dx,F dy,F dz,F r,int c){
 at(x,y,z);F len=sqrt(dx*dx+dy*dy+dz*dz);
 turn(atan2(dx,dz)*360/tau);glRotated(acos(dy/len)*360/tau,1,0,0);
 glScaled(r,len,r);color(c);glCallList(rod);pop();
}
void bone(F,F,F,F,F,F,F,F,int);
#include "woodwork.inl"
#include "snowpack.inl"
void model(int m){
 glEnable(GL_LIGHTING);
 if(m==Tree){
  branch(0,-.25,0,0,.68,0,.17,0x564434);
  oval(0,.43,0,.18,.045,.18,0xecd4a4);
 }else if(m==Stone){
  boulder(1);at(.86,.04,.35);boulder(.36);pop();
 }else if(m==Wood){
  for(int i=-1;i<=1;i++){
   at(.1*i,.09,i*.19);turn(11*i);logwood(-.73,0,0,1.46,0,.098,0x614331);
   oval(.1,.086,0,.49,.056,.08,0xf4f6fb);pop();
  }
  logwood(-.71,.247,-.2,1.28,.53,.12,0x725139);
 }else if(m==Berries){
  for(int i=0;i<14;i++){
   turn(137);F x=.35+.41*sin(i*19),y=.54+.27*cos(7*i);
   branch(0,-.08,0,x,y,.11,.018,0x593929);
   branch(x*.6,y*.55,.07,x*.52,.18,-.18,.012,0x593929);
   for(int k=-2;k<=2;k++){
    F s=.053*k;
    bone(x*.67,y*.61,.07,x+s,y+.133*sin(k*2+i),s-.09,.009,.002,0x6b4936);
    oval(x+s,y+.133*sin(k*2+i),s-.088,.026,.032,.026,0x9a2731);
   }
   oval(x,y,.11,.034,.034,.034,0xab2631);
   oval(x+.087,y-.06,.1,.032,.034,.031,0x911725);
  }
 }else if(m>=Iron){
  at(0,0,0);boulder(1.03);pop();
  int base=m==Iron?0xbb7560:m==Gold?0xffc14f:0x54d9e9;
  for(int i=0;i<7;i++){
   F x=.57*cos(i*2.4),z=.41*sin(i*2.4);
   at(x,.32+.13*cos(i*3.5),z);
   turn(43*i+22);glRotated(11*i,0,0,1);
   if(m==Gem){
    glDisable(GL_LIGHTING);
    F h=.28+.045*(i%3),r=.12;
    for(int j=0;j<5;j++){
     F a=j*tau/5,b=(j+1)*tau/5;
     glBegin(GL_TRIANGLES);color(base,.72+.13*(j%3));v(0,h,0);v(r*cos(a),0,r*sin(a));v(r*cos(b),0,r*sin(b));
     color(base,.53+.11*(j%3));v(0,-h*.34,0);v(r*cos(b),0,r*sin(b));v(r*cos(a),0,r*sin(a));glEnd();
    }
    glEnable(GL_LIGHTING);
   } else oval(0,.03,0,m==Gold?.165:.18,m==Gold?.078:.11,.112,base);
   pop();
  }
 }else{
  glDisable(GL_LIGHTING);
  box(0,.36,0,1.25,.72,.89,0xad663a);for(int i:{-1,1})box(.41*i,.36,0,.086,.75,.92,0x253c44);
  glEnable(GL_LIGHTING);oval(0,.73,0,.62,.078,.43,0xe8f1fe);
 }
 glDisable(GL_LIGHTING);
}
void cabin(){
 glEnable(GL_LIGHTING);

 at(0,0,0);if(g.stage==1)glScaled(1,.14+.86*g.reveal,1);
 for(int i=0;i<14;i++)branch(-2,.13,-1.57+i*.243,4,0,0,.145,0x785438);
 pop();
 if(g.stage==1){glDisable(GL_LIGHTING);return;}
 at(0,0,0);if(g.stage==2)glScaled(1,.10+.90*g.reveal,1);
 for(int i=0;i<10;i++){
  F y=.29+i*.205;int c=i%2?0x725039:0x62402b;
  logwood(-2.22,y,-1.52,4.44,0,.124,c);
  for(int j:{-1,1}){
   logwood(j*1.93,y+.07,-1.82,0,3.64,.126,c);
   logwood(.53*j,y,1.5,1.68*j,0,.12,c);
  }
 }
 pop();
 if(g.stage>=3){
  at(0,.63*(1-g.reveal)*(1-g.reveal),0);
  roofSnow();
  for(int i=-11;i<=11;i++){
   F z=i*.19;
   for(int j:{-1,1}){
    branch(0,3.37,z,j*2.46,-1.18,0,.13,0x4e3728);
   }
  }
  for(int i=0;i<6;i++){
   F w=2.07-i*.35;logwood(-w,2.32+i*.182,1.5,w*2,0,.116,0x63442e);
  }
  for(int i=0;i<6;i++){
   F w=2.07-i*.35;logwood(-w,2.32+i*.182,-1.5,w*2,0,.116,0x63442e);
  }
  for(int side:{-1,1}){
   branch(0,3.32,2.068,side*2.45,-1.19,0,.093,0x704928);
   branch(side*1.89,1.63,1.66,side*.18,.62,.42,.076,0x694f37);
   drift(side*1.72,-.019,1.61,1.16,.394,.721,side+3);
   drift(side*1.99,-.05,0,.71,.432,1.81,side+22);
  }
  branch(-1.42,2.56,-.72,0,1.56,0,.12,0x34383a);
  for(int i=0;i<3;i++)branch(-1.42,3.38+i*.36,-.72,0,.061,0,.137,0x191d21);
  for(int j:{-1,1})branch(-1.42+.108*j,4.12,-.72,0,.158,0,.013,0x313135);
  bone(-1.42,4.25,-.72,-1.42,4.34,-.72,.209,.04,0x48515a);
  glDisable(GL_LIGHTING);
  for(int j:{-1,1}){
   F x=1.27*j;
   box(x,1.352,1.63,.892,.96,.1,0x251914);
   for(int p:{-1,1}){
    box(x+p*.413,1.36,1.708,.069,1,.14,0x906949);
    box(x,1.36+p*.458,1.716,1.02,.096,.19,0x8a6241);
    for(int q=-1;q<=1;q++)
     box(x+p*.18,1.36+q*.267,1.7,.329,.239,.041,q==0?0xffc76b:q==1?0xe98d37:0xf2ab51);
   }
   glEnable(GL_LIGHTING);
   drift(x,.94,1.79,.488,.107,.163,j);
   drift(x,1.86,1.757,.504,.074,.117,j+2);
   glDisable(GL_LIGHTING);
  }
  material(grain);
  for(int j:{-1,1})box(.515*j,1.219,1.58,.132,2.063,.214,0x493020);
  box(0,2.21,1.61,1.27,.18,.221,0x79553b);
  for(int i=0;i<3;i++)box(0,.206-i*.08,1.71+i*.24,1.38,.105,.32,0x805f41);
  material(0);
  pop();
 }
 glDisable(GL_LIGHTING);
}
void cabinDoor(){
 if(g.stage<2)return;
 F gap=(g.pos-g.home-P{0,1.56}).len();
 at(-.46,.258,1.54);turn(clamp((1.63-gap)*127.,0.,98.));
 material(grain);
 for(int j=0;j<6;j++)box(.076+j*.154,.93,0,.152,1.869,.086,j%3?0x875e3e:0x785037);
 material(0);
 for(int side:{-1,1}){
  box(.46,.93+.661*side,.06,.904,.118,.061,0x593d2c);
  box(.149,.93+.661*side,.102,.327,.052,.038,0x29292a);
  for(int i=0;i<3;i++)oval(.03+.114*i,.93+.661*side,.127,.013,.013,.012,0x8b7457);
 }
 box(.815,.911,.055,.068,.185,.048,0x252526);
 oval(.815,.921,.107,.042,.036,.046,0xb7925a);
 pop();
 if(g.stage==3){
  glDepthMask(GL_FALSE);
  for(int i=0;i<16;i++){
   F q=fmod(i/16.+(prefs[Still]?0:g.time*.21),1.);
   at(-1.42-q*q*1.81,4.33+2.58*q,-.72+.18*sin(4*q));glScaled(.127+.39*q,.22+.28*q,.13+.19*q);
   color(0x9fa9b1,1,.105*(1-q));glCallList(sphere);pop();
  }
  glDepthMask(GL_TRUE);
 }
 glDisable(GL_LIGHTING);
}
#include "rigs.inl"
#include "walker.inl"
