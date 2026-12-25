#include "port/types.h"
struct R { F32 v; S32 a, b; };
struct P { char pad[0x18c]; R r[2]; char pad1a4[0x3c]; S32 m1e0; };
struct G { char pad[0x15c]; char m15c[4]; };
extern "C" GP(G) lbl_80404EDC;
extern "C" GP(const char) lbl_80405114[2];
extern "C" int fn_80055030(char*, const char*, int);
extern "C" void fn_8011AC5C(P*, int);
extern "C" void fn_8011ACC8(P*, int);
extern "C" void fn_8011AF60(P* p, int i)
{
    p->r[i].v += 1.0f;
    fn_80055030(lbl_80404EDC->m15c, lbl_80405114[i], 1);
    fn_8011AC5C(p, i);
    fn_8011ACC8(p, i);
    p->m1e0 = 0;
}
