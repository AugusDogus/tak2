#include "port/types.h"
struct R { F32 v; U32 f; S32 x; };
struct P { char pad[0x18]; R r[30]; };
extern "C" F32 lbl_80360118[];
extern "C" void fn_8011BDD8(P*, int);
extern "C" void fn_8011B954(P* p) { p->r[PORT_F(S32, p, 0x1b0)].v += lbl_80360118[0]; p->r[PORT_F(S32, p, 0x1b0)].f |= PORT_F(U32, p, 0x1b4); fn_8011BDD8(p, 0); }
