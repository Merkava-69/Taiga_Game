void railControls(){
 F x=X-245,y=120;
 if(g.underground){
  pane(x,y,232,155);textAt(x+116,y+17,"SHAFT   /   "+num(oreLeft())+" IRON",16,amber,1);
  for(int i=0;i<3;i++)button(x+9,y+32+i*29,214,26,DigA+i,
   "MINE SEAM "+num(i+1)+"    /    "+(g.veins[i]?num(g.veins[i])+" LEFT":"EMPTY"));
  button(x+9,y+119,214,29,ExitShaft,"WALK TO LADDER");
  return;
 }
 if(g.riding){
  pane(x,y,232,155);
  textAt(x+116,y+17,g.rideFrom?"CAB   /   FOREST":"CAB   /   MINE",17,amber,1);
  textAt(x+116,y+42,num(g.velocity*3.6)+" km/h      THROTTLE  "+num(g.throttle)+" / 3",16,white,1);
  button(x+8,y+60,105,28,ThrottleDown,"S  /  SLOW");
  button(x+119,y+60,105,28,ThrottleUp,"W  /  DRIVE");
  button(x+8,y+94,105,28,BrakeTrain,"X  /  BRAKE");
  button(x+119,y+94,105,28,FullTrain,"FULL");
  if(g.velocity<.03&&abs(g.trainT-g.station)<.001)button(x+8,y+126,216,24,StepOff,"STEP OFF");
  else textAt(x+116,y+138,"Automatic stop at platform",14,silver,1,false);
  return;
 }
 bool atDepot=(g.pos-entrances[0]).len()<2;
 string stage=g.freight==1?"TO THE SHAFT":g.freight==2?"LOADING   "+num(g.loading)+" s":g.freight==3?"RETURNING":g.calling?"IN TRANSIT":g.station?"MINE STATION":"FOREST STATION";
 pane(x,y,232,108);textAt(x+116,y+16,"RAIL   /   "+stage,15,amber,1,true,214);
 if(g.calling){
  rect(x+13,y+42,206,5,steel);
  rect(x+13,y+42,206*(g.freight==2?1-g.loading/loadingTime:g.rideFrom?1-g.trainT:g.trainT),5,gold);
  textAt(x+116,y+76,g.cargo?num(g.cargo)+" iron reserved":"Platform call in progress",16,silver,1);
 }else{
  button(x+9,y+32,214,30,VisitTrain,"T  /  WALK TO TRAIN & BOARD");
  button(x+9,y+69,214,30,SendTrain,g.delivery?(atDepot?"COLLECT ":"WALK TO COLLECT ")+num(g.delivery)+" IRON":g.station?"RETURN TRAIN TO FOREST":oreLeft()?"F  /  SEND FOR "+num(min(oreLeft(),loadSize))+" IRON":"SHAFT EMPTY",g.delivery>0);
 }
}
