#include "port/types.h"
#include "math/vec.h"
struct Mtx44 { F32 m[16]; };
struct O { char pad[0x108]; GP(Vec3f) c; char pad2[0x14c - 0x10c]; F32 r; };
extern "C" float lbl_8038A17C[];
extern "C" int fn_802E8890(void* unused, Mtx44* M, O* o, F32* out) {
    if (o->r == lbl_8038A17C[0]) {
        *out = lbl_8038A17C[0];
        return 1;
    }
    Vec3f* c = o->c;
    Vec3f p(c->x * M->m[0] + c->y * M->m[4] + c->z * M->m[8] + M->m[12],
            c->x * M->m[1] + c->y * M->m[5] + c->z * M->m[9] + M->m[13],
            c->x * M->m[2] + c->y * M->m[6] + c->z * M->m[10] + M->m[14]);
    float d = (p * p).Ref().Sum();
    *out = d;
    return d < o->r;
}
