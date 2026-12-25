#include "math/plain_calls.h"
#include "port/types.h"
#include "math/vec.h"
struct TypeId { U32 value, mask; };
struct Obj { U32 id; char p4[0x30]; Vec3f pos; };
struct ObjList { GP(GP(Obj)) d; S32 n; GP(Obj)& operator[](int i) { return d[i]; } };
struct Player {
    char p0[0x34]; Vec3f pos; Mtx33 rot; Vec3f vel;
    char p70[0x36c - 0x70]; F32 yaw;
    char p370[0x6378 - 0x370]; ObjList near;
    char p6380[0x10]; U32 flags;
};
struct Swing {
    GP(Player) o; char p4[0x74];
    S32 path; GP(Obj) veh; char p80[4]; F32 boost;
};
struct Level { S32 f0, type; };
struct Game { char p0[0x3a0]; GP(Level) level; };
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
extern const F32 lbl_80406F70;           // pi / 2
extern F32 lbl_80406F88;                 // degrees to radians
extern GP(Game) gWorld;            // game globals
extern TypeId lbl_803C5D3C[];
int Camera__TryComputeHeadingBetweenXZPoints(Vec3f*, float, float, F32*);   // in a1=3 out a2=1   (heading in degrees from a point to (x, z))
void fn_8010F210(Player*, F32*, F32*);    // out a2=1 a3=1
float cosf(float);                // cos
float sinf(float);                // sin
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline bool IsType(const Obj* o, const TypeId* t) { return (o->id & t->mask) == t->value; }
static inline float Rad(float deg) { return lbl_80406F88 * deg; }
static inline void AddY(Vec3f& v, float y) { v.y += y; }
// Player state: jump off (vertical boost s+0x84) with a 5 unit horizontal push. With the target list enabled
// (pl+0x6390 bit 2) the push and the facing go to the first object of type lbl_803C5D3C (other than s+0x7c) within
// 60 degrees of the facing, added to the current velocity; in level 0x1c the player instead turns a quarter to the
// side given by fn_8010F210 and is pushed along x; otherwise straight ahead.
extern "C" void RopeLaunch(Swing* s)
{
    AddY(s->o->vel, s->boost);
    PORT_TEMP(Vec3f, pos)(s->o->pos);
    float yaw = WrapPi(s->o->yaw);
    if (s->o->flags & 2) {
        int n = s->o->near.n;
        for (int i = 0; i < n; i++) {
            Obj* o = s->o->near[i];
            if (!IsType(o, lbl_803C5D3C)) continue;
            if (s->veh == o) continue;
            Vec3f at = o->pos;
            PORT_TEMP0(F32, ang);
            Camera__TryComputeHeadingBetweenXZPoints(&pos, at.x, at.z, &ang);
            ang = ang * lbl_80406F88;
            float d = WrapPi(ang - yaw);
            if (__builtin_fabsf(d) < Rad(60.0f)) {
                s->o->yaw = ang;
                float z = s->o->vel.z;
                s->o->vel.z = cosf(ang) * 5.0f + z;
                float x = s->o->vel.x;
                s->o->vel.x = sinf(ang) * 5.0f + x;
                s->path = 0;
                return;
            }
        }
    }
    if (gWorld->level->type == 0x1c) {
        PORT_TEMP0(F32, side);
        PORT_TEMP0(F32, other);
        fn_8010F210(s->o, &side, &other);
        if (!(side >= 0.0f)) side = -1.0f;
        else side = 1.0f;
        s->o->yaw -= side * lbl_80406F70;
        s->o->vel.z = 0.0f;
        s->o->vel.x = -side * 5.0f;
    } else {
        s->o->vel.z = cosf(yaw) * 5.0f;
        s->o->vel.x = sinf(yaw) * 5.0f;
    }
    s->path = 0;
}
