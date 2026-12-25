#include "port/types.h"
#include "math/vec.h"
struct N { GP(N) child; char pad[0x1c - 4]; Vec3f mn; Vec3f mx; };
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
static inline Vec3f Min(const Vec3f& a, const Vec3f& b) { return Vec3f(Min(a.x, b.x), Min(a.y, b.y), Min(a.z, b.z)); }
static inline Vec3f Max(const Vec3f& a, const Vec3f& b) { return Vec3f(Max(a.x, b.x), Max(a.y, b.y), Max(a.z, b.z)); }
extern "C" void fn_802595E4(N* n, Vec3f* mn, Vec3f* mx, int flag) {
    if (n->child) {
        fn_802595E4(n->child, mn, mx, flag);
        flag = 1;
    }
    if (flag) {
        *mn = Min(*mn, n->mn);
        *mx = Max(*mx, n->mx);
    } else {
        *mn = n->mn;
        *mx = n->mx;
    }
}
