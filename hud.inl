#include "rail_hud.inl"
F bodySize(){return prefs[LargeText]?18:15;}
string clockText(){return storage::timer(g.clock());}
string situation(){
 if(g.underground)return "GROUNDWATER SHAFT";
 if(g.riding)return "MINE TRAIN";
 if(g.inHut(g.pos))return "LOG LEAN-TO";
 if(g.sheltered())return "CABIN SHELTER";
 if(g.beneath())return "WINDBREAK";
 if(g.warm())return "BY THE FIRE";
 if(g.heat<25)return "FREEZING";
 return g.storm()?"BLIZZARD":"DEEP WINTER";
}
string contextLine(){
 if(g.underground)return "Refill at the blue pool";
 if(g.riding)return g.rideFrom?"To the forest station":"To the mine station";
 if(g.sheltered())return "Recovering warmth";
 if(g.inHut(g.pos))return "Protected from wind";
 if(g.warm())return "Firewood lasts "+storage::timer(g.fuel);
 if(g.heat<25)return "Seek shelter or light a fire";
 return g.beneath()?"Sheltered from wind":"Warmth   "+num(g.heat)+"%";
}
string objective(){
 if(g.underground)return "Explore the iron shaft";
 if(g.riding)return "Ride to the next station";
 if(g.cabin)return g.returnedAtDawn?"Explore ore country":"Stay alive until dawn";
 return g.clock()<stormStart?"Prepare for the incoming storm":"Complete your cabin";
}
void objectives(F x,F y,F w){
 string rows[3];
 if(g.underground){rows[0]="Click an iron seam to mine";rows[1]="Refill at the blue pool";rows[2]="Click the ladder to surface";}
 else if(g.riding){rows[0]=contextLine();rows[1]="W drive   /   S slow   /   X brake";rows[2]="Journey   "+num((g.rideFrom?1-g.trainT:g.trainT)*100)+"%";}
 else if(!g.cabin){
  rows[0]="Gather wood   ("+num(g.logs)+"/"+num(woodCost())+")";
  rows[1]=stoneCost()?"Gather stone   ("+num(g.rocks)+"/"+num(stoneCost())+")":"Finish the roof";
  rows[2]=string("Build   /   ")+stageName()+"   [B]";
 }else{
  rows[0]=g.returnedAtDawn?"Mine iron, gold and diamonds":"Dawn in   "+storage::timer(dawn-g.clock());
  rows[1]="Cabin   /   "+num((g.pos-g.home).len())+" m away";
  rows[2]=kai.fed>0?"Kai has eaten":"Feed Kai   /   Click his portrait";
 }
 textAt(x,y,"CURRENT OBJECTIVE   /   "+objective(),bodySize(),white,0,true,w);
 for(int i=0;i<3;i++)textAt(x+6,y+18+i*17,"-  "+rows[i],bodySize(),silver,0,false,w-7);
}
void compass(){
 F x=X-96,y=Y-116,r=74;
 hit(x-84,y-84,168,168,FieldMap,"Open field map   [M]");
 disk(x+1,y+2,85,ink,.45);disk(x,y,83,steel);disk(x,y,81,0x15283c);
 disk(x,y,74,0x8daac3);disk(x,y,72,0xe5eef4,1,.6);
 for(int j=0;j<32;j++){
  F a=tau*j/32;line(x+cos(a)*73,y+sin(a)*73,x+cos(a)*(j%4?75:78),y+sin(a)*(j%4?75:78),silver);
 }
 auto dot=[&](P p,int tint,F size){
  P d=(p-g.pos)*3.24;
  if(d.len()<69){disk(x+d.x,y+d.z,size+.7,0x233952);disk(x+d.x,y+d.z,size,tint);}
 };
 if(!g.underground){
  for(int j=-48;j<48;j++){
   F z=g.pos.z+j*.5;
   P a=(P{river(z),z}-g.pos)*3.24;
   if(a.len()<65)disk(x+a.x,y+a.z,6,0x8bafcc);
  }
  for(auto& a:items)if(!a.gone&&(a.p-g.pos).len()<21){
   if(a.kind==Tree)disk(x+(a.p.x-g.pos.x)*3.24,y+(a.p.z-g.pos.z)*3.24,1.7,0x365768,.27);
   if(a.kind==Berries)dot(a.p,0xac4850,1.8);
   if(a.kind>=Iron)dot(a.p,amber,2.4);
  }
  for(int i=0;i<45;i++)dot(railPoint(i/44.),0x723925,1.1);
  dot({bridgeX(),bridgeZ},0xad703f,3);dot(railPoint(g.trainT),0xc76d43,4);
  if(g.stage)dot(g.home,ink,4);
  if(g.fuel>0)dot(g.fire,gold,4);
 }else{dot(liftDown,gold,4);dot(pool,0x3782b1,6);for(int i=0;i<3;i++)if(g.veins[i])dot(oreSites[i],0xbf7743,4);}
 if(!g.path.empty())dot(g.path.back(),0x86b95d,4);
 disk(x,y,7,white);disk(x,y,5,0x3689ba);
 textAt(x,y-78,"N",15,white,1);textAt(x,y+78,"S",15,white,1);
 textAt(x-78,y,"W",15,white,1);textAt(x+78,y,"E",15,white,1);
 pane(X-228,Y-24,234,30);
 textAt(X-114,Y-12,g.underground?"GROUNDWATER  /  SHAFT":"ALASKA TAIGA   /   UNCHARTED REACHES",14,white,1,true,211);
 if(!g.underground)button(X-230,Y-51,73,23,FieldMap,"MAP   M");
}
F mapSide(){return min(512.,Y-192);}
void fieldMap(){
 F s=mapSide(),x=(X-s)/2,y=(Y-s)/2;
 framed(x-35,y-65,s+70,s+134);
 section(x-28,y-38,s+56,"ORE COUNTRY   /   FIELD MAP");
 rect(x,y,s,s,0xc3d6e4);
 for(int i=1;i<8;i++){
  line(x,y+s*i/8,x+s,y+s*i/8,0x8aa3b8,.6);
  line(x+s*i/8,y,x+s*i/8,y+s,0x8aa3b8,.6);
 }
 auto dot=[&](P p,int tint,F size,string name=""){
  if(!inMap(p))return;
  F px=x+(p.x+mapEdge)*s/(mapEdge*2),py=y+(p.z+mapEdge)*s/(mapEdge*2);
  if(size>=4&&tint!=0x6497bf)disk(px,py,size+1,ink);
  disk(px,py,size,tint);
  if(!name.empty())textAt(px+(p.x<0?-10:9),py-7,name,15,ink,p.x<0?2:0);
 };
 for(auto& a:items)if(!a.gone&&a.kind==Tree)dot(a.p,0x8ea7ad,1.45);
 for(int i=-152;i<=152;i++)dot({river(i*.5),i*.5},0x6497bf,6);
 for(int i=0;i<100;i++)dot(railPoint(i*.01),0x583e32,2);
 for(auto& a:items)if(!a.gone&&a.kind>=Iron)dot(a.p,a.kind==Iron?0xb86b51:a.kind==Gold?gold:0x4fcfde,5);
 dot(shaft,0x5e5965,6,"Shaft");dot(railA,0x764531,5,"Forest station");dot(railB,0x764531,5);
 dot(railPoint(g.trainT),0xcb5039,4);dot({bridgeX(),bridgeZ},0x805534,6,"Bridge");
 if(g.stage)dot(g.home,gold,6);
 if(!g.path.empty())dot(g.path.back(),0x84d27e,5);
 dot(g.pos,white,6);
 textAt(x,y+s+18,"IRON",15,0xf2ab95);textAt(x+58,y+s+18,"GOLD",15,gold);
 textAt(x+123,y+s+18,"DIAMOND",15,0x83e5ff);textAt(x+210,y+s+18,"YOU",15,white);
 textAt(x,y+s+41,g.notice>0?g.msg:"Click a destination to walk there.",16,silver,0,false,s-125);
 button(x+s-106,y+s+12,106,37,FieldMap,"CLOSE   M");
}
void supplies(){
 const int values[]={g.logs,g.rocks,g.food,g.iron,g.goldOre,g.gems};
 const char* names[]={"Wood","Stone","Food","Iron","Gold","Diamond"};
 const int iconX[]={510,574,632,789,510,573};
 F x=X/2-177;pane(x,-7,354,43);
 for(int j=0;j<6;j++){
  F l=x+11+j*57;
  hit(l-4,0,54,36,Inventory,names[j]);
  if(j<4)fieldArt.paint(iconX[j],5,28,25,l,6,27,24);
  else{
   int c=j==4?gold:0x84dafa;
   disk(l+12,18,10,ink);glBegin(GL_TRIANGLE_FAN);color(c);v(l+12,15,0);
   for(int k=0;k<=6;k++){F a=(k%6)*tau/6;color(c,.65+.24*cos(a+1));v(l+12+10*cos(a),18+9*sin(a),0);}
   glEnd();
  }
  textAt(l+29,18,num(values[j]),prefs[LargeText]?20:17);
 }
}
void vitals(){
 pane(-6,-7,352,43);
 int vals[]={int(ceil(-18-14*(g.storm()?1.:0.)+12*(g.warm()?1.:0.)+14*(g.sheltered()?1.:0.)+11*(g.underground?1.:0.))),int(ceil(g.life)),int(ceil(g.hunger)),int(ceil(g.water)),int(ceil(g.heat))};
 int xs[]={8,84,151,217,281};
 const char* names[]={"Local temperature (Celsius)","Health","Food   /   Eat a ration","Water   /   Drink","Warmth   /   Light or tend the fire"};
 for(int i=0;i<5;i++){
  int x=xs[i];fieldArt.paint(x,5,23,25,x,5,23,25);
  textAt(x+26,18,to_string(vals[i])+(i?"%":" C"),prefs[LargeText]?19:17,i?(vals[i]<24?0xff8d75:white):blue,0,true,36);
  hit(x,0,i?63:72,36,i==2?Eat:i==3?Drink:i==4?Fire:Inventory,names[i]);
 }
 if(!g.underground)fieldArt.vignette(0,31,147,13,4);
 pane(-5,135,211,41);rect(0,136,4,39,blue);
 fieldArt.paint(14,140,21,30,13,140,21,30);
 textAt(41,148,situation(),bodySize(),blue,0,true,160);
 textAt(41,164,contextLine(),bodySize()-1,white,0,false,159);
 hit(0,135,206,41,LogBook);
 if(!g.underground){
  pane(-5,181,211,39);rect(0,182,4,37,kai.fed>0?0x91d2aa:0xcc625d);
  fieldArt.paint(11,186,24,28,11,186,24,28);
  textAt(41,193,kai.fed>0?"KAI   /   FED":"KAI   /   ALERT",bodySize(),amber);
  textAt(41,209,g.riding?"Waiting at the station":kai.pace>.12?"Following your trail":"Watching wilderness",bodySize()-1,white,0,false,158);
  hit(0,181,206,39,Feed,"Feed Kai   /   1 ration");
 }
}
void timeStrip(){
 F x=X-301;pane(x,-7,308,43);
 textAt(x+14,18,"DAY "+to_string(1+int(g.time/day)),17);
 fieldArt.paint(1112,6,24,23,x+71,6,24,23);
 textAt(x+102,18,clockText(),17);
 string weather=g.storm()?"BLIZZARD":g.underground?"BELOW GROUND":g.clock()<stormStart?
  "BLIZZARD IN "+storage::timer(ceil(stormStart-g.clock())):g.clock()<dawn?"DAWN IN "+storage::timer(ceil(dawn-g.clock())):"DAYLIGHT";
 roundBox(x+152,8,138,20,10,0x365872);textAt(x+221,18,weather,14,white,1,true,129);
 hit(x,0,301,36,LogBook);
 for(int j=0;j<5;j++){
  int speed=j==0?0:1<<(j-1);
  string label=j==0?"II":j==1?">":num(speed)+"x";
  button(X-156+j*30,46,26,26,Speed+j,label,j&&rate==speed,j?num(speed)+"x speed":"Pause   /   Esc");
 }
 button(X-68,80,26,26,Minus,"-",false,"Zoom out");button(X-37,80,26,26,Plus,"+",false,"Zoom in");
 railControls();
 button(X-156,80,37,26,ViewLeft,"Q",false,"Rotate left");
 button(X-112,80,37,26,ViewRight,"E",false,"Rotate right");
 const int ids[]={Craft,LogBook,FieldMap,Settings};
 const char* labels[]={"Craft   [C]","Journal   [J]","Field map   [M]","Settings"};
 F top=Y/2-90;pane(X-37,top,45,150);
 for(int i=0;i<4;i++){
  F y=top+3+i*36;
  fieldArt.paint(1313,294+i*37,28,27,X-32,y+3,28,27);
  if(hit(X-37,y,37,36,ids[i],labels[i]))rect(X-37,y,37,36,gold,.28);
 }
}
void hotbar(){
 F y=Y-756;
 fieldArt.paint(8,539,101,119,8,y+539,101,119);
 rect(11,y+628,95,26,0x162736,.99);textAt(59,y+636,"ARTHUR",13,white,1);
 rect(17,y+646,83,5,0x394b56);rect(17,y+646,.83*g.life,5,0xd5a05b);
 hit(8,y+539,101,119,Inventory,"Arthur   /   Inventory");
 fieldArt.paint(116,578,69,80,116,y+578,69,80);
 rect(119,y+639,62,15,0x172f2d);textAt(150,y+646,kai.fed>0?"KAI  /  FED":"KAI",12,white,1);
 hit(116,y+578,69,80,Feed,"Feed Kai   /   1 ration");
 button(8,y+667,77,23,Craft,"CRAFT  (C)");button(91,y+667,97,23,Inventory,"INVENTORY  (I)");
 button(194,y+667,89,23,LogBook,"JOURNAL  (J)");button(289,y+667,75,23,Build,"BUILD  (B)");
 pane(-6,y+696,378,66);
 const int ids[]={Craft,Eat,Fire,Drink,Build,Inventory,FieldMap};
 const char* hints[]={"Craft tools  [C]","Eat a ration  [2]","Light fire: 2 wood  /  Tend: 1 wood","Drink water  [4]","Build cabin  [B]","Inventory  [I]","Field map  [M]"};
 for(int j=0;j<7;j++){
  int x=9+j*51;
  int src[]={9,60,112,162,214,265,317};
  fieldArt.paint(src[j],703,45,46,x,y+703,45,46);
  if(j==1||j==3||j==4||j==5||j==6){
   rect(x+2,y+705,41,42,0x192e3f);
   if(j==1)fieldArt.paint(631,5,28,25,x+6,y+714,32,29);
   if(j==3)fieldArt.paint(218,6,20,23,x+10,y+713,25,29);
   if(j==4)fieldArt.paint(510,5,28,25,x+7,y+715,31,27);
   if(j==5)fieldArt.paint(267,713,36,33,x+5,y+712,36,33);
   if(j==6)fieldArt.paint(1313,368,28,25,x+8,y+713,29,27);
  }
  if(j==1||j==2||j==3||j==4){
   rect(x+29,y+705,14,13,0x17293a);
   textAt(x+36,y+711,num(j==1?g.food:j==2?g.logs:j==3?g.flask:g.stage),12,white,1,true,13);
  }
  rect(x+1,y+704,11,13,ink);textAt(x+6,y+710,num(j+1),12,silver,1);
  if(hit(x,y+703,46,46,ids[j],hints[j]))roundBox(x,y+703,45,46,4,amber,1,true);
 }
}

string worldHint(){
 if(placeOpen)return "Choose a dry clearing. Right-click cancels.";
 if(g.notice>0)return g.msg;
 if(!prefs[ShowHints])return "";
 if(hoverAction<=SeamA&&hoverAction>=SeamC)return "Mine iron seam   /   "+num(g.veins[SeamA-hoverAction])+" left";
 if(hoverAction==BoardIntent)return "Board mine train";
 if(hoverAction==ForestPlatform||hoverAction==MinePlatform)return g.calling?"Train en route":
  (g.station==(hoverAction==MinePlatform)?"Board mine train":"Call train to platform");
 if(hoverAction==DescendIntent)return "Descend to groundwater shaft";
 if(hoverAction==AscendIntent)return "Climb to the mine station";
 if(hoverAction==PoolIntent||(hasGround&&g.underground&&inPool(hoverGround)))return "Fill flask from the groundwater pool";
 if(hoverItem>=0)return itemNames[items[hoverItem].kind];
 if(hasGround&&!g.underground&&!deck(hoverGround)&&bank(hoverGround)<.08)return "Fill at shore / Cross on the bridge";
 return "";
}
void drawerPanel(){
 buttons.clear();tip="";
 rect(0,0,X,Y,ink,.31);
 if(drawer==Map){fieldMap();return;}
 F x=X/2-239,y=Y/2-207;
 framed(x,y,478,414);
 section(x,y+36,478,drawer==Bag?"EXPEDITION INVENTORY":drawer==Workshop?"CRAFTING BENCH":"FIELD JOURNAL");
 if(drawer==Bag){
  string labels[]={"Wood","Stone","Iron","Gold","Diamonds","Food rations","Water rations","Fire remaining"};
  int values[]={g.logs,g.rocks,g.iron,g.goldOre,g.gems,g.food,g.flask,0};
  for(int i=0;i<8;i++){
   F l=x+38+i%2*215,t=y+83+i/2*38;
   textAt(l,t,labels[i],18,silver);textAt(l+177,t,i==7?storage::timer(g.fuel):num(values[i]),19,white,2);
  }
  button(x+33,y+234,128,43,Eat,"EAT");button(x+175,y+234,128,43,Drink,"DRINK");button(x+317,y+234,128,43,Feed,"FEED KAI");
  button(x+33,y+290,412,42,Fire,g.fuel>0?"TEND FIRE   /   1 WOOD":"LIGHT FIRE   /   2 WOOD");
 }else if(drawer==Workshop){
  for(int i=0;i<3;i++){
   F top=y+78+i*84;
   bool hot=hit(x+36,top,406,72,Pick+i);pane(x+36,top,406,72,hot);
   textAt(x+54,top+23,recipeNames[i],20,canCraft(i)?amber:white);
   textAt(x+54,top+49,g.crafted[i]?"Crafted":recipeCosts[i],17,g.crafted[i]?0xa0dcaf:silver,0,false);
  }
 }else{
  objectives(x+37,y+82,401);divider(x+30,y+157,418);
  const char* guide[]={"Click ground to walk or a resource to gather.","Right-click cancels. Scroll to zoom. Esc pauses.","Refill at the river. Cross at the bridge south of camp.","T boards the train. F sends it to collect iron.","Build a foundation, walls and roof. Reach dawn at 6:00.","The blizzard begins at 3:40. Stay by a fire or inside."};
  for(int i=0;i<6;i++)textAt(x+37,y+184+i*26,guide[i],17,silver,0,false,408);
 }
 if(g.notice>0)textAt(X/2,y+347,g.msg,16,amber,1,true,414);
 button(x+130,y+365,218,34,Return,"[ESC]   CLOSE");
}
void pausePanel(){
 buttons.clear();tip="";
 rect(0,0,X,Y,0x071523,.55);
 F x=X/2-228,y=Y/2-212;framed(x,y,456,424);
 section(x,y+35,456,g.won?"DAWN   /   YOU SURVIVED":g.over()?"LOST IN THE TAIGA":"EXPEDITION PAUSED");
 if(g.over()){
  textAt(X/2,y+98,g.won?"Your cabin held through the night.":"Your expedition ended at "+clockText()+".",19,silver,1);
  button(x+55,y+149,346,46,g.won?Explore:ContinueGame,g.won?"CONTINUE EXPLORING":"LOAD LAST SAVE");
  button(x+55,y+211,346,46,Restart,"START AGAIN");
  button(x+55,y+273,346,46,Home,"MAIN MENU");
 }else{
  button(x+47,y+74,362,43,Resume,"RESUME");
  button(x+47,y+126,362,43,Save,"SAVE EXPEDITION");
  button(x+47,y+178,362,43,Settings,"SETTINGS");
  button(x+47,y+230,362,43,LogBook,"FIELD GUIDE");
  button(x+47,y+282,362,43,Home,"SAVE AND RETURN TO MENU");
  button(x+47,y+334,362,43,Quit,"SAVE AND QUIT");
 }
 if(!message.empty())textAt(X/2,y+396,message,16,amber,1,true,403);
}
void hud(){
 overlay();
 F t=g.clock(),night=g.underground?0:clamp(min((t-105)/95,(dawn+22-t)/45),0.,1.);
 rect(0,0,X,Y,0x122744,night*.42);
 if(!g.underground){
  snow(0,0,X,Y,g.time,g.storm(),prefs[Snow],prefs[Still]);
  weatherEdges((.16+.7*(1-g.heat*.01))*prefs[Frost]*.01,0,0,X,Y);
 }
 vitals();supplies();timeStrip();hotbar();compass();
 F cx=X/2;
 pane(cx-174,Y-81,348,90);hit(cx-174,Y-81,348,81,LogBook,"Journal   [J]");
 objectives(cx-158,Y-65,318);
 string hint=!tip.empty()?tip:worldHint();
 if(g.work!=Nothing){
  hint=g.work==Extract?"Mining iron":g.work==Gather?itemNames[items[g.workId].kind]:g.work==Construct?"Building":g.work==Recipe?"Crafting":"Filling flask";
  pane(cx-137,Y-146,274,51);textAt(cx,Y-127,hint,17,amber,1);
  rect(cx-120,Y-110,240,4,steel);rect(cx-120,Y-110,240*clamp(g.workTime/g.workDuration,0.,1.),4,gold);
 }else if(!hint.empty()){
  F w=clamp(9.*hint.size()+33.,158.,473.);
  pane(cx-w/2,Y-129,w,34);textAt(cx,Y-112,hint,16,white,1,true,w-14);
 }
 if(g.paused||g.over())pausePanel();else if(drawer!=Closed)drawerPanel();
}
