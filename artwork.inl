// Embedded paintings and UI texture regions. All asset coordinates are in source pixels.
// Downsample the evergreen silhouettes when the atlas is decoded. Terrain shadows
// and tree sprites use the same four shapes.
unsigned char silhouettes[4][128][64]{};
constexpr int treeCrop[][4]={{8,5,395,668},{408,4,768,669},{769,4,1150,667},{1154,5,1531,666}};
struct Sheet {
 GLuint texture=0;
 int w=1,h=1;
 void bind()const{glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,texture);}
 void upload(int width,int height,const void* data,bool alpha=false){
  w=width;h=height;
  glGenTextures(1,&texture);bind();
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
  int fmt=alpha?GL_ALPHA:GL_RGBA;
  glTexImage2D(GL_TEXTURE_2D,0,fmt,w,h,0,fmt,GL_UNSIGNED_BYTE,data);
  glDisable(GL_TEXTURE_2D);
 }
 bool load(int id){
  auto res=FindResourceW(nullptr,MAKEINTRESOURCEW(id),MAKEINTRESOURCEW(10));
  if(!res)return false;
  auto bytes=(const BYTE*)LockResource(LoadResource(nullptr,res));
  IStream* stream=SHCreateMemStream(bytes,SizeofResource(nullptr,res));
  if(!stream)return false;
  bool decoded=false;
  {
   Gdiplus::Bitmap bmp(stream,FALSE);
   int width=bmp.GetWidth(),height=bmp.GetHeight();
   Gdiplus::BitmapData data{};
   Gdiplus::Rect area(0,0,width,height);
   if(width&&height&&bmp.LockBits(&area,Gdiplus::ImageLockModeRead,PixelFormat32bppARGB,&data)==Gdiplus::Ok){
    int tw=1,th=1;while(tw<width)tw*=2;while(th<height)th*=2;
    vector<unsigned char> rgba(tw*th*4);
    for(int j=0;j<height;j++){
     auto row=(const BYTE*)data.Scan0+data.Stride*j;
     for(int i=0;i<width;i++){
      auto out=&rgba[4*(j*tw+i)];
      out[0]=row[i*4+2];out[1]=row[i*4+1];out[2]=row[i*4];out[3]=row[i*4+3];
     }
    }
    if(id==105)for(int k=0;k<4;k++){
     auto c=treeCrop[k];
     for(int j=0;j<128;j++)for(int i=0;i<64;i++){
      int x=c[0]+(c[2]-c[0])*i/64,y=c[1]+(c[3]-c[1])*j/128;
      silhouettes[k][j][i]=rgba[(y*tw+x)*4+3];
     }
    }
    if(id!=105)upload(tw,th,rgba.data());
    decoded=true;
    bmp.UnlockBits(&data);
   }
  }
  stream->Release();return decoded;
 }
 void paint(F sx,F sy,F sw,F sh,F x,F y,F width,F height,int tint=0xffffff,F opacity=1)const{
  bind();color(tint,1,opacity);glBegin(GL_QUADS);
  glTexCoord2d(sx/w,sy/h);v(x,y,0);
  glTexCoord2d((sx+sw)/w,sy/h);v(x+width,y,0);
  glTexCoord2d((sx+sw)/w,(sy+sh)/h);v(x+width,y+height,0);
  glTexCoord2d(sx/w,(sy+sh)/h);v(x,y+height,0);
  glEnd();glDisable(GL_TEXTURE_2D);
 }
 // Feather the boundary between a cutout and the surrounding panel.
 void vignette(F x,F y,F width,F height,F border)const{
  bind();
  F px[]={0,border,width-border,width},py[]={0,border,height-border,height};
  for(int j=0;j<3;j++){
   glBegin(GL_QUAD_STRIP);
   for(int i=0;i<4;i++)for(int k:{j,j+1}){
    color(0xffffff,1,(i==0||i==3||k==0||k==3)?0:1);
    glTexCoord2d((x+px[i])/w,(y+py[k])/h);v(x+px[i],y+py[k],0);
   }
   glEnd();
  }
  glDisable(GL_TEXTURE_2D);
 }
 void region(F x,F y,F width,F height)const{paint(x,y,width,height,x,y,width,height);}
} titleArt,settingsArt,fieldArt,winterArt;
bool paintings(){
 ULONG_PTR token;Gdiplus::GdiplusStartupInput input;
 if(Gdiplus::GdiplusStartup(&token,&input,nullptr)!=Gdiplus::Ok)return false;
 bool ok=titleArt.load(102)&&settingsArt.load(103)&&fieldArt.load(104)&&winterArt.load(105);
 Gdiplus::GdiplusShutdown(token);return ok;
}

struct Lettering : Sheet {
 int widths[128]{};
 void make(bool heavy){
  HFONT face=CreateFontA(-42,0,0,0,heavy?700:400,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,"Arial Narrow");
  HDC buf=CreateCompatibleDC(dc);BITMAPINFO bi{};void* pixels=nullptr;
  bi.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);bi.bmiHeader.biWidth=1024;bi.bmiHeader.biHeight=-512;
  bi.bmiHeader.biPlanes=1;bi.bmiHeader.biBitCount=32;
  auto bmp=CreateDIBSection(buf,&bi,DIB_RGB_COLORS,&pixels,nullptr,0);
  auto old=SelectObject(buf,bmp);auto prev=SelectObject(buf,face);
  SetBkColor(buf,0);SetTextColor(buf,0xffffff);GetCharWidth32A(buf,0,127,widths);
  for(int i=32;i<127;i++){char ch=char(i);TextOutA(buf,i%16*64+4,i/16*64,&ch,1);}
  GdiFlush();vector<unsigned char> alpha(1024*512);
  for(int i=0;i<1024*512;i++)alpha[i]=((unsigned char*)pixels)[i*4];
  upload(1024,512,alpha.data(),true);
  SelectObject(buf,prev);SelectObject(buf,old);DeleteObject(face);DeleteObject(bmp);DeleteDC(buf);
 }
} letters[2];
void textAt(F x,F y,const string& str,F size=16,int tint=0xf4fbff,int align=0,bool heavy=true,F limit=1000){
 auto& face=letters[heavy];
 F width=0;for(unsigned char ch:str)if(ch<127)width+=face.widths[ch];
 F sy=size/42,sx=min(sy*1.05,limit/max(1.,width));
 x-=align*.5*width*sx;y-=size*.59;
 face.bind();color(tint);glBegin(GL_QUADS);
 for(unsigned char ch:str){
  if(ch>=127)continue;
  F u=(ch%16)/16.,t=(ch/16)/8.,l=x-4*sx,r=l+64*sx;
  glTexCoord2d(u,t);v(l,y,0);glTexCoord2d(u+1./16,t);v(r,y,0);
  glTexCoord2d(u+1./16,t+.125);v(r,y+64*sy,0);glTexCoord2d(u,t+.125);v(l,y+64*sy,0);
  x+=face.widths[ch]*sx;
 }
 glEnd();glDisable(GL_TEXTURE_2D);
}

