#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_8028D2FC=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
struct A { char pad[8]; S32 key; char pad2[0xb8]; GP(A) next; };
struct Q { GP(Q) next; S32 key; };
struct Ent { GP(A) head; S32 pad[3]; };
struct Pool { S32 a[3]; };
struct List { GP(Q) head; S32 a[2]; };
struct G { char pad[0x20]; Ent a[20]; Ent b[20]; char pad2[0x450 - 0x2a0]; Pool pool; List list; char pad3[0x480 - 0x468]; S32 handles[20]; };
extern "C" {
extern G lbl_803D62B4;
int fn_8028D2FC(int);
void fn_80291B40(void*);
void fn_801BBB44(void*, void*);
void fn_801BBC00(void*, void*);
}
extern "C" void fn_8028D47C(int f)
{
    if (f) {
        int key = fn_8028D2FC(f);
        if (key == 0x14) return;
        A* p = lbl_803D62B4.a[key].head;
        while (p) {
            A* cur = p;
            p = p->next;
            if (cur->key == key) fn_80291B40(cur);
        }
        p = lbl_803D62B4.b[key].head;
        while (p) {
            A* cur = p;
            p = p->next;
            if (cur->key == key) fn_80291B40(cur);
        }
        Q* q = lbl_803D62B4.list.head;
        while (q) {
            Q* cur = q;
            q = q->next;
            if (cur->key == key) {
                fn_801BBB44(&lbl_803D62B4.list, cur);
                fn_801BBC00(&lbl_803D62B4.pool, cur);
            }
        }
    } else {
        for (int i = 0; i < 20; i++) {
            if (lbl_803D62B4.handles[i]) fn_8028D47C(lbl_803D62B4.handles[i]);
        }
    }
}
