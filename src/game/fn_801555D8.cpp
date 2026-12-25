// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0x3f800000,0x92100838=0x40000000,0x92100834=0 PPC_RET=fn_8012A244=0x92100000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0xbf800000,0x92100838=0,0x92100834=0 PPC_RET=fn_8012A244=0x92100000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0,0x92100838=0,0x92100834=0x40400000 PPC_RET=fn_8012A244=0x92100000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0x3f800000,0x92100838=0x40000000,0x92100834=0 PPC_RET=fn_8012A244=0x92100000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0x3f800000,0x92100838=0,0x92100834=0x40400000 PPC_RET=fn_8012A244=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0,0x92100838=0,0x92100834=0 PPC_RET=fn_8012A244=0x92100000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0xbf800000,0x92100838=0,0x92100834=0x40400000 PPC_RET=fn_8012A244=0
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0x3f800000,0x92100838=0,0x92100834=0x40400000 PPC_RET=fn_8012A244=0x92100000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0x3f800000,0x92100838=0,0x92100834=0 PPC_RET=fn_8012A244=0x92100000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0xbf800000,0x92100838=0,0x92100834=0 PPC_RET=fn_8012A244=0x92100000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0x3f800000,0x92100838=0,0x92100834=0 PPC_RET=fn_8012A244=0
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0,0x92100838=0x40000000,0x92100834=0x40400000 PPC_RET=fn_8012A244=0x92100000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0xbf800000,0x92100838=0,0x92100834=0x40400000 PPC_RET=fn_8012A244=0x92100000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0,0x92100838=0,0x92100834=0 PPC_RET=fn_8012A244=0
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0x3f800000,0x92100838=0,0x92100834=0 PPC_RET=fn_8012A244=0x92100000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0,0x92100838=0x40000000,0x92100834=0 PPC_RET=fn_8012A244=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0,0x92100838=0x40000000,0x92100834=0x40400000 PPC_RET=fn_8012A244=0x92100000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0x3f800000,0x92100838=0x40000000,0x92100834=0 PPC_RET=fn_8012A244=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0x3f800000,0x92100838=0x40000000,0x92100834=0x40400000 PPC_RET=fn_8012A244=0x92100000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0,0x92100838=0,0x92100834=0x40400000 PPC_RET=fn_8012A244=0
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Entity {
    char p0[0x30];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS3(h)
    virtual void SeatPos(Vec3f* out);
    virtual void SeatRot(Mtx33* out);
};
struct Actor : Entity {
    Vec3f pos;                           // +0x34
    Mtx33 rot;                           // +0x40
    Vec3f vel;                           // +0x64
    Vec3f spin;                          // +0x70
    char p7c[0x2f0];
    F32 yaw;                             // +0x36c
    char p370[0x4c0];
    Vec3f travel;                        // +0x830: mount: direction of travel
    Vec3f rideVel;                       // +0x83c: mount: velocity
    char p848[0x34];
    F32 heading;                         // +0x87c: mount: heading in degrees
};
struct Ride {
    GP(Actor) pl;
    char p4[0xec];
    GP(char) handle;                     // +0xf0
};
extern "C" {
extern F32 lbl_80406F68, lbl_80406F88;   // pi, pi / 180
Actor* fn_8012A244(char*);               // the mount of a ride handle
float fn_8018C24C(float, float);         // atan2
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
static inline float Z(const Vec3f& v) { return v.z; }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Unit(const Vec3f& a)
{
    Vec3f v = a;
    float l = Self(v).Length();
    Self(v) *= 1.0f / l;
    return v;
}
// Start of riding a mount (s; *s = player, ride handle s+0xf0): sibling of the per-frame update fn_80155AFC. The
// player takes the seat position and orientation, the mount's +0x83c vector as velocity, its +0x70 vector, and the
// heading of the mount's direction of travel (+0x830) or, without horizontal speed, the mount's own heading.
extern "C" void fn_801555D8(Ride* s)
{
    if (fn_8012A244(s->handle)) {
        fn_8012A244(s->handle)->SeatPos(&s->pl->pos);
        fn_8012A244(s->handle)->SeatRot(&s->pl->rot);
        Actor* p = s->pl;
        p->vel = fn_8012A244(s->handle)->rideVel;
        Actor* q = s->pl;
        q->spin = fn_8012A244(s->handle)->spin;
        Vec3f v = fn_8012A244(s->handle)->travel;
        if (v.x != 0.0f || Z(v) != 0.0f) {
            v = Unit(v);
            s->pl->yaw = Atan2(v.x, Z(v));
        } else {
            s->pl->yaw = fn_8012A244(s->handle)->heading * lbl_80406F88;
        }
    }
}
