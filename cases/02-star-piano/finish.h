// Two-scale additive diffusion and film texture, computed at 1/8 resolution.
int w=W/8,h=H/8;
struct L{float c[3];};
vector<L> light(w*h),blur(w*h);
for(int j=0;j<h;j++)for(int i=0;i<w;i++){
int u[3]={};for(int y=0;y<8;y+=2)for(int x=0;x<8;x+=2){
auto v=&pixels[((j*8+y)*W+8*i+x)*4];int strength=max(0,(int)v[2]+v[1]-274);
for(int k=0;k<3;k++)u[k]+=strength*v[k];}
for(int k=0;k<3;k++)light[j*w+i].c[k]=u[k]*(1.f/(16*1000));}
for(int pass=0;pass<4;pass++){
int d=pass%2?w:1;
for(int j=0;j<h;j++)for(int i=0;i<w;i++){
int p=j*w+i,a=pass%2?j:i,n=pass%2?h:w;
for(int k=0;k<3;k++){
float v=0;for(int q=-3;q<=3;q++)v+=light[p+(clamp(a+q,0,n-1)-a)*d].c[k]*(4-abs(q));blur[p].c[k]=v*.0625f;}}
swap(light,blur);}
float fade=1-E(179.24,180);unsigned sd=1+(unsigned)(t*12);
for(int j=0;j<H;j++){
float v=(j*2.f-H)/H;int j0=min(j/8,h-1)*w,j1=min(j0+w,(h-1)*w);float dy=j%8*.125f;
for(int i=0;i<W;i++){
int p=(W*j+i)*4,i0=i/8,i1=min(i0+1,w-1);float dx=i%8*.125f,r=(i*2.f-W)/W;
float vign=1.025f-.069f*(v*v+r*r);sd^=sd<<13;sd^=sd>>17;sd^=sd<<5;
float noise=((sd&255)*(.015f)-1.41f);
for(int k=0;k<3;k++){
float b1=light[j0+i0].c[k]*(1-dx)+light[j0+i1].c[k]*dx;
float b2=light[j1+i0].c[k]*(1-dx)+light[j1+i1].c[k]*dx;
pixels[p+k]=clamp((int)(fade*(pixels[p+k]*vign+noise+b1*(1-dy)+b2*dy)),0,255);}}}
cairo_surface_mark_dirty(surf);
