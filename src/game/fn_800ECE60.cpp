// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=f1=1000.0
// ppcdiff-run: --sane PPC_ARGS=f1=-1000.0 PPC_FEWVALS=2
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
// Rim contact candidate of a wheel (w) written into a contact record (hit, kind 4): the offset between the scaled
// wheel point ((+0x198 + +0x1a4) * +0x1b0) and the scaled hub (+0x18c * +0x1bc) goes to hit+0x18, its height
// replaced by the wheel's +0x154. If that offset, divided by the half axes +0x140 / +0x148, lies outside the
// circle of radius +0x154 + margin, 0 is returned. Otherwise the side range (z * +0x24 -+ +0x9c) is written to
// outA / outB, the record gets the wheel point (+0), depth 0 (+0x24) and the offset taken through the transpose
// of +0x168 (+0xc), and 1 is returned.
extern "C" int fn_800ECE60(Wheel* w, F32* lo, F32* hi, Hit* hit, float margin)
{
    hit->kind = 4;
    Vec3f& p = hit->local;
    p = (w->v198 + w->v1a4) * w->v1b0 - w->v18c * w->v1bc;
    p.y = w->f154;
    float r = p.y + margin;
    float x = p.x / w->f140;
    float z = p.z / w->f148;
    if (x * x + z * z > r * r) return 0;
    *lo = p.z * w->radius;
    *hi = *lo + w->hold;
    *lo = *lo - w->hold;
    hit->pos = w->v198;
    hit->speed = 0.0f;
    hit->normal = w->rot * p;
    return 1;
}
