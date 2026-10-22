#include "port/types.h"
extern "C" { void fn_8029F2C0(void* o); void fn_802BF038(int a, int b); void fn_802B807C(void* n); void fn_801BAC74(void* p); void fn_801BBB44(void* l, void* n); void fn_801BBC00(void* l, void* n); extern struct Nd* lbl_803DAF40; extern char lbl_803DAF34[]; extern char lbl_803DAF28[]; }
struct Nd { GP(Nd) next; char pad[0x10]; GP(void) owner; };
struct O { char pad[0x24]; S32 c24; char pad2[4]; GP(U16) p2c; GP(void) p30; };
extern "C" void fn_802B7FC0(O* o) {
    int i = 0;
    fn_8029F2C0(o);
    while (i < o->c24) { int k = i; i++; fn_802BF038(o->p2c[k], 1); }
    Nd* n = lbl_803DAF40;
    while (n) {
        Nd* cur = n;
        void* ow = cur->owner;
        n = n->next;
        if (ow == o) fn_802B807C(cur);
    }
    fn_801BAC74(o->p2c);
    if (o->p30) fn_801BAC74(o->p30);
    fn_801BBB44(lbl_803DAF34, o);
    fn_801BBC00(lbl_803DAF28, o);
}
