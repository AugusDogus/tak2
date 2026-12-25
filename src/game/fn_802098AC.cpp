#include "port/types.h"
#include "math/vec.h"
struct TypeId { U32 value, mask; };
struct M33 {
    F32 m[9];
    M33& operator=(const M33& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
static inline Vec3f MulCol(const M33& r, const Vec3f& v)
{
    return Vec3f(v.x * r.m[0] + v.y * r.m[1] + v.z * r.m[2],
                 v.x * r.m[3] + v.y * r.m[4] + v.z * r.m[5],
                 v.x * r.m[6] + v.y * r.m[7] + v.z * r.m[8]);
}
struct Model { char p0[0x8c]; F32 scale; };
struct O {
    U32 type;
    char p4[0x34 - 4];
    Vec3f pos;          // 0x34
    M33 rot;            // 0x40
    char p64[0x74 - 0x64];
    F32 yaw;            // 0x74
    char p78[0x80 - 0x78];
    GP(Model) model;    // 0x80
    char p84[0x250 - 0x84];
    S32 f250;
    char p254[0x2a0 - 0x254];
    Vec3f ang;          // 0x2a0
    char p2ac[0x2b8 - 0x2ac];
    Vec3f f2b8, scale;  // 0x2b8, 0x2c4
    char p2d0[0x2f4 - 0x2d0];
    Vec3f f2f4;         // 0x2f4
    char p300[0x314 - 0x300];
    M33 oldRot;         // 0x314
    Vec3f oldAng, old2b8, oldScale, old2f4;     // 0x338
    F32 oldSize;        // 0x368
    char p36c[0x3a4 - 0x36c];
    GP(O) carrier;      // 0x3a4
    Vec3f local;        // 0x3a8
    F32 carrierYaw;     // 0x3b4
    const Vec3f& Pos() const { return pos; }
};
extern "C" TypeId kClass_Simple[];
static inline bool IsType(O* o, TypeId* t) { return (o->type & t->mask) == t->value; }
// Remembers the current transform, and the place on the carrier.
extern "C" void fn_802098AC(O* o)
{
    if (o->f250) {
        o->oldRot = o->rot;
        o->oldAng = o->ang;
        o->old2b8 = o->f2b8;
        o->oldScale = o->scale;
        o->old2f4 = o->f2f4;
        o->oldSize = o->model->scale;
        if (o->carrier) {
            o->local = MulCol(o->carrier->rot, o->pos - o->carrier->Pos());
            o->carrierYaw = IsType(o->carrier, kClass_Simple) ? o->carrier->ang.y : o->carrier->yaw;
        }
    }
}
