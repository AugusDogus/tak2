#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=0x92300000 PPC_POKE=0x92000000=0x11000040
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=0x92300000 PPC_POKE=0x92000000=0x15000000
// ppcdiff-run: PPC_FEWVALS=2
struct A { unsigned char type; char p1; U16 f2; };
struct B { char p0; char p1; U16 f2; S32 f4; };
struct G { char pad[0x10]; S32 f10; };
extern "C" {
extern G lbl_803D53E4;
int fn_80273A7C(B*);
int fn_80274FA8(int, int, int);
int fn_80274F60(int, int, int, int);
void fn_80282664(A*, int, int);
void fn_8028278C(A*, int, int);
int fn_80282998(A*);
void fn_80282594(A*, int);
}
extern "C" int fn_80282280(A* a, B* b, GP(A)* o1, S32* o2) {
    int r28 = fn_80274FA8(0x67, fn_80273A7C(b), 0);
    int r = 0;
    G* g = &lbl_803D53E4;
    if (g->f10) r = fn_80274F60(0x67, fn_80273A7C(b), g->f10, 0);
    switch (a->type) {
    case 0x15: fn_8028278C(a, r28, r); break;
    case 0x11: fn_80282664(a, r28, r); break;
    case 0x10: case 0x13: break;
    }
    if (a->f2 & 0x40) fn_80282594(a, fn_80282998(a));
    b->f2 &= ~1;
    *o1 = a;
    *o2 = b->f4;
    return 1;
}
