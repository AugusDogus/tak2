#include "port/types.h"
struct A { U16 h0; };
struct B { char p0, p1; U16 h2; S32 i4; };
struct C { S32 p0; U32 i4; S32 p8; };
extern "C" {
void fn_80275A18(A*);
int fn_80273A7C(B*);
int fn_80274FA8(int, int, int);
}
extern "C" int fn_80275B34(int, int);
extern "C" int fn_80283C60(A* a, B* b, GP(A)* o1, S32* o2) {
    unsigned short i = 0;
    fn_80275A18(a);
    int r26 = fn_80274FA8(0x60, fn_80273A7C(b), 0);
    int r28 = fn_80274FA8(0x206, fn_80273A7C(b), 0);
    fn_80274FA8(0x207, fn_80273A7C(b), 0);
    fn_80274FA8(0x208, fn_80273A7C(b), 0);
    for (; i < a->h0; i++) {
        C* c = (C*)fn_80275B34((int)a, i);
        c->p0 = fn_80275B34(r26, c->p0);
        switch (c->i4) {
        case 0x100:
            c->p8 = fn_80275B34(r28, c->p8);
            break;
        case 0x400:
            c->p8 = fn_80275B34(r28, c->p8);
            break;
        case 0x800:
            c->p8 = fn_80275B34(r28, c->p8);
            break;
        default: break;
        }
    }
    b->h2 &= ~1;
    *o1 = a;
    *o2 = b->i4;
    return 1;
}
