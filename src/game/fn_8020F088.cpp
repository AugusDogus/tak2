#include "port/types.h"
#include "math/vec.h"
struct M33 {
    F32 m[9];
    void Set(float a, float b, float c, float d, float e, float f, float g, float h, float i) {
        m[0] = a; m[1] = b; m[2] = c; m[3] = d; m[4] = e; m[5] = f; m[6] = g; m[7] = h; m[8] = i;
    }
};
struct M44 { F32 m[16]; };
extern "C" int fn_8020DA38(M33* m, int a, int b, int c, int d, int e, int f, int g);
// Splits the 4x4 matrix into a 3x3 rotation and a translation (written to pos), then forwards the rest.
extern "C" int fn_8020F088(const M44* m, int a, Vec3f* pos, int b, int c, int d, int e, int f, int g)
{
    PORT_TEMP0(M33, r);   // handed to guest code
    r.Set(m->m[0], m->m[1], m->m[2], m->m[4], m->m[5], m->m[6], m->m[8], m->m[9], m->m[10]);
    pos->Set(m->m[12], m->m[13], m->m[14]);
    return fn_8020DA38(&r, a, b, c, d, e, f, g);
}
