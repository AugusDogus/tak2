#include "port/types.h"
extern "C" F32 lbl_80358674[];
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" float fn_802AB6B8(char*, int);
extern "C" void fn_801C0BD0(char*, char*, int, float, float);
extern "C" void fn_80096B10(char* p, int i) { char* o = PORT_F(GP(char), p, 0xc8); S32 own; char* h = fn_802AB73C(p, i, &own); fn_801C0BD0(h, o, 0, fn_802AB6B8(p, i), lbl_80358674[0]); if (own && h) delete[] h; }
