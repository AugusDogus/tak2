#include "port/types.h"
extern "C" F32 lbl_8035FAF4[];
extern "C" char* fn_802AB73C(char*, int, S32*);
extern "C" float fn_802AB6B8(char*, int);
extern "C" int fn_802AB650(char*, int);
extern "C" void fn_801C0E70(char*);
extern "C" int fn_801C0BD0(char*, float, char*, char*, float);
extern "C" void fn_8026A5CC(char*, int);
extern "C" void fn_80115D98(char* p, int i) { S32 own = 1; char* h = fn_802AB73C(PORT_F(GP(char), p, 0x80), i, &own); float t = fn_802AB6B8(PORT_F(GP(char), p, 0x80), i); int k = fn_802AB650(PORT_F(GP(char), p, 0x80), i); fn_801C0E70(p + 0x6368); if (fn_801C0BD0(h, t, p, p + 0x6368, lbl_8035FAF4[0]) && !k) { if (PORT_F(GP(char), p, 0x6368)) fn_8026A5CC(PORT_F(GP(char), p, 0x6368), 3); PORT_F(S32, p, 0x6368) = k; } own = 0; }
