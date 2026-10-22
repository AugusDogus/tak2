#include "port/types.h"
extern "C" char lbl_803D617C[];
extern "C" char* fn_802AB650(char*, int);
extern "C" void fn_80278990(char*, char*);
extern "C" void fn_80097344(char* p, int i) { char* h = fn_802AB650(p, i); fn_80278990(lbl_803D617C, h); if (h) delete h; }
