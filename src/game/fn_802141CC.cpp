#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_802140F8(Vec3f* a, Vec3f* b, Vec3f* c, int u, Vec3f* d);
struct M44 {
    F32 m[16];
    void Set(float a, float b, float c, float d, float e, float f, float g, float h,
             float i, float j, float k, float l, float n, float o, float p, float q) {
        m[0] = a; m[1] = b; m[2] = c; m[3] = d;
        m[4] = e; m[5] = f; m[6] = g; m[7] = h;
        m[8] = i; m[9] = j; m[10] = k; m[11] = l;
        m[12] = n; m[13] = o; m[14] = p; m[15] = q;
    }
};
// Builds the 4x4 with the three axes in the columns and the position in the last row.
extern "C" void fn_802141CC(Vec3f* a, Vec3f* b, Vec3f* c, int u, M44* o) {
    Vec3f t;
    fn_802140F8(a, b, c, u, &t);
    const Vec3f& p = t;
    o->Set(a->x, b->x, c->x, 0.0f, a->y, b->y, c->y, 0.0f, a->z, b->z, c->z, 0.0f, p.x, p.y, p.z, 1.0f);
}
