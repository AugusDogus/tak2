// ppcdiff-run: --sane PPC_RET=fn_800ECCD0=0
// ppcdiff-run: --sane PPC_RET=fn_800ECCD0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_800ECCD0=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_RET=fn_800ECCD0=0 PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_RET=fn_800ECCD0=1
// ppcdiff-run: --sane PPC_RETSEQ=fn_800ECCD0=0/1
// ppcdiff-run: --sane PPC_RET=fn_800ECCD0=0 PPC_POKE=a1+0x40=0x40000000,a1+0x94=0x41200000,a1+0x24=0x3f800000
// ppcdiff-run: --sane PPC_RET=fn_800ECCD0=0 PPC_POKE=a1+0x40=0x40000000,a1+0x94=0xc1200000,a1+0x24=0x3f800000
// ppcdiff-run: --sane PPC_RET=fn_800ECCD0=0 PPC_POKE=a1+0x40=0x40000000,a1+0x94=0x3f800000,a1+0x24=0x3f800000
// ppcdiff-run: --sane PPC_RET=fn_800ECCD0=0 PPC_POKE=a1+0x40=0xc0000000,a1+0x94=0x41200000,a1+0x24=0x3f800000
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
extern "C" int fn_800ECCD0(Wheel* s, float a, float b, float unused, float d, Hit* hit);
// Side contact test of a wheel/slider (s) writing a contact record (hit): kind 7, side sign +0x94. First the test
// runs at the side offset (side * +0x24, limited to +-(+0x40) when that is positive) minus +0x194; if that misses, at
// the height `a` reduced by the side reach and +0xa0; if both miss, a default contact is built (normal from the
// frame +0x168 scaled by +0x158, direction -(+0x1a4, 0, +0x1ac), flag 0x10) and 0 is returned. On a hit 1 is
// returned and the contact height +0x160 is `a` minus the hit depth. +0x15c and +0x164 are set either way.
extern "C" int fn_800ED2E0(Wheel* s, Hit* hit, float a, float b)
{
    hit->kind = 7;
    hit->speed = s->speed;
    float x = -s->v18c.x;
    float t = s->speed * s->radius;
    if (!(s->f40 < 0.0f)) {
        if (!(t <= s->f40)) t = s->f40;
        else if (!(t >= -s->f40)) t = -s->f40;
    }
    if (!fn_800ECCD0(s, x, t - s->v18c.z, 0.0f, b, hit)) {
        float d = a - s->speed * (s->f28 + s->f150);
        if (!(s->speed < 0.0f)) d -= s->fa0;
        else d += s->fa0;
        Vec3f& c = s->v1a4;
        if (!fn_800ECCD0(s, (s->v198.x + c.x) * s->v1b0.x - s->v18c.x * s->v1bc.x, d / s->radius, 0.0f, b, hit)) {
            Vec3f& p = hit->local;
            p.x = 0.0f;
            p.y = s->f158;
            p.z = 0.0f;
            hit->normal = s->rot * p;
            hit->pos.Set(-c.x, 0.0f, -c.z);
            hit->kind |= 0x10;
            s->driven = 1;
            s->torque = a;
            s->drag = s->f28 + s->f150;
            return 0;
        }
    }
    s->driven = 1;
    s->torque = a - hit->local.z * s->radius;
    s->drag = s->f28 + s->f150;
    return 1;
}
