#include "port/types.h"
extern "C" int fn_802E3E90(void* o, int a, int p, int q, int r, int z);
struct T { char pad[0x24]; S32 c24; char pad2[4]; S32 c2c; };
struct O { char pad[0x94]; S32 c94; char pad2[0x14]; GP(T) pac; };
extern "C" int WaterMesh__IsPointInCell(O* o, int a, int x, int y, int z) {
    int v[4];
    int s = o->c94;
    int t0 = x + y * s;
    int t1 = x + (y + 1) * s;
    T* t = o->pac;
    v[0] = t->c2c + t0 * t->c24;
    v[1] = o->pac->c2c + (t0 + 1) * o->pac->c24;
    v[2] = o->pac->c2c + t1 * o->pac->c24;
    v[3] = o->pac->c2c + (t1 + 1) * o->pac->c24;
    int r = 0;
    if (fn_802E3E90(o, a, v[0], v[1], v[2], z) || fn_802E3E90(o, a, v[1], v[2], v[3], z)) r = 1;
    return r;
}
