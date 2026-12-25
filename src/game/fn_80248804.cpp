#include "port/types.h"
struct D;
struct L { GP(D) p0; GP(D) p4; };
struct D {
    char pad[0x10];
    S32 i10;
    char pad2[0x24 - 0x14];
    GP(D) p24;
    GP(D) p28;
    char pad3[0x40 - 0x2c];
    S32 i40;
    GP(D) p44;
    GP(D) p48;
};
struct N { char pad[0x10]; U32 f10; char pad2[0x184 - 0x14]; GP(D) d; };
extern "C" {
extern U32 lbl_80405BD0;
D* fn_80259998(L*);
void fn_8023E5B8(D*, int, D*);
void ActorNode__InsertAfter(D*, D*);
void fn_80248804(void*, N*, GP(D)*, int, L*);
}
extern "C" void fn_80248804(void* a, N* n, GP(D)* cur, int k, L* l) {
    D* d = n->d;
    int flag = 1;
    if (!(n->f10 & lbl_80405BD0)) flag = 0;
    if (flag) {
        if (d) {
            D* r = fn_80259998(l);
            if (r) {
                l->p4 = d;
                l->p0 = d;
                d->p44 = 0;
                d->p48 = 0;
            } else {
                d->p44 = r;
                d->p48 = l->p4;
                l->p4->p44 = d;
                l->p4 = d;
            }
        }
    } else {
        if (d->i40 != k) {
            fn_8023E5B8(d, k, *cur);
            d->i40 = k;
        } else if (d->i10 != (int)*cur) {
            ActorNode__InsertAfter(d, *cur);
        }
        *cur = d;
        if (d->p28) fn_80248804(a, (N*)d->p28, cur, k, l);
    }
    if (d->p24) fn_80248804(a, (N*)d->p24, cur, k, l);
}
