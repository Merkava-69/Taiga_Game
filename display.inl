// Query multisampling on a scratch surface before assigning the real pixel format.
int smoothFormat(HINSTANCE inst,PIXELFORMATDESCRIPTOR& pf){
 int result=ChoosePixelFormat(dc,&pf);
 HWND tmp=CreateWindowW(L"TaigaWindow",L"",WS_POPUP,0,0,32,32,nullptr,nullptr,inst,nullptr);
 HDC d=GetDC(tmp);SetPixelFormat(d,result,&pf);
 HGLRC rc=wglCreateContext(d);
 if(wglMakeCurrent(d,rc)){
  using Choose=BOOL(WINAPI*)(HDC,const int*,const FLOAT*,UINT,int*,UINT*);
  auto choose=(Choose)wglGetProcAddress("wglChoosePixelFormatARB");
  if(choose)for(int n:{4,2}){
   int options[]={0x2001,1,0x2010,1,0x2011,1,0x2013,0x202B,0x2014,24,0x2022,24,0x2041,1,0x2042,n,0};
   UINT count=0;int f;
   if(choose(dc,options,nullptr,1,&f,&count)&&count){result=f;break;}
  }
  wglMakeCurrent(nullptr,nullptr);
 }
 wglDeleteContext(rc);ReleaseDC(tmp,d);DestroyWindow(tmp);
 RECT r;GetClientRect(window,&r);W=r.right;H=r.bottom;
 return result;
}
void groundLight(P p,F w,F d,int tint,F amount){
 glDepthMask(GL_FALSE);
 const int n=w<1?4:w<2.5?7:10;
 for(int i=-n;i<n;i++){
  glBegin(GL_TRIANGLE_STRIP);
  for(int j=-n;j<=n;j++)for(int k:{i,i+1}){
   F x=F(j)/n,z=F(k)/n;P pt=p+P{x*w,z*d};
   color(tint,1,amount*pow(max(0.,1-x*x-z*z),1.5));v(pt.x,g.underground?-.011:height(pt)+.036,pt.z);
  }glEnd();
 }glDepthMask(GL_TRUE);
}
