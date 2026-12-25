#include "port/types.h"
#include "math/vec.h"
struct Mtx44 {
    F32 m[16];
};
inline Vec3f operator*(const Vec3f& v, const Mtx44& M) { return Vec3f(v.x * M.m[0] + v.y * M.m[4] + v.z * M.m[8] + M.m[12], v.x * M.m[1] + v.y * M.m[5] + v.z * M.m[9] + M.m[13], v.x * M.m[2] + v.y * M.m[6] + v.z * M.m[10] + M.m[14]); }
inline Vec3f Rotate(const Vec3f& v, const Mtx44& M) { return Vec3f(v.x * M.m[0] + v.y * M.m[4] + v.z * M.m[8], v.x * M.m[1] + v.y * M.m[5] + v.z * M.m[9], v.x * M.m[2] + v.y * M.m[6] + v.z * M.m[10]); }
inline void Set(Vec2f& v, float x, float y) { v.x = x; v.y = y; }
inline void Set(Vec2f& v, const Vec3f& r) { float x = r.x, y = r.z; v.x = x; v.y = y; }
struct Wave { Vec2f pos, vel; F32 life, amp;
};
struct Waves {
    char p0[0x164]; Vec2f size; char p16c[0x1fc - 0x16c];
    Mtx44 inv;
    char p23c[0x294 - 0x23c];
    GP(Wave) arr;
    S32 cur;
    S32 n;
    F32 radiusSq;
    char p2a4[4]; F32 ampScale; char p2ac[0x2c4 - 0x2ac];
    F32 speed;
    S32 active;
    const Mtx44& Inv() const { return inv; }
};
extern "C" void fn_802FFC48(Waves* o, const Vec3f& p, const Vec3f& v, float amp)
{
    Vec3f a = p * o->Inv();
    Vec3f b = Rotate(v, o->Inv());
    Set(o->arr[o->cur].pos, a);
    Set(o->arr[o->cur].vel, b.x * o->size.x, b.z * o->size.y);
    o->arr[o->cur].life = 1.0f;
    o->arr[o->cur].amp = amp * o->ampScale;
    if (++o->cur == o->n) o->cur = 0;
    o->active = 1;
}
