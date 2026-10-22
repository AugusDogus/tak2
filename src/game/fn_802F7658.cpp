#include "port/types.h"
struct B { char pad[0x74]; U32 f74; unsigned char f78, f79; char pad2[2]; GP(B) next; };
struct E { char pad[0x40]; GP(B) b; };
struct PList { GP(GP(E)) data; S32 count; };
struct O { char pad[0x1c]; GP(PList) l; };
extern "C" void fn_802F68A8(E*, void*);   // r4 = the chosen chunk (PORT proto_asm 2026-10-06)
extern "C" void fn_802F7658(O* o)
{
    int k = 3;
    do {
        B* best = 0;
        E* bestObj;
        PList* l = o->l;
        int n = l->count;
        int i = 0;
        if (i < n) {
            int j = 0;
            do {
                int idx = j;
                j++;
                int c = n;
                while (idx < 0)
                    idx += c;
                while (idx >= c)
                    idx -= c;
                E* e = l->data[idx];
                B* b = e->b;
                if (b) {
                    do {
                        int a = 1;
                        if (b->f78 == 0)
                            a = 0;
                        if (!a) {
                            int a2 = 1;
                            if (b->f79 == 0)
                                a2 = 0;
                            if (!a2)
                                break;
                        }
                        b = b->next;
                    } while (b);
                    if (b) {
                        if (best == 0 || b->f74 < best->f74) {
                            best = b;
                            bestObj = e;
                        }
                    }
                }
                i = j;
            } while (i < n);
        }
        if (best == 0)
            return;
        int z = 1;
        if (best->f78 == 0)
            z = 0;
        if (!z)
            fn_802F68A8(bestObj, best);
    } while (--k >= 0);
}
