#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_8028D2FC=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
struct Ent { GP(void) head; S32 pad[3]; };
struct A { char pad[8]; S32 key; char pad2[0xb8]; GP(A) next; };
struct Q { GP(Q) next; S32 key; };
struct G { char pad[0x20]; Ent a[20]; Ent b[20]; char pad2[0x480 - 0x2a0]; S32 list[20]; };
extern "C" {
extern G lbl_803D62B4;
extern GP(Q) lbl_803D6710[];
extern char lbl_803D6704[];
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
        A* p = (A*)lbl_803D62B4.a[key].head;
        while (p) {
            A* cur = p;
            p = p->next;
            if (cur->key == key) fn_80291B40(cur);
        }
        p = (A*)lbl_803D62B4.b[key].head;
        while (p) {
            A* cur = p;
            p = p->next;
            if (cur->key == key) fn_80291B40(cur);
        }
        Q* q = lbl_803D6710[0];
        if (q) do {
            Q* cur = q;
            q = q->next;
            if (cur->key == key) {
                fn_801BBB44(lbl_803D6710, cur);
                fn_801BBC00(lbl_803D6704, cur);
            }
        } while (q);
    } else {
        S32* p = lbl_803D62B4.list;
        int n = 20;
        do {
            int v = *p;
            p++;
            if (v) fn_8028D47C(v);
        } while (--n);
    }
}
