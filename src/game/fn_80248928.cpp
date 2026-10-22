#include "port/types.h"
struct D;
struct L { GP(D) p0; GP(D) p4; };
struct D {
    char pad[0x10];
    S32 i10;
    char pad1[0x1c - 0x14];
    GP(void) p1c;
    char pad2[0x24 - 0x20];
    GP(D) p24;
    GP(D) p28;
    char pad3[0x40 - 0x2c];
    S32 i40;
};
struct N { char pad[0x10]; U32 f10; char pad2[0x184 - 0x14]; GP(D) d; };
extern "C" {
extern U32 lbl_80405BD0;
void fn_80248A58(void*, void*, void*, N*, GP(D)*, int, L*);
void fn_8023E5B8(D*, int, D*);
void fn_8023E690(D*, D*);
void fn_80248804(void*, N*, GP(D)*, int, L*);
int fn_80248928(void*, void*, N*, GP(D)*, int, L*);
}
extern "C" int fn_80248928(void* a, void* b, N* n, GP(D)* cur, int k, L* l) {
    for (;;) {
        D* d = n->d;
        int flag = 1;
        if (!(n->f10 & lbl_80405BD0)) flag = 0;
        if (!flag) {
            fn_80248A58(a, b, d->p1c, n, cur, k, l);
            if (d->i40 != k) {
                fn_8023E5B8(d, k, *cur);
                d->i40 = k;
            } else if (d->i10 != (int)*cur) {
                fn_8023E690(d, *cur);
            }
            *cur = d;
            if (d->p28) fn_80248804(a, (N*)d->p28, cur, k, l);
            return 1;
        }
        if (d->p24) {
            if (fn_80248928(a, b, (N*)d->p24, cur, k, l)) return 1;
        }
        if (d->p28) {
            n = (N*)d->p28;
            continue;
        }
        return 0;
    }
}
