#include "port/types.h"
struct Ent { char pad[0x18]; F32 f18; };
struct O { char pad[8]; F32 f8; char pad2[0x20 - 0xc]; S32 n; GP(Ent) tbl; };
extern "C" float fn_8026DCDC(O*, float);
extern "C" int fn_8026DE20(O* o, float x)
{
    x = fn_8026DCDC(o, x);
    int idx = (int)((x - o->tbl[0].f18) * (float)(o->n - 1) / o->f8);
    if (!(x >= o->tbl[idx].f18)) {
        while (idx > 0 && x < o->tbl[idx].f18) idx--;
    } else {
        while (idx < o->n - 1 && x > o->tbl[idx + 1].f18) idx++;
    }
    return idx;
}
