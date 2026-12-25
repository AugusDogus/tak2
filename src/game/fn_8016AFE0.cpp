#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Path { char pad[0x14]; VS2(a) virtual Vec3f Tangent(float t); virtual float Nearest(Vec3f p); };   // +0x18, +0x20
extern "C" {
extern const F32 lbl_80406F88;           // degrees to radians
void* GetPathMgr(void);                 // path manager
int fn_8026C1CC(void*, const char*);
Path* PathManager__FindPath(void*, const char*, int);
float cosf(float);                // cos
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float LenSq(const Vec3f& a) { return (a * a).Ref().Sum(); }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline bool SameSign(float a, float b)
{
    if (a == 0.0f || b == 0.0f) return true;
    if (a < 0.0f && b < 0.0f) return true;
    return a > 0.0f && b > 0.0f;
}
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
// Contact test of the board: +1 when the travel direction leaves the surface with normal nrm by more than the limit,
// else -1. The limit is 0 without the guide path, else cos 120 or cos 60 degrees depending on whether the normal
// points along or against the path's direction at pos. The vertical part of the velocity only counts when it has the
// same sign as the normal's.
extern "C" float fn_8016AFE0(const Vec3f* vel, const Vec3f* nrm, const Vec3f* pos)
{
    Vec3f v;
    float lim = 0.0f;
    Path* path = PathManager__FindPath(GetPathMgr(), "TheRightWay", fn_8026C1CC(GetPathMgr(), "TheRightWay"));
    if (path) {
        float t = path->Nearest(*pos);
        Vec3f dir = path->Tangent(t);
        if (Dot(*nrm, dir) >= 0.0f) lim = cosf(lbl_80406F88 * 120.0f);
        else lim = cosf(lbl_80406F88 * 60.0f);
    }
    v = *vel;
    if (!SameSign(vel->y, nrm->y)) SetY(v, 0.0f);
    if (LenSq(v) == 0.0f) v = *vel;
    NormFast(v);
    return Dot(v, *nrm) < lim ? -1.0f : 1.0f;
}
