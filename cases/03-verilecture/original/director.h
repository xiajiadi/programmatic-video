#include "end.h"
void frame(){
lensSet();
if(t<30||t>=110&&t<117.5||t>=140&&t<157.5)first();
else if(t<37.5)ident();
else if(t>=52.5&&t<62.5||t>=72.5&&t<82.5)circuitry(t>70);
else if(t>=82.5&&t<92.5)indexer();
else if(t>=117.5&&t<130)voice();
else if(t>=135&&t<140)exportDoc();
else if(t>=170)outro();
else app();}
