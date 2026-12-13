#include "props.h"
#include "surface.h"
// All interface elements are drawn in vectors using the project's Windows reference screens.
void bar(D x,D y,D w,D h,D r,C c,D a=1){card(x,y,w,h,r,c,a);}
void shell(bool entry){
rect(0,0,1500,1000,paper);rect(0,0,300,1000,0xede9df);
line(300,0,300,1000,1.2,rule);line(300,64,1500,64,1.2,rule);
seal(20,21,.84);line(26,118,269,118,1.4,rule);
for(int j=0;j<3;j++){
D y=169+j*62;bool sel=entry?j==0:j==1;C c=sel?ivory:muted;
if(sel){card(17,y-23,265,56,10,0x123e32,.13);card(17,y-27,265,56,10,pine);}
body((S[]){"导入音频","音频记录","专业词库"}[j],72,y+8,20,c);
if(!j){m(36,y+4);l(36,y+10);l(54,y+10);l(54,y+4);s(1.6,c);line(45,y+4,45,y-8,1.6,c);m(39,y-2);l(45,y-8);l(51,y-2);s(1.7,c);
body("↗",249,y+6,18,fire);}
else if(j==1)headset(45,y,.89,c);
else for(int i=0;i<4;i++)line(36+i*5,y-8,36+i*5+(i==3?4:0),y+8,2,c);}
card(24,671,251,140,9,0xe2ece2);padlock(244,696,.94,pine);bold("音频、原始转写和教材",41,707,16,pine);bold("文件保留在本机",41,729,16,pine);
body("只有在明确授权后，必要的转写",41,764,14,muted);body("文本才会发送到你的文本模型。",41,786,14,muted);
card(24,833,250,66,9,ivory);level(50,864,.86,pine);bold("NVIDIA GeForce RTX 3060",73,862,13);label("Fun-ASR-Nano-2512",73,881,12);dot(254,866,4,pine);
body("设置",64,941,18,muted);arc(41,935,8);s(2,muted);dot(41,935,3,muted);
dot(1169,32,4,0x62a77c);dot(1306,32,4,0x62a77c);body("本地转写已就绪",1182,38,15,muted);body("文本整理已连接",1318,38,15,muted);
arc(1455,32,19);s(1,rule);for(int j=-1;j<=1;j++)line(1447,32+j*5,1463,32+j*5,1.3,forest);}
void importUI(){
shell(true);
bold("0 1    /    音 频 导 入",366,126,14,red);
title("导入一段课堂录音",362,210,72);
body("音频留在本机。转录完成后，再按你的授权发送必要的文本给云端模型。",364,252,19,muted);
line(363,292,1437,292,1,rule);
card(370,337,1075,72,8,red,.15);card(363,330,1075,72,8,forest);
body("本地 ASR 已就绪",384,359,14,0xc3d9bb);bold("Fun-ASR-Nano-2512",384,385,17,ivory);
body("服务商",726,359,14,0xc3d9bb);bold("deepseek-v4-flash",726,385,17,ivory);
padlock(1149,365,.94,ivory);body("音频、原始转录和教材原文件保留在本机",1171,372,13,ivory);
bool picked=t>=44.37;
shadow(369,451,591,409,12,.88,.32);
card(363,442,603,421,12,ivory);D dash[]={4,5};cairo_set_dash(g,dash,2,0);border(363,442,603,421,12,1.35,picked?red:0xb2ad9f);cairo_set_dash(g,nullptr,0,0);
D k=1;dot(664,595,36*k,picked?red:pine);iconfile(664,594,1.02*k,ivory);
title(picked?"计算机网络.wav":"选择音频文件",664,678,29,forest,1,.5);
body(picked?"选择音频文件":"导入课堂录音",664,716,16,muted,1,.5);
if(picked)bold("取消",664,747,16,pine,1,.5);
for(int j=0;j<2;j++){
D y=482+j*163;label(j?"03":"02",1009,y,21,red);title(j?"专业词库（可选）":"识别语言",1061,y,25);}
body("ASR 语言只影响识别，不会翻译。",1061,516,15,muted);
card(1057,537,378,48,8,0xe7e3da);card(1151,540,92,42,6,ivory);
for(int i=0;i<4;i++)bold((S[]){"自动识别","中文","英文","粤语"}[i],1105+i*94,567,15,i==1?pine:muted,1,.5);
body("一个任务最多关联一个词库。",1061,676,15,muted);
card(1057,699,378,53,7,ivory);border(1057,699,378,53,7,1,rule);body("不使用词库",1077,733,17);m(1400,722);l(1406,728);l(1412,722);s(2,pine);
D v=0;card(1057,793,378,59,8,0xbec6b8);card(1057,788+5*v,378,58,8,picked?blend(pine,forest,v):0x98aa9f);bolt(1193,817+5*v,.9,ivory);bold("开始处理",1215,824+5*v,18,ivory);
bold("0 4    /    可 追 溯 记 录",365,939,14,red);title("最近记录",363,988,34);
}
S heads[]={"考试题型及分值分布","考试范围","互联网的组成"};
S detail[]={"判断题十分，名词解释二十一分，填空题十分，选择题三十分，总分一百分。","主要考查前六章，第七章有少量内容（两分或三分），需搞清楚互联网的基本特点。","互联网由边缘部分和核心部分组成。"};
void point(int i,D x,D y,D k,D hi=0,D listen=0){
push(x,y,k);card(0,0,1070,143,9,ivory);border(0,0,1070,143,9,1,0xe1dccc);
txt("0"+to_string(i+1),21,47,24,red,1,4,0);
title(heads[i],68,48,23);
if(i==1)rect(195,63,227*hi,22,0xffcc7e,.59);
body(detail[i],68,81,16,muted);
label("1",69,117,14);body("转写文本",85,117,13,muted);label(i==0?"· 0:00":i==1?"· 0:40":"· 1:00",145,117,14,i==1&&hi>0?red:muted);
card(980,23,71,33,5,blend(0xe4ede5,pine,listen));
headset(994,39,.64,listen>.5?ivory:pine);bold("回听",1008,45,14,listen>.5?ivory:pine);pop();}
void player(D pos){
/*player_begin*/card(1093,199,344,96,9,forest);line(1117,222,1415,222,5,ivory,.19);
line(1117,222,1117+298*pos/1743,222,5,fire);dot(1117+298*pos/1743,222,3,ivory);
dot(1133,260,19,ivory);
if(pos>0)card(1126,253,14,14,2,forest);else{m(1128,252);l(1141,260);l(1128,268);f(pine);}
label(clocktext(pos)+" / 29:03",1166,266,15,ivory);headset(1406,261,.84,ivory);
}
void resultUI(bool raw,D pos,bool after=false){
shell(false);
bold("←    音频记录",365,132,17,pine);bold("音 频 记 录   /   9 月 3 日   1 4 : 5 4",366,182,13,red);
title("计算机网络",360,256,68);headset(375,284,.81,muted);label("29:03",394,290,16);bolt(477,282,.79,muted);label("Fun Nano",496,290,16);iconfile(610,283,.61,muted);body("不使用词库",629,290,15,muted);
player(pos);
line(364,326,1437,326,1,rule);card(366,354,156,51,6,0x13382a,.18);card(364,349,156,51,6,pine);star(384,375,11,ivory);bold("重新生成重点",405,382,16,ivory);
for(int i=0;i<2;i++){D x=1212+i*133;card(x,353,i?92:124,41,7,!i&&after&&t>132?pine:paper);border(x,353,i?92:124,41,7,1,rule);
bold(i?"导出 JSON":"导出 Markdown",x+10,380,15,!i&&after&&t>132?ivory:forest);}
rect(365,421,1072,43,0xf9ebd8);rect(365,421,4,43,fire);star(392,442,10,0x906035);body("自动整理可能有误，请对照课程要求和原音核对。",413,449,14,0x745338);
for(int j=0;j<2;j++){D x=366+j*157;title(j?"转写文本":"考试重点",x,514,24,j==raw?pine:muted);card(x+99,493,36,22,5,0xe8e5db);label(j?"117":"35",x+117,510,13,muted,1,.5);}
line(364,537,1437,537,1,rule);rect(366+157*raw,534,127,3,red);
if(!raw){
iconfile(377,572,.67,red);bold("未匹配章节",397,579,14,red);
for(int i=0;i<3;i++)point(i,366,594+i*150,1,0,0);
}else{
body("校准转写",379,588,16,muted);card(454,561,73,37,5,0xdceae0);bold("原始转写",459,587,15,pine);
for(int i=0;i<5;i++){D y=615+84*i;
D hi=0;
rect(365,y,1072,83,blend(ivory,0xe4efe4,hi));label(i<3?"0:"+to_string(100+i*20).substr(1):i==3?"1:00":"1:20",380,y+32,15,red);
S row[]={"判断题十分，名词解释二十一分，填空题十分，选择题三十分。","剩下的二十分，好吧？总共是一百分啊。题目不难，题目不难。","那么我们说从这个我们来看一看，具体而言呢，主要是前面的这个六张六张，然后当然我们说第七章有一点点，就那么几分，","基本特点。这个东西来进行这么个啊，这个共享，好，后面有关于计算机网络的这个基本概念要搞清。","关于计算机网络的基本概念。"};
body(row[i],473,y+33,15,forest);if(i==2){body("两分或者三分啊不够。然后我们说第七章里面呢，",473,y+61,15);headset(1407,y+29,.75,pine);}if(i==1)body("然后呢，具体内容来说明，主要是一些基础性的。",473,y+61,15);}}
}
void display(bool entry,bool raw=false,D pos=0,bool after=false){
shadow(-32,-34,1564,1081,47,2.6,1.6);
alloy(750,499,893,.65);rr(-34,-45,1568,1089,46);f();
card(-30,-41,1560,1080,43,0x090c0b);border(-27,-38,1554,1074,41,2,0x3b403d);
dot(750,-21,10,0x191f20);dot(750,-21,6,0x030405);dot(751,-23,3,0x273643);dot(779,-20,2.5,jade);
push();rr(0,0,1500,1000,13);cairo_clip(g);
if(entry)importUI();else resultUI(raw,pos,after);
pop();
for(int j=0;j<2;j++){card(90+j*1100,1034,212,16,6,0x666f66);}
slab(-114,1047,1728,33,14,0xd8d3c5,0x6b6b61);line(-95,1049,1595,1049,2,white,.59);card(622,1047,256,11,5,0x585f59);}
void desktop(bool entry,bool raw,bool after,D pos,D scale){
 // A state change only changes the fields that are supposed to change.
 int key=entry?(t<44.37?1:2):raw?3:after&&t>132?5:4;
 auto &base=fixedScreen(key,-144,-74,1792,1192,[&]{
    D old=t;
    t=(D[]){0,40,46,65,95,133}[key];
    display(entry,raw,0,after);t=old;
 });
 D d=resolution*scale;
 base.paint(d);
 if(entry){
    if(t>41.8){
      D a=E(42,43.66),go=E(44.82,48.68),x=1344-665*a+574*go,y=958-260*a+130*go;
      D opacity=E(41.8,42.11)*(1-E(44.35,44.64));
      if(opacity>.001){
        push(x-96,y-91);
        fixedScreen(10,-65,-67,360,184,[&]{
          shadow(-25,-39,277,84,11);card(-25,-39,277,84,12,pine);iconfile(7,4,1.11,ivory);
          bold("计算机网络.wav",34,11,23,ivory);
        }).paint(d,opacity);
        pop();
      }
      hand(x,y,1.17,t<47?44.36:50);
    }
 }else if(raw){
    rect(365,783,1072,83,0x55936a,.123*E(66.5,67.8));
 }else{
   if(t<110){
     rect(561,807,227*E(98,99.62),22,0xffbf5d,.42);
     if(t>107.7){
       fixedScreen(11,1344,765,76,40,[&]{
         card(1346,767,71,33,5,pine);headset(1360,783,.64,ivory);bold("回听",1374,789,14,ivory);
       }).paint(d,E(107.7,108.1));
     }
   }
   if(pos>0)fixedScreen(100+int(pos),1089,195,352,104,[&]{player(floor(pos));}).paint(d);
 }
}
