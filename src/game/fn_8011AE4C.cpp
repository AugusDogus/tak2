#include "port/types.h"
struct E { S32 a; S32 b; F32 c; };
extern "C" E lbl_80377EAC[];
extern "C" GP(const char) lbl_80405110[2];
extern "C" S32 lbl_80376758[];
struct O { char pad[0x60fc]; S32 id; };
struct P { char pad[0x10]; F32 m10; char pad14[0x28]; F32 m3c; char pad40[0x190]; S32 m1d0, m1d4; F32 m1d8, m1dc; char pad1e0[0x3c]; GP(O) o; };
extern "C" void fn_8004FD88(O*, int, int, U32, const char*, int);
extern "C" void fn_8004FADC(O*, int, int, U32, int);
extern "C" void fn_8011AE4C(P* p, int i) { fn_8004FD88(p->o, p->o->id, lbl_80377EAC[i].b, (U32)lbl_80377EAC[i].c, lbl_80405110[i], 0); fn_8004FADC(p->o, p->o->id, lbl_80376758[0], (U32)p->m3c, 1); p->m10 = 5.0f; p->m1d0 = i; p->m1d8 = 10.0f; }
