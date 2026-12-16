void audioLevels(const Preferences& p){
 masterGain=p[Master]*.01;stepGain=p[Steps]*.01;worldGain=p[Effects]*.01;
}
void toggleScreen(){
 static WINDOWPLACEMENT old{sizeof(old)};
 fullscreen=!fullscreen;
 if(fullscreen){
  GetWindowPlacement(window,&old);MONITORINFO m{sizeof(m)};
  GetMonitorInfoW(MonitorFromWindow(window,MONITOR_DEFAULTTONEAREST),&m);
  auto r=m.rcMonitor;
  SetWindowLongW(window,GWL_STYLE,WS_POPUP|WS_VISIBLE);
  SetWindowPos(window,HWND_TOP,r.left,r.top,r.right-r.left,r.bottom-r.top,SWP_FRAMECHANGED);
 }else{
  SetWindowLongW(window,GWL_STYLE,WS_OVERLAPPEDWINDOW|WS_VISIBLE);
  SetWindowPlacement(window,&old);
  SetWindowPos(window,nullptr,0,0,0,0,SWP_FRAMECHANGED|SWP_NOZORDER|SWP_NOMOVE|SWP_NOSIZE);
 }
}
void zoomBy(F steps){g.zoom=clamp(g.zoom*pow(.95-prefs[ZoomStep]*.0015,steps),4.,16.);}
Hit dragArea{};
void stopDrag(){
 if(drag>=0){drag=-1;if(GetCapture()==window)ReleaseCapture();}
}
void adjust(int x,int y){
 if(drag<0)return;
 F t=(ux(x)-dragArea.x-5)/(dragArea.w-10);
 if(dragArea.h>60){
  F a=atan2(uy(y)-dragArea.y-dragArea.h/2,ux(x)-dragArea.x-dragArea.w/2)/tau;
  if(a<.25)a+=1;
  t=(a-.37)/.76;
 }
 draft[drag]=clamp(int(lround(t*100)),0,100);message="";
}
void configure(int tab=0){
 previous=page;page=Config;tabIndex=tab;draft=prefs;message="";previewStorm=false;
}
void back(){
 stopDrag();message="";
 if(page==Config){page=previous;return;}
 if(page==Title){configure();return;}
 if(page==Overwrite){page=g.over()?Play:SelectSlot;return;}
 if(page!=Play){page=Title;return;}
 if(g.over())return;
 if(g.paused){g.paused=false;return;}
 if(drawer!=Closed){drawer=Closed;return;}
 if(placeOpen&&!g.paused){placeOpen=false;return;}
 g.paused=!g.paused;
}
void enterPlay(){
 page=Play;rate=1;placeOpen=false;drawer=Closed;g.paused=false;message="";
 cameraReady=false;
}
void startExpedition(int mode){
 reset();enterPlay();challenge=mode;kai={};
 g.zoom=cameraDistance();g.angle=-46;
 if(mode==2){g.food=0;g.heat=50;}
 else{g.fire={-.76,1.33};g.fuel=30+prefs[FireTime]*.6;}
}
void newSlot(int i){
 storage::active=i;startExpedition(newMode);
 if(!storage::save())g.say("Could not save this expedition");
}
void loadSlot(int i){
 if(i>=0&&storage::load(i))enterPlay();
 else message="No readable save in this slot";
}
void beginNew(int mode){
 newMode=mode;
 for(int i=0;i<3;i++)if(storage::slots[i].label.empty()){newSlot(i);return;}
 page=SelectSlot;
}
void openDrawer(Drawer next){
 if(next==Map&&g.underground){g.say("Use the ladder to reach the surface map");return;}
 drawer=drawer==next?Closed:next;placeOpen=false;
}
void clickButton(int action){
 if(action==Block)return;
 // Do not dispatch a second click against an outdated screen.
 buttons.clear();
 message="";
 switch(action){
  case Fullscreen:toggleScreen();return;
  case Quit:
   if(storage::active>=0&&g.life>0&&!storage::save()){message="Save failed. Use Alt+F4 to exit without saving.";return;}
   storage::active=-1;PostQuitMessage(0);return;
  case NewGame:beginNew(0);return;
  case ContinueGame:
   if(page==Play)loadSlot(storage::active);
   else if(storage::recent()<0)beginNew(0);else loadSlot(storage::recent());
   return;
  case Load:page=LoadGame;return;
  case Confirm:newSlot(chosenSlot);return;
  case Challenge:page=Challenges;return;
  case About:page=Credits;return;
  case Patch:page=Notes;return;
  case Settings:configure();return;
  case AudioMenu:configure(1);return;
  case Help:page=Notes;return;
  case Return:back();return;
  case Apply:{
   bool zoomChanged=draft[Camera]!=prefs[Camera];
   bool ok=storage::apply();audioLevels(prefs);
   if(zoomChanged)g.zoom=cameraDistance();
   message=ok?"Changes applied":"Applied for this session. Cannot write settings.";return;
  }
  case Restore:draft=defaults;message="Defaults restored. Press Enter to apply.";return;
  case Weather:previewStorm=!previewStorm;return;
  case AudioTest:
   draft[Sound]=100;audioLevels(draft);
   message=testBeep()?"Test cue sent to Windows output":audioReason();audioLevels(prefs);return;
  case Save:message=storage::save()?"Expedition saved":"Unable to save expedition";return;
  case Home:
   if(g.life>0&&!storage::save()){message="Unable to save expedition";return;}
   storage::active=-1;page=Title;menuFocus=1;drawer=Closed;return;
  case Restart:newMode=challenge;chosenSlot=storage::active;page=Overwrite;return;
  case Resume:g.paused=false;return;
  case Explore:g.won=false;g.returnedAtDawn=true;g.say("Explore ore country. Weather will cycle.");return;
 }
 if(action>=Tab&&action<Tab+6){tabIndex=action-Tab;return;}
 if(action>=Slot&&action<Slot+3){
  int i=action-Slot;
  if(page==LoadGame)loadSlot(i);
  else if(storage::slots[i].label.empty())newSlot(i);
  else{chosenSlot=i;page=Overwrite;}
  return;
 }
 if(action>=Trial&&action<Trial+3){beginNew(action-Trial);return;}
 if(page!=Play||g.over())return;
 if(action==LogBook){if(g.paused)drawer=Closed;g.paused=false;openDrawer(Journal);return;}
 if(g.paused)return;
 if(action==ViewLeft||action==ViewRight){g.viewGoal+=action==ViewLeft?-30:30;return;}
 if(action==VisitTrain||action==SendTrain){
  if(g.underground||g.riding||g.calling){g.say("Train unavailable");return;}
  if(action==VisitTrain)queueAction(entrances[g.station],BoardIntent);
  else if(g.delivery&&(g.pos-entrances[0]).len()>2)queueAction(entrances[0],CollectOre);
  else if(g.pending==BoardIntent||g.pending==ForestPlatform||g.pending==MinePlatform)g.say("Cancel boarding before dispatch");
  else freight();
  return;
 }
 if(action>=DigA&&action<=DigC){mineVein(action-DigA);return;}
 if(g.riding){
  if(action==ThrottleUp){setThrottle(g.throttle+1);return;}
  if(action==ThrottleDown){setThrottle(g.throttle-1);return;}
  if(action==FullTrain){setThrottle(3);return;}
  if(action==BrakeTrain){setThrottle(0);return;}
  if(action==StepOff){leaveCab();return;}
 }
 if(action==Craft){openDrawer(Workshop);return;}
 if(action==FieldMap){openDrawer(Map);return;}
 if(action==Inventory){openDrawer(Bag);return;}
 if(action==Minus||action==Plus){zoomBy(action==Plus?1:-1);return;}
 if(action>=Speed&&action<=Speed+4){
  if(action==Speed)g.paused=true;else rate=1<<(action-Speed-1);
  return;
 }
 if(action==Feed){
  if(g.underground||g.riding)g.say("Meet Kai on the surface");
  else if(kai.fed>0)g.say("Kai has already eaten");
  else if(!g.food)g.say("Find berries for Kai");
  else{kai.fed=120;g.food--;g.say("Kai is fed");cue(Pickup);}
  return;
 }
 if(g.riding){g.say("Wait for the train to arrive");return;}
 if(action==ExitShaft&&g.underground){queueAction(liftDown,AscendIntent);return;}
 if(action==Build){
  drawer=Closed;
  if(g.underground){g.say("Build a cabin on the surface");return;}
  if(!g.stage){
   if(g.logs<woodCost()||g.rocks<stoneCost()){g.say("Foundation needs 3 wood + 2 stone");return;}
   cancel();placeOpen=!placeOpen;
  }else if(g.stage<3)queueAction(g.home,BuildIntent);
  else g.say("Cabin complete");
  return;
 }
 if(action>=Pick&&action<=DiamondPick){
  int id=action-Pick;
  if(!canCraft(id)){g.say(g.crafted[id]?"Already crafted":string("Needs ")+recipeCosts[id]);return;}
  drawer=Closed;begin(Recipe,id,g.pos,.62);return;
 }
 immediate(action);
}
bool uiClick(int x,int y){
 F px=ux(x),py=uy(y);
 for(auto it=buttons.rbegin();it!=buttons.rend();++it)if(it->contains(px,py)){
  int action=it->id;
  if(action>=Widget){
   int key=action-Widget;
   if(it->w==58)draft[key]=draft[key]?0:100;
   else{drag=key;dragArea=*it;SetCapture(window);adjust(x,y);}
  }else clickButton(action);
  return true;
 }
 if(drawer==Map&&!g.paused&&!g.over()&&page==Play){
  F s=mapSide();P p{(px-X/2)*mapEdge*2/s,(py-Y/2)*mapEdge*2/s};
  if(inMap(p)&&!g.riding){
   if(valid(p)){queueAction(p,MoveOnly);drawer=Closed;}
   else g.say("That point is blocked");
  }
 }
 return page!=Play||drawer!=Closed;
}
void keyPress(int k){
 if(k==VK_F11){toggleScreen();return;}
 if(k==VK_ESCAPE){back();return;}
 if(page==Config){
  if(k==VK_RETURN)clickButton(Apply);
  if(k=='R')clickButton(Restore);
  if(k==VK_SPACE)clickButton(Weather);
  if(k==VK_LEFT||k==VK_RIGHT)tabIndex=(tabIndex+(k==VK_LEFT?5:1))%6;
  return;
 }
 if(page==Title){
  if(k==VK_UP||k==VK_DOWN)menuFocus=(menuFocus+(k==VK_UP?6:1))%7;
  const int ids[]={NewGame,ContinueGame,Load,Challenge,Settings,About,Quit};
  if(k==VK_RETURN)clickButton(ids[menuFocus]);return;
 }
 if(page!=Play||g.over()||g.paused||!prefs[Shortcuts])return;
 if(k==VK_SPACE){back();return;}
 if(drawer==Closed){
  if(k=='Q'||k=='E'){clickButton(k=='Q'?ViewLeft:ViewRight);return;}
  if(k=='V'){g.viewGoal=0;return;}
  if(k=='T'||k=='F'){clickButton(k=='T'?VisitTrain:SendTrain);return;}
  if(g.riding&&(k=='W'||k=='S'||k=='X')){clickButton(k=='W'?ThrottleUp:k=='S'?ThrottleDown:BrakeTrain);return;}
 }
 const string keys="CIJBM1234567";
 const int ids[]={Craft,Inventory,LogBook,Build,FieldMap,Craft,Eat,Fire,Drink,Build,Inventory,FieldMap};
 auto idx=keys.find(char(k));if(idx!=string::npos)clickButton(ids[idx]);
}
bool checkInterface(){
 using namespace storage;
 folder=fs::temp_directory_path()/("TaigaTest"+to_string(GetCurrentProcessId())+"-"+to_string(GetTickCount64()));
 if(!fs::create_directory(folder))return false;
 auto press=[](int x,int y){draw();uiClick(x,y);stopDrag();};
 press(130,548);if(page!=Config)return false;
 for(int i=0;i<6;i++){
  press(224+i*176,103);if(tabIndex!=i)return false;
 }
 keyPress(VK_SPACE);if(!previewStorm)return false;
 keyPress('R');if(draft!=defaults)return false;
 press(220,110);press(434,370);if(draft[Frost]<30||draft[Frost]>40)return false;
 keyPress(VK_RETURN);keyPress(VK_ESCAPE);press(120,344);
 if(page!=Play||active!=0||prefs[Frost]!=draft[Frost])return false;
 press(228,679);if(drawer!=Journal)return false;back();
 press(1247,636);if(drawer!=Map)return false;back();
 press(130,679);if(drawer!=Bag)return false;back();
 g.logs=11;g.time=123;items[2].gone=true;kai.fed=88;
 keyPress(VK_ESCAPE);press(631,467);
 if(page!=Title||recent()!=0)return false;
 g.logs=0;press(120,393);
 if(page!=Play||g.logs!=11||g.time!=123||!items[2].gone||kai.fed!=88)return false;
 press(1322,416);if(page!=Config||previous!=Play)return false;
 press(604,654);if(draft[Glint]!=0)return false;
 keyPress(VK_ESCAPE);if(page!=Play||prefs[Glint]==0)return false;
 press(1260,57);if(rate!=2)return false;
 keyPress('C');if(drawer!=Workshop)return false;
 g.iron=3;press(643,271);if(g.work!=Recipe||drawer!=Closed)return false;
 for(int i=0;i<20;i++)update(.04);
 if(!g.crafted[0]||g.logs!=9)return false;
 clickButton(Home);press(172,501);press(579,397);
 if(challenge!=2||active!=1||g.food||g.fuel||g.heat!=50)return false;
 clickButton(Home);press(156,451);press(578,267);
 if(active!=0||!g.crafted[0]||challenge!=0)return false;
 auto runFor=[](int frames){for(int i=0;i<frames;i++)update(.04);};
 press(1195,203);runFor(172);
 if(!g.calling||g.freight!=2||!storage::save())return false;
 auto left=g.loading;g=Game{};
 if(!storage::load(0)||g.loading!=left||g.cargo!=6||oreLeft()!=30)return false;
 runFor(436);if(g.delivery!=6||g.iron!=0)return false;
 keyPress('F');runFor(213);
 if(g.iron!=6||g.delivery!=0)return false;
 keyPress('T');runFor(5);
 if(!g.riding||g.velocity!=0)return false;
 press(1265,194);runFor(42);
 if(g.velocity<2||!storage::save()||!storage::load(0)||g.throttle!=1)return false;
 keyPress('X');runFor(30);if(g.velocity!=0)return false;
 keyPress('W');keyPress('W');keyPress('W');runFor(170);
 if(g.riding||g.station!=1)return false;
 queueAction(shaft,DescendIntent);runFor(115);
 if(!g.underground)return false;
 press(1201,195);runFor(148);
 if(g.iron!=10||g.veins[1]!=8)return false;
 keyPress('Q');runFor(25);if(abs(g.heading+30)>1)return false;
 keyPress(VK_ESCAPE);clickButton(Home);
 press(150,337);if(active!=2)return false;
 clickButton(Home);press(150,337);if(page!=SelectSlot)return false;
 press(560,265);if(page!=Overwrite)return false;
 keyPress(VK_ESCAPE);if(page!=SelectSlot||active!=-1)return false;
 fs::remove(path(2));fs::remove(path(1));fs::remove(path(0));fs::remove(folder/"settings.txt");fs::remove(folder);
 return glGetError()==GL_NO_ERROR;
}

