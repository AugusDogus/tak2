#include "port/types.h"
#include "game/vtab.h"
struct Ent { S32 id; char a[0x24]; };
struct T { char a[0x70]; S32 n; Ent e[1]; };
extern "C" {
extern T lbl_803D6BE0;
extern Ent lbl_803D6C54;
}
static inline int Inline1(int a, const int& b) { return a < b; }
extern "C" Ent* fn_80299A44(int id)
{
    if (id) {
        T* t = &lbl_803D6BE0;
        int i = 1;
        if (i < t->n) {
            int n = t->n;
            Ent* p = &t->e[1];
            Ent* q = p;
            do {
                int v = q->id;
                q++;
                if (id == v) return p;
                i++;
                p++;
            } while (Inline1(i, n));
        }
    }
    return &lbl_803D6C54;
}
