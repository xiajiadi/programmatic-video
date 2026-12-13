// Small immediate-mode canvas, backed by the Cairo runtime.
#include <bits/stdc++.h>
using namespace std;
using V=void*; using D=double; using S=string; using C=int;
extern "C" {
void cairo_set_dash(V,const D*,int,D);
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
const char* fonts[]={"Noto Sans CJK SC","Noto Sans CJK SC","DejaVu Sans Mono","DejaVu Sans","Noto Serif CJK SC","Liberation Sans","Caveat","Inter","DM Mono","Noto Serif CJK SC"};
cairo_select_font_face(g,fonts[font],0,font==1||font==3||font==5||font==4||font==7);cairo_set_font_size(g,size);
D ext[6];cairo_text_extents(g,str.c_str(),ext);
D X=x-ext[4]*align;if(a>.001){col(c,a);m(X,y);cairo_show_text(g,str.c_str());cairo_new_path(g);}return X+ext[4];}
const C coal=0x0b1615, forest=0x10392f, pine=0x1f604e, jade=0x87c5a2, paper=0xf4efe6, ivory=0xfffcf5, red=0xd86633, fire=0xff8f51, muted=0x586961, rule=0xd8d3c6;
thread_local D lens,focus,tilt,keystone,skew,shade,grain,blurAll;
void lensSet(D b=.0,D fy=.50,D slope=.0,D p=.0,D q=.0,D v=.06,D noise=1){
lens=b;focus=fy;tilt=slope;keystone=p;skew=q;shade=v;grain=noise;blurAll=0;}
D span(D a,D z,D u=.43){return E(a,a+u)*E(z,z-u);}
void slab(D x,D y,D w,D h,D r,C a,C b){vg(y,y+h,a,b);rr(x,y,w,h,r);f();}
void border(D x,D y,D w,D h,D r,D width,C c,D a=1){rr(x,y,w,h,r);s(width,c,a);}
void shadow(D x,D y,D w,D h,D r,D d=1,D strength=1){
for(int i=14;i>0;i--){D j=i*d*2.4;card(x-j*.61+j*.27,y-j*.17+4*d,w+j*1.22,h+j*1.28,r+j*.61,0x100d08,strength*(.008+.076*pow((15-i)/14.,3)));}}
void label(S a,D x,D y,D z=18,C c=muted,D opacity=1,D align=0){txt(a,x,y,z,c,opacity,8,align);}
void title(S a,D x,D y,D z=48,C c=forest,D opacity=1,D align=0){txt(a,x,y,z,c,opacity,4,align);}
void body(S a,D x,D y,D z=24,C c=forest,D opacity=1,D align=0){txt(a,x,y,z,c,opacity,0,align);}
void bold(S a,D x,D y,D z=24,C c=forest,D opacity=1,D align=0){txt(a,x,y,z,c,opacity,1,align);}
void brand(D x,D y,D k,D opening=1){
push(x,y,k/64.);
push(0,0,1,.11*(1-opening));card(6+14*(1-opening),7,50,52,8,0xd86d3b);pop();
card(5,5,49,50,8,pine);
title("课",30,42,34,ivory,1,.5);pop();}
void seal(D x,D y,D k,C color=forest){
push(x,y,k);brand(0,0,91);title("课溯",104,51,51,color);label("V E R I L E C T U R E",107,78,13,color);pop();}
void headset(D x,D y,D k,C color){
push(x,y,k);arc(0,0,10,pi,tau);s(2,color);for(int j:{-1,1})border(j*7.5-2.5,-1,5,10,2,2,color);pop();}
void padlock(D x,D y,D k,C c){
push(x,y,k);arc(0,-2,6,pi,tau);s(2,c);border(-9,-2,18,14,3,1.9,c);line(0,4,0,7,2,c);pop();}
void bolt(D x,D y,D k,C c){
push(x,y,k);m(3,-12);l(-9,2);l(-1,2);l(-3,12);l(9,-3);l(1,-3);l(3,-12);s(2,c);pop();}
void yes(D x,D y,D k,C c){m(x-8*k,y);l(x-2*k,y+6*k);l(x+9*k,y-8*k);s(2.8*k,c);}
void iconfile(D x,D y,D k,C c){
push(x,y,k);m(-11,-13);l(4,-13);l(11,-6);l(11,13);l(-11,13);l(-11,-13);s(2,c);m(4,-13);l(4,-5);l(11,-5);s(2,c);
for(int i=0;i<3;i++)line(-6,0+i*4,5-i*i,i*4,1.65,c);pop();}
void hand(D x,D y,D k,D when){
D v=pulse(when,.14);push(x,y,k*(1-.18*v),-.16);
for(int j=1;j>=0;j--){push(j*2,j*4);m(0,0);l(3,40);l(13,30);l(23,46);l(31,41);l(21,26);l(36,24);l(0,0);s(5,j?0:ivory,j?.19:1);m(0,0);l(3,40);l(13,30);l(23,46);l(31,41);l(21,26);l(36,24);f(0x111813,j?.32:1);pop();}pop();
D u=R(when,when+.72);if(u>0&&u<1){arc(x,y,57*sqrt(u));s(3,red,1-u);}}
S clocktext(int n){char a[64];sprintf(a,"%02d:%02d",n/60,n%60);return a;}
D wave(D i){
return (.22+.78*rnd((int)i*19+219))*(.14+.86*pow(.5+.24*sin(.09*i)+.17*cos(.042*i)+.09*sin(.016*i),1.37));}
void spectrum(D x,D y,D w,D h,D pos,D scroll,int N,C a,C z){
for(int j=0;j<N;j++){
D r=wave(j+floor(scroll))*h+1;D X=x+(j-mod(scroll,1))*w/N;
line(X,y-r,X,y+r,.54*w/N,j<N*pos?a:z);}}
void level(D x,D y,D k,C c){for(int j=-2;j<=2;j++){D h=k*(3+9*pow(cos(j*2+t*4),2));line(x+k*j*5,y-h,x+k*j*5,y+h,k*2.5,c);}}
void background(C a,C z){
grad(-120,-80,1460,1120,a,z);box(-1800,-1700,5100,4000);}
void gloss(D x,D y,D w,D h,D phase,D a=.22){
push();cut(x,y,w,h);
D d=x-w*.6+phase*w*1.6;
grad(d,y,d+w*.3,y+w*.12,white,white,0,a);m(d,y);l(d+w*.35,y);l(d+w*.35-h*.4,y+h);l(d-h*.4,y+h);f();
pop();}
thread_local S words;
thread_local D alpha;
thread_local bool invert;
void caption(D a,D z,S str,bool dark=false){if(t<a||t>z)return;words=str;alpha=span(a,z);invert=dark;}
void subtitles(){
S str=words;bool dark=invert;
D v=alpha;if(v<.01)return;
push(800,813+(1-v)*14);
D w=txt(str,0,0,36,0,0,1,0);
card(-w*.5-35,-49,w+70,74,12,dark?ivory:0x071c17,.92*v);
txt(str,0,0,36,dark?forest:ivory,v,1);pop();}
void blinds(D x,D a=.13){
push(x,0,1,-.57);
for(int i=-3;i<=6;i++){D X=i*357;grad(X,0,X+258,0,0x331d10,0x2b251c,a,.01);box(X,-1200,259,3300);}
pop();}
