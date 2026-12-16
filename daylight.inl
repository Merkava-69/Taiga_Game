// A light-space depth atlas and the resolved scene share the compatibility
// renderer's exact transforms. The interface is drawn after this pass.
namespace daylightFX {
#define PROC(ret,name,...) static ret(APIENTRY *name)(__VA_ARGS__)
PROC(GLuint,CreateShader,GLenum);
PROC(void,ShaderSource,GLuint,GLsizei,const char**,const GLint*);
PROC(void,CompileShader,GLuint);
PROC(void,GetShaderiv,GLuint,GLenum,GLint*);
PROC(void,GetShaderInfoLog,GLuint,GLsizei,GLsizei*,char*);
PROC(GLuint,CreateProgram);
PROC(void,AttachShader,GLuint,GLuint);
PROC(void,LinkProgram,GLuint);
PROC(void,GetProgramiv,GLuint,GLenum,GLint*);
PROC(void,UseProgram,GLuint);
PROC(GLint,GetUniformLocation,GLuint,const char*);
PROC(void,Uniform1i,GLint,GLint);
PROC(void,Uniform4f,GLint,GLfloat,GLfloat,GLfloat,GLfloat);
PROC(void,UniformMatrix4fv,GLint,GLsizei,GLboolean,const GLfloat*);
PROC(void,ActiveTexture,GLenum);
PROC(void,BlendColor,GLfloat,GLfloat,GLfloat,GLfloat);
PROC(void,GenFramebuffers,GLsizei,GLuint*);
PROC(void,BindFramebuffer,GLenum,GLuint);
PROC(GLenum,CheckFramebufferStatus,GLenum);
PROC(void,FramebufferTexture2D,GLenum,GLenum,GLenum,GLuint,GLint);
PROC(void,BlitFramebuffer,GLint,GLint,GLint,GLint,GLint,GLint,GLint,GLint,GLbitfield,GLenum);
#undef PROC
constexpr int atlas=2048,fb=0x8D40;
GLuint program,frame[2],maps[3];
GLfloat light[16];
bool ready=false;
int width=0,heightPx=0;
void target(int i,int w,int h){
 glBindTexture(GL_TEXTURE_2D,maps[i]);
 glTexImage2D(GL_TEXTURE_2D,0,i?0x81A6:GL_RGBA8,w,h,0,i?GL_DEPTH_COMPONENT:GL_RGBA,i?GL_UNSIGNED_INT:GL_UNSIGNED_BYTE,nullptr);
 for(int a:{GL_TEXTURE_WRAP_S,GL_TEXTURE_WRAP_T})glTexParameteri(GL_TEXTURE_2D,a,0x812F);
 for(int a:{GL_TEXTURE_MIN_FILTER,GL_TEXTURE_MAG_FILTER})glTexParameteri(GL_TEXTURE_2D,a,i==1?GL_NEAREST:GL_LINEAR);
 if(i==2){glTexParameteri(GL_TEXTURE_2D,0x884C,0x884E);glTexParameteri(GL_TEXTURE_2D,0x884D,GL_LEQUAL);}
 FramebufferTexture2D(fb,i?0x8D00:0x8CE0,GL_TEXTURE_2D,maps[i],0);
 glBindTexture(GL_TEXTURE_2D,0);
}
void init(){
#define LOAD(name) name=(decltype(name))wglGetProcAddress("gl" #name);if(!name)return
 LOAD(CreateShader);LOAD(ShaderSource);LOAD(CompileShader);LOAD(GetShaderiv);LOAD(GetShaderInfoLog);
 LOAD(CreateProgram);LOAD(AttachShader);LOAD(LinkProgram);LOAD(GetProgramiv);LOAD(UseProgram);
 LOAD(GetUniformLocation);LOAD(Uniform1i);LOAD(Uniform4f);LOAD(UniformMatrix4fv);LOAD(ActiveTexture);LOAD(BlendColor);
 LOAD(GenFramebuffers);LOAD(BindFramebuffer);LOAD(FramebufferTexture2D);LOAD(CheckFramebufferStatus);LOAD(BlitFramebuffer);
#undef LOAD
 const char *frag=R"GLSL(#version 120
 uniform sampler2D scene, depths;
 uniform sampler2DShadow shade;
 uniform mat4 sunSpace, camera;
 uniform vec4 screen, fire, air, lantern;
 float linearZ(vec2 uv){return 180./(180.-texture2D(depths,uv).x*179.);}
 vec3 eyePoint(vec2 uv){
  return linearZ(uv)*vec3((2.*uv-1.)*screen.zw,-1.);
 }
 // Sample the shorter derivative across discontinuities to avoid outline halos.
 vec3 tangent(vec2 uv,vec2 d,vec3 p){
  vec3 a=eyePoint(uv+d)-p,b=p-eyePoint(uv-d);
  return abs(a.z)<abs(b.z)?a:b;
 }
 float hash(vec2 p){return fract(52.982*fract(dot(p,vec2(.06711056,.00583715))));}
 void main(){
  vec2 uv=gl_FragCoord.xy*screen.xy;
  vec3 c=texture2D(scene,uv).rgb;
  vec3 p=eyePoint(uv);
  vec3 n=normalize(cross(tangent(uv,vec2(screen.x,0),p),tangent(uv,vec2(0,screen.y),p)));
  vec3 w=(camera*vec4(p,1.)).xyz, wn=mat3(camera)*n;
  float grain=hash(gl_FragCoord.xy);
  float reach=clamp(.57/(-p.z*screen.w*2.*screen.y),5.,48.);
  float a=grain*6.283;
  vec2 delta=vec2(cos(a),sin(a));
  float occ=0.;
  for(int i=0;i<16;i++){
   vec3 diff=eyePoint(uv+delta*screen.xy*(1.8+reach*(float(i)+.3)/16.))-p;
   float d=length(diff);
   occ+=max(0.,dot(n,diff)/max(d,.001)-.115)*(1.-smoothstep(.08,.87,d));
   delta=mat2(-.73737,.67549,-.67549,-.73737)*delta;
  }
  float distanceFog=smoothstep(air.x,air.y,-p.z);
  vec3 l=(sunSpace*vec4(w+wn*.027,1.)).xyz*.5+.5;
  float light=0.;
  for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
   light+=shadow2D(shade,l+vec3(vec2(float(i),float(j))*.00073,-.00025)).r;
  }
  float shadow=(1.-light/9.)*(1.-smoothstep(.42,.5,max(abs(l.x-.5),abs(l.y-.5))))*air.z;
  vec3 lit=c*vec3(1.004,.998,.983);
  lit*=mix(vec3(1.),vec3(.61,.734,.86),shadow);
  lit*=1.-min(.57,occ*.087);
  float snow=smoothstep(.61,.94,c.b)*smoothstep(.64,.89,c.r);
  float glitter=hash(floor(w.xz*58.));
  lit+=snow*(glitter-.45)*.026;
  lit+=snow*max(0.,glitter-.974)*2.6*(1.-shadow);
  vec3 warm=fire.xyz-w;
  float ember=fire.w*max(.15,dot(wn,normalize(warm)))*max(0.,1.-length(warm)*.35);
  lit+=vec3(.48,.205,.045)*ember;
  vec3 toLamp=lantern.xyz-w;
  float lum=max(.1,dot(wn,normalize(toLamp)))*max(0.,1.-length(toLamp)*.398);
  lit+=vec3(.40,.215,.068)*lum*lum;
  float glow=0.;
  for(int k=0;k<12;k++){
   vec3 b=texture2D(scene,uv+delta*screen.xy*(float(k)*1.7+1.)).rgb;
   glow+=smoothstep(.87,1.,b.r)*smoothstep(.28,.58,b.r-b.b);
   delta=mat2(-.73737,.67549,-.67549,-.73737)*delta;
  }
  lit+=vec3(.034,.015,.003)*glow;
  lit=mix(vec3(dot(lit,vec3(.26,.65,.09))),lit,.89);
  lit=(lit-.42)*1.036+.42+vec3(.006,.022,.043)*(1.-lit);
  lit=mix(lit,c,distanceFog*.94);
  lit*=1.-.28*dot(uv-.5,uv-.5);
  gl_FragColor=vec4(lit+.014*(grain-.5),1.);
 }
)GLSL";
 GLuint shader=CreateShader(0x8B30);ShaderSource(shader,1,&frag,nullptr);CompileShader(shader);
 GLint ok=0;GetShaderiv(shader,0x8B81,&ok);
 if(!ok){char msg[2048]={};GetShaderInfoLog(shader,2047,nullptr,msg);OutputDebugStringA(msg);return;}
 program=CreateProgram();AttachShader(program,shader);LinkProgram(program);GetProgramiv(program,0x8B82,&ok);if(!ok)return;
 glGenTextures(3,maps);GenFramebuffers(2,frame);
 BindFramebuffer(fb,frame[0]);glDrawBuffer(GL_NONE);glReadBuffer(GL_NONE);
 target(2,atlas,atlas);
 ready=CheckFramebufferStatus(fb)==0x8CD5;BindFramebuffer(fb,0);
}
void begin(P cam){
 F r=max(15.,g.zoom*2.56);
 // Quantize in sun space so walking does not make the penumbra crawl.
 BindFramebuffer(fb,frame[0]);glViewport(0,0,atlas,atlas);glClear(GL_DEPTH_BUFFER_BIT);
 glMatrixMode(GL_PROJECTION);glPushMatrix();glLoadIdentity();
 glOrtho(-r,r,-r,r,1,181);
 gluLookAt(-.86*62,62,.51*62,0,0,0,0,1,0);
 glGetFloatv(GL_PROJECTION_MATRIX,light);
 for(int i=0;i<3;i++){
  F offset=light[i]*cam.x+light[i+8]*cam.z;
  light[12+i]-=float(i<2?round(offset*atlas*.5)*2./atlas:offset);
 }
 glLoadMatrixf(light);
 glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();
 glDisable(GL_FOG);glEnable(GL_POLYGON_OFFSET_FILL);glPolygonOffset(1.45f,2.f);
}
void finish(){
 glDisable(GL_POLYGON_OFFSET_FILL);glPopMatrix();glMatrixMode(GL_PROJECTION);glPopMatrix();glMatrixMode(GL_MODELVIEW);
 BindFramebuffer(fb,0);glViewport(0,0,W,H);glEnable(GL_FOG);
}
void resolve(F dist){
 if(!ready)return;
 if(width!=W||heightPx!=H){
  width=W;heightPx=H;BindFramebuffer(fb,frame[1]);target(0,W,H);target(1,W,H);
  ready=CheckFramebufferStatus(fb)==0x8CD5;BindFramebuffer(fb,0);if(!ready)return;
 }
 BindFramebuffer(0x8CA9,frame[1]);BlitFramebuffer(0,0,W,H,0,0,W,H,GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT,GL_NEAREST);BindFramebuffer(fb,0);
 glDisable(GL_DEPTH_TEST);glDisable(GL_BLEND);
 glMatrixMode(GL_PROJECTION);glPushMatrix();glLoadIdentity();glMatrixMode(GL_MODELVIEW);glPushMatrix();glLoadIdentity();
 UseProgram(program);
 auto loc=[](const char *s){return GetUniformLocation(program,s);};
 for(int i=0;i<3;i++){ActiveTexture(0x84C0+i);glBindTexture(GL_TEXTURE_2D,maps[i]);Uniform1i(loc(i==0?"scene":i==1?"depths":"shade"),i);}
 GLfloat inv[16]={};inv[15]=1;
 for(int i=0;i<3;i++)for(int j=0;j<3;j++){
  inv[4*i+j]=float(view[4*j+i]);inv[12+j]-=float(view[4*j+i]*view[12+i]);
 }
 UniformMatrix4fv(loc("camera"),1,0,inv);UniformMatrix4fv(loc("sunSpace"),1,0,light);
 Uniform4f(loc("screen"),1.f/W,1.f/H,float(1/proj[0]),float(1/proj[5]));
 Uniform4f(loc("fire"),float(g.fire.x),float(height(g.fire)+.66),float(g.fire.z),g.fuel>0?float(1.13+.12*sin(g.time*13)):0.f);
 P spot=g.camp();
 Uniform4f(loc("lantern"),float(spot.x+1.32),float(height(spot)+1.67),float(spot.z+.95),1);
 Uniform4f(loc("air"),float(dist),float(dist+(g.storm()?10:17)+prefs[Sight]*.28),g.storm()?.38f:1.f,0);
 glBegin(GL_QUADS);v(-1,-1,0);v(1,-1,0);v(1,1,0);v(-1,1,0);glEnd();
 UseProgram(0);
 for(int i=2;i>=0;i--){ActiveTexture(0x84C0+i);glBindTexture(GL_TEXTURE_2D,0);}
 glPopMatrix();glMatrixMode(GL_PROJECTION);glPopMatrix();glMatrixMode(GL_MODELVIEW);glEnable(GL_BLEND);glEnable(GL_DEPTH_TEST);
}
}
