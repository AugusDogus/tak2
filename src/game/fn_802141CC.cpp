#include "port/types.h"
extern "C" { void fn_802140F8(void* a, void* b, void* c, int u, void* d); extern const F32 lbl_8037EFE4[]; extern const F32 lbl_8037EFE8[]; }
struct V { F32 x, y, z; };
extern "C" void fn_802141CC(V* a, V* b, V* c, int u, F32* o) {
    V t;
    fn_802140F8(a, b, c, u, &t);
    float zero = lbl_8037EFE4[0];
    float one = lbl_8037EFE8[0];
    o[0] = a->x;
    o[15] = one;
    o[1] = b->x;
    o[2] = c->x;
    o[4] = a->y;
    o[5] = b->y;
    o[6] = c->y;
    o[8] = a->z;
    o[9] = b->z;
    o[10] = c->z;
    o[11] = zero;
    o[12] = t.x;
    o[13] = t.y;
    o[14] = t.z;
    o[3] = zero;
    o[7] = zero;
}
