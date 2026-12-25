#include "port/types.h"
#include "game/box.h"

struct Obj { char pad[0x38]; GP(Box) box; char pad2[0x84 - 0x3c]; S32 flags; };
struct List { U16 count; };
struct World { char pad[0x2d4]; GP(List) list; };
extern "C" {
World* SceneMgr__FindSceneByType(int x);
int fn_8029D254(World* s);   // takes the previous call's result, left in r3 (protoscan LEFTOVER, 2026-10-07)
Obj* dblGetItem(List* l, int i);
int fn_8029B7F4(Vec3f* pt) {
    World* w = SceneMgr__FindSceneByType(0);
    if (!fn_8029D254(w)) return 1;
    for (int i = 0; i < w->list->count - 1; i++) {
        Obj* o = dblGetItem(w->list, i);
        if (o->flags & 4) continue;
        Box* b = o->box;
        Vec3f l;
        Vec3f d(pt->x - b->origin->x, pt->y - b->origin->y, pt->z - b->origin->z);
        float lx = d.x * b->rot->m[0] + d.y * b->rot->m[1] + d.z * b->rot->m[2];
        float ly = d.x * b->rot->m[3] + d.y * b->rot->m[4] + d.z * b->rot->m[5];
        float lz = d.x * b->rot->m[6] + d.y * b->rot->m[7] + d.z * b->rot->m[8];
        l.x = lx; l.y = ly; l.z = lz;
        if (b->Contains(l)) return 0;
    }
    return 1;
}
}
