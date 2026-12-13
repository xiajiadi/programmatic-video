#include "light.h"
#include "qr.h"
void indexer(){
D a=E(82.5,87.13),u=E(87,90.3),z=E(90.2,92.5);
background(0x344439,0x0a1b16);
cam(685+115*a,446+110*u,1.11+.14*a-.34*u+.22*z,-.19+.24*a-.05*u);
for(int j=7;j>=0;j--){
D off=fmod(54*t+j*134.,1010.);
push(66+j*211,303-off,1,.08);card(-82,-104,159,1931,8,0x142d26);
for(int i=0;i<73;i++){
D y=i*24;label(to_string(int(rnd(i*173+j*31)*1000000000)),0,y,16,j%2?0xf2c387:jade,.29,.5);}pop();}
for(int j=0;j<2;j++){
push(220+1160*j,0);
alloy(0,0,38);rr(-38,-633,76,2268,2);f();card(-14,-500,28,2113,3,coal);
for(int i=-14;i<=18;i++){D y=i*61+mod(216*t,61);card(-7,y,14,37,3,0x5b675e);}
pop();}
for(int i=5;i>=0;i--){
D s0=t-82.5;
D p=(s0*1.16-i+2)*.5;
D Y=417+280*(p-1.56);
D dy=350+i*61;
D yy=mix(Y,dy,clamp((s0-3.38)*.76,0.,1.));
D X=800+(i%2?121:-121)*sin(s0*2+i)*(1-a);
push(X,yy,1-.13*u,(.06+.23*(1-a))*(i%2?1:-1)*(1-u));
shadow(-437,-105,874,234,7,.89);card(-437,-105,874,234,7,ivory);
for(int q=0;q<15;q++){D x=-403+q*57;dot(x,-97,4,0x7f8e79);}
label("V L    /    0"+to_string(i+1),-401,-53,16,red);
label(clocktext(i?20+i*20:0),395,-53,22,pine,1,1);
line(-401,-33,401,-33,1,rule);
title((S[]){"题型与分值","考试范围","互联网的组成","课堂录音","转写片段","课堂录音"}[i],-402,24,37);
spectrum(-400,80,792,41,.36+t*.011,0,203,pine,0xbbc4af);pop();}
D scanner=1197-1657*E(82.5,86.58);push(0,scanner);
shadow(105,-56,1378,116,17,1.3);
slab(105,-56,1378,116,17,0x899287,0x131916);
card(117,-51,1354,104,14,0x202c29);
for(int j=0;j<16;j++)screw(148+86*j,0,8);
card(363,-36,874,72,8,0x080d0b);for(int i=0;i<180;i++)line(381+4.7*i,-22,381+4.7*i,22,2,fire,.35+.6*rnd(i+int(t*15)));
line(325,61,1275,61,5,fire);pop();
if(u>0){
push(800,477+842*(1-u),1,.22*(1-u));shadow(-536,-65,1073,150,14,2.4,1.46);point(1,-536,-65,1,z,0);pop();}
pop();lensSet(.62,.52,-.29,.081,-.11+.09*u,.19,1.42);
caption(83.12,87.56,"转写里的句子，整理成复习重点。",true);
caption(87.68,92.47,"每条重点，都标着它来自哪一段。");}
void voice(){
D d=t-117.5,progress=R(117.5,130);
background(0x071e17,0x0c322a);halo(600,700,1100,0x4d8463,.42);
lensSet(.17,.48,0,0,0,.16,1.25);
ribbon(678,.62+.3*sin(t*1.1),.74,.32,-.052);
D X=800-110*d;
push(0,0);
for(int i=-25;i<118;i++){
D x=X+i*22;
if(x<0||x>1600)continue;
line(x,583,x,i%5?596:616,1.6,jade,.83);if(i%5==0)label(clocktext(40+i/5),x,648,18,ivory,.73,.5);}
for(int j=-140;j<507;j++){
D x=X+j*5.5;
if(x<0||x>1600)continue;
D h=wave(33+j)*185+3;
line(x,465-h,x,465+h,3.3,x<800?fire:ivory,.95);}
line(800,296,800,621,2.1,fire);m(791,291);l(809,291);l(800,305);f(fire);halo(800,463,160,fire,.24);pop();
label("VERILECTURE    /    00:40",105,94,19,ivory,.95);
headset(1231,86,1.1,ivory);bold("原始转写节选",1264,95,23,ivory);
D a=E(117.5,118.04);label(clocktext(40+int(d)),800,789,86,ivory,a,.5);
D e1=E(120.61,121.17),e2=E(125.35,125.94);
S phrase=t<120.87?"具体而言呢":t<125.65?"然后当然我们说第七章有一点点":"就那么几分";
D alpha=t<120.87?span(117.95,120.9,.31):t<125.65?span(120.84,125.63,.32):span(125.64,130,.31);
D yy=244-19*alpha;
if(t>120.86&&t<125.65){D k=E(122.3,123.45);rect(791,yy+18,224*k,6,fire,alpha);}
title(phrase,800,yy,t<120.87||t>125.65?81:73,ivory,alpha,.5);
D v=E(129.3,130);rect(0,0,1600,900,paper,v);}
void exportDoc(){
D a=E(135,137.35);
desk();cam(802,522+92*a,1.16+.14*a,-.13+.16*a);
D y=490-421*a;
push(0,y);shadow(331,-85,935,1207,3,1.4);rect(331,-85,935,1207,ivory);
for(int j=0;j<4;j++)dot(367,62+j*260,10,0x876a4a);
label("MARKDOWN    /    01",420,94,17,pine);iconfile(1169,84,1.2,pine);
title("计算机网络",416,193,68);line(420,235,1181,235,2,pine);
for(int i=0;i<3;i++){
D yy=308+206*i;title(heads[i],423,yy,33);label(i==0?"00:00":i==1?"00:40":"01:00",1177,yy,24,red,1,1);
if(i==1){rect(420,59+yy,368*E(137.31,138.78),15,0xffc176,.76);
body("主要考查前六章，第七章有少量内容。",422,yy+62,24);body("复习时注意互联网的基本特点。",422,yy+102,24);}
else body(i==0?"判断题、名词解释、填空题、选择题……":detail[i],422,yy+62,23,muted);
line(421,yy+149,1181,yy+149,1,rule);}
pop();pen(1210,314,-.32);blinds(113+119*a,.18);pop();
lensSet(.78,.48,.33,-.11,.08,.17,1.69);}
void outro(){
D u=E(170,171.62);
lensSet(0,.5,0,0,0,.085,.72);
background(0x123f34,0x071b17);ribbon(808,.43,.47,.56,-.17);
push(0,49*(1-u));brand(202,227,186,u);title("课溯",415,363,107,ivory,u);txt("VeriLecture",653,357,63,ivory,u,7,0);
title("把课堂录音变成可核对的复习重点。",221,510,45,ivory,u);
label("github.com/xiajiadi/verilecture-v3",223,606,27,0xf4bd85,u);
label("v0.3.0-alpha.4     /     MIT",223,662,20,0xd9e5cd,u);pop();
D a=E(170.61,171.75);if(a>0){
push(1251,427,a);int pixel=7;D w=qrn*pixel;
card(-w/2-34,-w/2-34,w+68,w+68,14,ivory);
for(int j=0;j<qrn;j++)for(int i=0;i<qrn;i++)if(qrdata[j*qrn+i]=='1')rect(i*pixel-w/2,j*pixel-w/2,pixel+.45,pixel+.45,0x041813);
body("扫码查看 GitHub 仓库",0,w/2+85,24,ivory,1,.5);pop();}}
