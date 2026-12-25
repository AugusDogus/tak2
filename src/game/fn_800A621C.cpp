#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x250=0
// ppcdiff-run: --sane PPC_POKE=a1+0x250=1,a1+0x538=0
// ppcdiff-run: --sane PPC_POKE=a1+0x250=1,a1+0x538=3,0x803C5D1C=0x100,0x803C5D20=0xff00
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000250=1,0x92000538=2,0x92000524=0x92100000,0x92000528=0x92200000,0x92100000=0x100,0x92200000=0x200,0x803C5D1C=0x100,0x803C5D20=0xff00
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000250=1,0x92000538=1,0x92000524=0x92100000,0x920002a4=0x3f000000,0x92000510=0x3f000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000250=1,0x92000538=0xffffffff
// ppcdiff-plain: off the rider count +0x538 is random
#include "math/vec.h"
struct TypeId { U32 id, mask; };
struct Teeter;
extern "C" {
extern TypeId lbl_803C5D1C[];            // class id / mask (light rider)
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
int fn_801E3D9C(Teeter* o);
}
struct Rider { U32 type; char p4[0x34 - 4]; Vec3f pos; };
static inline bool IsA(Rider* o, TypeId& t) { return (o->type & t.mask) == t.id; }
static inline float X(const Vec3f& v) { return v.x; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
struct Teeter {
    char p0[0x34];
    Vec3f pos;
    char p40[0x70 - 0x40];
    Vec3f vel;           // 0x70
    char p7c[0x250 - 0x7c];
    S32 active;
    char p254[0x2a4 - 0x254];
    F32 heading;
    char p2a8[0x4f4 - 0x2a8];
    F32 inertia;
    char p4f8[0x510 - 0x4f8];
    F32 lastHeading;     // 0x510
    Vec3f normal;        // 0x514
    F32 offset;
    GP(Rider) riders[5]; // 0x524
    S32 count;           // 0x538
    F32 torque;          // 0x53c
    Vec3f lastVel;       // 0x540
};
// Balance step of a seesaw-like prop (s, only while active, +0x250): when its heading (+0x2a4) changed, the tilt
// plane is rebuilt (normal (-sin, 0, -cos) in +0x514, offset +0x520 through its position). Each rider (+0x524,
// count +0x538) adds weight * distance to the torque +0x53c and weight * distance^2 to the inertia (base +0x4f4),
// with weight 4 for riders of class lbl_803C5D1C and 10 otherwise; the torque is then scaled by -9.81 / inertia
// and the current tilt (+0x70, +0x78) is remembered in +0x540 / +0x548.
extern "C" void fn_800A621C(Teeter* s)
{
    if (!s->active) return;
    fn_801E3D9C(s);
    if (s->lastHeading != s->heading) {
        s->lastHeading = s->heading;
        s->normal.Set(-fn_8018D424(s->lastHeading), 0.0f, -fn_8018D25C(s->lastHeading));
        s->offset = -Dot(s->normal, s->pos);
    }
    float inertia = s->inertia;
    s->torque = 0.0f;
    for (int i = 0; i < s->count; i++) {
        float w = IsA(s->riders[i], lbl_803C5D1C[0]) ? 4.0f : 10.0f;
        float d = Dot(s->riders[i]->pos, s->normal) + s->offset;
        s->torque += w * d;
        inertia += w * d * d;
    }
    s->torque *= -9.81f / inertia;
    s->lastVel.x = X(s->vel);
    s->lastVel.z = Z(s->vel);
}
