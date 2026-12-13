#include "product.h"
// 3D ribbon made of parallel parametric curves and moving tracer particles.
void ribbon(D y,D power,D shift,D fade,D lean=0){
if(fade<.01)return;
push(800,y,1,lean);
for(int j=0;j<=68;j++){
D v=(j-34)/34.,ph=t*1.52+shift,ang=(v*1.7+ph*.7);
C c=blend(0x439578,0xf2efbd,.51+.47*cos(ang));
if(j>50)c=blend(0xf6c188,red,(j-50)/18.);
auto xy=[&](D u){
D q=u*.005+shift;
D depth=1+.08*sin(q*1.67-ph+v)*v;
D a=power*(86*sin(q*1.52+ph*.83+v*.76)+62*cos(q*.86+v*2.3+ph*.83)+35*sin(q*2.44+ph*.49+v*.72));
return pair<D,D>{u*depth+28*v,a+v*86*cos(q*.73+ph*.44)};};
for(int i=-115;i<=115;i++){
auto [x,z]=xy(i*10);if(i==-115)m(x,z);else l(x,z);}
s(j%12?1.16:2.4,c,fade*(.4+.36*cos(ang)*cos(ang)));
for(int i=0;i<6;i++){auto [x,z]=xy(mod(rnd(j+120*i)*2060-t*(62+154*rnd(j)),2060)-1030);
dot(x,z,.9+2*rnd(j*9+i),milk,fade*.89);if((j+17*i)%31==1)halo(x,z,34,sun,fade*.68);}}
pop();}
void ident(){
D a=E(30,31.67),b1=E(32,34.43),c=E(36.34,37.5);
background(0x123d33,0x041412);halo(630,433,923,0x397459,.41);
lensSet(.31,.54,.09,0,0,.23,1.06);
cam(800,450,1+.09*a+1.68*c,.12*(1-b1));ribbon(462+158*b1,1.45-.83*b1,t*.067,1-.4*b1,-.15+.23*b1);
for(int i=-90;i<91;i++){
D y=wave(i+int(t*32))*426*(1-b1);line(800+10*i,450-y,800+10*i,450+y,3.4,ivory,(1-a)*.84);}
D f1=E(31.95,34);
push(800,420,.74+.26*f1);
if(f1>0){push(-62-172*f1,-98,f1);brand(0,0,176,f1);pop();}
title("课溯",56,442-450+29,111,ivory,f1,.5);
label("V E R I L E C T U R E",69,79,23,ivory,f1,.5);pop();pop();
rect(0,0,1600,900,paper,c);}
void circuitry(bool mode){
D u=mode?t-72.5:t-52.5;
D a=e(0,4.9,u),v=e(5,9.98,u);
background(0x162c23,0x07120f);
cam(738+62*a,470,mode?1.18-.29*a+.27*v:1.88-.96*a+.34*v,.22-.32*a+.11*v);
for(int i=-20;i<=20;i++)for(int j=-16;j<=16;j++)dot(800+i*61,450+j*61,1.15,0x79a492,.25);
for(int side=0;side<4;side++){
push(800,450,1,side*pi/2);
for(int j=-15;j<=15;j++){
D y=j*12.9,d=210+134*rnd(j+61),v2=y*(1.38+2.4*rnd(j+78)),w=d+abs(v2-y);
D end=1044-202*rnd(j+974);
m(169,y);l(d,y);l(w,v2);l(end,v2);
s(j%4?1.3:2.3,side%2?0x438469:0xd68b51,.58);
D q=mod(u*.37+rnd(j+side*191),1);
if(side==0||side==3)q=1-q;
D xx=mix(172,end,q),yy=mix(y,v2,ramp(d,w+.01,xx));
if(!mode||side!=0||u>4.5){
dot(xx,yy,2.4,j%2?fire:ivory);halo(xx,yy,22,j%2?red:jade,.83);}
dot(end,v2,4,j%2?red:pine);
alloy(199,y,21);rr(176,y-3.3,39,6.6,1.1);f();}
for(int j=0;j<24;j++){
D x=310+rnd(j+side*29)*642,y=111+rnd(j+123)*409;push(x,y,1,j%2*pi/2);
card(0,0,25,11,2,0x080c0b);rect(0,0,4,11,0xb89768);rect(21,0,4,11,0xb89768);line(4,1,20,1,1,ivory,.52);
pop();}pop();}
push(800,450);
shadow(-200,-200,400,400,31,2,1.44);
alloy(0,0,256,.6);rr(-195,-195,390,390,22);f();
slab(-190,-190,380,380,21,0x303933,0x101714);
for(int j=-171;j<172;j+=2)line(-173,j,173,j,.7,ivory,.065*rnd(j));
border(-161,-161,322,322,16,1.3,0x99967a);
for(int i:{-1,1})for(int j:{-1,1})screw(i*173,j*173,8,i+j*2);
if(mode){
D unlocked=e(4.25,4.7,u);
push(0,-38,.96);
arc(0,-25-34*unlocked,39,pi,tau);s(13,ivory);
line(-39,-27-34*unlocked,-39,-3,13,ivory);line(39,-27-34*unlocked,39,-4-31*unlocked,13,ivory);
card(-67,-18,134,92,16,blend(0xd36e38,pine,unlocked));if(u<4.46){dot(0,19,11,ivory);line(0,19,0,44,8,ivory);}else yes(0,28,3.2,ivory);pop();
title(u<4.49?"文本整理":"已获授权",0,103,39,ivory,1,.5);
}else{
label("L O C A L   /   A S R",0,-99,15,0xdcd9b7,1,.5);
spectrum(-128,-18,256,83,.5,u*38,54,fire,jade);
title("本地转写",0,96,38,ivory,1,.5);
}
gloss(-160,-160,320,320,mod(.1*u,1),.16);pop();
if(mode&&u>4.51){
for(int j=0;j<4;j++){D z=mod(.52*(u-4.5)-j*.25,1);if(u-4.5<j*.5)continue;
D x=1005+788*z;D y=412+48*sin(j*3);
push(x,y,.93*e(0,.16,z));card(-67,-38,153,76,10,paper);label((S[]){"00:00","00:20","00:40","01:00"}[j],9,-5,18,pine,1,.5);for(int n=0;n<2;n++)line(-45,9+n*8,55-13*n,9+n*8,2,pine,.6);pop();}}
pop();lensSet(.78,.5,-.54,.12,-.17+u*.021,.19,1.52);
if(mode){caption(72.59,77.26,"整理重点前，先配置文本服务并明确授权。",true);
caption(77.32,82.44,"按授权发送必要的文本，音频留在本机。",true);}
else {caption(53.25,58.64,"本地转写，不上传课堂录音。",true);
if(u>6){D z=E(58.5,62.49);rect(0,0,1600,900,forest,z*.90);
ribbon(475,z*1.11,1.1,z);}}
}
