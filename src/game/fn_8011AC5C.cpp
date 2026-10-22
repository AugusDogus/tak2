#include "port/types.h"
struct T { U32 f; S32 a, b; };
extern "C" T lbl_80377EB8[];
struct R { F32 v; S32 a, b; };
struct P { char pad[0x18c]; R r[8]; };
extern "C" F32 lbl_80360080[];
extern "C" void fn_8011ACC8(P*, int);
extern "C" void fn_8011AC5C(P* p, int i) { if ((lbl_80377EB8[i].f & 0x1000) && p->r[i].v > lbl_80360080[0]) { PORT_F(S32, p, 0x1cc) = i; PORT_F(S32, p, 0x1c8) = 0; PORT_F(S32, p, 0x1e0) = 0; fn_8011ACC8(p, i); } }
