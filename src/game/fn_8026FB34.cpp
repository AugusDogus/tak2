#include "port/types.h"
#include "math/vec.h"
struct Box { Vec3f mn, mx; };
extern "C" void fn_8026FB34(Box* a, Vec3f* p, int n) {
    for (int i = 0; i < n; i++) {
        float x = p->x; if (a->mn.x < x) x = a->mn.x;
        float y = p->y; if (a->mn.y < y) y = a->mn.y;
        float z = p->z; if (a->mn.z < z) z = a->mn.z;
        Vec3f t(x, y, z);
        a->mn = t;
        float x2 = p->x; if (a->mx.x > x2) x2 = a->mx.x;
        float y2 = p->y; if (a->mx.y > y2) y2 = a->mx.y;
        float z2 = p->z; if (a->mx.z > z2) z2 = a->mx.z;
        Vec3f t2(x2, y2, z2);
        a->mx = t2;
        p++;
    }
}
