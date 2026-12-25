// ppcdiff-plain: off without a contact both versions pass an unwritten stack vector (flag 0); the runs zero the stack
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0xc4=1,a1+0x44=0x01000000
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0xc4=1,a1+0x44=0x01000000 PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0xc4=1,a1+0x44=0
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0xc4=0,a1+0x44=0x01000000
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x22c=0
#include "port/types.h"
#include "math/vec.h"
struct Mat3 : Mtx33 {
    Vec3f operator*(const Vec3f& v) const {
        return Vec3f(v.x * m[0] + v.y * m[1] + v.z * m[2],
                     v.x * m[3] + v.y * m[4] + v.z * m[5],
                     v.x * m[6] + v.y * m[7] + v.z * m[8]);
    }
};
// Contact record of a wheel.
struct Hit {
    Vec3f pos;                           // +0x00
    Vec3f normal;                        // +0x0c
    Vec3f local;                         // +0x18
    F32 speed;                           // +0x24
    U8 kind;                             // +0x28
};
struct Wheel {
    char pad0[0x24]; F32 radius; F32 f28; F32 f2c; char pad30[0x40 - 0x30];
    F32 f40; U8 kind; char pad45[3]; GP(struct Body) body; char pad4c[0x58 - 0x4c];
    Mtx33 m58; Vec3f pos7c; Vec3f vel88; F32 speed; F32 angle; F32 hold; F32 fa0; char pada4[4];
    S32 fa8; S32 fac; Vec3f normalB0; GP(struct Surface) surface; char padc0[4]; S32 fc4; char padc8[0xd8 - 0xc8];
    Vec3f vd8; Vec3f ve4; Vec3f vf0; char padfc[0x114 - 0xfc]; Mtx33 m114; char pad138[0x140 - 0x138];
    F32 f140, f144, f148, f14c, f150, f154, f158; S32 driven; F32 torque; F32 drag;
    Mat3 rot;                            // +0x168
    Vec3f v18c; Vec3f v198; Vec3f v1a4; Vec3f v1b0; Vec3f v1bc; F32 side; char pad1cc[0x22c - 0x1cc]; GP(void) trail;
};
struct Body { char pad0[0x40]; Mtx33 rot; Vec3f vel; Vec3f spin; };
extern "C" void fn_802F5A18(void* trail, Vec3f* pos, Vec3f* vel, int on);
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline Vec3f Sub(Vec3f& v, const Vec3f& o) { Vec3f t = v - o; v = t; return t; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
// Update a wheel's skid trail (+0x22c) at the contact point +0xd8: with ground contact (+0xc4, flag 1 of byte
// +0x44) the trail gets the contact's slip velocity: the body's (+0x48) angular velocity (+0x70) crossed with the
// wheel arm (+0xf0), taken through the body matrix (+0x40), plus the body velocity (+0x64), minus its part along
// the contact normal (+0xe4); without contact the trail is just fed the point.
extern "C" void fn_800ED93C(Wheel* w)
{
    if (!w->trail) return;
    if (w->fc4 && (w->kind & 1)) {
        Body* b = w->body;
        PORT_TEMP(Vec3f, v)(b->vel + Cross(b->spin, w->vf0) * b->rot);
        Sub(v, w->ve4 * Dot(w->ve4, v));
        fn_802F5A18(w->trail, &w->vd8, &v, 1);
    } else {
        PORT_TEMP0(Vec3f, v);            // left unwritten, as in the original (flag 0)
        fn_802F5A18(w->trail, &w->vd8, &v, 0);
    }
}
