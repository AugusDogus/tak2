#include "port/types.h"
#include "game/vtab.h"
struct Ent { U32 id; U32 fl; char a[0x60]; F32 f68; F32 f6c; char b[0x38]; F32 fa8; char c[0x64]; };
extern "C" {
extern GP(Ent) lbl_803D66E4[];
void fn_80295788(void* e, float);
}
extern "C" int fn_80293748(unsigned h, float v, int k)
{
    Ent* e = &lbl_803D66E4[0][h >> 16];
    if (e->id != h) return 0;
    if ((e->fl & 7) == 5) {
        fn_80295788(e, v);
    } else {
        if (!k) e->fa8 = v;
        float old = e->f68;
        e->f6c = v;
        if (old > v) e->f68 = v;
    }
    return 1;
}
