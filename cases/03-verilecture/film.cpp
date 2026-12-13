#include "director.h"
int main(int argc,char**argv){
int W=atoi(argv[1]),H=W*9/16;
bool preview=S(argv[2])=="still";
int first=preview?3:atoi(argv[2]),last=preview?argc:atoi(argv[3]);
#pragma omp parallel for ordered schedule(dynamic,1) num_threads(6)
for(int i=first;i<last;i++){
t=preview?atof(argv[i]):i/48.; resolution=W/1600.;
vector<unsigned char> pixels(W*H*4);auto surf=cairo_image_surface_create_for_data(pixels.data(),1,W,H,4*W);
g=cairo_create(surf);sc(W/1600.,W/1600.);cairo_set_line_cap(g,1);cairo_set_line_join(g,1);
alpha=0;frame();
if(cairo_status(g))abort();
cairo_surface_flush(surf);
if(!(t>=37.5&&t<52.5||t>=62.5&&t<72.5||t>=92.5&&t<110||t>=130&&t<135||t>=157.5&&t<170)){
#include "finish.h"
}
subtitles();cairo_surface_flush(surf);
#pragma omp ordered
{
if(preview)cairo_surface_write_to_png(surf,("test/"+S(argv[i])+".png").c_str());
else if(fwrite(pixels.data(),4,W*H,stdout)!=W*H)abort();
}
cairo_destroy(g);cairo_surface_destroy(surf);
}}
