#include "port/types.h"
#include "game/nodepool.h"
struct Hdr24 { char d[0x18]; };
static inline void NpInit2(NodePool* pl, int blockBytes) {
    int cnt = pl->count;
    Array<GP(char)>* a = (Array<GP(char)>*)NP_NEW_OBJ(Hdr24);
    if (cnt == 0) {
        a->data = (GP(char)*)NP_NEW(4);
        a->cap = 1;
    } else {
        a->data = (GP(char)*)NP_NEW(0x20);
        a->cap = 8;
        a->grow = 4;
    }
    a->count = 0;
    a->clearOnFree = 0;
    a->f14 = 0;
    if (cnt == 0) a->grow = 0;
    pl->blocks = a;
    NpGrow(pl, blockBytes);
}
struct Obj { char pad[0x64]; GP(char) vt; NodePool pool; S32 pad2; };
extern "C" {
extern char lbl_80382128[];
void fn_80268D3C(Obj*, const char*, int, int, int);
}
extern "C" Obj* fn_802695AC(Obj* o, const char* name, int a, int b, int c)
{
    fn_80268D3C(o, name, a, b, c);
    o->vt = lbl_80382128;
    o->pool.count = 8;
    o->pool.head = 0;
    o->pad2 = 0;
    NpInit2(&o->pool, 0x5c);
    return o;
}
