#include "port/types.h"
struct Ent { char pad[0x18]; F32 f18; };
struct O { char pad[8]; F32 f8; char pad2[0x20 - 0xc]; S32 n; GP(Ent) tbl; };
extern "C" float fn_8026DCDC(O*, float);
extern "C" int fn_8026DE20(O* o, float x)
{
    x = fn_8026DCDC(o, x);
    int n = o->n - 1;
    Ent* t = o->tbl;
    int idx = (int)((x - t->f18) * (float)n / o->f8);
    Ent* e = &t[idx];
    if (!(x >= e->f18)) {
        if (idx > 0) {
            Ent* p = e;
            do {
                idx--;
                if (idx <= 0)
                    break;
                p--;
            } while (x < p->f18);
        }
    } else if (idx < n) {
        if (x > e[1].f18) {
            int off = idx * 0x1c;
            do {
                idx++;
                off += 0x1c;
                if (idx >= n)
                    break;
            } while (x > ((Ent*)((char*)o->tbl + off))[1].f18);
        }
    }
    return idx;
}
