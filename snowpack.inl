// Rounded wind lips, settled snow, and fractured stone.
void drift(F x,F y,F z,F w,F h,F d,int seed){
 at(x,y,z);glScaled(w,h,d);
 for(int j=0;j<6;j++){
  glBegin(GL_TRIANGLE_STRIP);
  for(int i=0;i<=24;i++)for(int k:{j,j+1}){
   F a=tau*i/24,t=k/6.,r=1.-t;
   F v0=1+.13*sin(3*a+seed)+.071*sin(7*a+seed*.17)+.053*cos(4*a+3*t);
   F u=cos(a)*r*v0,b=sin(a)*r*v0;
   F rise=.96-r*r*(1.36+.12*sin(a*4+t))+.065*sin(u*6+seed)*cos(b*7);
   glNormal3d(2.43*u+.15*sin(a*6)*r,1,2.54*b-.19*cos(a*3)*r);
   color(0xd8e7f6,1-.19*pow(r,5));v(u+.16*t,rise,b);
  }glEnd();
 }
 pop();
}
void boulder(F s){
 at(0,0,0);glScaled(s,s,s);
 material(flecks);
 for(int j=0;j<5;j++){
  glBegin(GL_TRIANGLE_STRIP);
  for(int i=0;i<=16;i++)for(int k:{j,j+1}){
   F a=tau*i/16;
   F r=(1+.12*sin(3*a)+.066*cos(7*a))*(k==5?0:k==4?.56:k==3?.76:k==2?.91:1.);
   F y=(k==0?-.29:k==1?.12:k==2?.32:k==3?.4:k==4?.51:.55)+.093*r*cos(a*2+k*.51);
   F h=hash2(i%16,k);
   glNormal3d(cos(a)+.29*sin(a*6+k),k<2?.18:k<4?.72:1.88,sin(a)+.37*cos(5*a+k));
   color(k==3?0x91948c:k==1?0x48494a:0x626368,.74+.46*h);
   v(r*cos(a)*.91+.14*y,y,r*sin(a)*.64);
  }glEnd();
 }
 material(0);drift(.033,.396,0,.86,.321,.59,7);
 drift(-.46,.012,.32,.61,.202,.38,3);pop();
}
// A single wrapped blanket over both roof pitches, including its underside.
void mantle(F w,F d,F peak,F pitch,F thick){
 auto rise=[&](F x,F z){
  return peak-pitch*sqrt(x*x+.066)+.061*sin(x*2.4+z)*cos(z*2.96)+.032*cos(z*5+x*4)+.043*(noise(x*4,z*4)-.5);
 };
 for(int j=-26;j<26;j++){
  glBegin(GL_TRIANGLE_STRIP);
  for(int i=-34;i<=34;i++)for(int k:{j,j+1}){
   F u=i/34.,t=k/26.;
   F x=u*w,z=t*d;
   F a=pow(abs(u),12),b=pow(abs(t),13),rim=max(a,b);
   F variation=noise(8*x,8*z);
   x+=a*.086*sin(7*z+x);z+=b*.05*sin(8*x+z);
   F drop=thick*(.66+.39*variation)*rim;
   F y=rise(x,z)-drop;
   F nx=(rise(x-.05,z)-rise(x+.05,z))*10+1.74*a*u;
   F nz=(rise(x,z-.05)-rise(x,z+.05))*10+1.96*b*t;
   glNormal3d(nx,1,nz);
   color(0xdae8f4,.99+.034*variation-.079*rim);v(x,y,z);
  }glEnd();
 }
 for(int edge:{0,1})for(int side:{-1,1}){
  int n=edge?26:34;
  glBegin(GL_TRIANGLE_STRIP);
  for(int i=-n;i<=n;i++){
   F x=(edge?side:i/34.)*w,z=(edge?i/26.:side)*d;
   F variation=noise(8*x,8*z);
   x+=pow(abs(x/w),12)*.086*sin(7*z+x);z+=pow(abs(z/d),13)*.05*sin(8*x+z);
   F y=rise(x,z)-thick*(.66+.39*variation);
   glNormal3d(edge?side:0,.03,edge?0:side);color(0xc6d9ee);v(x,y,z);
   glNormal3d(edge?side:0,-1,edge?0:side);color(0x92a9c2);
   v(x*(edge?.86:1),y-.068-.14*variation,z*(edge?1:.86));
  }glEnd();
  for(int i=0;i<23;i++){
   if(hash2(i,edge+side)<.54)continue;
   F t=hash2(i,side+7)*1.94-.97;
   F x=w*(edge?side*.95:t),z=d*(edge?t:side*.95);
   F y=rise(x,z)-thick*.74;
   bone(x,y,z,x+.009,y-.12-.217*hash2(i,3),z,.015+.023*hash2(i,33),.002,0xb7d1e2);
  }
 }
}
void roofSnow(){mantle(2.674,2.285,3.87,.48,.293);}

