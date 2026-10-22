#include "port/types.h"
struct A { U16 h0; };
struct B { char p0, p1; U16 h2; S32 i4; };
struct C { char pad[0x9c]; S32 i9c; };
extern "C" {
extern char lbl_803D6AD4[];
void fn_80275A18(A*);
int fn_80273A7C(B*);
int fn_80274FA8(int, int, int);
C* fn_80275B34(A*, int);
void fn_80276F5C(C*, A*, int, int);
int fn_802A52FC(char*);
}
extern "C" int fn_80277384(A* a, B* b, GP(A)* o1, S32* o2) {
    fn_80275A18(a);
    int r27 = fn_80274FA8(0x22, fn_80273A7C(b), 0);
    if (!r27) {
        r27 = fn_80274FA8(0x23, fn_80273A7C(b), 0);
        if (!r27) r27 = fn_80274FA8(0x28, fn_80273A7C(b), 0);
    }
    int r26 = fn_80274FA8(0x62, fn_80273A7C(b), 0);
    for (unsigned short i = 0; i < a->h0; i++) {
        C* c = fn_80275B34(a, i);
        fn_80276F5C(c, a, r27, r26);
        c->i9c = fn_802A52FC(lbl_803D6AD4);
    }
    b->h2 &= ~1;
    *o1 = a;
    *o2 = b->i4;
    return 1;
}
