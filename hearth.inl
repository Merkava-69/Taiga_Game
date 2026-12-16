void firepit(){
 static GLuint ring=0;
 if(!ring){
  ring=glGenLists(1);glNewList(ring,GL_COMPILE);
  glEnable(GL_LIGHTING);material(flecks);
  oval(0,-.026,0,.734,.086,.726,0x342e2a);
  for(int i=0;i<13;i++){
   turn(360./13);
   at(.574+.03*sin(i*2),.053,0);
   glScaled(.128+.046*hash2(i,0),.102+.071*hash2(7,i),.147+.035*hash2(8,i));
   for(int j=0;j<4;j++){
    glBegin(GL_TRIANGLE_STRIP);
    for(int k=0;k<=8;k++)for(int q:{j,j+1}){
     F a=k*tau/8,h=hash2(k%8+i,q),r=(q==4?0:q==3?.69:1)*(.83+.37*h);
     glNormal3d(r*cos(a),q*.52-.34,r*sin(a));
     color(i%2?0x766a5c:0x545458,.8+.43*h);
     v(r*cos(a),q*.497-1+.26*h,r*sin(a));
    }glEnd();
   }
   pop();
  }
  material(0);glDisable(GL_LIGHTING);
  for(int i=0;i<84;i++){
   turn(137.5);F x=.49*hash2(i,7);
   oval(x,.054+.062*hash2(1,i),0,.058,.031,.044,i%4?0xb44517:0x37231e);
  }
  glEnable(GL_LIGHTING);
  for(int j=0;j<7;j++){
   turn(51.42);
   at(.45,.094,0);glRotated(-36-9*cos(j*2),0,0,1);
   logwood(-.57,0,0,.604,0,.065+.02*hash2(j,54),0x4f3425);
   for(int k=0;k<4;k++){
    turn(.3);branch(-.51,.057,.039-.024*k,.349,.009,0,.014,0x302622);
   }
   pop();
  }
  glDisable(GL_LIGHTING);
  glEndList();
 }
 glCallList(ring);
}
void firelight(){
 at(g.fire.x,height(g.fire),g.fire.z);
 firepit();glDepthMask(GL_FALSE);
 F time=prefs[Still]?0:g.time;
 for(int j=0;j<21;j++){
  F t=time*8.4+j*2.21,b=.31*hash2(j,52);
  F h=(.54+.19*sin(t)+.19*sin(1.68*t))*(1.-b)+.363;
  F x=b*cos(j*2.4),z=b*sin(j*2.4);
  for(int k=0;k<7;k++){
   glBegin(GL_TRIANGLE_STRIP);
   for(int i=0;i<=7;i++)for(int n:{k,k+1}){
    F q=n/7.,a=tau*i/7,r=(.065+.051*hash2(j,2))*(1-q)*(.84+.3*sin(t+q*9));
    F bend=.134*q*q*sin(10*q-t)-.041*q;
    color(n<2?0xff7218:n<4?0xffd347:n<6?0xff7b12:0xfc3b08,1,(.89-q*.85)*(1-.77*b));
    v(x+bend+r*cos(a),.109+h*q,z+r*sin(a)+.062*q*sin(7*q+t));
   }glEnd();
  }
 }
 for(int j=0;j<prefs[Ember]/3;j++){
  F u=fmod(time*.61+hash2(j,8),1.);
  at(.24*sin(j*22+u*3)-u*u*.42,.37+u*1.68,.26*cos(j*15));
  color(0xffb544,1,1-u);glScaled(.009,.024,.01);glCallList(sphere);pop();
 }
 for(int i=0;i<24;i++){
  F u=fmod(time*.42+i/24.,1.);color(0x787675,1,.063*(1-u));
  at(-u*u+.1*sin(i*27),.624+u*2.86,.076*cos(11*u));glScaled(.14+.34*u,.25+.29*u,.24);glCallList(sphere);pop();
 }
 glDepthMask(GL_TRUE);pop();
}
