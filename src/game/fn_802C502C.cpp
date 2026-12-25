#include "port/types.h"
#include "game/vtab.h"
struct E { char pad[4]; VS3(a) virtual int S3(int); };
struct Lst { GP(GP(E)) arr; S32 count; };
struct O { char pad[0x2c]; S32 f2c; char pad2[0x38 - 0x30]; GP(GP(Lst)) tab; GP(Lst) l; };
extern "C" {
int fn_802C497C(O*);
int SpatialGrid__GetCell(O*, int, S32*, S32*);
int fn_802C55E4(O*, int, int);
void fn_802C51EC(void);
void qsort(GP(E)*, int, int, void (*)(void));
}
extern "C" int fn_802C502C(O* o, int a, GP(E)* out, int max, int sort)
{
    if (o->f2c == 0)
        fn_802C497C(o);
    int x;
    int y;
    if (!SpatialGrid__GetCell(o, a, &x, &y))
        return 0;
    int n = 0;
    int i = 0;
    if (i < o->l->count && n != max) {
        int off = 0;
        GP(E)* dst = out;
        do {
            E* e = *(GP(E)*)(off + (int)o->l->arr);   // a guest field: (int) gives its guest address and your converter translates the cast back
            if (e->S3(a)) {
                *dst = e;
                n++;
                dst++;
            }
            i++;
            off += 4;
        } while (i < o->l->count && n != max);
    }
    Lst* m = o->tab[fn_802C55E4(o, x, y)];
    if (m) {
        i = 0;
        if (i < m->count && n != max) {
            int off = 0;
            GP(E)* dst = (GP(E)*)((n << 2) + (long)out);
            do {
                E* e = *(GP(E)*)(off + (int)m->arr);
                if (e->S3(a)) {
                    *dst = e;
                    n++;
                    dst++;
                }
                i++;
                off += 4;
            } while (i < m->count && n != max);
        }
        if (sort)
            qsort(out, n, 4, fn_802C51EC);
    }
    return n;
}
