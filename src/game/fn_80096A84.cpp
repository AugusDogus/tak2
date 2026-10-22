#include "port/types.h"
extern "C" F32 lbl_80358670[];
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" float fn_802AB6B8(char*, int);
extern "C" void fn_801C09A4(char*, S32*, float, float);
extern "C" void fn_802AB564(char*, int, int);
extern "C" void fn_80096A84(char* p, int i) { S32 own; char* h = fn_802AB73C(p, i, &own); float f = fn_802AB6B8(p, i); S32 r = 0; fn_801C09A4(h, &r, f, lbl_80358670[0]); fn_802AB564(p, i, r); if (own && h) delete[] h; }
