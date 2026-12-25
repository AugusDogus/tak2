// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0xa8=0,a1+0xac=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0xa8=0,a1+0xac=0,a1+0x140=0x3a83126f,a1+0x148=0x3a83126f PPC_ARGS=f2=0.5
// ppcdiff-run: --sane PPC_POKE=a1+0xa8=0,a1+0xac=0,a1+0x140=0x447a0000,a1+0x148=0x447a0000,a1+0x24=0x3f800000,a1+0x158=0x3f800000 PPC_ARGS=f2=5.0
// ppcdiff-run: --sane PPC_POKE=a1+0xa8=0,a1+0xac=1,a1+0x1c8=0xbf800000
// ppcdiff-run: --sane PPC_POKE=a1+0xa8=1,a1+0xac=0,a1+0x1c8=0x3f800000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0xa8=1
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
// End contact of a wheel/slider (s) at height a, writing a contact record (hit) of kind 6 for side +0x1c8: the
// local contact point is (a mix of +0x198 / +0x1a4 / +0x18c, +0x158, the height reduced by the side reach and
// +0xa0, over +0x24). Without the +0xa8 / +0xac flags the point must lie within the ellipse +0x140 / +0x148
// widened by b, else 0 is returned. Otherwise the point is turned by the frame +0x168 (hit +0xc), the direction
// (+0x198, 0, height / +0x1b8 - +0x1ac) and the side are stored and 1 is returned.
extern "C" int fn_800ED140(Wheel* s, float a, float b, Hit* hit)
{
    hit->kind = 6;
    float d = a - s->side * (s->f28 + s->f150);
    if (!(s->side < 0.0f)) d -= s->fa0;
    else d += s->fa0;
    Vec3f& p = hit->local;
    p.x = (s->v198.x + s->v1a4.x) * s->v1b0.x - s->v18c.x * s->v1bc.x;
    p.y = s->f158;
    float r = p.y + b;
    p.z = d / s->radius;
    float x = p.x / s->f140;
    float z = p.z / s->f148;
    if (s->fa8 == 0 && s->fac == 0 && !(x * x + z * z <= r * r)) return 0;
    Vec3f& q = hit->local;
    hit->normal = s->rot * q;
    hit->pos.x = s->v198.x;
    hit->pos.y = 0.0f;
    hit->pos.z = q.z / s->v1b0.z - s->v1a4.z;
    hit->speed = s->side;
    return 1;
}
