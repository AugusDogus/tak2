#include "port/types.h"
struct Rec { char pad[0xa0]; U16 flags; char pad2[6]; };
struct R { U16 w0, w2; GP(Rec) recs; };
struct Pair { S32 a; GP(void) ptr; };
struct Pool { Pair pairs[30]; };
extern "C" {
extern GP(Pool) gGfxState244;
R* TexBind__FindBlock(Pool*, unsigned short);
void fn_802BF038(unsigned short, int);
int MemFree(void*);
}
static inline unsigned short NextUsed(unsigned short id)
{
    Pool* pool = gGfxState244;
    unsigned lim = 3000;
    do {
        id = id + 1;
        R* r = TexBind__FindBlock(pool, id);
        if (r->w2 == 100) {
            id = r->w0 + 99;
        } else {
            Rec* rec;
            if (!r->recs) rec = 0;
            else rec = r->recs + (id - r->w0);
            if (rec->flags & 1) return id;
        }
    } while (id < lim);
    return 0;
}
extern "C" void fn_802BEDAC(int a)
{
    unsigned short id = NextUsed(0);
    while (id) {
        fn_802BF038(id, a);
        id = NextUsed(id);
    }
    if (a) {
        Pool* p = gGfxState244;
        if (p) {
            Pair* q = p->pairs + 30;
            while ((Pair*)p != q) {
                q--;
                if (q->ptr) MemFree(q->ptr);
            }
            delete p;
        }
        gGfxState244 = 0;
    }
}
