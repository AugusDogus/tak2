#include "port/types.h"
#include "game/vtab.h"
struct Q { U16 n; };
struct Obj { char a[0x2d0]; S32 v2d0; GP(Q) v2d4; };
struct R { char a[0x88]; S32 v88; };
extern "C" {
Obj* fn_8029ABE0(unsigned h);
int SceneNode__FindChild(int a, int b);
R* dblGetItem(Q* q, int i);
}
extern "C" int SceneMgr__IsInstanceInScene(int self, unsigned h)
{
    Obj* o = fn_8029ABE0(h);
    if (!o) return 0;
    int p = o->v2d0;
    if (!p) return 0;
    int r = SceneNode__FindChild(p, self);
    if (r) return r;
    Q* q = o->v2d4;
    if (q) {
        int i = 0;
        if (i < q->n) {
            do {
                r = SceneNode__FindChild(dblGetItem(q, i)->v88, self);
                if (r) return r;
                q = o->v2d4;
                i++;
            } while (i < q->n);
        }
    }
    return 0;
}
