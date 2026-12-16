enum Page {Title,Play,Config,LoadGame,Challenges,Credits,Notes,SelectSlot,Overwrite};
enum Drawer {Closed,Map,Bag,Workshop,Journal};
enum Button {Block=-1,Eat,Drink,Fire,Build,Craft,Guide,Pick,Lantern,DiamondPick,Resume,Restart,Quit,Explore,
 FieldMap,AudioTest,ExitShaft,NewGame,ContinueGame,Load,Challenge,Settings,About,Patch,Return,Apply,
 Restore,Weather,Inventory,LogBook,Home,Save,Feed,Plus,Minus,Confirm,AudioMenu,Help,Fullscreen,
 Speed=50,Tab=60,Slot=70,Trial=80,VisitTrain=84,SendTrain,ThrottleDown,ThrottleUp,BrakeTrain,FullTrain,StepOff,DigA,DigB,DigC,ViewLeft,ViewRight,Widget=100};
struct Hit{
 F x,y,w,h;
 int id;
 string tip;
 bool contains(F px,F py)const{return px>=x&&py>=y&&px<x+w&&py<y+h;}
};
Page page=Title,previous=Title;
Drawer drawer=Closed;
vector<Hit> buttons;
int mouseX=-1,mouseY=-1,hoverItem=-1,hoverAction=MoveOnly;
P hoverGround;
bool hasGround=false,placeOpen=false,previewStorm=false,fullscreen=false;
GLdouble proj[16],view[16]; GLint viewport[4];bool cameraReady=false;
int tabIndex=0,drag=-1,rate=1,newMode=0,chosenSlot=0,menuFocus=1;
F uiTime=0,scale=1,X=1344,Y=756,offsetX=0,offsetY=0;
string message,tip;
constexpr int silver=0xc5d9e6,amber=0xffd698,steel=0x7090a6;
F ux(int x){return x/scale-offsetX;}
F uy(int y){return y/scale-offsetY;}
void layout(){
 scale=min(W/1344.,H/756.);
 X=W/scale;Y=H/scale;
 offsetX=page==Play?0:(X-1344)/2;
 offsetY=page==Play?0:(Y-756)/2;
}
void overlay(){
 glDisable(GL_FOG);glDisable(GL_LIGHTING);glDisable(GL_DEPTH_TEST);
 glMatrixMode(GL_PROJECTION);glLoadIdentity();
 glOrtho(-offsetX,X-offsetX,Y-offsetY,-offsetY,-1,1);
 glMatrixMode(GL_MODELVIEW);glLoadIdentity();
 buttons.clear();tip="";
}
bool overUI(int x,int y){
 for(auto& b:buttons)if(b.contains(ux(x),uy(y)))return true;
 return false;
}
bool hit(F x,F y,F w,F h,int action,string hint=""){
 Hit b{x,y,w,h,action,hint};buttons.push_back(b);
 bool over=b.contains(ux(mouseX),uy(mouseY));
 if(over)tip=hint;
 return over;
}
void line(F x,F y,F ex,F ey,int tint,F opacity=1,F width=1){
 glLineWidth(float(max(1.,scale*width)));color(tint,1,opacity);
 glBegin(GL_LINES);v(x,y,0);v(ex,ey,0);glEnd();glLineWidth(1);
}
void disk(F x,F y,F r,int tint,F alpha=1,F rim=-1){
 color(tint,1,alpha);glBegin(GL_TRIANGLE_FAN);v(x,y,0);
 if(rim>=0)color(tint,1,rim);
 for(int j=0;j<=72;j++){F a=j*tau/72;v(x+r*cos(a),y+r*sin(a),0);}
 glEnd();
}
void roundBox(F x,F y,F w,F h,F r,int tint,F opacity=1,bool outline=false){
 color(tint,1,opacity);glBegin(outline?GL_LINE_LOOP:GL_TRIANGLE_FAN);
 if(!outline)v(x+w*.5,y+h*.5,0);
 for(int i=0;i<=4;i++)for(int j=0;j<=(i==4?0:6);j++){
  F a=(i+j/6.)*tau/4;
  v(x+(i%4==0||i%4==3?w-r:r)+r*cos(a),y+(i%4<2?h-r:r)+r*sin(a),0);
 }
 glEnd();
}
void pane(F x,F y,F w,F h,bool hot=false,F radius=5){
 roundBox(x+1,y+2,w,h,radius,0x081522,.32);
 roundBox(x,y,w,h,radius,hot?0x385366:0x172a3b,prefs[Contrast]?1:.91);
 roundBox(x,y,w,h,radius,hot?amber:steel,hot?1:.87,true);
 line(x+radius,y+1,x+w-radius,y+1,0xe4f5ff,.13);
}
void button(F x,F y,F w,F h,int id,string title,bool active=false,string hint=""){
 bool hot=hit(x,y,w,h,id,hint);
 pane(x,y,w,h,hot||active);
 textAt(x+w/2,y+h/2,title,h<31?14:17,hot||active?amber:white,1,true,w-10);
}
void snow(F x,F y,F w,F h,F clock,bool storm,int density,bool still){
 if(still)clock=0;
 int count=int((storm?11:2.4)*density*w*h/(1344.*756.));
 glBegin(GL_QUADS);
 for(int i=0;i<count;i++){
  F z=hash2(i,61),s=.65+z*z*2.95,wind=storm?4.:.53;
  F py=y+fmod(hash2(i,9)*h+clock*(24+78*z),h);
  F px=x+fmod(hash2(i,52)*w+clock*wind*(24+78*z)+9*sin(i+clock)+12,w);
  F d=s*wind;
  if(px+d+s>x+w||py+s>y+h)continue;
  color(white,1,.14+.42*z);
  v(px,py,0);v(px+s,py,0);v(px+s+d,py+s,0);v(px+d,py+s,0);
 }
 glEnd();
}
void weatherEdges(F amount,F x,F y,F w,F h){
 for(int i=0;i<4;i++){
  glBegin(GL_QUAD_STRIP);
  for(int j=0;j<=64;j++){
   F u=j/64.,depth=(.015+.108*hash2(j,i))*.8;
   F a=i<2?u*w:i==2?0:w,b=i<2?(i==0?0:h):u*h;
   color(0xc4e8fc,1,amount);v(x+a,y+b,0);
   color(0xe2f5ff,1,0);v(x+a+(i==2?1:i==3?-1:0)*depth*h,y+b+(i==0?1:i==1?-1:0)*depth*h,0);
  }
  glEnd();
 }
}
void framed(F x,F y,F w,F h){
 // Nine-slice the frosted edges, keeping the crystals at native size.
 auto& a=settingsArt;
 pane(x+1,y+1,w-2,h-2,false,10);
 glBegin(GL_QUADS);color(0x344a5c,1,.84);v(x+6,y+6,0);v(x+w-6,y+6,0);
 color(0x203648,1,.91);v(x+w-6,y+h-6,0);v(x+6,y+h-6,0);glEnd();
 a.paint(287,162,18,18,x,y,18,18);a.paint(644,162,18,18,x+w-18,y,18,18);
 a.paint(287,680,18,18,x,y+h-18,18,18);a.paint(644,680,18,18,x+w-18,y+h-18,18,18);
 a.paint(305,162,339,9,x+18,y,w-36,9);
 a.paint(305,689,339,9,x+18,y+h-9,w-36,9);
 a.paint(287,180,11,500,x,y+18,11,h-36);a.paint(651,180,11,500,x+w-11,y+18,11,h-36);
}
void divider(F x,F y,F w){line(x,y,x+w,y,0xa7c2d2,.4);disk(x+w/2,y,2,0x889daa);}
