// The star piano uses the same note times as score.py.
void space(D u=0,D heat=0){
vg(0,900,0x030920,blend(0x132552,0x652948,heat));box(-400,-500,2400,2000);
halo(390+u*2,333,770,blend(0x155787,0xfd4532,heat),.48);
halo(1122-u*3,755,752,0x7536bd,.37);dust(-u*2,u*.23,.94,.79);}
void hit(D x,D y,D when,C c=sun,D size=1){
D u=(t-when)/1.66;if(u<0||u>=1)return;
push(x,y,size);
for(int i=0;i<3;i++){
D q=ramp(0,1,u*1.2-i*.096);if(q==0)continue;
arc(0,0,23+286*(1-pow(1-q,2)));s(1+6*(1-q),c,.84*pow(1-q,2));}
for(int j=0;j<33;j++){
D a=j*2.4,r=24+(130+170*rnd(j))*pow(u,.61);D xx=cos(a)*r,yy=sin(a)*r+45*u*u;
star(xx,yy,2+8*rnd(j+54),j%2?c:milk,1-u,a+u);}
gem(0,0,87*exp(-u*5),c,1-u,u);pop();}
void pointer(D x,D y,D k=1){
push(x,y,k,-.21);m(0,0);l(6,53);l(19,40);l(30,60);l(41,54);l(29,34);l(47,30);f(milk);pop();}
void staff(D flow,D a=1,D y=421){
for(int j=-2;j<=2;j++){
for(int i=-20;i<=180;i++){
D x=i*10,u=.007*x+flow,h=y+j*66+45*sin(u+j*.2)+17*cos(u*.52-t);
if(i==-20)m(x,h);else l(x,h);}
s(j?1.6:2.6,ice,a*(j?.27:.5));}}
void code(D local,bool fix){
D z=local;cam(761+sin(z)*65,420+56*(z-2),1.13+.041*z,-.105+.013*z);
S orig[]={"// a little sky for you","const sky = new StarPiano()","for (const star of sky) {","  const pitch = heightToNote(star.y)","  star.onTap = () => play(pitch)","}","sky.playAll()"};
S solved[]={"// one star at a time","canvas.onpointermove = event => {","  const star = sky.nearest(event)","  if (!star || star === last) return","  play(star.pitch)","  sparkle(star)","  last = star","}"};
for(int i=0;i<(fix?8:7);i++){
D y=192+i*75;D u=ramp(0,.49,local-i*.46);
if(u<.001)continue;
S text=fix?solved[i]:orig[i];D x=268;
txt(to_string(i+1),193,y,28,ice,.3,2);
if(u<1||i==(fix?7:6))card(250,y-50,1040,70,15,mint,.06);
D right=txt(text.substr(0,int(text.length()*u)),x,y,38,i==0?0x759dbd:i%3==0?sun:i%3==1?mint:milk,1,2,0);
if(u<1)rect(right+4,y-35,4,43,mint);}
pop();
for(int i=0;i<8;i++){D y=mod(764*rnd(i)-t*100,1000);gem(1358+100*sin(i+t),y,14+7*sin(i+t*3),i%2?mint:sun,.82);}}
void spiral(D heat){
D u=t-66,twist=.33*u+.064*u*u+.58*max(0.,u-5)*max(0.,u-5);
D zoom=.54+.104*u+.19*heat;
cam(800,450,zoom,-.37+.063*u+heat*.06*sin(t*10));push(800,450);
sc(1,.43+.16*heat);
halo(0,0,1140,blend(0x536ceb,peach,heat),.53);
for(int i=0;i<3900;i++){
D r=30+1022*pow(rnd(i+49),1.31);
D a=i%4*pi*.5+r*.0049+twist+1.3*heat*rnd(i+31)+(rnd(i+221)+rnd(i+271)-1)*1.11;
D x=r*cos(a),y=r*sin(a);C c=blend(i%4==1?sun:i%5==0?mint:i%7?0x87bcff:white,i%4?0xff5f43:sun,heat);
D size=(.25+2.54*pow(rnd(i+127),3))*(1.26+.52*sin(i+4*t));
if(i%48==1)gem(x,y,size*4,c);
else if(heat>.14){D a2=a-heat*.105;line(x,y,cos(a2)*r,sin(a2)*r,size,c,.8);}
else dot(x,y,size,c,.76);}
halo(0,0,469,sun,.66);halo(0,0,210,milk,.78);pop();
gem(800,450,89+21*cos(4*pi*t),sun);pop();}
void tunnel(D u,D intensity=1){
for(int i=0;i<520;i++){
D z=mod(rnd(i)*8-u,8)+.11,angle=i*2.4;
D r=(320+996*rnd(i+142))/z;
D x=800+cos(angle)*r,y=450+sin(angle)*r;
D len=min(490.,r*.105*intensity/z);
line(x,y,x+len*cos(angle),y+len*sin(angle),min(6.,7/z),i%3?ice:sun,sat(1-z*.12)*.71);}}
void play(){
if(t<46){
D z=t-38;space(z*21);
D drift=E(40,42)*.8+E(42,44)*.7-E(44,46)*1.5;
cam(800+36*drift,450+27*drift,1+.10*sin(z*1.6));
for(int i=0;i<5;i++){arc(800,450,102+i*63+7*sin(t+i),-t*.24+i*2,-t*.24+i*2+4.6);s(1.7,ice,.14);}
gem(800,450,67+8*sin(z*3.14),sun,1,z*.3);
for(int i=0;i<3;i++)hit(800,450,40+i*2,i%2?mint:sun,1+i*.41);
D d=1-E(38,40)+.23*sin(z*pi/2)*sin(z*pi/2)+E(44.6,46);
pointer(822+412*d,458+270*d,1.15-.29*cos(z*pi));pop();
rect(0,0,1600,900,milk,E(38.63,38));
}else if(t<54){
D z=t-46;space(t*2);staff(t*.78,.58);
D x0=143,y0=658;cam(800+56*sin(z*.9),450,1+.052*sin(z),-.05*cos(z*.5));
D p=min(7.,z);for(int i=0;i<8;i++){
D x=x0+i*186,y=y0-i*62,when=46+i,a=e(-.72,0,z-i);
if(i>0){D u=e(0,1,z-i+1);line(x-186,y+62,x-186+186*u,y+62-62*u,3,mint,.69);}
line(x,y+41,x,739,1.5,mint,a*.21);gem(x,y,(21+5*sin(t*3+i))*a,i%2?mint:sun);
hit(x,y,when,i%2?mint:sun,.8);}
D u=floor(p)+e(.12,1,p-floor(p));pointer(x0+186*u+7,y0-62*u+9,1);pop();
sub(46.6,51.92,"星星挂得越高，音就越高。");
}else if(t<60){
space(t*2);code(t-54,false);
D u=E(58.6,60);if(u>0){halo(800,450,1200,blue,u*.69);tunnel((t-58.6)*3,u*4);}
}else if(t<66){
space((t-60)*25);tunnel((t-60)*2.44,3.9);halo(800,450,370+160*sin(t),0x6a8af9,.68);
gem(800,450,45+14*sin(pi*t),sun);sub(60.42,65.85,"要是让整片银河一起唱呢？");
}else{
D heat=E(69.8,75);space(t*2,heat);spiral(heat);
if(t>69.99)for(int i=0;i<40;i++)hit(rnd(i+93)*1600,rnd(i+214)*900,70+6*pow(i/40.,.72),i%3?peach:milk,.4+rnd(i));
rect(0,0,1600,900,0xffe8cf,.8*E(75.45,76));}}
void build(){
if(t<96){
D u=t-88;space(u*17);staff(t,.65);
D px=154;D ys[]={517,398,267,405,573,332,240,460,341};
for(int j=0;j<9;j++){
D x=px+j*163,y=ys[j],when=89+.75*j;
for(int i=0;i<3;i++){arc(x,y,37+9*i);s(1,mint,.19);}
if(j>0){
D a=e(0,.75,t-when+.75);line(x-163,ys[j-1],x-163+163*a,mix(ys[j-1],y,a),3,mint,.66);}
gem(x,y,14+E(when-.1,when+.1)*10+4*sin(t+j),j%2?mint:sun);
hit(x,y,when,mint,.72);}
D k=sat((t-89)/6)*8;int i=min(7,int(k));D x=px+k*163,y=mix(ys[i],ys[i+1],k-i);
dot(x,y,9,white);arc(x,y,33+5*cos(8*t));s(3,milk,.78);
sub(88.5,94.86,"手指划过哪颗星，哪颗星才会响。");
}else if(t<98){vg(0,900,0x452b4d,0xbd5c56);box(0,0,1600,900);
push(750+180*(t-97),387,2.62,.16);keyboard(0,-63,1,true);pop();halo(100,35,428,peach,.56);
}else if(t<102){space(35*t);code(t-98,true);}
else if(t<106){
space(t*6);staff(2*t);cam(800,450,1.06,-.09);knot(800,232,39,mint);
D a=E(102,103);for(int i=0;i<13;i++){
D x=110+i*115,y=452+98*sin(i*.92);gem(x,y,17,sun);hit(x,y,102.5+i*.25,sun,.55);}
txt("给妹妹的星星琴",800,704,53,milk,a,4);
pop();}
else if(t<110){
city(96*(t-106),E(106,110),55);rail(744);motes();sub(106.05,109.94,"天亮的时候，终于做好了。");
}else{
D u=E(110,111.4);space(t*3);
push(800,456+120*(1-u)-700*pow(E(113,114),3),.64+.36*u,.34*(u-1));
card(-342,-203,684,406,32,0xe8af83);
m(-337,-187);l(0,87);l(337,-187);f(0xffebc5);
m(-340,190);l(-86,-8);l(0,62);l(86,-8);l(340,190);f(0xf6c595);
dot(0,50,68,0xc04e46);dot(0,46,61,0xfa674e);star(0,46,43,milk,1,t*.46);
txt("生日快乐",0,-87,48,0x912f41,1,4);
for(int j=0;j<12;j++){D a=t*.25+j*pi/6;star(544*cos(a),316*sin(a),18+12*sin(3*t+j),sun,1,a);}
pop();}}
