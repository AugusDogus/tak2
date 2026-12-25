#include "port/types.h"
struct Q { S32 a, b; U32 flags; };
struct E { U32 age; S32 key; S32 v8; char a[8]; GP(Q) v14; char b[4]; };
struct P { U32 n; char a[8]; GP(E) e; };
// oldest entry of another key whose user has (flag) or lacks (!flag) bit 0x1000; it is claimed for the key
extern "C" E* fn_802B0F80(P* p, int key, int flag)
{
    E* best = 0;
    unsigned oldest = 0xffffffff;
    E* list = p->e;
    for (unsigned i = 0; i < p->n; i++) {
        if (list[i].v8 != 0 && list[i].key != key) {
            unsigned age = list[i].age;
            if (age <= oldest) {
                if (list[i].v14) {
                    if (flag) {
                        if (list[i].v14->flags & 0x1000) { oldest = age; best = &list[i]; }
                    } else {
                        if (!(list[i].v14->flags & 0x1000)) { oldest = age; best = &list[i]; }
                    }
                } else {
                    if (!flag) { oldest = age; best = &list[i]; }
                }
            }
        }
    }
    if (best) best->key = key;
    return best;
}
