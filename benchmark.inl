// Repeatable offscreen timing at the capture resolution. No saves or audio devices.
int benchmark(){
 using Clock=chrono::steady_clock;
 ofstream out("timing.txt");out<<glGetString(GL_RENDERER)<<" "<<W<<"x"<<H<<"\n";
 startExpedition(0);
 for(int scene=0;scene<3;++scene){
  g.zoom=scene==0?11.4:scene==1?5.1:16.;g.heading=g.viewGoal=0;
  int n=120;vector<F> frames;
  for(int i=-12;i<n;i++){
   auto start=Clock::now();
   g.heading=g.viewGoal=i*.5;
   update(1./60);draw();glFinish();
   if(i>=0)frames.push_back(chrono::duration<F,milli>(Clock::now()-start).count());
  }
  F sum=0;for(F d:frames)sum+=d;
  sort(frames.begin(),frames.end());
  out<<"zoom "<<g.zoom<<" avg_ms "<<sum/n<<" p95_ms "<<frames[int(n*.95)]<<"\n";
 }
 auto start=Clock::now();int points=0;
 for(int i=0;i<5;i++)for(auto p:oreSites)points+=int(route({0,0},p*7).size());
 out<<"route_ms "<<chrono::duration<F,milli>(Clock::now()-start).count()/15<<" points "<<points<<"\n";
 return glGetError()==GL_NO_ERROR?0:3;
}
