#include "port/types.h"
#include "game/vtab.h"
struct Rec { char a[0x14]; U32 f14; };
struct Obj { char a[0x2d4]; S32 v2d4; };
struct N { GP(N) next; S32 h; char b[0x2c8]; GP(Rec) v2d0; };
extern "C" {
extern GP(N) lbl_803D6A18[];
Obj* fn_8029ABE0(unsigned h);
int SceneMgr__FindSceneOfInstance(int self, unsigned h);
void SceneMgr__DetachInstance(int self, unsigned h);
int fn_8029AEA0(int self, unsigned h, int z);
}
extern "C" void SceneMgr__ReattachInstance(int self, unsigned h)
{
    if (h) {
        Obj* o = fn_8029ABE0(h);
        if (!o) return;
        if (!o->v2d4) return;
        if (!SceneMgr__FindSceneOfInstance(self, h)) return;
        SceneMgr__DetachInstance(self, h);
        fn_8029AEA0(self, h, 0);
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
            SceneMgr__ReattachInstance(self, n->h);
            r = n->v2d0;
            r->f14 = r->f14 | 0x10000000;
        }
        n = n->next;
    } while (n);
}
