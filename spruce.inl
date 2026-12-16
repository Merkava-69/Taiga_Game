// Needle clusters are built once from individual stems and needle strokes.
// Only the fine fringe uses alpha testing. Branches bend in three dimensions
// and the snow mantle has a separate curved surface.
GLuint needles,grove;
void needleMap(){
 constexpr int n=256;
 vector<unsigned char> pix(n*n*4);
 auto mark=[&](F x,F y,F dx,F dy,F width,F tone){
  int count=int(hypot(dx,dy)*1.6)+1;
  for(int j=0;j<=count;j++){
   F t=j/F(count),cx=x+t*dx,cy=y+t*dy,rad=width*(1-.68*t);
   for(int v=int(cy-rad);v<=int(cy+rad);v++)for(int u=int(cx-rad);u<=int(cx+rad);u++){
    if(u<0||u>=n||v<0||v>=n)continue;
    auto b=&pix[(v*n+u)*4];
    F d=clamp(.58+rad-hypot(u-cx,v-cy),0.,1.);
    b[3]=max(b[3],(unsigned char)(255*d));
    for(int k=0;k<3;k++)b[k]=(unsigned char)clamp(tone*(.78+.22*t)+hash2(u,v)*17,0.,255.);
   }
  }
 };
 mark(128,1,0,244,6,161);
 for(int j=0;j<48;j++){
  F root=j*4.7+2,frac=root/245,s=j%2?1.:-1.;
  F dx=s*(.64+.35*hash2(j,99))*104*pow(1-frac,.56),dy=min(233-root,21+59*hash2(j,42));
  F tint=129+hash2(j,19)*92;
  mark(128,root,dx,dy,3.8,tint);
  for(int k=0;k<46;k++){
   F t=k/46.,side=k%2?1.:-1.,l=9+hash2(j,k)*17;
   F a=atan2(dy,dx)+side*(.38+.94*hash2(k,j+3));
   mark(128+t*dx,root+t*dy,l*cos(a),l*sin(a),1.65,tint+44*hash2(k,j));
  }
 }
 glGenTextures(1,&needles);glBindTexture(GL_TEXTURE_2D,needles);
 gluBuild2DMipmaps(GL_TEXTURE_2D,GL_RGBA,n,n,GL_RGBA,GL_UNSIGNED_BYTE,pix.data());
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
}
void growPine(int type,bool distant,bool farTree){
 int seed=159+type*237;
 auto random=[&](){return hash2(++seed,92);};
 glEnable(GL_LIGHTING);
 if(!farTree)drift(0,-.042,0,.89,.24,.82,type+7);
 material(grain);
 for(int i=0;i<9;i++){
  glBegin(GL_TRIANGLE_STRIP);
  for(int j=0;j<=18;j++)for(int k:{i,i+1}){
   F a=tau*j/18,r=(.129-.0127*k+(k==0?.067:0))*(.84+.26*hash2(j%18,k/3));
   glNormal3d(cos(a),.03,sin(a));color(0x715644,.68+.61*hash2(j%18,k/2));
   v(r*cos(a),-.26+k*.815,r*sin(a));
  }glEnd();
 }
 material(0);
 if(!distant){
  // Bark plates, snapped twigs, and wind-blown needles around the roots.
  glBegin(GL_TRIANGLES);
  for(int k=0;k<132;k++){
   F a=k*2.399,y=.04+random()*2.8,r=.131-.013*y;
   F u=cos(a)*r,b=sin(a)*r;
   glNormal3d(cos(a),0,sin(a));color(k%3?0x614735:0x918275);
   v(u-.018*sin(a),y,b+.018*cos(a));v(u+.018*sin(a),y,b-.018*cos(a));v(u*.982,y+.14+random()*.341,b*.982);
  }
  glEnd();
 }
 if(!distant)for(int j=0;j<25;j++){
  turn(136);F y=.66+j*.171;
  F len=.13+.44*hash2(j,type);
  bone(0,y,0,len,y-.12-hash2(type,j)*.18,0,.033,.008,0x47392d);
  bone(len*.6,y-.109,0,len*.851,y-.224,.135,.014,.004,0x54402e);
 }
 glDisable(GL_LIGHTING);
 seed=2112+type*197;
 struct Limb{F a,len,h,dip,bow,load;};
 vector<Limb> limbs;
 int rows=11;
 for(int j=0;j<rows;j++){
  F level=F(j)/rows,base=type==1?3.13:type==3?1.26:1.89;
  F h=mix(base,6.96,level)+.18*random();
  int count=8-int(random()*2.5);
  for(int k=0;k<count;k++){
   F a=tau*(k+random()*.77)/count+j*2.399;
   F len=(.08+(type==1?1.38:1.69)*pow(1.-level,.71))*(.63+.54*random());
   F dip=(type==1?.11:.24)+.44*random()+level*.14;
   F load=clamp((type==2?.99:type==1?.52:.8)+.48*(random()-.5),.21,1.);
   limbs.push_back({a,len,h+.29*random(),dip,.09+.14*random(),load});
  }
 }
 glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,needles);
 glEnable(GL_ALPHA_TEST);glAlphaFunc(GL_GREATER,.49f);
 glBegin(GL_TRIANGLES);
 for(auto b:limbs){
  seed=int(b.a*13133+b.h*779);
  F ca=cos(b.a),sa=sin(b.a);
  int count=farTree?1:distant?3:9;
  for(int j=0;j<count;j++){
   F side=j%2?1.:-1.,start=j==0?0:.057+(j-1)*.084;
   F angle=b.a+(j==0?0:side*(.55+.45*random()));
   F len=b.len*(j==0?1.09:(distant?.85:.56-start*.29)*(.81+.36*random()));
   F width=len*(j==0?(farTree?.53:distant?.374:.257):.305);
   F tilt=b.dip+(j==0?.01:.24+.57*random());
   F x=start*b.len*ca,z=start*b.len*sa,y=b.h-b.len*(start*b.dip+b.bow*sin(3.14*start));
   F light=.81+.48*random()+.13*start;
   int shade=random()<b.load*.42?0x95b3bc:type==1?0x435750:0x45615c;
   auto point=[&](F u,F t){
    F s=u*width,along=t*len;
    color(t<.78&&u==0?0xb3c9d7:shade,light*(.94+.11*t+.08*u));
    glTexCoord2d(.5+.5*u,t);
    v(x+along*cos(angle)-s*sin(angle),y-tilt*along-len*(.12*sin(t*3.14)+.16*abs(u))-.32*s*side,z+along*sin(angle)+s*cos(angle));
   };
   for(int k:{0,1})for(int q:{-1,0}){
    F t=k*.51,t2=k?.998:.51;
    point(q,t);point(q+1,t);point(q,t2);
    point(q,t2);point(q+1,t);point(q+1,t2);
   }
  }
 }
 glEnd();glDisable(GL_TEXTURE_2D);glDisable(GL_ALPHA_TEST);
 // Scalloped drifts over the spine and drooping lateral twigs.
 glEnable(GL_LIGHTING);
 glBegin(GL_TRIANGLES);
 for(auto b:limbs){
  seed=int(b.h*92+b.a*377);
  int count=distant?1:7;
  for(int j=0;j<count;j++){
   if(j&&random()>b.load*1.13)continue;
   F start=j?.1+(j-1)*.108:0;
   F a=b.a+(j?(j%2?1.:-1.)*(.58+.35*random()):0);
   F length=b.len*(j?(.55-start*.32)*(.76+.37*random()):(.84+.26*random()));
   F width=b.len*(j?.111:(distant?.26:.176))*b.load*(1.22-.54*start);
   F tilt=b.dip+(j?.34+.48*random():0);
   F x=start*b.len*cos(b.a),z=start*b.len*sin(b.a);
   F y=b.h+.026-b.len*(start*b.dip+b.bow*sin(start*3.14));
   F bright=(.91+.12*random())*(j?.95:1.);
   int segments=farTree?2:distant?4:j?3:6;
   auto point=[&](int k,int side){
    F t=k/F(segments),u=side*.5;
    F w=width*(.13+.87*pow(max(0.,sin(t*3.14159)),.59))*(.65+.59*hash2(k+int(b.h*100),side+j));
    F vSide=u*w,drop=(j?.102:b.bow);
    F py=y-length*(tilt*t+drop*sin(3.14*t))+.67*w*sqrt(1-u*u)-.033*t;
    F slope=tilt+3.14*drop*cos(3.14*t),lateral=u*(abs(side)==2?2.35:1.13);
    glNormal3d(slope*cos(a)-lateral*sin(a),1,slope*sin(a)+lateral*cos(a));
    color(abs(side)==2?0xa1b7c7:0xe1eef9,bright);
    v(x+length*t*cos(a)-vSide*sin(a),py,z+length*t*sin(a)+vSide*cos(a));
   };
   int step=j||distant?2:1;
   for(int i=0;i<segments;i++)for(int s=-2;s<2;s+=step){
    point(i,s);point(i,s+step);point(i+1,s);
    point(i+1,s);point(i,s+step);point(i+1,s+step);
   }
  }
 }
 glEnd();glDisable(GL_LIGHTING);
}
void buildGrove(){
 needleMap();grove=glGenLists(12);
 for(int n=0;n<12;n++){
  glNewList(grove+n,GL_COMPILE);growPine(n%4,n>3,n>7);glEndList();
 }
}
