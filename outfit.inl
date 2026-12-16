// Folded fabric wrapped around an articulated bone.
void sleeve(F x,F y,F z,F bx,F by,F bz,F w,F r,int tint){
 F dx=bx-x,dy=by-y,dz=bz-z,d=max(.01,sqrt(dx*dx+dy*dy+dz*dz));
 at(x,y,z);turn(atan2(dx,dz)*360/tau);glRotated(acos(clamp(dy/d,-1.,1.))*360/tau,1,0,0);
 for(int i=0;i<11;i++){
  glBegin(GL_TRIANGLE_STRIP);
  for(int j=0;j<=20;j++)for(int k:{i,i+1}){
   F a=j*tau/20,t=k/11.,c=cos(a),s=sin(a);
   F crease=sin(28*t+2*sin(3*a+7*t))*(.044+.051*t);
   F radius=mix(w,r,t)*(1+crease+.034*sin(5*a+3*t));
   glNormal3d(c,(w-r)/d+.21*sin(4*a+t*29),s);color(tint,1.14+crease*2.61+.096*cos(6*a));
   v(c*radius,d*t+.009*sin(4*a+7*t),s*radius);
  }glEnd();
 }
 pop();
}
void hood(){
 material(flecks);
 oval(0,.202,-.055,.198,.235,.209,0x6a4a33);
 oval(0,.206,.068,.154,.183,.111,0x34251c);
 oval(0,.213,.13,.115,.147,.092,0xd4996d);
 oval(0,.109,.145,.108,.096,.087,0x382617);
 oval(0,.311,.065,.146,.084,.164,0x503b2c);
 oval(0,.293,.105,.149,.031,.148,0x3c332b);
 oval(0,.025,0,.225,.078,.191,0x664131);
 for(int k=0;k<8;k++){
  glBegin(GL_TRIANGLE_STRIP);
  for(int j=0;j<=64;j++)for(int i:{k,k+1}){
   F a=j*tau/64,t=i*tau/8,s=sin(a),c=cos(a),u=hash2(j%64,i%8);
   F w=.052+.016*u;
   glNormal3d(c*cos(t),s*cos(t),sin(t));
   color(tintMix(0x684d32,0xe6d1a4,.76*u+.22*cos(t)+.15));
   v((.17+w*cos(t))*c,.207+(.194+w*cos(t))*s,.128+.021*s+w*sin(t));
  }glEnd();
 }
 glBegin(GL_TRIANGLES);
 for(int j=0;j<1900;j++){
  F a=j*2.39996,t=hash2(j,1)*tau,c=cos(a),s=sin(a),q=hash2(j,23);
  F x=(.17+.055*cos(t))*c,y=.207+(.194+.055*cos(t))*s,z=.128+.021*s+.054*sin(t);
  F h=.009+.026*hash2(j,17);
  glNormal3d(c*cos(t),s*cos(t),sin(t));
  color(tintMix(0x694e35,0xefd7b5,q*.69+.32*cos(t)+.17));
  v(x,y,z);v(x-.008*s,y+.008*c,z+.004);
  v(x+h*cos(t)*c+.008*sin(j),y+h*cos(t)*s-.018,z+h*sin(t));
 }
 glEnd();
 material(0);
 for(int j:{-1,1}){
  at(j*.055,.221,.196);turn(j*21);
  oval(0,0,0,.032,.013,.014,0x9e644b);
  oval(0,.002,.011,.019,.007,.009,0x281d17);
  bone(-.038*j,.017,.012,.041*j,.031,-.001,.012,.007,0x34251c);
  pop();
  oval(j*.083,.156,.18,.025,.053,.029,0x443023);
  bone(0,.144,.229,.061*j,.122,.213,.015,.011,0x291c17);
 }
 bone(0,.219,.207,0,.168,.229,.013,.018,0xc38762);
 oval(0,.164,.232,.023,.016,.018,0xdb9e73);
 glBegin(GL_TRIANGLES);
 for(int j=0;j<170;j++){
  F x=.092*cos(j*2.4),y=.091+.064*hash2(j,52),z=.14+.092*sqrt(max(0.,1-x*x/.0117));
  glNormal3d(x*8,-.33,.95);color(tintMix(0x241e17,0x805a3e,hash2(j,3)));
  v(x,y,z);v(x+.009,y,z);v(x*.78,y-.042-.05*hash2(j,4),z);
 }
 glEnd();
}

