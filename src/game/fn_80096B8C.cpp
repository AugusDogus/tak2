#include "port/types.h"
extern "C" F32 lbl_80358678[];
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" float fn_802AB6B8(char*, int);
extern "C" int fn_802AB650(char*, int);
extern "C" int fn_801C0D14(int);
extern "C" void fn_802AB564(char*, int, int);
extern "C" int fn_801C0BD0(char*, char*, S32*, float, float);
extern "C" void fn_80096B8C(char* p, int i) { char* c = PORT_F(GP(char), p, 0xc8); S32 own; char* h = fn_802AB73C(p, i, &own); float t = fn_802AB6B8(p, i); int k = fn_802AB650(p, i); int z = fn_801C0D14(k); if (z) fn_802AB564(p, i, k); else { S32 r = z; fn_801C0BD0(h, c, &r, t, lbl_80358678[0]); fn_802AB564(p, i, r); } if (own && h) delete[] h; }
// ppcdiff-run: PPC_RET=fn_801C0D14=0
// ppcdiff-run: PPC_RET=fn_801C0D14=1
