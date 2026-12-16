// Deterministic capture of the same simulation and mixer used in play.
// The test route uses fresh state and never opens a player's save directory.
bool captureReel(){
 ofstream frames("game.rgb",ios::binary),track("game.pcm",ios::binary);
 if(!frames||!track)return false;
 vector<unsigned char> pixels(W*H*3);
 glPixelStorei(GL_PACK_ALIGNMENT,1);
 constexpr int fps=30;
 array<int16_t,soundRate/fps> block{};
 recording=true;
 startExpedition(0);g.zoom=5.56;g.angle=-20;
 wildlife[0].pos={3.26,-1.6};wildlife[0].yaw=49;wildlife[0].goal=wildlife[0].pos;
 wildlife[1].pos={-2.53,.13};wildlife[1].goal=wildlife[1].pos;
 for(int frame=0;frame<fps*18;frame++){
  switch(frame){
   case 24:queueAction({-3.1,-2.3},MoveOnly);break;
   case 82:g.viewGoal=-26;break;
   case 92:g.viewGoal=0;queueAction(items[5].p,5);break;
   case 211:cancel();g.pos=entrances[0];g.zoom=5.55;g.heading=g.viewGoal=-23;startRide();break;
   case 226:setThrottle(2);break;
   case 267:setThrottle(3);break;
   case 308:g.viewGoal=11;break;
   case 416:transit(true);g.zoom=5.7;g.heading=g.viewGoal=12;break;
   case 426:mineVein(2);break;
  }
  update(1./fps);draw();
  glReadPixels(0,0,W,H,GL_RGB,GL_UNSIGNED_BYTE,pixels.data());
  frames.write((char*)pixels.data(),pixels.size());
  audio.source.fill(block.data(),block.size());track.write((char*)block.data(),sizeof(block));
 }
 frames.close();track.close();
 return frames&&track&&glGetError()==GL_NO_ERROR;
}
