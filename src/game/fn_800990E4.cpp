#include "port/types.h"
extern "C" GP(char) lbl_80404EDC;
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" int fn_80054FD4(char*, char*);
extern "C" void fn_802AB564(char*, int, int);
extern "C" void fn_800990E4(char* p, int i) { S32 own; char* h = fn_802AB73C(p, i, &own); fn_802AB564(p, i, fn_80054FD4(lbl_80404EDC + 0x15c, h)); if (own && h) delete[] h; }
