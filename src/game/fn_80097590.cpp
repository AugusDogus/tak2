#include "port/types.h"
extern "C" char lbl_803D617C[];
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" int fn_802AB650(char*, int);
extern "C" char* fn_80278A80(char*, char*);
extern "C" void fn_80097590(char* p, int i) { int f = 1; S32 own; char* h = fn_802AB73C(p, i, &own); if (!fn_802AB650(p, i)) f = 0; char* o = fn_80278A80(lbl_803D617C, h); if (!o) return; if (f) PORT_F(U32, o, 0x70) |= 1; else PORT_F(U32, o, 0x70) &= ~1; if (own && h) delete[] h; }
