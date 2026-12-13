// Optical pass. Keystone transform, bilinear sampling, a graduated focal plane,
// multiscale defocus, vignette and T-grain. Everything derives from this frame.
auto *pix=pixels.data();
int w=W/5,h=H/5;
struct RGBf {float val[3];};
vector<RGBf> small(w*h),tmp(w*h);
if(lens>0||blurAll>0){
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
 int u[3]={};for(int k=0;k<5;k++)for(int r=0;r<5;r++){
 auto p=&pix[4*((5*j+k)*W+i*5+r)];for(int c=0;c<3;c++)u[c]+=p[c];}
 for(int c=0;c<3;c++)small[j*w+i].val[c]=u[c]*.04f;}
 for(int pass=0;pass<2;pass++){
 int d=pass?w:1;
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
 int p=j*w+i,a=pass?j:i,n=pass?h:w;
 for(int k=0;k<3;k++){
 float v=0;for(int q=-2;q<=2;q++)v+=small[p+(clamp(a+q,0,n-1)-a)*d].val[k]*(3-abs(q));tmp[p].val[k]=v/9;}}
 swap(small,tmp);}}
vector<unsigned char> result(W*H*4,255);
float invW=1.f/W,invH=1.f/H;
unsigned sd=111+int(6*t);
float fade=1-E(179.43,180);
float crop=1-.51f*(abs(keystone)+abs(skew));
for(int j=0;j<H;j++){
 float Y=j*invH-.5f;
 for(int i=0;i<W;i++){
 float X=i*invW-.5f,F=crop/(1+Y*keystone+X*skew);
 float x=clamp((X*F+.5f)*W,0.f,W-1.01f),y=clamp((Y*F+.5f)*H,0.f,H-1.01f);
 int ix=x,iy=y,idx=(iy*W+ix)*4;float dx=x-ix,dy=y-iy;
 float z=Y+.5f-focus+tilt*X,loss=min(1.,blurAll+lens*z*z*z*z*12);
 float vign=fade*(1.016f-shade*(X*X+Y*Y)*2.7f);
 float tx=max(0.f,(x-2)*.2f),ty=max(0.f,(y-2)*.2f);
 int ax=min(int(tx),w-2),ay=min(int(ty),h-2);float u=min(1.f,tx-ax),v=min(1.f,ty-ay);
 int p=ay*w+ax;
 sd^=sd<<13;sd^=sd>>17;sd^=sd<<5;
 float grainV=(int(sd&255)+int((sd>>8)&255)-255)*.012f*grain;
 for(int k=0;k<3;k++){
 float c=(pix[idx+k]*(1-dx)+pix[idx+4+k]*dx)*(1-dy)+(pix[idx+4*W+k]*(1-dx)+pix[idx+4*W+4+k]*dx)*dy;
 if(loss>.01f){float b1=small[p].val[k]*(1-u)+small[p+1].val[k]*u,b2=small[p+w].val[k]*(1-u)+small[p+w+1].val[k]*u;
 c+=(b1*(1-v)+b2*v-c)*loss;}
 result[(j*W+i)*4+k]=clamp(int(vign*(c+grainV)+.5f),0,255);}}}
memcpy(pix,result.data(),result.size());cairo_surface_mark_dirty(surf);
