#include "math/vec.h"
struct A { char pad[0x10]; Vec3f v10; char padx[4]; Mtx33* m; Vec3f* c; };
struct X { char pad[0x178]; float f178; };
extern "C" void fn_8024E238(X* x, A* a, Vec3f* p, Vec3f* o1, Vec3f* o2, float t) {
    Vec3f d = *p - *a->c;
    float* m = a->m->m;
    Vec3f v(d.x * m[0] + d.y * m[1] + d.z * m[2], d.x * m[3] + d.y * m[4] + d.z * m[5], d.x * m[6] + d.y * m[7] + d.z * m[8]);
    *o1 = v;
    Vec3f e = a->v10 * x->f178;
    *o2 = e;
    float k = x->f178 * t;
    Vec3f w(o2->x + k, o2->y + k, o2->z + k);
    *o2 = w;
    Vec3f c = w;
}
