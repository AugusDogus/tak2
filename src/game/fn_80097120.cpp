#include "port/types.h"
extern "C" char lbl_803D53E4[];
extern "C" int fn_802AB650(char*, int);
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" void fn_801CB92C(char*, char*, int, int);
extern "C" void fn_80273AA0(char*, int, int);
extern "C" void fn_80097120(char* p, int i) { int f = 1; if (!fn_802AB650(p, i)) f = 0; S32 own; char* h = fn_802AB73C(p, i, &own); if (f) fn_801CB92C(lbl_803D53E4, h, 0, 0); else fn_80273AA0(h, 0, 0); if (own && h) delete[] h; }
