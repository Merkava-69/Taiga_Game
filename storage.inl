// Per-user files keep the standalone exe playable from read-only folders.
namespace storage {
 namespace fs=std::filesystem;
 fs::path folder;
 int active=-1;
 F savedTime=0;
 struct Slot {
  string label;
  fs::file_time_type date{};
 };
 array<Slot,3> slots;
 fs::path path(int slot){return folder/("trail"+to_string(slot+1)+".sav");}
 string timer(F t){
  int s=max(0,int(t));
  return to_string(s/60)+":"+(s%60<10?"0":"")+to_string(s%60);
 }
 string summary(F time,bool below,int mode){
  return string(mode==1?"Whiteout":mode==2?"Cold start":below?"The shaft":"Deep winter")+
    "  /  Day "+to_string(1+int(time/day))+"  /  "+timer(fmod(time,day));
 }
 bool commit(ofstream& f,const fs::path& file){
  f.close();
  return bool(f)&&MoveFileExW((file.wstring()+L".tmp").c_str(),file.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
 }
 bool apply(){
  prefs=draft;soundOn=prefs[Sound]!=0;muteAudio();
  auto file=folder/"settings.txt";
  ofstream f(file.wstring()+L".tmp");
  for(int n:prefs)f<<n<<' ';
  return commit(f,file);
 }
 void readSlot(int i){
  slots[i]={};ifstream f(path(i));string version;F t;bool below;int mode;
  if((f>>version>>t>>below>>mode)&&version=="Taiga2"&&t>=0&&t<1e8){
   error_code err;slots[i]={summary(t,below,mode),fs::last_write_time(path(i),err)};
  }
 }
 void init(){
  wchar_t base[MAX_PATH]{};
  if(FAILED(SHGetFolderPathW(nullptr,CSIDL_LOCAL_APPDATA,nullptr,0,base)))wcscpy_s(base,L".");
  folder=fs::path(base)/"Taiga"/"RailsBelow";
  error_code err;fs::create_directories(folder,err);
  ifstream f(folder/"settings.txt");
  for(int& value:prefs){int n;if(!(f>>n)||n<0||n>100)break;value=n;}
  soundOn=prefs[Sound]!=0;
  for(int i=0;i<3;i++)readSlot(i);
 }
 int recent(){
  int which=-1;
  for(int i=0;i<3;i++)if(!slots[i].label.empty()&&(which<0||slots[i].date>slots[which].date))which=i;
  return which;
 }
 bool save(){
  if(active<0||g.life<=0)return false;
  auto file=path(active);ofstream f(file.wstring()+L".tmp");
  f.precision(17);
  f<<"Taiga2 "<<g.time<<' '<<g.underground<<' '<<challenge<<'\n';
  for(P p:{g.pos,g.home,g.fire,kai.pos})f<<p.x<<' '<<p.z<<'\n';
  for(F n:{g.life,g.hunger,g.water,g.heat,g.fuel,g.zoom,g.angle,g.trainT,g.rideTime,kai.fed})f<<n<<' ';
  f<<'\n';
  for(int n:{g.logs,g.rocks,g.food,g.flask,g.iron,g.goldOre,g.gems,g.stage,g.station,g.rideFrom})f<<n<<' ';
  for(bool b:{g.riding,g.calling,g.returnedAtDawn,g.crafted[0],g.crafted[1],g.crafted[2]})f<<b<<' ';
  f<<'\n'<<items.size()<<'\n';
  for(auto& a:items)f<<(a.gone?'1':'0');
  f<<"\nRAIL3 "<<g.velocity<<' '<<g.throttle<<' '<<g.freight<<' '<<g.loading<<' '<<g.cargo<<' '<<g.delivery
   <<' '<<g.veins[0]<<' '<<g.veins[1]<<' '<<g.veins[2]<<' '<<g.viewGoal<<' '<<g.oldSite<<'\n';
  if(!commit(f,file))return false;
  readSlot(active);savedTime=g.time;return true;
 }
 bool load(int i){
  ifstream f(path(i));Game a;TrailDog dog;string id,mask;size_t count;int mode;
  f>>id>>a.time>>a.underground>>mode;
  for(P* p:{&a.pos,&a.home,&a.fire,&dog.pos})f>>p->x>>p->z;
  for(F* n:{&a.life,&a.hunger,&a.water,&a.heat,&a.fuel,&a.zoom,&a.angle,&a.trainT,&a.rideTime,&dog.fed})f>>*n;
  for(int* n:{&a.logs,&a.rocks,&a.food,&a.flask,&a.iron,&a.goldOre,&a.gems,&a.stage,&a.station,&a.rideFrom})f>>*n;
  f>>a.riding>>a.calling>>a.returnedAtDawn>>a.crafted[0]>>a.crafted[1]>>a.crafted[2]>>count>>mask;
  if(!f||id!="Taiga2"||count!=items.size()||mask.size()!=count||a.zoom<4||a.zoom>16||
     !inMap(a.pos)||!inMap(a.home)||!inMap(a.fire)||!inMap(dog.pos)||a.station<0||a.station>1||
     a.stage<0||a.stage>3||a.life<=0||a.time<0||a.time>1e8||mode<0||mode>2)return false;
  string tag;
  if(f>>tag){
   if(tag!="RAIL3"||!(f>>a.velocity>>a.throttle>>a.freight>>a.loading>>a.cargo>>a.delivery>>
      a.veins[0]>>a.veins[1]>>a.veins[2]>>a.viewGoal>>a.oldSite))return false;
   if(a.velocity<0||a.velocity>9||a.throttle<0||a.throttle>3||a.freight<0||a.freight>3||
      a.cargo<0||a.cargo>6||a.delivery<0||a.delivery>6)return false;
   for(int v:a.veins)if(v<0||v>12)return false;
   a.heading=a.viewGoal;
  }else{
   if(a.riding||a.calling)a.throttle=3;
   a.oldSite=a.stage&&abs(a.home.x-leanTo.x)<4.1&&abs(a.home.z-leanTo.z)<3.39;
  }
  if(a.rideFrom<0||a.rideFrom>1||a.trainT<0||a.trainT>1)return false;
  reset();g=a;kai=dog;challenge=mode;active=i;savedTime=g.time;g.cabin=g.stage==3;
  for(size_t j=0;j<count;j++)items[j].gone=mask[j]=='1';
  // A pre-3D save can be inside the new walls or a vein.
  if(!g.riding&&!valid(g.pos)){
   P candidate=approach(g.pos,1.42);
   if(!valid(candidate))candidate=g.underground?poolShore:entrances[0];
   g.pos=candidate;
  }
  return true;
 }
}
