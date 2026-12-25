#include "port/types.h"
#include "game/vtab.h"
struct Obj { char a[0x2d0]; S32 v2d0; };
struct N { GP(N) next; S32 h; };
extern "C" {
extern GP(N) lbl_803D6A18[];
Obj* fn_8029ABE0(unsigned h);
int SceneMgr__IsInstanceInScene(int self, unsigned h);
}
extern "C" int SceneMgr__FindSceneOfInstance(int self, unsigned h)
{
    if (h) {
        Obj* o = fn_8029ABE0(h);
        if (!o) return 0;
        if (!o->v2d0) return 0;
        return SceneMgr__IsInstanceInScene(self, h) != 0;
    }
    N* n = lbl_803D6A18[0];
    if (n) do {
        if (SceneMgr__FindSceneOfInstance(self, n->h) == 1) return 1;
        n = n->next;
    } while (n);
    return 0;
}
