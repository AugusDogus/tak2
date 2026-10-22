#include "port/types.h"
extern "C" GP(char) lbl_80404EDC;
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" int fn_802AB650(char*, int);
extern "C" int fn_80055030(char*, char*, int);
extern "C" void fn_802AB564(char*, int, int);
extern "C" void fn_80099158(char* p, int i) { S32 own; char* h = fn_802AB73C(p, i, &own); int v = fn_802AB650(p, i); fn_802AB564(p, i, fn_80055030(lbl_80404EDC + 0x15c, h, v)); if (own && h) delete[] h; }
