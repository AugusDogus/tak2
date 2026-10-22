#include "port/types.h"
#include "math/vec.h"
#include "game/cross.h"
#define F(T, p, off) PORT_F(T, p, off)
// Orientation matrix of the body (owner +0, rows at +0x40): row k as a vector.
struct Rot {
    F32 m[9];
    Vec3f Row(int k) const { return Vec3f(m[k * 3], m[k * 3 + 1], m[k * 3 + 2]); }
};
static inline Vec3f CrossT(const Vec3f& a, const Vec3f& b) { Vec3f c = Cross(a, b); return c; }
#define ROT(o) ((Rot*)(F(GP(char), o, 0) + 0x40))

// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000954=1
// ppcdiff-run: PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000954=0
// Heading of a mover: with a surface normal set (+0x954, normal at +0xc1c) the side axis crossed with the normal,
// else the body's forward row.
extern "C" Vec3f fn_801711D0(char* o) {
    Vec3f a;
    Vec3f r;
    if (F(S32, o, 0x954)) {
        a = ROT(o)->Row(0);
        r = CrossT(a, F(Vec3f, o, 0xc1c));
    } else {
        r = ROT(o)->Row(2);
    }
    return r;
}
