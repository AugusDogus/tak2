#include "port/types.h"
#include "game/vtab.h"
struct Rec { char a[0x14]; U32 f14; };
struct Obj { char a[0x2d0]; GP(Rec) v2d0; char b[0x54]; S32 v328; };
struct N { GP(N) next; S32 h; char b[0x2c8]; GP(Rec) v2d0; };
extern "C" {
extern GP(N) lbl_803D6A18[];
Obj* fn_8029ABE0(unsigned h);
Rec* fn_8029ADF4(int self, unsigned h);
void fn_80281F94(void* r);
}
extern "C" void fn_8029B3C8(int self, unsigned h)
{
    if (h) {
        Obj* o = fn_8029ABE0(h);
        if (!o) return;
        if (o->v328 != 0) return;
        if (!o->v2d0) return;
        Rec* r = fn_8029ADF4(self, h);
        if (r) {
            fn_80281F94(r);
            r->f14 = r->f14 & 0x7fffffff;
        }
        return;
    }
    N* n = lbl_803D6A18[0];
    if (n) do {
        Rec* r = n->v2d0;
        if (r) r->f14 = r->f14 & ~0x10000000;
        n = n->next;
    } while (n);
    n = lbl_803D6A18[0];
    if (n) do {
        Rec* r = n->v2d0;
        if (r && !(r->f14 & 0x10000000)) {
            fn_8029B3C8(self, n->h);
            r = n->v2d0;
            r->f14 = r->f14 | 0x10000000;
        }
        n = n->next;
    } while (n);
}
