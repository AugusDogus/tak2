#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_8037FEF0[];
extern char lbl_80344EA0[];
int fn_8021912C(void* o);
}
struct Rect { F32 x0, z0, x1, z1; };
struct Box {
    S32 kind;
    Vec3f lo, hi;
    Box() { kind = 3; }
};
struct Node {
    S32 pool;
    S32 f4, f8, fc;
    GP(char) vt;
    Node() { pool = 0; vt = lbl_80344EA0; }
    ~Node() { vt = lbl_80344EA0; }
};
struct Test : Node {
    S32 kind;
    Test(int k) { kind = k; }
};
struct Pair : Test {
    GP(Box) a;
    GP(void) b;
    S32 flags;
    S32 hit;
    Pair(Box* x, void* y) : Test(6) { vt = lbl_8037FEF0; a = x; b = y; flags = 0; }
};
extern "C" int fn_802C42DC(char* o, Rect* p)
{
    Box box;
    // Box over the rectangle p that is unbounded in height.
    Vec3f& l = box.lo;
    l.x = p->x0;
    l.y = -10000.0f;
    l.z = p->z0;
    float x = p->x1, z = p->z1;
    Vec3f& h = box.hi;
    h.x = x;
    h.y = 10000.0f;
    h.z = z;
    Pair t(&box, o + 8);
    return fn_8021912C(&t);
}
