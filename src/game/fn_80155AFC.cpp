// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0xbf800000,0x92100838=0x40000000,0x92100834=0,0x92100894=1,0x9240021c=0 PPC_RET=fn_8012A244=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0,0x92100838=0,0x92100834=0x40400000,0x92100894=0,0x9240021c=0 PPC_RET=fn_8012A244=0
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0x3f800000,0x92100838=0,0x92100834=0,0x92100894=0,0x9240021c=0x3f800000 PPC_RET=fn_8012A244=0x92100000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0xbf800000,0x92100838=0,0x92100834=0x40400000,0x92100894=0,0x9240021c=0x3f800000 PPC_RET=fn_8012A244=0
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0x3f800000,0x92100838=0,0x92100834=0,0x92100894=0,0x9240021c=0 PPC_RET=fn_8012A244=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0x3f800000,0x92100838=0,0x92100834=0x40400000,0x92100894=0,0x9240021c=0 PPC_RET=fn_8012A244=0x92100000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0x3f800000,0x92100838=0,0x92100834=0,0x92100894=0,0x9240021c=0x3f800000 PPC_RET=fn_8012A244=0x92100000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0xbf800000,0x92100838=0x40000000,0x92100834=0x40400000,0x92100894=1,0x9240021c=0x3f800000 PPC_RET=fn_8012A244=0
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0,0x92100838=0,0x92100834=0x40400000,0x92100894=0,0x9240021c=0x3f800000 PPC_RET=fn_8012A244=0x92100000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0xbf800000,0x92100838=0,0x92100834=0,0x92100894=1,0x9240021c=0 PPC_RET=fn_8012A244=0x92100000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0,0x92100838=0,0x92100834=0x40400000,0x92100894=0,0x9240021c=0 PPC_RET=fn_8012A244=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0,0x92100838=0,0x92100834=0,0x92100894=1,0x9240021c=0 PPC_RET=fn_8012A244=0x92100000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0,0x92100838=0,0x92100834=0,0x92100894=0,0x9240021c=0x3f800000 PPC_RET=fn_8012A244=0x92100000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0x3f800000,0x92100838=0x40000000,0x92100834=0x40400000,0x92100894=1,0x9240021c=0x3f800000 PPC_RET=fn_8012A244=0x92100000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0,0x92100838=0,0x92100834=0x40400000,0x92100894=1,0x9240021c=0x3f800000 PPC_RET=fn_8012A244=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0x3f800000,0x92100838=0x40000000,0x92100834=0,0x92100894=1,0x9240021c=0 PPC_RET=fn_8012A244=0x92100000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0,0x92100838=0,0x92100834=0,0x92100894=0,0x9240021c=0 PPC_RET=fn_8012A244=0x92100000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0,0x92100838=0,0x92100834=0,0x92100894=0,0x9240021c=0x3f800000 PPC_RET=fn_8012A244=0x92100000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0xbf800000,0x92100838=0,0x92100834=0,0x92100894=1,0x9240021c=0x3f800000 PPC_RET=fn_8012A244=0x92100000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0xbf800000,0x92100838=0,0x92100834=0x40400000,0x92100894=1,0x9240021c=0 PPC_RET=fn_8012A244=0x92100000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0x3f800000,0x92100838=0,0x92100834=0,0x92100894=1,0x9240021c=0x3f800000 PPC_RET=fn_8012A244=0x92100000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0x3f800000,0x92100838=0x40000000,0x92100834=0x40400000,0x92100894=1,0x9240021c=0x3f800000 PPC_RET=fn_8012A244=0x92100000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0x3f800000,0x92100838=0,0x92100834=0x40400000,0x92100894=0,0x9240021c=0 PPC_RET=fn_8012A244=0x92100000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,0x92100830=0x3f800000,0x92100838=0x40000000,0x92100834=0,0x92100894=1,0x9240021c=0x3f800000 PPC_RET=fn_8012A244=0
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F68, lbl_80406F88;   // pi, pi / 180
float fn_8018C24C(float, float);         // atan2
}
struct Body30 {
    char p0[0x30];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS3(h)
    virtual void SeatPos(Vec3f* out);
    virtual void SeatRot(Mtx33* out);
};
struct Mount : Body30 {
    char p34[0x3c];
    Vec3f f70;
    char p7c[0x7b4];
    Vec3f vel;
    char p83c[0x40];
    F32 heading;
    char p880[0x14];
    S32 f894;
};
struct Player {
    char p0[0x34];
    Vec3f pos;
    Mtx33 rot;
    Vec3f vel;
    Vec3f f70;
    char p7c[0x1a0];
    F32 f21c;
    char p220[0x14c];
    F32 yaw;
};
struct Ride {
    GP(Player) pl;
    char p4[0xec];
    GP(char) handle;
};
extern "C" {
void fn_8012A154(char*, float);
Mount* fn_8012A244(char*);               // the mount of a ride handle
void fn_80155DCC(Ride* s);
}
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Unit(const Vec3f& a)
{
    Vec3f v = a;
    float l = Self(v).Length();
    Self(v) *= 1.0f / l;
    return v;
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (!(x <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
static inline float Z(const Vec3f& v) { return v.z; }
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
// Riding update of a player component (s; *s = player, ride handle s+0xf0): while there is a mount the player takes
// the seat position and orientation from it (virtual slots 59 and 60), its velocity (mount+0x830) and its +0x70
// vector; the player's heading follows the direction of travel, or the mount's own heading (mount+0x87c, degrees)
// when it has no horizontal speed; fn_80155DCC runs when the mount flags +0x894 or the player's +0x21c is zero.
// Finally the handle is ticked.
extern "C" void fn_80155AFC(Ride* s, float dt)
{
    if (fn_8012A244(s->handle)) {
        fn_8012A244(s->handle)->SeatPos(&s->pl->pos);
        fn_8012A244(s->handle)->SeatRot(&s->pl->rot);
        Player* p = s->pl;
        p->vel = fn_8012A244(s->handle)->vel;
        p = s->pl;
        p->f70 = fn_8012A244(s->handle)->f70;
        Vec3f v = fn_8012A244(s->handle)->vel;
        if (v.x != 0.0f || Z(v) != 0.0f) {
            v = Unit(v);
            s->pl->yaw = Yaw(v);
        } else {
            s->pl->yaw = fn_8012A244(s->handle)->heading * lbl_80406F88;
        }
        if (fn_8012A244(s->handle)->f894 || s->pl->f21c == 0.0f) fn_80155DCC(s);
    }
    fn_8012A154(s->handle, dt);
}
