// Blend the dorsal coat through guard hairs into a light winter undercoat.
int tintMix(int a,int b,F t){
 t=clamp(t,0.,1.);
 int c=0;
 for(int k:{0,8,16})c|=int(mix((a>>k)&255,(b>>k)&255,t))<<k;
 return c;
}
struct Ring {F z,y,w,h;};
void loft(initializer_list<Ring> rings,int upper,int lower,bool pelt=false){
 int n=int(rings.size());auto pts=rings.begin();
 auto point=[&](int k,int i,bool hair){
  F theta=tau*i/32,c=cos(theta),s=sin(theta);
  Ring p=pts[k],a=pts[max(0,k-1)],b=pts[min(k+1,n-1)];
  F slope=-(s*(b.y-a.y)+s*s*(b.h-a.h)+c*c*(b.w-a.w))/max(.01,b.z-a.z);
  F grain=hash2(i%32,k),d=pelt?.971+.066*grain:1;
  glNormal3d(c,s*p.w/max(.03,p.h),slope);
  F bib=pelt?.52-1.58*(s+.34)+.48*(grain-.5):-.94*s;
  int tint=tintMix(upper,lower,bib);
  color(tint,pelt?.87+.39*grain:1.);
  F x=c*p.w*d,y=p.y+s*p.h*d;
  v(x,y,p.z);
  if(hair){
   F reach=.015+.024*grain;
   v(x+.008*c,y-.008,p.z+.009);
   color(tint,1.08);v(x+reach*.35*c,y+reach*(s*.41-.55),p.z-reach);
  }
 };
 for(int k=1;k<n;k++){
  glBegin(GL_TRIANGLE_STRIP);
  for(int i=0;i<=32;i++){point(k-1,i,false);point(k,i,false);}
  glEnd();
 }
 if(pelt){
  glBegin(GL_TRIANGLES);
  for(int k=1;k<n-1;k++)for(int i=0;i<32;i++)point(k,i,true);
  glEnd();
 }
}
// Taper along the leg's line of action, keeping the hock and paw continuous.
struct Section {F y,z,w,d;int tint;};
void limb(F x,initializer_list<Section> path,F crease=0){
 auto p=path.begin();int n=int(path.size());
 for(int j=1;j<n;j++){
  glBegin(GL_TRIANGLE_STRIP);
  for(int i=0;i<=16;i++)for(int k:{j-1,j}){
   auto a=p[max(0,k-1)],b=p[min(n-1,k+1)],q=p[k];
   F c=cos(i*tau/16),s=sin(i*tau/16),f=hash2(k,i%16)-.5;
   F slope=(s*(b.z-a.z)+c*c*(b.w-a.w)+s*s*(b.d-a.d))/max(.025,a.y-b.y);
   glNormal3d(c,slope+f*crease*4,s);color(q.tint,.96+f*(.17+crease*1.2));
   v(x+c*q.w*(1+crease*f),q.y+.042*f*crease,s*q.d*(1+crease*f)+q.z);
  }glEnd();
 }
}
void ear(bool deer,int color0){
 for(int i=0;i<5;i++){
  glBegin(GL_TRIANGLE_STRIP);
  for(int j=0;j<=16;j++)for(int k:{i,i+1}){
   F t=k*.2,a=tau*j/16;
   F w=deer?.073*pow(max(0.,sin(t*2.84+.30159)),.69):.081*(1-t*t);
   F s=sin(a);
   glNormal3d(cos(a),t*.44,s);
   color(s>.55&&k>0&&k<5?0xb78773:color0,.76+.34*t);
   v(w*cos(a),t*(deer?.208:.161),w*s*.45-.037*t);
  }glEnd();
 }
}
void brushTail(bool dog,F phase,F gait,int coat,int belly){
 F y[17]={},z[17]={},ang[17];
 for(int k=0;k<=16;k++){
  F t=k/16.;
  ang[k]=(dog?.06+t*(2.86-1.85*ease(gait)):-.83+.98*t+.51*ease(gait))+.21*sin(phase-t*4)*gait+.058*cos(g.time*3-3*t);
  if(k){z[k]=z[k-1]-.049*cos(ang[k]);y[k]=y[k-1]+.049*sin(ang[k]);}
 }
 for(int i=0;i<16;i++){
  glBegin(GL_TRIANGLE_STRIP);
  for(int j=0;j<=16;j++)for(int k:{i,i+1}){
   F t=k/16.,s=sin(j*tau/16),c=cos(j*tau/16),f=hash2(j%16,k);
   F r=(.069+.057*sin(t*3.91))*(.93+.16*f)*min(1.,(1-t)*4);
   glNormal3d(c,s*cos(ang[k]),s*sin(ang[k]));
   color(tintMix(coat,belly,(dog?.34-s:0)+max(0.,t-.68)*5),.92+.31*f);
   v(c*r,y[k]+s*cos(ang[k])*r,z[k]+s*sin(ang[k])*r);
  }glEnd();
 }
}
