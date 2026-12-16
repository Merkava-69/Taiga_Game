void titleScreen(){
 titleArt.region(0,0,1344,756);
 // Reuse the unlettered sky behind the local utility controls.
 titleArt.paint(1188,0,-156,88,1188,0,156,88);
 glBegin(GL_QUADS);color(0x182c40,1,0);v(1016,88,0);v(1016,137,0);
 color(0x182c40);v(1090,137,0);v(1090,88,0);glEnd();
 rect(1090,88,254,49,0x182c40);
 textAt(1321,18,"v0.6   /   IRON LINE",14,white,2);
 button(1190,37,37,37,AudioMenu,"SFX",false,"Sound settings");
 button(1236,37,37,37,Help,"?",false,"Expedition notes");
 button(1282,37,37,37,Fullscreen,fullscreen?"[ ]":"[+]",false,"Toggle fullscreen  /  F11");
 bool hover=hit(1016,88,328,49,Patch);
 textAt(1319,103,"PATCH NOTES",16,hover?amber:white,2);
 textAt(1319,121,"RAILS BELOW   /   WINTER EXPEDITION",14,silver,2,false);
 // Continue carries a live save summary, including the empty slot state.
 int recent=storage::recent();
 
 roundBox(72,376,271,49,5,0x373532);
 color(amber);glBegin(GL_TRIANGLES);v(87,386,0);v(87,402,0);v(101,394,0);glEnd();
 textAt(112,392,"CONTINUE",18,amber);
 textAt(112,411,recent<0?"Start a new expedition":storage::slots[recent].label,14,0xf1e1c8,0,false,218);
 const int rows[]={328,374,436,482,528,575,621};
 const int actions[]={NewGame,ContinueGame,Load,Challenge,Settings,About,Quit};
 for(int j=0;j<7;j++){
  int h=j==1?53:37;
  bool hovered=hit(70,rows[j],275,h,actions[j]);
  if(hovered||(j==menuFocus&&j!=1)){
   roundBox(70,rows[j],275,h,5,0xffb765,.18);
   roundBox(70,rows[j],275,h,5,amber,1,true);
   roundBox(68,rows[j]-2,279,h+4,6,gold,.44,true);
  }
 }
 if(hit(1029,584,289,146,Challenge))roundBox(1029,584,289,146,6,amber,1,true);
 snow(365,0,646,756,uiTime,false,prefs[Snow],prefs[Still]);
 if(!prefs[Still])disk(649,554,51+4*sin(uiTime*7),0xffad4a,.33,0);
 if(!tip.empty()){pane(1074,147,246,32);textAt(1197,163,tip,16,white,1);}
 if(!message.empty()){pane(70,286,310,34);textAt(225,303,message,16,amber,1);}
}
const char* tabs[]={"GRAPHICS","AUDIO","GAMEPLAY","CONTROLS","ACCESSIBILITY","SURVIVAL SIMULATION"};
const char* subtitles[]={"Optical Clarity","Soundscape","Survival Rules","Muscle Memory","Adaptations","Wilderness Tuning"};
void section(F x,F y,F w,string title){
 textAt(x+w/2,y,title,17,white,1,true,w-22);divider(x+18,y+17,w-36);
}
void trackBar(int key,F x,F y,F w,bool brass=true){
 bool over=hit(x-5,y-11,w+10,22,Widget+key);
 F p=draft[key]*.01*w;
 roundBox(x,y-4,w,8,4,0x132536);roundBox(x,y-4,w,8,4,steel,1,true);
 if(p>3)roundBox(x+1,y-3,p-1,6,3,brass?0xd6a569:0x8bbcd9);
 line(x+3,y-2,x+p,y-2,white,.45);
 for(int j=1;j<4;j++)disk(x+j*w/4,y,1.4,silver,.65);
 if(over||drag==key)disk(x+p,y,14,amber,.6,0);
 if(brass)settingsArt.paint(987,234,16,15,x+p-8,y-7.5,16,15);
 else settingsArt.paint(592,363,15,15,x+p-8,y-7.5,16,15);
}
void toggle(int key,F x,F y){
 bool on=draft[key]!=0,over=hit(x,y,58,28,Widget+key);
 roundBox(x,y,58,28,14,on?0x5b849e:0x102131);
 roundBox(x,y,58,28,14,over?gold:blue,1,true);
 F atX=x+(on?44:14);disk(atX,y+14,11,white);
 disk(atX+1,y+15,10,0xb8d3e4);disk(atX-2,y+11,8,white,.9,0);
}
void dial(int key,int y,bool flame){
 F x=373;
 bool hot=hit(x-40,y-40,80,80,Widget+key);
 settingsArt.vignette(328,flame?527:234,89,86,6);
 F a=(.37+.76*draft[key]/100.)*tau;
 line(x+cos(a)*30,y+sin(a)*30,x+cos(a)*40,y+sin(a)*40,hot?white:flame?gold:0x87ccff,1,3);
 textAt(x,y+44,to_string(draft[key])+"%",14,hot?amber:white,1);
 line(425,y,453,y,steel);disk(424,y,2,steel);
}
void graphics(){
 framed(287,162,375,536);section(287,182,375,"THERMAL & OPTICAL CALIBRATION");
 auto heading=[](int y,string name){
  settingsArt.vignette(304,y-12,25,25,4);
  textAt(332,y,name,15,white);
 };
 heading(223,"SNOW REFRACTION & BLIZZARD DENSITY");
 dial(Snow,276,false);settingsArt.region(454,235,184,81);
 snow(456,237,179,76,uiTime,true,draft[Snow]*5,draft[Still]);divider(307,328,332);
 heading(349,"FROST & CONDENSATION EFFECTS");trackBar(Frost,346,370,253,false);
 const char* frost[]={"None","Light","Heavy","Ice crust"};
 for(int i=0;i<4;i++)textAt(346+i*84,387,frost[i],13,silver,1,false);
 divider(307,406,332);heading(425,"VISIBILITY RANGE  /  FOG OF WAR");
 settingsArt.vignette(326,435,315,52,6);
 settingsArt.paint(400,449,44,22,531,449,44,22);
 settingsArt.paint(473,440,20,40,541,440,20,40);
 bool over=hit(362,440,226,40,Widget+Sight);
 F mark=367+216*draft[Sight]/100.;
 settingsArt.paint(541,439,20,42,mark-10,439,20,42,over?0xffe0b2:0xffffff);
 divider(307,494,332);heading(516,"CAMPFIRE & EMBER RENDERING");
 dial(Ember,568,true);settingsArt.region(454,528,183,67);
 if(!draft[Still])disk(545,566,32,0xffaf49,.006*draft[Ember],0);
 textAt(545,604,"Low         Medium         High          Ultra",13,silver,1,false);
 divider(307,622,332);heading(646,"ICE & WATER REFLECTIONS");
 textAt(332,664,"Glints along the frozen river",14,silver,0,false);toggle(Glint,578,639);
}
void tuning(){
 framed(682,162,416,343);section(682,182,416,"WILDERNESS TUNING  /  SURVIVAL RULES");
 settingsArt.vignette(713,203,181,141,10);
 bool hot=hit(722,214,122,122,Widget+Chill);
 F a=(.37+.76*draft[Chill]/100.)*tau;
 disk(784,274,24,0x35454e);
 disk(779,267,17,0x758996,.65,0);
 line(784,274,784+cos(a)*37,274+sin(a)*37,hot?white:amber,1,2);
 disk(784,274,4,0xe8c797);
 auto tuningSlider=[](F x,F y,int key,string title,string low,string high){
  textAt(x,y,title,14.5,white,0,true,176);
  trackBar(key,x+7,y+18,151,key==Metabolism||key==Steps);
  textAt(x,y+35,low,13,silver,0,false);textAt(x+170,y+35,high,13,silver,2,false);
 };
 tuningSlider(898,223,Metabolism,"METABOLISM RATE","Slow","Rapid");
 tuningSlider(898,293,Chill,"WIND CHILL SEVERITY","Gentle","Frostbite");
 tuningSlider(703,363,Autonomy,"DOG COMPANION AUTONOMY","Independent","Close");
 tuningSlider(898,363,Scarcity,"RESOURCE SCARCITY","Plentiful","Scarce");
 tuningSlider(703,434,Steps,"FOOTSTEP VOLUME","Silent","Enhanced");
 tuningSlider(898,434,ZoomStep,"CAMERA ZOOM SPEED","Fine","Fast");
 divider(701,344,376);divider(701,414,376);line(883,355,883,484,steel,.6);
 settingsArt.region(682,520,416,177);
 hit(682,520,416,177,Weather);
 if(previewStorm)rect(685,545,410,128,0x254765,.4);
 if(!draft[Still])disk(916,631,34,0xffac45,.005*draft[Ember],0);
 snow(686,545,406,126,uiTime,previewStorm,draft[Snow]*4,draft[Still]);
 weatherEdges(draft[Frost]*.007,686,545,406,126);
}
struct SettingRow {int key;const char* title;const char* info;bool flag=false;};
void otherSettings(){
 static const SettingRow rows[][4]={
  {{Sound,"SOUND EFFECTS","Enable the Windows audio mixer",true},{Master,"MASTER VOLUME","All game sounds"},{Effects,"TOOLS & WILDLANDS","Work, rail, pickups and water"},{Steps,"FOOTSTEPS","Walking on snow"}},
  {{Camera,"STARTING CAMERA DISTANCE","Near to wide view"},{Alerts,"STORM WARNING","Alert 30 seconds before the blizzard",true},{ShowHints,"FIELD HINTS","Display resource and travel prompts",true},{FireTime,"FIRE DURATION","Burn time per bundle, 30 to 90 seconds"}},
  {{ZoomStep,"ZOOM SENSITIVITY","Mouse wheel and zoom buttons"},{Reverse,"INVERT MOUSE WHEEL","Reverse the direction of wheel zoom",true},{CancelRight,"RIGHT-CLICK TO CANCEL","Stop movement, work and construction",true},{Shortcuts,"KEYBOARD SHORTCUTS","C craft   I pack   J journal   B build   M map",true}},
  {{Contrast,"HIGH CONTRAST","Opaque panels behind field text",true},{LargeText,"LARGER HUD TEXT","Enlarge field labels and readouts",true},{Still,"REDUCE MOTION","Freeze windblown snow and light pulses",true},{ShowHints,"FIELD HINTS","Show names and available actions",true}},
  {{Metabolism,"METABOLISM RATE","Food consumption"},{Thirst,"THIRST RATE","Water consumption"},{Chill,"WIND CHILL","Cooling outdoors and during storms"},{Scarcity,"RESOURCE SCARCITY","Amount of wood, stone and berries gathered"}}
 };
 framed(287,162,375,536);section(287,182,375,tabs[tabIndex]);
 int y=233;
 for(auto& row:rows[tabIndex-1]){
  textAt(317,y,row.title,17);
  textAt(317,y+23,row.info,15,silver,0,false,308);
  if(row.flag)toggle(row.key,573,y-13);
  else{trackBar(row.key,323,y+54,248);textAt(630,y+54,to_string(draft[row.key])+"%",16,amber,2);}
  divider(310,y+82,325);y+=101;
 }
 if(tabIndex==1)button(315,630,318,42,AudioTest,"TEST SOUND");
 else textAt(475,648,"[ENTER]   APPLY CHANGES",16,amber,1);
}
void settings(){
 settingsArt.region(0,0,1344,756);
 // The original frame and preview surround a live, reconfigurable control surface.
 rect(303,175,343,508,0x1c3042);rect(700,175,379,314,0x263b4d);
 const int edges[]={150,326,501,677,852,1028,1208};
 if(tabIndex){
  settingsArt.paint(326,80,166,58,150,80,170,58);
  for(int i=0;i<6;i++){
   int x=edges[i],w=edges[i+1]-x-9;
   bool active=tabIndex==i;
   roundBox(x,86,w,46,6,active?0xc3deec:0x203647);
   roundBox(x,86,w,46,6,active?white:steel,1,true);
   textAt(x+w/2,101,tabs[i],16,active?ink:white,1,true,w-8);
   textAt(x+w/2,117,subtitles[i],14,active?ink:silver,1,false);
  }
 }
 for(int i=0;i<6;i++)if(hit(edges[i],83,edges[i+1]-edges[i]-7,52,Tab+i))
  roundBox(edges[i],85,edges[i+1]-edges[i]-9,47,5,amber,1,true);
 if(tabIndex==0)graphics();else otherSettings();
 tuning();
 if(hit(384,721,180,35,Return))rect(383,720,181,2,gold);
 if(hit(566,721,200,35,Apply))rect(566,720,200,2,gold);
 if(hit(771,721,196,35,Restore))rect(771,720,196,2,gold);
 if(!message.empty()){pane(428,681,495,37);textAt(675,699,message,16,amber,1,true,470);}
}

void menu(){
 overlay();
 if(page==Title||page==Config){
  if(page==Config)settings();else titleScreen();
  return;
 }
 titleArt.region(0,0,1344,756);rect(0,0,1344,756,0x091826,.66);
 framed(398,168,548,420);
 if(page==SelectSlot||page==LoadGame){
  section(398,205,548,page==SelectSlot?"NEW GAME   /   CHOOSE A SAVE SLOT":"LOAD GAME   /   EXPEDITIONS");
  for(int i=0;i<3;i++){
   auto name=storage::slots[i].label;
   button(437,248+i*74,470,58,Slot+i,"0"+to_string(i+1)+"      "+(name.empty()?"Empty slot":name));
  }
 }else if(page==Overwrite){
  section(398,205,548,"REPLACE EXPEDITION?");
  textAt(672,281,storage::slots[chosenSlot].label,22,white,1);
  textAt(672,323,"The previous save in this slot will be lost.",18,silver,1,false);
  button(472,393,400,49,Confirm,"REPLACE SAVE AND START");
 }else if(page==Challenges){
  section(398,205,548,"SURVIVAL CHALLENGES");
  button(445,260,454,47,Trial+1,"WHITEOUT");
  textAt(672,334,"Cold, hunger and thirst drain 42% faster.",18,silver,1,false);
  button(445,375,454,47,Trial+2,"COLD START");
  textAt(672,449,"No fire, no rations and only half your warmth.",18,silver,1,false);
 }else{
  section(398,205,548,page==Credits?"CREDITS":"PATCH NOTES   /   RAILS BELOW");
  const char* credits[]={"TAIGA   /   THE LONELY WHITE","Frostbound Games   /   2026","Rails Below   /   Winter edition","Interface and landscape art from the Taiga concepts","3D wilderness   /   Iron freight and the mine shaft","Windows   /   OpenGL   /   WinMM"};
  const char* notes[]={"WINTER EXPEDITION","T boards the train. W accelerates, S slows, X brakes.","Press F to dispatch freight or collect the iron delivery.","Build your cabin before dawn and look after Kai.","Use Q and E to look around. V resets your view.","Three slots save your progress as you explore."};
  for(int i=0;i<6;i++)textAt(672,264+i*39,page==Credits?credits[i]:notes[i],i?18:23,i?white:amber,1,i==0,480);
 }
 if(!message.empty())textAt(672,486,message,16,amber,1);
 button(509,513,326,42,Return,"[ESC]   BACK");
}
