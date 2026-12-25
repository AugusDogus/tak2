#include "port/types.h"
struct P { char pad[0x1b0]; S32 m1b0, m1b4, m1b8; char pad1bc[0x2c]; S32 m1e8; char pad1ec[0xc]; S32 m1f8; char pad1fc[0x10]; S32 m20c;
    int Is(int s) { return m1b0 == s; }
};
extern "C" int fn_8011C064(P*, int, int, int);
extern "C" void fn_8011BDD8(P*, int);
extern "C" void fn_8011A864(P* p)
{
    if (p->Is(2) || p->Is(1) || p->Is(5)) fn_8011C064(p, p->m1b0, p->m1b4, 1);
    else fn_8011BDD8(p, 0);
    p->m1e8 = 0;
    p->m1f8 = 0;
    p->m20c = 0;
    p->m1b8 = 0;
}
