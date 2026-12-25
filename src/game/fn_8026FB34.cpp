#include "port/types.h"
#include "math/vec.h"
inline float Min(float a, float b) { if (!(b >= a)) return b; return a; }
inline float Max(float a, float b) { if (!(b <= a)) return b; return a; }
inline Vec3f Min(const Vec3f& a, const Vec3f& b) { return Vec3f(Min(a.x, b.x), Min(a.y, b.y), Min(a.z, b.z)); }
inline Vec3f Max(const Vec3f& a, const Vec3f& b) { return Vec3f(Max(a.x, b.x), Max(a.y, b.y), Max(a.z, b.z)); }
struct Box {
    Vec3f mn, mx;
    void Add(const Vec3f& p)
    {
        mn = Min(p, mn).Ref(); mx = Max(p, mx).Ref();
    }
};
// Grows the box by n points.
extern "C" void fn_8026FB34(Box* b, Vec3f* p, int n)
{
    for (int i = 0; i < n; i++, p++) b->Add(*p);
}
