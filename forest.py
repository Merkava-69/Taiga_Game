"""Rebuild the fixed-angle foliage atlas. Python 3, Pillow, numpy and scipy."""
from PIL import Image,ImageDraw
from math import *
import random as R
import numpy as np
from scipy.ndimage import gaussian_filter
r=R.uniform
def tree(seed):
 R.seed(seed+11)
 im=Image.new('RGBA',(1024,2048))
 d=ImageDraw.Draw(im)
 def c(rgb,m):
  return tuple(min(255,int(v*m)) for v in rgb)
 def line(p,q,col,w):
  d.line([p,q],col,max(1,int(w)))
 def dot(x,y,w,h,col):
  d.ellipse((x-w,y-h,x+w,y+h),col)
 def trunk(y):return 512+sin(y*.004)*9
 base=1980
 for y in range(40,base):
  t=y/base
  w=5+33*t**1.6
  for i in range(-int(w),int(w)+1):
   light=.84-.32*i/w+.08*sin(i*1.12+y*.02)+r(-.12,.12)
   if i<-w*.77:light+=.8
   d.point((int(trunk(y))+i,y),c((101,83,67),light))
 def branch(x,y,dx,dy,depth,light,load):
  length=hypot(dx,dy)
  points=[]
  for j in range(17):
   t=j/16
   points.append((x+dx*t+sin(t*5)*depth*9,y+dy*t+sin(t*pi)*length*.073))
  d.line(points,c((72,65,54),light),5)
  for j in range(1,17):
   x1,y1=points[j]
   width=(.55+min(1,length/230)*.45)*(1.05-j/25)
   for side in (-1,1):
    X=x1+(dx*.13+side*r(24,69))*width
    Y=y1+(.06*dy+r(45,93))*width
    col=c((42,69,69),light*r(.61,1.04))
    line((x1,y1),(X,Y),col,6*width)
    for i in range(13):
     t=i/13
     a=x1+(X-x1)*t;b=y1+(Y-y1)*t
     for sign in (-1,1):
      line((a,b),(a+sign*r(6,27)*width+(X-x1)*.2,b+r(9,33)*width),c((57,83,82),light*r(.51,1.33)),r(2,6)*width)
  for j in range(1,17):
   x1,y1=points[j]
   w=r(13,28)*load*(1.35-j/23)
   if r(0,1)>load+.16:continue
   for side in (-1,1):
    X=x1+side*r(.4,1.6)*w+dx*.07
    Y=y1+r(.38,1.42)*w
    for i in range(6,-1,-1):
     t=i/6;a=x1+(X-x1)*t;b=y1+(Y-y1)*t
     s=w*(.68-.33*t)*r(.8,1.2)
     dot(a,b,s,s*1.25,c((126,155,179),light))
     dot(a-3,b-s*.36,s*.95,s*.92,c((183,207,224),light))
     dot(a-s*.21,b-s*.66,s*.76,s*.55,c((229,240,247),light*r(.94,1.05)))
 # Back branches and forward branches follow successive whorls.
 rows=[(y,r(0,6.28)) for y in range(105, [1530,1720,1330,1570,1750,1450][seed],72)]
 for back in (True,False):
  for y,phase in reversed(rows):
   size=(y/1650)**.68
   for k in range(6):
    a=phase+k*pi/3
    z=sin(a)
    if (z<0)!=back:continue
    L=(55+310*size)*r(.75,1.18)
    dx=L*cos(a);dy=L*(r(.31,.67)+.48*z)+r(16,58)
    light=(.86-.21*cos(a)+.06*z+.08*(1-size))*r(.84,1.14)
    branch(trunk(y),y+r(-22,22),dx,dy,z,light,[.98,.78,.57,1.05,.91,.82][seed]*r(.67,1.19))
 for j in range(15):
  y=60+j*6
  line((trunk(y),y),(trunk(y)+r(-29,29),y+52),(165,191,205),8)
 im=im.resize((512,1024),Image.Resampling.LANCZOS)
 a=np.asarray(im).astype(float)
 noise=np.random.default_rng(seed).normal(size=a.shape[:2])
 a[:,:,:3]+= (noise*5+gaussian_filter(noise,3)*53)[:,:,None]
 return Image.fromarray(a.clip(0,255).astype('uint8'))
if __name__=='__main__':
 with open('forest.bin','wb') as f:
  for i in range(6):
   im=tree(i)
   for j in range(11):
    f.write(im.tobytes())
    im=im.resize((max(1,im.width//2),max(1,im.height//2)),Image.Resampling.LANCZOS)


