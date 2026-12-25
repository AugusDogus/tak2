#include "port/types.h"
extern "C" void SecondaryModelSet__Update(void* p, float);
struct Q16 { S32 a, b, c, d; };
struct Q24 { S32 a, b, c, d, e, f; };
struct S { char pad[0xc]; GP(char) p0c; };
struct O { char pad[0x80]; GP(char) p80; char pad2[0x20]; GP(S) pa4; };
extern "C" void fn_8023CE74(O* o, float pf1) {
    if (o->pa4) {
        SecondaryModelSet__Update(o->pa4, pf1);
        *(Q16*)(o->p80 + 0x50) = *(Q16*)(o->pa4->p0c + 0x50);
        *(Q24*)(o->p80 + 0x60) = *(Q24*)(o->pa4->p0c + 0x60);
    }
}
