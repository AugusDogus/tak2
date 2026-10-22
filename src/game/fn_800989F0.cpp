#include "port/types.h"
extern "C" char lbl_8034BB90[];
extern "C" char lbl_803D53E4[];
extern "C" int fn_802AB650(char*, int);
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" int fn_80190C20(char*, char*);
extern "C" int fn_801CBBE8(char*, int, char*, int, int);
extern "C" void fn_802AB564(char*, int, int);
extern "C" void fn_800989F0(char* p, int i) { int k = fn_802AB650(p, i); int r = 0; S32 own; char* h = fn_802AB73C(p, i, &own); if (h && fn_80190C20(h, lbl_8034BB90)) r = fn_801CBBE8(lbl_803D53E4, k, h, 0, 0); if (own && h) delete[] h; fn_802AB564(p, i, r); }
