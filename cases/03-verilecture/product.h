#include "app.h"
void studio(D x=0){
background(0x3d715c,0x071d19);halo(1090,90,1180,0xb8d388,.34);blinds(83+x,.18);
for(int j=0;j<42;j++){
D y=910-j*23;
m(-200,y);
b(521,y+107*sin(.06*j+t*.27),1277,y+276*cos(.17*j+.31*t),1850,y-321);
s(1.45,0xc5e2b4,.12);}
}
// Quintic easing gives zero velocity and zero acceleration at reading holds.
D glide(D a,D b){
 D u=R(a,b);return u*u*u*(10+u*(-15+6*u));
}
void app(){
 studio(65*sin(t*.76));
 D x=750,y=509,k=.66,r=.0;
 bool entry=t<52.5,raw=t>=62.5&&t<72.5,after=t>=130&&t<140;
 D pos=0;
 if(entry){
   D reveal=glide(38.47,41.78),file=glide(41.98,43.85),start=glide(45.45,48.93);
   x=775-25*reveal+40*file+262*start;
   y=260+205*reveal+117*file+96*start;
   k=1.35-.59*reveal+.22*file+.39*start;
   caption(37.62,42.6,"把那节课的录音，交给课溯。");
   caption(45,50.26,"选好语言，在本机开始转写。");
 }else if(raw){
   D u=glide(63.77,66.42),v=glide(67.94,70.93);
   x=780+20*u-111*v;
   y=480+84*u+110*v;
   k=.92+.17*u+.50*v;
   caption(62.64,67.21,"转写分段保留，每一段都有时间。");
   caption(67.5,72.39,"校准会生成新版本，原始转写仍然保留。");
 }else if(after){
   x=1188;y=343;k=2.01;pos=40+t-117.5;
   caption(130.1,134.91,"确认后，导出 Markdown，放进复习笔记。");
 }else if(t<110){
   D list=glide(93.51,96.56),zoom=glide(96.92,99.38),play=glide(103.85,107.73);
   x=750+100*list-48*zoom+405*play;
   y=486+140*list+137*zoom+8*play;
   k=.751+.28*list+.48*zoom+.32*play;
   caption(92.89,97.61,"整理出的考试重点，带着来源和时间。");
   caption(99.26,104.42,"两分还是三分？老师当时怎么说的？");
   caption(105.1,109.98,"点一下「回听」。");
   if(t>=108.75)pos=40+t-108.75;
 }else{
   D pull=glide(157.92,162.65);
   x=835-85*pull;y=680-123*pull;k=1.18-.576*pull;
   pos=40+t-157.5;
 }
 // Keep all glyphs, icons and controls on one plane. Never rescale locally.
 cam(x,y,k,r);desktop(entry,raw,after,pos,k);
 if(after)hand(1485-184*glide(130,132.34),652-275*glide(130,132.34),.86,132.5);
 else if(t>103&&t<110)hand(1077+319*glide(105,107.9),905-115*glide(105,107.9),.78,108.75);
 pop();
 if(entry)rect(0,0,1600,900,forest,E(51.48,52.5));
 if(t>157.49){
 D a=span(161.9,169.67,.7);
 title("每一条重点，都能回到课堂原音。",800,852-9*a,41,ivory,a,.5);}
}
