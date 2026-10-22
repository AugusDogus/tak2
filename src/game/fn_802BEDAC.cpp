#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
struct Rec { char pad[0xa0]; U16 flags; char pad2[6]; };
struct R { U16 w0, w2; GP(Rec) recs; };
struct Pair { S32 a; GP(void) ptr; };
struct Pool { Pair pairs[30]; };
extern "C" {
extern GP(Pool) lbl_804058EC;
R* fn_802C15D8(Pool*, unsigned short);
void fn_802BF038(unsigned short, int);
void fn_801BAC74(void*);
}
static inline unsigned short NextUsed(unsigned short id)
{
    Pool* pool = lbl_804058EC;
    unsigned lim = 3000;
    do {
        id = id + 1;
        R* r = fn_802C15D8(pool, id);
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
        Pool* p = lbl_804058EC;
        if (p) {
            Pair* q = p->pairs + 30;
            while ((Pair*)p != q) {
                q--;
                if (q->ptr) fn_801BAC74(q->ptr);
            }
            delete p;
        }
        lbl_804058EC = 0;
    }
}
