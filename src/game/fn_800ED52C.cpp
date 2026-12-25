// ppcdiff: vfill=3 vstk=0
// ppcdiff_c: vsret=3
// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_POKE=a1+0xbc=0
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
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
struct Surface { VS6(a) virtual Vec3f Velocity(Vec3f* at); };
// Take a contact record (c: point +0, normal +0xc, depth +0x24, flags byte +0x28) into a wheel (w): the normal
// goes through the wheel's matrix +0x58 into +0xb0; the point goes through the transpose of +0x168, then through
// +0x114 plus the offset +0xd8 into +0x7c; the surface object's (+0xbc) velocity, if any, is kept in +0x88; depth
// and flags are copied to +0x94 and +0x44.
extern "C" void fn_800ED52C(Wheel* w, Hit* c)
{
    w->normalB0 = c->normal * w->m58;
    w->pos7c = w->rot * c->pos * w->m114 + w->vd8;
    if (w->surface) w->vel88 = w->surface->Velocity(&w->pos7c);
    w->speed = c->speed;
    w->kind = c->kind;
}
