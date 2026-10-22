#include "port/types.h"
struct R { F32 v; S32 a, b; };
struct P { char pad[0x180]; R r[8]; };
extern "C" F32 lbl_803600B4[];
extern "C" GP(char) lbl_80404EDC;
extern "C" S32 lbl_80405110[];
extern "C" int fn_80055030(char*, int, int);
extern "C" void fn_8011ADDC(P*, int);
extern "C" void fn_8011AE4C(P*, int);
extern "C" void fn_8011AFE4(P* p, int i) { p->r[i].v += lbl_803600B4[0]; fn_80055030(lbl_80404EDC + 0x15c, lbl_80405110[i], 1); fn_8011ADDC(p, i); fn_8011AE4C(p, i); PORT_F(S32, p, 0x1e0) = 1; }
