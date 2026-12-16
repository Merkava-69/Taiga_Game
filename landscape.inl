GLuint ground;
int variant(P p){return int(abs(135*p.x+317*p.z))%6;}
int pineType(P p){
 static const int types[]={0,2,0,1,2,3};
 int n=variant(p);
 if(n==5&&sin(p.x*15+p.z*23)>.02)n=1;
 return types[n];
}
F mix(F a,F b,F t){return a+(b-a)*t;}
F hash2(int x,int y){
 unsigned h=unsigned(x)*31357327u+unsigned(y)*373517137u;
 h=(h^(h>>16))*0x7feb352du;h=(h^(h>>15))*0x846ca68bu;
 return (h^(h>>16))/4294967295.;
}
F noise(F x,F z){
 int i=int(floor(x)),j=int(floor(z));x-=i;z-=j;
 x=x*x*(3-2*x);z=z*z*(3-2*z);
 return mix(mix(hash2(i,j),hash2(i+1,j),x),mix(hash2(i,j+1),hash2(i+1,j+1),x),z);
}
void terrain(bool liveSun){
 constexpr int N=2048; constexpr F extent=94, density=N/(extent*2);
 vector<float> shadow(N*N);
 for(auto& a:items){
  int centerX=int((a.p.x+extent)*density),centerY=int((a.p.z+extent)*density);
  F s=a.size;bool pine=a.kind==Tree;
  int radius=int((pine?9.:1.6)*s*density);
  for(int j=-radius;j<=radius;j++)for(int i=-radius;i<=radius;i++){
   F x=i/(s*density),z=j/(s*density);
   F t=.86*x-.51*z,q=.51*x+.86*z;
   F sh=max(0.,1-(x*x+z*z)*(pine?.64:1.36));
   if(pine){
    int u=int(q*21+32),b=124-int(t*18);
    if(u>=0&&u<64&&b>=0&&b<128)sh=max(sh,silhouettes[pineType(a.p)][b][u]/273.);
   }else sh=max(sh,.8-1.18*((t-.4)*(t-.4)+q*q*1.45));
   int px=i+centerX,pz=j+centerY;if(px>=0&&px<N&&pz>=0&&pz<N){auto& pixel=shadow[pz*N+px];pixel=max(pixel,float(sh));}
  }
 }
 for(int k=0;k<3;k++){
  auto temp=shadow;
  for(int i=N+1;i<N*N-N-1;i++)shadow[i]=(temp[i]*2+temp[i-1]+temp[i+1]+temp[i-N]+temp[i+N])/6;
 }
 vector<unsigned char> data(N*N*3);
 for(int j=0;j<N;j++)for(int i=0;i<N;i++){
  F x=(i+.5)/density-extent,z=(j+.5)/density-extent;
  F a=noise(x*.56,z*.56),b=noise(x*2,z*2),c=noise(x*6,z*6),d=hash2(i,j);
  F bankDist=bank({x,z})+.55*(a-.5)+.26*(b-.5)+.12*(c-.5);
  F ice=clamp(.36-bankDist*4,0.,1.);
  F wind=noise(.61*x-.3*z,2.4*z+.58*x+1.5*a);
  F tone=(a-.5)*18+(b-.5)*9+(c-.5)*5+(d-.5)*12+(noise(.18*x,.18*z)-.5)*27+12*(wind-.5);
  tone+=18*(noise(.52*x+1.2*b,.49*z)-.5);
  F shade=shadow[j*N+i]*(liveSun?.12:.89)+max(0.,.23-abs(bankDist)*.31);
  F crack=abs(noise(1.4*x+.68*z,.43*z+.16*b)-.53);
  F water=46*a+33*b+24*c+18*d+max(0.,1-crack*27)*54;
  water+=max(0.,1-abs(bankDist+.09)*5)*33;
  F rgb[]={mix(226+tone,71+water,ice)-shade*114,mix(236+tone,105+water,ice)-shade*87,mix(245+tone,128+water,ice)-shade*57};
  for(int k=0;k<3;k++)data[(j*N+i)*3+k]=(unsigned char)clamp(rgb[k],0.,255.);
 }
 glGenTextures(1,&ground);glBindTexture(GL_TEXTURE_2D,ground);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
 glTexImage2D(GL_TEXTURE_2D,0,GL_RGB,N,N,0,GL_RGB,GL_UNSIGNED_BYTE,data.data());
 for(int row=0;row<12;row++)for(int col=0;col<12;col++){
 int ox=col*40-240,oz=row*40-240;
 glNewList(land+row*12+col,GL_COMPILE);
 for(int j=oz;j<oz+40;j++){
  glBegin(GL_TRIANGLE_STRIP);
  for(int i=ox;i<=ox+40;i++)for(int k:{j,j+1}){
   P p{i*.38,k*.38};F y=height(p);
   F slope=height(p+P{.22,-.16})-height(p-P{.22,-.16});
   F l=clamp(1.+1.3*slope,.63,1.16);
   glColor3d(l,l*.82+.18,l*.49+.51);
   glTexCoord2d(.5+p.x/(2*extent),.5+p.z/(2*extent));v(p.x,y,p.z);
  }
  glEnd();
 }
 glEndList();
 }
}
void drawTerrain(P cam,F yaw){
 glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,ground);
 F c=cos(yaw),s=sin(yaw);
 for(int row=0;row<12;row++)for(int col=0;col<12;col++){
  F x=(col-5.5)*15.2-cam.x,z=(row-5.5)*15.2-cam.z;
  F depth=z*c-x*s,side=x*c+z*s;
  if(depth>g.zoom*2.3+18||depth< -g.zoom*7.-23)continue;
  if(abs(side)>max(g.zoom-.26*depth,0.)*W/H+16+5.*W/H)continue;
  glCallList(land+row*12+col);
 }
 glDisable(GL_TEXTURE_2D);
}
