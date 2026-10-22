#include "port/types.h"
struct E { char pad[4]; S32 f4, f8, fc; };
struct P { GP(char) arr; char pad[8]; S32 fc; S32 f10; };
struct XB { GP(P) owner; S32 f4, f8, fc; virtual ~XB(); };
struct X : XB { char pad[0x28 - 0x14]; GP(X) nx; char pad2[4]; S32 i30; };
struct O { char pad[0x10]; GP(void) vp; char pad2[0x1c - 0x14]; GP(X) x; };
extern "C" char lbl_8037FE78[];
extern "C" char lbl_80344EA0[];
extern "C" void __builtin_delete(void*);
extern "C" void fn_80237ED8(O* o, int a) {
    o->vp = lbl_8037FE78;
    if (o->x) {
        do {
            X* n = o->x;
            if (n->i30) {
                o->x = n->nx;
                if (n) {
                    if (n->owner) {
                        n->~X();
                        P* ow = n->owner;
                        if (n->fc == ow->fc) {
                            int nx = n->f4;
                            ow->f10 = nx;
                            if (nx == -1) ow->fc = 0;
                            else {
                                E* e = (E*)(ow->arr + nx);
                                int v = e->fc;
                                ow->fc = v;
                                e->f8 = v;
                            }
                        } else {
                            E* e = (E*)(ow->arr + n->f8);
                            e->f4 = n->f4;
                            int nx = n->f4;
                            if (nx != -1) {
                                E* e2 = (E*)(ow->arr + nx);
                                e2->f8 = n->f8;
                            }
                        }
                    } else {
                        delete n;
                    }
                }
            } else {
                o->x = n->nx;
            }
        } while (o->x);
    }
    o->vp = lbl_80344EA0;
    if (a & 1) __builtin_delete(o);
}
