#include "port/types.h"
#include "math/vec.h"
static inline float Swap(float v)
{
    float r;
    char* s = (char*)&v;
    char* d = (char*)&r;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    return r;
}
static inline float Abs(float v) { return __builtin_fabsf(v); }
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void Swap(Vec3f& v)
{
    v.x = Swap(v.x);
    v.y = Swap(v.y);
    v.z = Swap(v.z);
}
struct Box { Vec3f lo, hi; };
struct Node {
    char pad0[0x80];
    GP(Node) child;                      // stored as an index
    GP(Node) next;                       // stored as an index
    char pad88[0xc0 - 0x88];
    S32 xc0;
    GP(Node) parent;
    U8 id;
    char padc9[7];
    Box box;
    char pade8[8];
};
// Fix up a node of a loaded model hierarchy: links it to its parent, swaps the bounding box when its values
// only make sense in the other byte order, and turns the child and sibling indices into pointers.
extern "C" void fn_802829CC(Node* base, Node* n, Node* parent, int arg, U32* mask)
{
    if (n->id <= 0x1f) *mask |= 1 << n->id;
    n->parent = parent;
    n->xc0 = 0;
    int bad = 0;
    if (Abs(X(n->box.hi)) > 10000.0f || Abs(Y(n->box.hi)) > 10000.0f || Abs(Z(n->box.hi)) > 10000.0f ||
        Abs(X(n->box.lo)) > 10000.0f || Abs(Y(n->box.lo)) > 10000.0f || Abs(Z(n->box.lo)) > 10000.0f)
        bad = 1;
    if (!(Abs(X(n->box.hi)) >= 0.01f) && !(Abs(Y(n->box.hi)) >= 0.01f) && !(Abs(Z(n->box.hi)) >= 0.01f) &&
        !(Abs(X(n->box.lo)) >= 0.01f) && !(Abs(Y(n->box.lo)) >= 0.01f) && !(Abs(Z(n->box.lo)) >= 0.01f))
        bad = 1;
    if (X(n->box.hi) == -3.39e38f && Y(n->box.hi) == -3.39e38f && Z(n->box.hi) == -3.39e38f &&
        X(n->box.lo) == 3.39e38f && Y(n->box.lo) == 3.39e38f && Z(n->box.lo) == 3.39e38f)
        bad = 0;
    if (bad) {
        Box b = n->box;
        Swap(b.lo);
        Vec3f& hi = b.hi;
        Swap(hi);
        if (!(Abs(X(b.hi)) >= 10000.0f) && !(Abs(Y(b.hi)) >= 10000.0f) && !(Abs(Z(b.hi)) >= 10000.0f) &&
            !(Abs(X(b.lo)) >= 10000.0f) && !(Abs(Y(b.lo)) >= 10000.0f) && !(Abs(Z(b.lo)) >= 10000.0f))
            n->box = b;
        if (X(b.hi) == -3.39e38f && Y(b.hi) == -3.39e38f && Z(b.hi) == -3.39e38f &&
            X(b.lo) == 3.39e38f && Y(b.lo) == 3.39e38f && Z(b.lo) == 3.39e38f)
            n->box = b;
    }
    if (n->child) {
        n->child = base + (int)PORT_ADDR(n->child);
        fn_802829CC(base, n->child, n, arg, mask);
    }
    if (n->next) {
        n->next = base + (int)PORT_ADDR(n->next);
        fn_802829CC(base, n->next, parent, arg, mask);
    }
}
