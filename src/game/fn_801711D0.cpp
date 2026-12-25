#include "port/types.h"
#include "math/vec.h"
// Cross product with cofactors, proved by fn_801B1D18, fn_801B5CF8, fn_801B05A4, fn_801B299C. Needs port/types.h, math/vec.h.
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
struct Rot {
    F32 m[9];
    Vec3f Right() const { return Vec3f(m[0], m[1], m[2]); }
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
struct Player { char pad0[0x40]; Rot rot; };
struct Ride {
    GP(Player) player;
    char pad4[0x954 - 4];
    S32 grounded;                        // +0x954
    char pad958[0xc1c - 0x958];
    Vec3f normal;                        // +0xc1c
};

// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000954=1
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000954=0
// Heading of a mover: with a surface normal set (+0x954, normal at +0xc1c) the side axis crossed with the normal,
// else the body's forward row.
extern "C" Vec3f fn_801711D0(Ride* s) {
    Vec3f a;
    Vec3f r;
    if (s->grounded) {
        a = s->player->rot.Right();
        r = Cross(a, s->normal);
    } else {
        r = s->player->rot.Fwd();
    }
    return r;
}
