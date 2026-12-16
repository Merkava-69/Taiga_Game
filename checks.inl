bool check(bool ok,const char* label){if(!ok)fprintf(stderr,"FAIL: %s\n",label);return ok;}
void advance(F t){for(int k=0;k<int(ceil(t/.04));k++)update(.04);}
bool testGame(){
 reset();
 queueAction({-3.1,-2.3},MoveOnly);advance(3.6);
 if(!check(g.inHut(g.pos),"walk inside lean-to"))return false;
 queueAction(items[5].p,5);advance(6);
 if(!check(items[5].gone&&g.logs==3,"leave lean-to and chop pine"))return false;
 reset();if(!check(items.size()>900&&valid({70,70})&& !valid({79,0}),"expanded world"))return false;
 queueAction(items[0].p,0);advance(.25);cancel();advance(.7);
 if(!check(g.logs==0&&!items[0].gone,"cancel before pickup"))return false;
 queueAction(items[0].p,0);advance(2);if(!check(g.logs==2&&items[0].gone,"queued mouse pickup once"))return false;
 queueAction(items[1].p,1);advance(3);if(!check(g.rocks==2,"walk and gather stone"))return false;
 int ironNode=7;for(int i=0;i<int(items.size());i++)if(items[i].kind==Iron){ironNode=i;break;}
 queueAction(items[ironNode].p,ironNode);advance(9);
 if(!check(g.iron==3&&canCraft(0),"mine iron / unlock recipe"))return false;
 begin(Recipe,0,g.pos,.62);advance(.7);
 if(!check(g.crafted[0]&&g.iron==0&&g.logs==0&&!canCraft(0),"craft once and consume materials"))return false;
 for(int i=0;i<int(items.size());i++)if(items[i].kind==Gold){queueAction(items[i].p,i);break;}
 advance(16);if(!check(g.goldOre==2,"explore to and mine gold"))return false;
 if(!check(!canCraft(1)&&!canCraft(2),"missing materials cannot craft"))return false;
 g.logs=3;g.iron=2;g.gems=2;
 begin(Recipe,1,g.pos,.62);advance(.7);
 if(!check(g.crafted[1]&&g.goldOre==0&&g.logs==1,"gold lantern recipe"))return false;
 begin(Recipe,2,g.pos,.62);advance(.7);
 if(!check(g.crafted[2]&&g.gems==0&&g.iron==0&&g.logs==0,"diamond upgrade recipe"))return false;
 SoundMix audioTest;array<int16_t,650> buf{};
 if(!check(audioTest.clips[0]!=audioTest.clips[1]&&audioTest.clips[0]!=audioTest.clips[TimberStep*takes],"surface and step variation"))return false;
 for(int id=0;id<CueCount;id++){
  audioTest.voices.clear();audioTest.add(Cue(id));
  if(!check(audioTest.fill(buf.data(),buf.size())&&any_of(buf.begin(),buf.end(),[](int16_t x){return abs(x)>100;}),"audible PCM cue samples"))return false;
 }
 audioTest.voices.clear();audioTest.add(Step);audioTest.add(BuildHit);
 if(!check(audioTest.fill(buf.data(),buf.size())&&audioTest.voices.size()==2,"concurrent audio mix"))return false;
 g.logs=10;g.rocks=4;P home={1.6,3.7};
 if(!check(canPlace(home),"valid clearing"))return false;
 g.pos=home+P{0,1.15};
 queueAction(home,BuildIntent);advance(.42);cancel();advance(.7);
 if(!check(g.stage==0&&g.logs==10,"cancel building without material loss"))return false;
 for(int i=0;i<3;i++){queueAction(home,BuildIntent);advance(2.1);if(!check(g.stage==i+1,"build stage commits"))return false;}
 if(!check(g.cabin&&g.logs==2&&g.rocks==0&&g.sheltered(),"finished cabin and stage costs"))return false;
 if(!check(!valid(home+P{1.94,0})&&valid(home+P{0,1.65}),"wall collision, open door"))return false;
 g.pos={river(0)-3.25,0};g.flask=0;queueAction({river(0),0},RefillIntent);advance(3.2);
 if(!check(g.flask==3&&dry(g.pos)&&!deck(g.pos)&&bank(g.pos)>.035,"refill from dry shore"))return false;
 P west{river(1)-3.4,1},east{river(1)+3.4,1};
 if(!check(!valid({river(1),1})&&valid({bridgeX(),bridgeZ})&&!segmentClear(west,east),"river is blocked, bridge walkable"))return false;
 g.pos=west;queueAction(east,MoveOnly);
 if(!check(!g.path.empty(),"cross-bank path exists"))return false;
 bool crossedOnDeck=false;
 for(int k=0;k<340&&!g.path.empty();k++){
  update(.04);if(!check(dry(g.pos),"all movement feet stay out of the river"))return false;
  if(bank(g.pos)<0&&deck(g.pos))crossedOnDeck=true;
 }
 if(!check(crossedOnDeck&&(east-g.pos).len()<.15,"cross only over bridge"))return false;
 queueAction(west,MoveOnly);advance(12);
 if(!check((west-g.pos).len()<.15,"return across bridge"))return false;
 g.pos=entrances[0];
 queueAction(entrances[0],BoardIntent);advance(.08);
 if(!check(g.riding,"board at forest platform"))return false;
 advance(.8);
 if(!check(g.trainT==0&&g.throttle==0,"cab waits at platform"))return false;
 setThrottle(3);advance(1.35);setThrottle(0);advance(1.2);
 F stopped=g.trainT;advance(.5);
 if(!check(stopped>0&&stopped<.5&&g.trainT==stopped&&g.velocity==0,"brake holds"))return false;
 setThrottle(3);advance(1.68);
 if(!check(g.riding&&g.trainT>.33&&g.trainT<.66&&(g.pos-railPoint(g.trainT)).len()<.001,"ride on track"))return false;
 advance(4.5);
 if(!check(!g.riding&&g.station==1&&(g.pos-entrances[1]).len()<.10,"disembark at mine"))return false;
 queueAction(shaft,DescendIntent);advance(4.4);
 if(!check(g.underground&&inCave(g.pos),"walk into explorable shaft"))return false;
 int prior=g.iron;
 mineVein(0);advance(7);
 if(!check(g.iron==prior+4&&oreLeft()==32,"extract iron by hand"))return false;
 g.flask=0;queueAction(pool,PoolIntent);advance(4.8);
 if(!check(g.flask==3&&!inPool(g.pos),"groundwater refill at shore"))return false;
 queueAction(liftDown,AscendIntent);advance(5.0);
 if(!check(!g.underground&&g.flask==3&&(g.pos-shaft).len()<2.1,"return to surface preserving inventory"))return false;
 queueAction(entrances[1],BoardIntent);advance(3.);setThrottle(3);advance(7.);
 if(!check(!g.riding&&g.station==0,"return train reaches forest"))return false;
 P stay=g.pos;prior=g.iron;freight();advance(7.);
 if(!check(g.freight==2&&g.station==1&&oreLeft()==26&&g.cargo==6,"load at shaft"))return false;
 freight();advance(18);
 if(!check(g.delivery==6&&g.iron==prior&&g.station==0&&(g.pos-stay).len()<.01,"freight returns without rider"))return false;
 freight();if(!check(g.iron==prior+6&&g.delivery==0,"unload once"))return false;
 g.pos=entrances[1];queueAction(entrances[1],MinePlatform);advance(.10);
 if(!check(g.calling&&!g.riding,"remote station requests train"))return false;
 advance(7);
 if(!check(!g.calling&&g.station==1&&(g.pos-entrances[1]).len()<.10,"called train arrives without moving player"))return false;
 g.pos=home;g.hunger=g.water=90;g.time=dawn-.05;advance(.12);
 if(!check(g.won,"survive to dawn"))return false;
 return true;
}
