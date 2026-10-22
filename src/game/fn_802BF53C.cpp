#include "port/types.h"
struct Rec { char pad[0xa0]; U16 flags; };
struct R { U16 w0, w2; GP(Rec) recs; };
struct Pool;
extern "C" {
extern GP(Pool) lbl_804058EC;
int fn_802B874C(void);
int fn_802B871C(void);
int fn_802B8728(void);
R* fn_802C15D8(Pool*, int);
}
extern "C" int fn_802BF53C(int a, unsigned mask)
{
    Pool* pool = lbl_804058EC;
    if (fn_802B874C()) {
        fn_802B871C();
        if (a == fn_802B8728()) a = fn_802B871C();
    }
    R* r = fn_802C15D8(pool, a);
    Rec* rec;
    if (!r) rec = 0;
    else {
        Rec* x = 0;
        if (r->recs) x = (Rec*)((char*)r->recs + (a - r->w0) * 0xa8);
        rec = x;
    }
    int ok = 1;
    if (!(rec->flags & mask)) ok = 0;
    return ok;
}
