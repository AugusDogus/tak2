#include "port/types.h"
struct S1 { char pad[0x38]; S32 f38; };
struct E { char pad[8]; signed char b; char pad1[0x14 - 9]; S32 f14; char pad2[4]; GP(S1) s; char pad3[0x30 - 0x20]; GP(U32) tbl; };
struct O { char pad[0xf0]; GP(E) e[1]; char pad2[0x108 - 0xf4 - 0]; };
struct O2 { char pad[0xf0]; GP(E) e[6]; U16 h; };
static inline GP(E)& Inline1(GP(E)* a, int b) {  return a[b]; }
static inline unsigned short Inline2(O2* o) { return o->h; }
static inline int Inline3(unsigned char a, int b) { return a - b; }
extern "C" int fn_802A8254(O2* o, int idx, S32* cnt, int unused, int unused2)
{
    GP(E)* t1; E* e = o->e[idx];
    if (e) {
        if (e->s->f38)
            *cnt = *cnt + 4;
    }
    int b = e->b;
    e->b = Inline3(b, 1);  
    
    
    
    t1 = o->e; unsigned lim = e->tbl[b]; float t = (float)Inline2(o) * 0.1f; Inline1(t1, idx)->f14 = ((unsigned)t) >= lim;
    return 0;
}
