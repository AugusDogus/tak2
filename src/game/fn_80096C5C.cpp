#include "port/types.h"
extern "C" F32 lbl_8035867C[];
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" float fn_802AB6B8(char*, int);
extern "C" void fn_801C0BD0(char*, char*, S32*, float, float);
extern "C" void fn_802AB564(char*, int, int);
extern "C" void fn_80096C5C(char* p, int i) { char* o = PORT_F(GP(char), p, 0xc8); S32 own; char* h = fn_802AB73C(p, i, &own); float f = fn_802AB6B8(p, i); S32 r = 0; fn_801C0BD0(h, o, &r, f, lbl_8035867C[0]); fn_802AB564(p, i, r); if (own && h) delete[] h; }
