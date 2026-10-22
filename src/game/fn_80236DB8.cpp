#include "port/types.h"
struct V3 { F32 x, y, z; };
struct T { char pad[0x14]; S32 i14, i18; unsigned char b1c, b1d, b1e, b1f; };
struct E { char pad[0x10]; char s10[0xc]; char s1c[0xc]; char s28[0xc]; S32 i34, i38, i3c; char pad2[0x4c - 0x40]; };
struct M { char pad[0x18]; S32 n; char pad2[4]; GP(E) e; };
struct Q { char pad[0x18]; S32 i18; };
struct O { char pad[0xc]; GP(M) m; GP(Q) q; };
extern "C" V3* lbl_803A81F4[];
extern "C" int fn_80236EDC(O*, V3*, char*);
extern "C" int fn_80236DB8(O* o) {
    if (!o->q) return 0;
    if (o->q->i18 <= 0) {
        int n = o->m->n;
        if (n > 0) {
            int i = 0;
            do {
                E* base = o->m->e;
                T* t = *(GP(T)*)((char*)base + i * 0x4c);
                E* e = (E*)((char*)base + i * 0x4c);
                e->i34 = fn_80236EDC(o, lbl_803A81F4[t->b1f] + t->i14, e->s10);
                t = *(GP(T)*)((char*)base + i * 0x4c);
                e->i38 = fn_80236EDC(o, lbl_803A81F4[t->b1f] + t->i18, e->s1c);
                t = *(GP(T)*)((char*)base + i * 0x4c);
                int k = t->b1c | (t->b1d << 8) | (t->b1e << 16);
                e->i3c = fn_80236EDC(o, lbl_803A81F4[t->b1f] + k, e->s28);
                i++;
            } while (i < n);
        }
    }
    return 1;
}
