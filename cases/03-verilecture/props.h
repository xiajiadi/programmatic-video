#include "canvas.h"
// Machined aluminium, knurling, tape transport and capstans
void alloy(D x,D y,D r,D theta=0,D a=1){
D dx=cos(theta)*r,dy=sin(theta)*r;auto p=cairo_pattern_create_linear(x-dx,y-dy,x+dx,y+dy);
int pal[]={0x282c29,0xc7c8be,0xf5eeda,0x777c76,0x4c5250,0xc5c7b8,0x62645d,0xfffeef,0x2c302c};
for(int i=0;i<=8;i++)stop(p,i/8.,pal[i],a);use(p);}
void metal(D x,D y,D r,D phase=0,bool dark=false){
push(x,y,1,phase);
alloy(0,0,r);arc(0,0,r);f();
for(int i=0;i<150;i++){
D a=i*pi/75;D lum=.53+.21*cos(a*2)+.19*cos(a*4+.8)+.18*sin(a*7);
m(0,0);l(r*cos(a),r*sin(a));l(r*cos(a+.049),r*sin(a+.049));f(blend(dark?0x0d1515:0x424847,dark?0x59625f:0xf9f5e3,lum));}
for(int i=0;i<r-1;i+=2){arc(0,0,i+1);s(.55,0,rnd(i)*.28);}
arc(0,0,r);s(1.35,ivory,.73);pop();}
void screw(D x,D y,D r,D a=0){
dot(x,y+1,r+1,0xbfb6a3);dot(x,y,r+1.3,0x0c1211);alloy(x,y,r,a);arc(x,y,r*.86);f();
push(x,y,r,a);line(-.57,0,.57,0,.21,coal);line(0,-.57,0,.57,.22,coal);pop();}
void reel(D x,D y,D r,D rot,D fill){
push(x,y,r/250.);
dot(0,5,254,0xb6b6a6,.34);dot(0,0,254,0x050807);
dot(0,0,244,0x262420);
for(int j=0;j<109;j++){D a=239-j*1.05;arc(0,0,a);s(.8,rnd(j)>.4?0x090806:0xb48056,.17+.4*rnd(j+123));}
dot(0,0,fill,0x1b130e);for(int j=0;j<47;j++){arc(0,0,fill-j*1.6);s(.93,0xd89c6c,.17*rnd(j));}
push(0,0,1,rot);
for(int j=0;j<6;j++){push(0,0,1,j*pi/3);
m(-45,-75);l(-34,-224);l(22,-224);l(37,-75);grad(-42,0,36,0,0x515753,0xbec5b9);f();
line(-33,-221,-43,-79,2,ivory,.7);line(-32,-220,-18,-86,2,0x262a26,.42);screw(-6,-182,7,.7*j);pop();}
for(int i=0;i<8;i++){arc(0,0,216+i*3);s(3.1,i%2?0x8c9386:0x383e3a);}
for(int i=0;i<120;i++){D a=i*pi/60;line(218*cos(a),218*sin(a),(i%5==0?231:222)*cos(a),(i%5==0?231:222)*sin(a),1.8,ivory,.83);}
arc(0,0,232,-1.39,-.98);s(8,red);
metal(0,0,103,.18,true);
for(int i=0;i<3;i++)screw(83*cos(i*tau/3),83*sin(i*tau/3),7,i);
dot(0,0,67,0x050806);metal(0,0,61,.6);dot(0,0,32,0x1c2420);metal(0,0,24,.6,true);line(0,-12,0,14,5,coal);
pop();
arc(0,0,241,-2.68,-.69);s(6,ivory,.58);arc(0,0,243,.1,1.8);s(3,sun,.5);
pop();}
void meter(D x,D y,D k,int id){
push(x,y,k);
card(-6,-6,367,200,13,0x050a09);slab(0,0,355,188,10,0xa99671,0xf7d494);
halo(178,69,218,0xfffae1,.57);
push();cut(0,0,355,188);
for(int i=-22;i<=22;i++){
D a=i*.028;
push(177,282,1,a);line(0,-226,0,i%4==0?-248:-237,i%4==0?2:1,i<12?coal:0xad3920);
if(i%4==0)label(to_string(i/4),0,-253,13,i<12?coal:0xad3920,1,.5);
pop();}
arc(177,282,222,-2.18,-1.25);s(3,coal);arc(177,282,222,-1.25,-.95);s(6,0xba3921);
label("V U",178,111,28,coal,1,.5);label(id?"R   /  02":"L   /  01",177,143,12,coal,1,.5);
D a=.33*sin(10*t+id*.9)+.11*sin(24*t+id)+.06;
push(177,238,1,a);line(5,0,5,-208,5,coal,.26);line(0,0,0,-208,3,0x8c301d);pop();oval(178,202,89,44,coal);pop();
gloss(0,0,355,188,.51+.14*sin(.68*t));
pop();}
D timeNow(){
if(t<22.5)return 1743;
if(t<30)return 1743-631*E(22.74,24.6)-682*E(24.91,25.88)+696*E(26.17,27.44)-546*E(27.74,29.71);
return 1743-1703*E(110,116.67)+max(0.,t-117.5);}
void deck(){
D r=t*1.33;D n=timeNow();if(t>=22)r+=n*.023;
background(0x354342,0x060c0b);
slab(80,31,1480,877,44,0x7c837a,0x1a2220);slab(84,36,1472,863,43,0x303833,0x131917);
border(112,61,1415,805,24,2,0x060a09);
for(int i=0;i<840;i++)line(104,i+48,1534,i+48,.52,i%2?white:0,rnd(i)*.047);
for(int x:{135,1503})for(int y:{93,835})screw(x,y,11,.004*x*y);
reel(388,352,222,r,155+n*.034);reel(1238,352,222,r*1.14,216-n*.034);
for(int j=0;j<2;j++){
D x=j?1407:211;line(x,463,x,623,4,0x120a06);line(x,623,j?1024:633,690,4,0x200f05);dot(x,622,39,coal);metal(x,622,31);screw(x,622,12,r);}
card(591,631,453,118,13,0x0b0f0f);border(591,631,453,118,13,2,0x606961);
S s0=clocktext(n+.2);
for(int i=0;i<5;i++){D x=652+i*83;
if(i!=2){slab(x-38,642,75,95,6,0x383f3b,0x111613);line(x-36,690,x+36,690,2,0x020505);}
label(s0.substr(i,1),x,722,87,i<2?ivory:fire,1,.5);if(i!=2)line(x-36,691,x+36,691,2.6,0x060908,.75);}
label("M I N                       S E C",815,777,15,ivory,.63,.5);
meter(632,151,.99,0);meter(632,366,.99,1);
for(int i=0;i<2;i++){D x=i?1310:315;dot(x,750,64,0x090b0b);metal(x,748,55,.24);
for(int j=0;j<25;j++){D a=2.5+j*.183;line(x+68*cos(a),750+68*sin(a),x+74*cos(a),750+74*sin(a),2,ivory,.6);}}
for(int i=0;i<24;i++){D x=590+i*20;slab(x,810,15,14,2,i<18?0x239b73:red,i<18?0xb7f4b7:fire);if(i>16+7*sin(t*7.7))rect(x,810,15,14,0x060e0d,.87);}
dot(1379,99,9,red);halo(1379,99,51,red,.75);label("STEREO",1278,106,18,ivory);
label("TAPE  /  07",192,104,21,ivory);
halo(367+220*cos(t*.46),65,655,0xffb468,.12);}
void desk(){
background(0xc0996c,0x70402a);
for(int j=0;j<640;j++){
D y=-900+4.7*j;
m(-1650,y);b(-800,y+11*sin(j*.032),400,y-54*cos(j*.079),2950,y+55*sin(j*.08));s(1+2*rnd(j),j%3?0x472415:0xffd69e,.04+.12*rnd(j+24));}
for(int j=0;j<6;j++){D y=-430+j*363;line(-1600,y,3100,y,4,0x361b0d,.51);line(-1600,y+4,3100,y+4,2,0xffd29b,.46);}}
void pen(D x,D y,D a){
push(x,y,1,a);shadow(-18,16,35,566,13,.7);
m(0,0);l(-17,82);l(17,82);alloy(0,0,23);f();dot(0,0,2.4,0);
grad(-20,0,20,0,0x030b08,0x264138);rr(-20,76,40,535,13);f();line(-11,82,-11,602,4,white,.13);
for(int i=0;i<27;i++)line(-18,97+i*4,18,97+i*4,1.45,0x090a0a,.7);
for(int j:{79,244,257,570,593}){alloy(0,0,22);box(-20,j,40,6);}
alloy(0,0,22);rr(-15,392,9,185,5);f();
pop();}
void notebook(bool end){
D u=end?E(150,157.5):E(15,22.5);
cam(755+132*u,460+125*u,1.12+.26*u,-.14+.13*u);desk();
shadow(182,-94,1211,1160,28,2.7);card(180,-97,1210,1162,23,0x17473a);
for(int j=7;j>=0;j--)card(199+2*j,-84+3*j,1156,1104,16,j%2?0xb4a88e:0xe9dfc9);
card(202,-87,1153,1106,16,0xfff8e4);
for(int i=0;i<34;i++)for(int j=0;j<35;j++)dot(229+32*j,18+i*32,1.16,0x947450,.39);
for(int i=0;i<22;i++){D y=i*48;dot(242,y,8,coal);line(172,y+5,241,y+5,11,0x392f1b,.36);alloy(209,y,34,.02);m(170,y);l(242,y);s(10);}
label("F I N A L    /    0 7",326,168,22,pine);label("DEC    22:47",1192,168,21,muted,1,1);
title("计算机网络",324,268,80);line(323,303,1204,303,2,forest);
txt("Review list",1040,273,65,pine,.76,6);
for(int i=0;i<7;i++){D x=385+(i%4)*223,y=400+164*(i/4);
border(x-33,y-34,61,61,9,2,pine);label("0"+to_string(i+1),x+61,y+17,58,forest);
if(i<6 ||end){D a=i<6?1:E(153.6,154.25);yes(x,y,3*a,i<6?pine:red);}
else txt("?",x-2,y+26,96,red,E(16,16.55),6);
}
if(!end){push();cut(761,440,301*E(17.37,18.45),260);arc(888,566,103,.03,6.19);s(5,red);pop();}
else{push();cut(760,628,478*E(151.3,153.33),158);txt("00:40",881,748,110,red,1,6);m(772,762);b(830,748,943,752,1040,744);s(4,red);pop();}
label("01  /  01",339,884,19,muted);
pen(1208+37*u,387,.13);blinds(125+80*u,.17);pop();
lensSet(.9,.57,-.31,.082,-.037,.16,1.94);
if(end)caption(151.1,156.77,"这次，我在笔记旁多写了一个时间。");
else caption(16.74,22.3,"我的笔记，偏偏只写到第六章。");}
void bubble(D x,D y,D w,S text,D when,int person,bool me=false){
if(t<when)return;
D a=E(when,when+.32)+.036*pulse(when+.32,.09);
push(x,y+20*(1-a),a);
if(!me){
C cc=person?0x734b38:0x303f38;card(-73,0,54,54,17,cc);
if(!person){for(int i=0;i<4;i++){arc(-46,27,8+4*i,pi*.15,pi*1.41);s(1.8,0xe4daaf);}}
else{dot(-46,27,16,0xffb45e);for(int i=0;i<3;i++)line(-65,30+i*5,-27,30+i*5,2.4,cc);}
body(person?"阿杭":"小乔",0,-9,17,muted);}
card(0,0,w,66,18,me?pine:ivory);
body(text,22,44,27,me?ivory:coal);pop();}
void phone(bool end){
D u=end?R(140,150):R(5,15);
D y=end?510+209*E(142,148):345+192*E(6.5,14);
cam(793+18*sin(t*.65),y,1.48+.17*u,.13-.21*u);
desk();push(322,399,1,-.26);card(-201,-600,361,1250,12,forest);for(int i=0;i<9;i++)line(117-i*3,-600,117-i*3,620,1,0xecd98b,.42);pop();pen(1189,281,-.39);
push(800,530);
shadow(-325,-610,650,1220,100,2.08,1.6);
for(int j=0;j<3;j++){alloy(-326,-415,71,pi*.5);rr(-334,-407+j*130,11,j?83:54,4);f();}
alloy(0,0,330,1.23);rr(-330,-621,660,1242,93);f();border(-327,-617,654,1234,94,3,ivory,.7);
card(-321,-612,642,1225,87,0x090b0c);
push();rr(-307,-599,614,1198,77);cairo_clip(g);
rect(-310,-600,620,1200,0xe5e8de);label(end?"22:53":"22:47",-239,-552,23,coal);card(-81,-581,162,43,21,0x0a0c0b);dot(52,-560,11,0x202829);dot(54,-562,5,0x293952);
border(193,-570,39,19,4,2,coal);card(196,-567,23,13,2,coal);
for(int j=0;j<4;j++)rect(145+j*8,-553-j*4,5,4+j*4,coal);
m(-255,-507);l(-269,-492);l(-255,-477);s(3,coal);bold("计网复习小组（4）",4,-481,25,coal,1,.5);for(int j=0;j<3;j++)dot(237+j*9,-493,2.7,coal);
line(-310,-455,310,-455,1,0xcecec7);label("22:47",0,-402,17,muted,1,.5);
bubble(-206,-340,315,"第七章到底考不考？",5.62,0);
bubble(-206,-220,342,"我记得只考前六章啊。",8.12,1);
bubble(-206,-100,318,"可我好像听到过……",10.65,0);
if(!end)bubble(-107,18,368,"等等，我有那节课的录音。",12.5,0,true);
else{
bubble(-107,-15,368,"等等，我有那节课的录音。",12.5,0,true);
bubble(-66,67,318,"考。老师提到第七章了。",140.48,0,true);
bubble(-177,155,429,"从第 40 秒听，老师讲了范围。",142.58,0,true);
bubble(-206,288,367,"还好问了，差点就跳过了。",145.64,1);}
card(-279,477,554,60,16,ivory);line(-86,574,86,574,6,coal);
gloss(-308,-600,616,1200,.27+.45*u,.093);pop();pop();pop();lensSet(.72,.54,.36,-.054,.097-.09*u,.13,1.07);}
void first(){
if(t<5 ||(t>=22.5&&t<30)||(t>=110&&t<117.5)){
D u=R(0,5);D x=0,y=0,z=0,r=0;
if(t<2.5){x=416+118*u;y=342+91*u;z=3.7-2.45*u;r=-.34+.44*u;}
else if(t<5){x=820;y=685-93*E(2.5,5);z=2.74-.86*E(2.5,5);r=.075*(5-t);}
else if(t<25){x=800;y=438;z=1.04+.28*R(22.5,25);r=.085-.036*(t-22.5);}
else if(t<26.25){x=819;y=332;z=2.69-.28*R(25,26.25);r=-.12;}
else if(t<27.5){x=1107;y=350;z=2.23+.82*R(26.25,27.5);r=.13;}
else if(t<30){x=819;y=688;z=1.99+.72*R(27.5,30);r=.075-.04*(t-27.5);}
else if(t<112.5){x=1137-482*E(110,112.5);y=364;z=1.78+.26*sin(t*2.4);r=-.22+.25*(t-110);}
else{x=818;y=688-88*(1-E(112.5,116.4));z=1.6+1.14*E(112.5,116.8);r=-.17+.17*E(112.5,116.4);}
cam(x,y,z,r);deck();pop();lensSet(1.3,.5,.3,.06,.105,.26,1.76);
if(t<5)caption(2.6,4.98,"期末前夜，一段 29 分 03 秒的录音。",true);
else if(t<30)caption(22.71,29.66,"可我该从哪一秒开始听？",true);
}else if(t<15||t>=140&&t<150)phone(t>100);
else notebook(t>100);}
