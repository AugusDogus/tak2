// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_ARGS=f1=0.0,f2=0.0
// ppcdiff-run: --sane PPC_ARGS=f1=0.00005,f2=0.5
// ppcdiff-run: --sane PPC_ARGS=f1=0.5,f2=0.00005
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3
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
static inline float Fabs(float x) { return __builtin_fabs(x); }
// Rim contact of a wheel/slider (s) in the direction (a, b): nothing (0) for a zero direction. The direction is
// scaled onto the ellipse with half axes +0x144 / +0x14c, pushed out by the reach +0x158 + d, and written to the
// contact record: local point (+0x18; y = +0x158), the point turned by the frame +0x168 (+0xc) and the direction
// (+0: x / +0x1b0 - +0x1a4, 0, z / +0x1b8 - +0x1ac). Returns 1. The third float argument is unused.
extern "C" int fn_800ECCD0(Wheel* s, float a, float b, float unused, float d, Hit* hit)
{
    if (!(Fabs(a) > 0.0001f) && !(Fabs(b) > 0.0001f)) return 0;
    float t1 = b * s->f144;
    float t2 = a * s->f14c;
    float ab = s->f144 * s->f14c;
    float k = fn_8018CF54((ab * ab) / (t2 * t2 + t1 * t1));
    Vec3f& p = hit->local;
    p.x = a * k * (s->f158 + d);
    p.y = s->f158;
    p.z = b * k * (s->f158 + d);
    hit->normal = s->rot * p;
    hit->pos.Set(p.x / s->v1b0.x - s->v1a4.x, 0.0f, p.z / s->v1b0.z - s->v1a4.z);
    return 1;
}
