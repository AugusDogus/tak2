#include "port/types.h"
struct R { F32 v; S32 a, b; };
struct P { char pad[0x180]; R r[2]; char pad198[0x48]; S32 m1e0; };
struct G { char pad[0x15c]; char m15c[4]; };
extern "C" GP(G) lbl_80404EDC;
extern "C" GP(const char) lbl_80405110[2];
extern "C" int fn_80055030(char*, const char*, int);
extern "C" void fn_8011ADDC(P*, int);
extern "C" void fn_8011AE4C(P*, int);
extern "C" void fn_8011AFE4(P* p, int i)
{
    p->r[i].v += 1.0f;
    fn_80055030(lbl_80404EDC->m15c, lbl_80405110[i], 1);
    fn_8011ADDC(p, i);
    fn_8011AE4C(p, i);
    p->m1e0 = 1;
}
