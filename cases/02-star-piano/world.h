#include "canvas.h"
// Orbits and vanishing points
void knot(D x,D y,D rad,C c=white,D a=1,D rot=0){
push(x,y,rad/44,rot);
for(int j=0;j<6;j++){
 push(0,0,1,j*pi/3);
 m(-30,-19);l(-30,0);l(0,17.32);s(5.3,c,a);
 arc(-8,-19,22,pi,5.316);s(5.3,c,a);
 pop();
}pop();}
void sky(D dawn=0,D off=0){
auto p=cairo_pattern_create_linear(0,off,0,off+900);
stop(p,0,blend(0x050b22,0x27408a,dawn));stop(p,.44,blend(0x172c63,0xb578a3,dawn));stop(p,.74,blend(0x625288,0xff9a7a,dawn));stop(p,1,blend(0xff967b,0xffdb87,dawn));use(p);box(-2000,-1300,6000,4000);}
void dust(D u,D v=0,D density=1,D a=1,D speed=1){
for(int i=0;i<650*density;i++){
D d=.22+.78*rnd(i+4825),x=mod(1720*rnd(i+891)+u*d,1720)-60,y=mod(1000*rnd(i+2312)+v*d,1000)-50;
D h=.66+.33*sin(i*31+t*speed*(1+3*rnd(i+234)));
C c=i%5==0?sun:i%3?ice:milk;
if(i%23==0)star(x,y,(3+6*d)*h,c,a);
else dot(x,y,.5+1.55*d,c,a*h);}
}
void moon(D x,D y,D r,D a=1){
halo(x,y,r*5,0xf9b684,.29*a);halo(x,y,r*2,milk,.27*a);
push(x,y,r,-.36);m(-.12,-.9928);b(-1.44,-.79,-1.25,.91,-.07,1);b(.49,1.03,.99,.59,1,.05);b(.27,.65,-.66,-.26,-.12,-.9928);f(0xffedbb,a);pop();}
void streak(D start,D x,D y,D len=360,D speed=950,D angle=2.76,C color=milk){
D u=t-start;if(u<0||u>2)return;D a=e(0,.24,u)*e(2,.84,u);
push(x+cos(angle)*speed*u,y+sin(angle)*speed*u,1,angle);
grad(-len,0,0,0,blue,color,0,a);m(0,-2);l(-len,0);l(0,2);f();gem(0,0,10*a,color);pop();}
void cloud(D x,D y,D k,C color,D a,int id){
push(x,y,k);m(-340,0);for(int i=-6;i<=6;i++){D h=(1-abs(i)/7.)*(15+65*rnd(100*id+i));D xx=i*50;
b(xx-35,-h*.25,xx-35,-h,xx,-h);b(xx+32,-h,xx+46,-h*.12,xx+82,-h*.33);}
l(470,0);f(color,a);pop();}
void train(D x,D y,D k){
push(x,y,k);
for(int i=0;i<9;i++){
D X=i*432;card(X,y*0-95,425,90,16,0x33467b);rect(X+6,-31,414,7,peach);rect(X+12,-95,399,3,0xffd5a0);
for(int j=0;j<9;j++){card(X+13+45*j,-80,36,40,4,0xffd488);if(j%4==1)rect(X+31+45*j,-80,2,40,ink);}
}pop();}
void city(D travel,D dawn=0,D level=0,D lights=0){
sky(dawn);dust(-travel*.04,0,.78,.82-.65*dawn);
moon(1230-travel*.04,156+level,71,1-.8*dawn);
for(int i=0;i<8;i++)cloud(mod(823*i-travel*.08-5*t,2500)-400,300+320*rnd(i)+level,.4+rnd(i+332),0xe7a2c7,.08+.12*dawn,i);
if(dawn>0){halo(385,900-dawn*373,570,0xffcf93,dawn*.96);dot(385,900-dawn*373,68,0xfff2bb,dawn);}
for(int j=0;j<4;j++){
D w=85+41*j,u=travel*(.12+.22*j);C front=blend((C[]){0x514875,0x2b3160,0x151f46,0x0a112d}[j],(C[]){0xc47d86,0x87547a,0x3f3865,0x1e2043}[j],dawn);
for(int i=floor((u-370)/w);i<(2100+u)/w;i++){
int id=j*153+i;D x=i*w-u,h=(150+245*rnd(id+243)+82*sin(id*.47))*(1-.11*j);D y=745+level+j*84-h;
if(i%7==1||i%7==-6){y-=150;line(x+.55*w,y,x+.55*w,y-111,3,front);rect(x+w*.35,y-39,w*.4,40,front);dot(x+.55*w,y-111,3,peach,.6+.4*sin(6*t));}
rect(x,y,w+2,1200,front);rect(x+.77*w,y,.23*w,1200,ink,.24);rect(x,y,w,2,sun,.2);rect(x+.15*w,y-12,w*.34,14,front);
D step=w/7;for(int p=0;p<6;p++)for(int q=0;q<min(19.,(1060-y)/(step*1.32));q++){
D z=rnd(9184*id+p+q*7),xx=x+step*(p+.45),yy=y+11+q*step*1.32;
if(z>.72+.13*dawn || (lights>0&&abs(xx-lights)<42&&z>.25)){
rect(xx,yy,step*.56,step*.71,z>.87?sun:0x89cdec,(.18+.8*rnd(id*8+p-q))*(j==0?.48:.86));}
else if(j>=2&&z<.45)rect(xx,yy,step*.56,step*.71,ink,.43);}
if(j>=2){for(int p=0;p<3;p++){rect(x+3+p*9,y-26,5,26,front);}if(id%4==0){line(x+10,y-40,x+w+55,y+42,2,ink);}}
}
if(j==2){D h=700+level;rect(-260,h,2300,35,ink);for(int i=-2;i<10;i++)rect(i*280-mod(travel*.66,280),h,37,500,ink);
train(mod(400*t+travel*.8+1000,5500)-3100,h,.73);}
}}
void rail(D y,D dx=0){
for(int i=-2;i<24;i++)rect(i*100+dx,y,10,700,0x090e24);
rect(-500,y,3000,20,0x090e24);rect(-500,y,3000,3,0x967599);rect(-500,y+51,3000,5,ink);}
void cat(D x,D y,D k,D look=0){
push(x,y,k);C c=0x0b1027;
m(30,-8);b(147,42,158,-64+30*sin(t*2),93,-38+12*sin(t*2));s(22,c);
m(-65,-1);b(-85,-35,-35,-81,-40,-120);l(28,-130);b(31,-60,99,-40,69,0);f(c);
push(-7+look*8,-126+2*sin(t*2),1,look*.19);
m(-54,-13);l(-53,-61);l(-25,-37);b(-10,-40,5,-41,26,-37);l(54,-64);l(53,-13);b(71,52,-67,53,-54,-13);f(c);
m(-53,-18);l(-53,-61);l(-25,-37);s(3,0xca8ea0);m(26,-37);l(54,-64);l(53,-35);s(3,sun);
for(int j:{-1,1}){
D h=1-pow(max(0.,cos(t*2.56)),120);
oval(22*j+look*9,-6,8,10*h,sun);
oval(22*j+look*12,-6,3,8*h,ink);
for(int i=0;i<3;i++)line(j*40,6+4*i,j*73,2+i*10,1.8,0x4a4266);}
dot(look*10,5,3,peach);pop();
m(-40,-92);b(-24,-81,14,-83,27,-91);s(8,peach);dot(-7,-81,8,sun);
pop();}
void scarf(D x,D y,D rot){
push(x,y,1,rot);
for(int i=0;i<2;i++){
D h=sin(t*3+i)*28;
m(0,0);b(-72,42,-164,-96+h,-298+i*44,-21-h);l(-271+i*44,-15-h);l(-275+i*44,2-h);
b(-167,-44+h,-92,75,-3,40);f(i?0xff7949:0xc63446);}
pop();}
void girl(D x,D y,D k,bool phones=false,D tilt=0,bool smile=false){
push(x,y,k);D wind=sin(2*t);
scarf(-12,-144,-.05+.08*wind);
m(-108,14);b(-90,-43,-102,-141,-24,-153);l(38,-148);b(95,-117,73,-34,98,14);vg(-150,0,0xf29b48,0xbc4043);f();
m(-99,-19);b(-92,-142,-62,-128,-41,-143);s(7,sun);
m(-67,5);b(-58,-18,-61,-76,-35,-95);s(4,0xa83c41);
m(2,-124);l(0,-197);l(53,-189);l(48,-132);f(0xc4614e);
push(-2,-199+3*wind,1,-.15+tilt+.033*wind);
C hair=0x17152f;
m(2,36);b(-97,103,-157,62+wind*12,-211,35+wind*20);b(-148,51,-129,-5,-112,-74);b(-96,-155,50,-166,87,-74);l(31,-15);f(hair);
m(-26,21);b(-155,121+wind*31,-167,12,-239,35+wind*24);s(4,hair);
m(-58,-62);b(-42,-160,104,-135,93,-30);l(106,-12);l(95,-5);b(93,43,51,54,-11,33);grad(-42,5,94,-38,0xb35055,0xffc782);f();
m(86,-75);b(63,-66,43,-40,6,-33);l(-1,50);b(-79,93,-151,23,-107,-78);b(-73,-168,62,-159,93,-71);l(96,-51);f(hair);
m(-112,-66);b(-86,-156,48,-165,87,-85);s(4,0xa8758c);
m(-105,-27);b(-77,-106,-26,-115,4,-108);s(8,0x383056);
m(71,-49);b(80,-53,85,-54,88,-52);s(3,hair);
D blink=1-pow(max(0.,cos(2.1*t)),110);
if(smile){m(64,-18);b(68,-31,80,-32,84,-24);s(4,hair);}
else{oval(77,-26,6.8,12*blink,hair);dot(79,-31,2.9*blink,milk);}
oval(60,-2,15,7,0xff714f,.48);
m(91,13);b(87,14,84,14,smile?78:86,smile?7:12);s(2.4,0x932e39);
dot(10,-9,19,0xe9916d);
if(phones){
m(-67,-105);b(35,-210,38,-37,18,-8);s(18,0x363354);
m(-67,-110);b(38,-214,39,-37,21,-8);s(5,ice);
oval(9,-10,41,48,0x100e27);oval(3,-12,32,41,0x7170a7);oval(1,-11,28,35,0x232448);
star(1,-11,15,mint);m(9,29);b(24,67,82,97,64,235);s(3,mint);}
else {star(-35,-47,14,sun,1,.17);star(-60,-33,7,sun);}
pop();
m(-61,-147);b(-26,-156,24,-134,64,-161);l(71,-122);b(46,-91,-29,-102,-61,-120);f(0xfc5941);
m(-55,-146);b(-26,-143,25,-126,62,-155);s(6,0xff9d54);
pop();}
void motes(D n=80,D a=1){
for(int i=0;i<n;i++){
D x=mod(rnd(i+182)*1800+t*(20+50*rnd(i+10)),1800)-100;
D y=mod(rnd(i+2021)*1100-t*(10+24*rnd(i+5))+26*sin(t+i),1100)-100;
D w=.51+.48*sin(i+2*t);dot(x,y,(1+4*rnd(i+67))*w,i%2?sun:ice,a*w);}}
