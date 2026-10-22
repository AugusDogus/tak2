#include "port/types.h"
#include "math/vec.h"
struct N { GP(N) child; char pad[0x1c - 4]; Vec3f mn; Vec3f mx; };
extern "C" void fn_802595E4(N* n, Vec3f* mn, Vec3f* mx, int flag) {
    if (n->child) {
        fn_802595E4(n->child, mn, mx, flag);
        flag = 1;
    }
    if (flag) {
        float x = n->mn.x; if (mn->x < x) x = mn->x;
        float y = n->mn.y; if (mn->y < y) y = mn->y;
        float z = n->mn.z; if (mn->z < z) z = mn->z;
        Vec3f t(x, y, z);
        *mn = t;
        float x2 = n->mx.x; if (mx->x > x2) x2 = mx->x;
        float y2 = n->mx.y; if (mx->y > y2) y2 = mx->y;
        float z2 = n->mx.z; if (mx->z > z2) z2 = mx->z;
        Vec3f t2(x2, y2, z2);
        *mx = t2;
    }
}
