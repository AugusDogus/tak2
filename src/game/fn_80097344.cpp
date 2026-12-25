#include "port/types.h"
extern "C" char lbl_803D617C[];
extern "C" char* ts_PopInt(char*, int);
extern "C" void fn_80278990(char*, char*);
extern "C" void Light__DestroyPointLight(char* p, int i) { char* h = ts_PopInt(p, i); fn_80278990(lbl_803D617C, h); if (h) delete h; }
