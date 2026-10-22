#include "port/types.h"
struct T { U32 f; S32 a, b; };
extern "C" T lbl_80377EAC[];
struct R { F32 v; S32 a, b; };
struct P { char pad[0x180]; R r[8]; };
extern "C" F32 lbl_80360098[];
extern "C" void fn_8011AE4C(P*, int);
extern "C" void fn_8011ADDC(P* p, int i) { if ((lbl_80377EAC[i].f & 0x1000) && p->r[i].v > lbl_80360098[0]) {
PORT_F(S32, p, 0x1c8) = i; PORT_F(S32, p, 0x1cc) = 0; PORT_F(S32, p, 0x1e0) = 1;
fn_8011AE4C(p, i); } }
