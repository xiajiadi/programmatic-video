// Small immediate-mode canvas, backed by the Cairo runtime.
#include <bits/stdc++.h>
using namespace std;
using V=void*; using D=double; using S=string; using C=int;
extern "C" {
V cairo_image_surface_create_for_data(unsigned char*,int,int,int,int);
V cairo_create(V);void cairo_destroy(V); void cairo_surface_destroy(V); void cairo_surface_flush(V); void cairo_surface_mark_dirty(V);
void cairo_save(V);void cairo_restore(V);void cairo_translate(V,D,D);void cairo_scale(V,D,D);void cairo_rotate(V,D);
void cairo_set_source_rgba(V,D,D,D,D);void cairo_set_source(V,V); void cairo_set_operator(V,int);
void cairo_set_line_width(V,D);void cairo_set_line_cap(V,int);void cairo_set_line_join(V,int);void cairo_new_path(V);
void cairo_move_to(V,D,D);void cairo_line_to(V,D,D);void cairo_curve_to(V,D,D,D,D,D,D);
void cairo_arc(V,D,D,D,D,D);void cairo_close_path(V);void cairo_fill(V);void cairo_paint(V);void cairo_stroke(V);
void cairo_rectangle(V,D,D,D,D);void cairo_clip(V);V cairo_pattern_create_linear(D,D,D,D);
V cairo_pattern_create_radial(D,D,D,D,D,D); void cairo_pattern_add_color_stop_rgba(V,D,D,D,D,D);void cairo_pattern_destroy(V);
void cairo_select_font_face(V,const char*,int,int);void cairo_set_font_size(V,D);void cairo_show_text(V,const char*); void cairo_text_extents(V,const char*,D*);
int cairo_surface_write_to_png(V,const char*);int cairo_status(V);
}
const D pi=M_PI, tau=2*pi;
const C milk=0xfff8e5,ice=0xc7faff,mint=0x5cfad8,blue=0x628bfe,ink=0x080f28, sun=0xffcb78,peach=0xff886a,white=0xffffff;
thread_local V g;
thread_local D t;
D sat(D x){return clamp(x,0.,1.);}
D mix(D x,D y,D f){return x+(y-x)*f;}
D ramp(D a,D b,D x){return sat((x-a)/(b-a));}
D e(D a,D b,D x){D f=ramp(a,b,x);return f*f*(3-2*f);}
D E(D a,D b){return e(a,b,t);}
D R(D a,D b){return ramp(a,b,t);}
D burst(D when,D len){return t<when?0:exp(-(t-when)*4/len);}
D pulse(D when,D len){return exp(-pow((t-when)/len,2));}
D rnd(int i){unsigned v=(unsigned)i*1664525u+1013904223u;v=(v^(v>>16))*0x7feb352du;v=(v^(v>>15))*0x846ca68bu;return (v^(v>>16))*2.3283064365386963e-10;}
D mod(D v,D size){return v-size*floor(v/size);}
C blend(C a,C b,D k){int x=0;for(int i=0;i<24;i+=8)x|=(int)mix((a>>i)&255,(b>>i)&255,sat(k))<<i;return x;}
#define RGB(c) (((c)>>16)&255)/255.,(((c)>>8)&255)/255.,((c)&255)/255.
void col(C c,D a=1){cairo_set_source_rgba(g,RGB(c),sat(a));}
void stop(V p,D pos,C c,D a=1){cairo_pattern_add_color_stop_rgba(p,pos,RGB(c),sat(a));}
void use(V p){cairo_set_source(g,p);cairo_pattern_destroy(p);}
void grad(D x,D y,D X,D Y,C a,C b,D A=1,D B=1){auto p=cairo_pattern_create_linear(x,y,X,Y);stop(p,0,a,A);stop(p,1,b,B);use(p);}
void vg(D y,D Y,C a,C b,D A=1,D B=1){grad(0,y,0,Y,a,b,A,B);}
void push(D x=0,D y=0,D k=1,D r=0){cairo_save(g);cairo_translate(g,x,y);cairo_rotate(g,r);cairo_scale(g,max(.00001,k),max(.00001,k));}
void pop(){cairo_restore(g);}
void sc(D x,D y){cairo_scale(g,x,y);}
void cam(D x,D y,D k,D r=0){push(800,450,k,r);cairo_translate(g,-x,-y);}
void m(D x,D y){cairo_move_to(g,x,y);}
void l(D x,D y){cairo_line_to(g,x,y);}
void b(D x,D y,D X,D Y,D u,D v){cairo_curve_to(g,x,y,X,Y,u,v);}
void f(){cairo_fill(g);}
void f(C c,D a=1){col(c,a);f();}
void s(D w){cairo_set_line_width(g,w);cairo_stroke(g);}
void s(D w,C c,D a=1){col(c,a);s(w);}
void box(D x,D y,D w,D h){cairo_rectangle(g,x,y,w,h);f();}
void rect(D x,D y,D w,D h,C c,D a=1){col(c,a);box(x,y,w,h);}
void cut(D x,D y,D w,D h){cairo_rectangle(g,x,y,w,h);cairo_clip(g);}
void line(D x,D y,D X,D Y,D w,C c,D a=1){m(x,y);l(X,Y);s(w,c,a);}
void arc(D x,D y,D r,D a=0,D z=tau){cairo_arc(g,x,y,max(.001,r),a,z);}
void dot(D x,D y,D r,C c,D a=1){if(r<=0||a<.001)return;arc(x,y,r);f(c,a);}
void oval(D x,D y,D w,D h,C c,D a=1){if(w<=0||h<=0)return;push(x,y);sc(w,h);dot(0,0,1,c,a);pop();}
void rr(D x,D y,D w,D h,D r){
r=min({r,h*.5,w*.5});arc(x+w-r,y+r,r,-pi*.5,0);arc(x+w-r,y+h-r,r,0,pi*.5);arc(x+r,y+h-r,r,pi*.5,pi);arc(x+r,y+r,r,pi,pi*1.5);cairo_close_path(g);}
void card(D x,D y,D w,D h,D r,C c,D a=1){rr(x,y,w,h,r);f(c,a);}
void halo(D x,D y,D r,C c,D a){
if(a<.002||r<.03)return;
auto p=cairo_pattern_create_radial(x,y,0,x,y,r);
stop(p,0,c,a);stop(p,.23,c,a*.57);stop(p,.59,c,a*.14);stop(p,1,c,0);use(p);box(x-r,y-r,2*r,2*r);}
void star(D x,D y,D r,C c,D a=1,D rot=0){
if(r<.01||a<.002)return;push(x,y,r,rot);m(0,-1.2);b(.12,-.19,.15,-.105,.87,0);b(.15,.105,.12,.19,0,1.2);b(-.12,.19,-.15,.105,-.87,0);b(-.15,-.105,-.12,-.19,0,-1.2);f(c,a);pop();}
void gem(D x,D y,D r,C c,D a=1,D rot=0){halo(x,y,r*4,c,.47*a);halo(x,y,r*1.45,c,.72*a);star(x,y,r,milk,a,rot);dot(x,y,r*.18,white,a);}
D txt(S str,D x,D y,D size,C c=white,D a=1,int font=0,D align=.5){
const char* fonts[]={"Noto Sans CJK SC","Noto Sans CJK SC","DejaVu Sans Mono","DejaVu Sans","Noto Serif CJK SC","Liberation Sans"};
cairo_select_font_face(g,fonts[font],0,font==1||font==3||font==5);cairo_set_font_size(g,size);
D ext[6];cairo_text_extents(g,str.c_str(),ext);
D X=x-ext[4]*align;if(a>.001){col(c,a);m(X,y);cairo_show_text(g,str.c_str());cairo_new_path(g);}return X+ext[4];}
void sub(D a,D z,S str,C c=milk){
D alpha=E(a,a+.45)*E(z,z-.42);if(alpha<.001)return;
vg(660,900,ink,0x02071a,0,.77*alpha);box(0,660,1600,240);
txt(str,800,813+11*(1-alpha),40,c,alpha,1);}
void typing(S str,D x,D y,D sz,D a,D z,C c=milk){
int n=str.size()/3;D k=R(a,z)*n;auto X=txt(str.substr(0,3*(int)k),x,y,sz,c,1,0,0);
if(t<z||mod(t-z,.8)<.45)rect(X+5,y-sz*.85,3,sz,mint);}
