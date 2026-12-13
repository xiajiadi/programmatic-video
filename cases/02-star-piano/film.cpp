#include "room.h"
#include "musicbox.h"
#include "voyage.h"
void frame(){
if(t<20)opening();
else if(t<26){desk(1.005+.019*(t-20)+1.01*pow(R(24,26),3));rect(0,0,1600,900,milk,E(20.6,20));sub(20.35,24.85,"我想了很久，打开了电脑。");}
else if(t<38)chat(false);
else if(t<76)play();
else if(t<80){desk(1.16-.15*E(76,79.99),true);sub(76.65,79.72,"……好吵。");}
else if(t<88)chat(true);
else if(t<114)build();
else voyage();
}
int main(int argc,char**argv){
int W=atoi(argv[1]),H=W*9/16;
bool preview=S(argv[2])=="still";
int first=preview?3:atoi(argv[2]),last=preview?argc:atoi(argv[3]);
#pragma omp parallel for ordered schedule(dynamic,1) num_threads(6)
for(int i=first;i<last;i++){
t=preview?atof(argv[i]):i/24.;
vector<unsigned char> pixels(W*H*4);auto surf=cairo_image_surface_create_for_data(pixels.data(),1,W,H,4*W);
g=cairo_create(surf);sc(W/1600.,W/1600.);cairo_set_line_cap(g,1);cairo_set_line_join(g,1);
frame();
if(cairo_status(g))abort();
cairo_surface_flush(surf);
#include "finish.h"
#pragma omp ordered
{
if(preview)cairo_surface_write_to_png(surf,("test/"+S(argv[i])+".png").c_str());
else if(fwrite(pixels.data(),4,W*H,stdout)!=W*H)abort();
}
cairo_destroy(g);cairo_surface_destroy(surf);
}}
