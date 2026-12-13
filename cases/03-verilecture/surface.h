// One unchanging raster grid per layout, with exact 2x2 prefiltering.
// Camera movement never changes the hinting or the width of a line of type.
#include <mutex>
#include <map>
extern "C" {
void cairo_set_source_surface(V,V,D,D);
V cairo_get_source(V);
void cairo_pattern_set_filter(V,int);
void cairo_paint_with_alpha(V,D);
}
struct Screen {
 struct Layer {int w,h; vector<unsigned char> data;};
 Layer levels[4];
 D x,y;
 Screen(D left,D top,int width,int height,const function<void()>& draw):x(left),y(top){
  V saveG=g; auto &L=levels[0]; L.w=4*width; L.h=4*height;
  L.data.resize(4*L.w*L.h);
  V s=cairo_image_surface_create_for_data(L.data.data(),0,L.w,L.h,4*L.w);
  g=cairo_create(s); sc(4,4); cairo_translate(g,-x,-y);
  cairo_set_line_cap(g,1);cairo_set_line_join(g,1);
  draw(); if(cairo_status(g))abort();
  cairo_surface_flush(s); cairo_destroy(g);cairo_surface_destroy(s); g=saveG;
  for(int level=1;level<4;level++){
   Layer &from=levels[level-1],&to=levels[level];
   to.w=from.w/2;to.h=from.h/2;to.data.resize(4*to.w*to.h);
   for(int row=0;row<to.h;row++){
    auto p=from.data.data()+row*8*from.w;
    auto q=p+4*from.w;
    auto dst=to.data.data()+row*4*to.w;
    for(int i=0;i<to.w;i++)
      for(int c=0;c<4;c++){
       int j=i*8+c;
       dst[i*4+c]=(p[j]+p[j+4]+q[j]+q[j+4]+2)>>2;
      }
   }
  }
 }
 void paint(D density,D opacity=1){
  auto pass=[&](int k,D a){
   if(a<.0001)return;
   auto& L=levels[k];
   auto surf=cairo_image_surface_create_for_data(L.data.data(),0,L.w,L.h,4*L.w);
   push(x,y,(1<<k)*.25);
   cairo_set_source_surface(g,surf,0,0);
   cairo_pattern_set_filter(cairo_get_source(g),4); // bilinear, subpixel camera
   cairo_paint_with_alpha(g,a*opacity);pop();cairo_surface_destroy(surf);
  };
  D f=clamp(log2(4/(1.36*density)),0.,3.);
  int k=int(f);
  if(k==3||opacity<1){pass(min(3,int(f+.5)),1);return;}
  pass(k+1,1);pass(k,1-e(0,1,f-k));
 }
};
thread_local D resolution=1.2;
Screen& fixedScreen(int key,D x,D y,int w,int h,const function<void()>& draw){
 static map<int,unique_ptr<Screen>> cache;
 static mutex guard;
 lock_guard<mutex> lock(guard);
 auto& s=cache[key];
 if(!s) s=make_unique<Screen>(x,y,w,h,draw);
 return *s;
}
