#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
struct Box { Vec3f lo, hi; };
struct Node {
    GP(void) mesh;
    char pad[0x1c - 4];
    Box box;
    char pad2[0x17c - 0x34];
    GP(Node) next;
};
struct Owner { GP(Node) first; };
extern "C" void fn_802595E4(void*, Vec3f*, Vec3f*, int);
static inline float Min(float a, float b) { if (a < b) return a; return b; }
static inline float Max(float a, float b) { if (a > b) return a; return b; }

static inline Vec3f Min(const Vec3f& a, const Vec3f& b) { return Vec3f(Min(a.x, b.x), Min(a.y, b.y), Min(a.z, b.z)); }
static inline Vec3f Max(const Vec3f& a, const Vec3f& b) { return Vec3f(Max(a.x, b.x), Max(a.y, b.y), Max(a.z, b.z)); }
// Grows the box by one node, or starts it when `grow` is 0.
static inline void Add(Node* n, Vec3f* lo, Vec3f* hi, int grow)
{
    if (n->mesh) {
        fn_802595E4(n->mesh, lo, hi, grow);
        grow = 1;
    }
    if (grow) {
        *lo = Min(*lo, n->box.lo);
        *hi = Max(*hi, n->box.hi);
    } else {
        *lo = n->box.lo;
        *hi = n->box.hi;
    }
}
extern "C" void fn_80239E6C(Owner* o, Vec3f* lo, Vec3f* hi, int grow)
{
    Node* n = o->first;
    if (!n) return;
    Add(n, lo, hi, grow);
    for (n = o->first->next; n; n = n->next) Add(n, lo, hi, 1);
}
