#include "foley.inl"
#ifndef TAIGA_LOGIC_TEST
struct AudioEngine {
 static constexpr int blocks=4,frames=640;
 HWAVEOUT device=nullptr;HANDLE signal=nullptr;thread worker;mutex lock;
 array<array<int16_t,frames*2>,blocks> samples{};
 array<WAVEHDR,blocks> headers{};
 array<bool,blocks> prepared{},live{},hasSound{};
 SoundMix source;
 atomic<bool> running{false};atomic<unsigned> error{0},heardBlocks{0};
 void fail(MMRESULT e){error.store(e);running=false;}
 bool start(){
  if(device){if(running)return true;stop();}
  error=0;heardBlocks=0;
  signal=CreateEventW(nullptr,FALSE,FALSE,nullptr);if(!signal){error=MMSYSERR_ERROR;return false;}
  WAVEFORMATEX wf{WAVE_FORMAT_PCM,2,soundRate,soundRate*4,4,16,0};
  MMRESULT r=waveOutOpen(&device,WAVE_MAPPER,&wf,reinterpret_cast<DWORD_PTR>(signal),0,CALLBACK_EVENT);
  if(r!=MMSYSERR_NOERROR){device=nullptr;fail(r);CloseHandle(signal);signal=nullptr;return false;}
  for(int i=0;i<blocks;i++){
   headers[i]={};headers[i].lpData=reinterpret_cast<char*>(samples[i].data());headers[i].dwBufferLength=sizeof(samples[i]);
   r=waveOutPrepareHeader(device,&headers[i],sizeof(WAVEHDR));
   if(r!=MMSYSERR_NOERROR){fail(r);stop();return false;}prepared[i]=true;
  }
  running=true;worker=thread([this]{
   while(running){
    for(int i=0;i<blocks&&running;i++){
     if(live[i]&&!(headers[i].dwFlags&WHDR_DONE))continue;
     if(live[i]&&hasSound[i])heardBlocks++;
     array<int16_t,frames> mono;
     {lock_guard<mutex> hold(lock);hasSound[i]=source.fill(mono.data(),frames);}
     for(int j=0;j<frames;j++)samples[i][2*j]=samples[i][2*j+1]=mono[j];
     MMRESULT code=waveOutWrite(device,&headers[i],sizeof(WAVEHDR));
     if(code!=MMSYSERR_NOERROR){fail(code);break;}live[i]=true;
    }
    if(running)WaitForSingleObject(signal,9);
   }
  });return true;
 }
 bool add(Cue c){if(!running)return false;lock_guard<mutex> hold(lock);source.add(c);return true;}
 void clear(){lock_guard<mutex> hold(lock);source.voices.clear();}
 void stop(){
  running=false;if(signal)SetEvent(signal);if(worker.joinable())worker.join();
  if(device){waveOutReset(device);for(int i=0;i<blocks;i++)if(prepared[i])waveOutUnprepareHeader(device,&headers[i],sizeof(WAVEHDR));waveOutClose(device);}
  device=nullptr;if(signal)CloseHandle(signal);signal=nullptr;prepared.fill(false);live.fill(false);hasSound.fill(false);clear();
 }
 string diagnosis(){
  unsigned e=error.load();if(!e)return "No Windows playback device opened";
  char msg[128]{};waveOutGetErrorTextA(e,msg,sizeof(msg));
  return string("Audio ")+to_string(e)+": "+(msg[0]?msg:"device unavailable");
 }
 ~AudioEngine(){stop();}
} audio;
bool recording=false;
void cue(Cue c){if(!soundOn)return;if(recording)audio.source.add(c);else audio.add(c);}
void muteAudio(){if(!soundOn)audio.clear();}
bool testBeep(){return (audio.running||audio.start())&&audio.add(TestTone);}
string audioReason(){return audio.diagnosis();}
bool deviceAvailable(){return audio.running;}
int verifyDevice(){
 if(!testBeep())return 5;
 for(int i=0;i<100&&audio.heardBlocks==0&&audio.running;i++)Sleep(10);
 bool ok=audio.heardBlocks>0;audio.stop();return ok?0:6;
}
#else
void cue(Cue){}
void muteAudio(){}
bool testBeep(){return false;}
string audioReason(){return "Audio hardware is Windows-only";}
bool deviceAvailable(){return false;}
#endif

