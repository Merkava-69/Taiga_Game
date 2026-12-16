// Object-space grain follows each model as the camera turns.
GLuint flecks,grain;
void surfaceMaps(){
 GLuint names[2];glGenTextures(2,names);flecks=names[0];grain=names[1];
 for(int i=0;i<2;i++){
  constexpr int N=256;vector<unsigned char> texels(N*N);
  for(int z=0;z<N;z++)for(int x=0;x<N;x++){
   F q=hash2(x,z);
   F band=sin(z*.92+2.6*noise(x*.04,z*.07)+1.05*sin(.12*x+.067*z));
   F p=i?174+band*29+58*(q-.5)+72*noise(.035*x,.55*z):
     142+71*noise(x*.15,z*.15)+54*noise(x*.42,z*.39)+93*(q-.5);
   texels[z*N+x]=(unsigned char)clamp(p,0.,255.);
  }
  glBindTexture(GL_TEXTURE_2D,names[i]);
  gluBuild2DMipmaps(GL_TEXTURE_2D,GL_LUMINANCE,N,N,GL_LUMINANCE,GL_UNSIGNED_BYTE,texels.data());
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
 }
}
void material(GLuint texture){
 if(!texture){glDisable(GL_TEXTURE_GEN_S);glDisable(GL_TEXTURE_GEN_T);glDisable(GL_TEXTURE_2D);return;}
 GLfloat s[]={.47f,.07f,.28f,0},t[]={-.13f,.63f,.34f,0};
 if(texture==grain){s[0]=.68f;s[1]=.04f;s[2]=.05f;t[0]=.015f;t[1]=.04f;t[2]=.39f;}
 glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,texture);
 glTexGeni(GL_S,GL_TEXTURE_GEN_MODE,GL_OBJECT_LINEAR);glTexGeni(GL_T,GL_TEXTURE_GEN_MODE,GL_OBJECT_LINEAR);
 glTexGenfv(GL_S,GL_OBJECT_PLANE,s);glTexGenfv(GL_T,GL_OBJECT_PLANE,t);
 glEnable(GL_TEXTURE_GEN_S);glEnable(GL_TEXTURE_GEN_T);
}
