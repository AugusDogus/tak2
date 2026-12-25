// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0,0x92100630=0,0x92100638=0x40000000,0x92100634=0,0x9210067c=1 PPC_RET=fn_8012A244=0x92600000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92100000,0x92100630=0x3f800000,0x92100638=0,0x92100634=0,0x9210067c=0 PPC_RET=fn_8012A244=0x92600000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0,0x92100630=0,0x92100638=0x40000000,0x92100634=0x40400000,0x9210067c=1 PPC_RET=fn_8012A244=0x92600000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0,0x92100630=0x3f800000,0x92100638=0,0x92100634=0x40400000,0x9210067c=1 PPC_RET=fn_8012A244=0x92600000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92100000,0x92100630=0,0x92100638=0x40000000,0x92100634=0,0x9210067c=1 PPC_RET=fn_8012A244=0x92600000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92100000,0x92100630=0xbf800000,0x92100638=0,0x92100634=0x40400000,0x9210067c=1 PPC_RET=fn_8012A244=0x92600000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0,0x92100630=0xbf800000,0x92100638=0,0x92100634=0,0x9210067c=0 PPC_RET=fn_8012A244=0x92600000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92100000,0x92100630=0x3f800000,0x92100638=0,0x92100634=0,0x9210067c=1 PPC_RET=fn_8012A244=0x92600000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92100000,0x92100630=0,0x92100638=0x40000000,0x92100634=0,0x9210067c=0 PPC_RET=fn_8012A244=0x92600000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92100000,0x92100630=0,0x92100638=0x40000000,0x92100634=0x40400000,0x9210067c=1 PPC_RET=fn_8012A244=0x92600000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0,0x92100630=0x3f800000,0x92100638=0x40000000,0x92100634=0,0x9210067c=0 PPC_RET=fn_8012A244=0x92600000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0,0x92100630=0x3f800000,0x92100638=0,0x92100634=0,0x9210067c=1 PPC_RET=fn_8012A244=0x92600000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92100000,0x92100630=0,0x92100638=0,0x92100634=0,0x9210067c=0 PPC_RET=fn_8012A244=0x92600000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92100000,0x92100630=0,0x92100638=0x40000000,0x92100634=0x40400000,0x9210067c=0 PPC_RET=fn_8012A244=0x92600000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92100000,0x92100630=0xbf800000,0x92100638=0,0x92100634=0,0x9210067c=0 PPC_RET=fn_8012A244=0x92600000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92100000,0x92100630=0xbf800000,0x92100638=0,0x92100634=0x40400000,0x9210067c=0 PPC_RET=fn_8012A244=0x92600000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92100000,0x92100630=0xbf800000,0x92100638=0x40000000,0x92100634=0x40400000,0x9210067c=0 PPC_RET=fn_8012A244=0x92600000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0,0x92100630=0x3f800000,0x92100638=0x40000000,0x92100634=0x40400000,0x9210067c=0 PPC_RET=fn_8012A244=0x92600000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0,0x92100630=0xbf800000,0x92100638=0x40000000,0x92100634=0,0x9210067c=0 PPC_RET=fn_8012A244=0x92600000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92100000,0x92100630=0xbf800000,0x92100638=0x40000000,0x92100634=0,0x9210067c=0 PPC_RET=fn_8012A244=0x92600000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92100000,0x92100630=0x3f800000,0x92100638=0,0x92100634=0x40400000,0x9210067c=1 PPC_RET=fn_8012A244=0x92600000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92100000,0x92100630=0xbf800000,0x92100638=0x40000000,0x92100634=0x40400000,0x9210067c=0 PPC_RET=fn_8012A244=0x92600000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0x92100000,0x92100630=0,0x92100638=0,0x92100634=0x40400000,0x9210067c=1 PPC_RET=fn_8012A244=0x92600000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92500538=0,0x92100630=0xbf800000,0x92100638=0,0x92100634=0,0x9210067c=0 PPC_RET=fn_8012A244=0x92600000 PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Player {
    char pad0[0x34];
    Vec3f pos, rot;                      // +0x34, +0x40
    char pad4c[0x64 - 0x4c];
    Vec3f vel, vel2;                     // +0x64, +0x70
    char pad7c[0x36c - 0x7c];
    F32 heading;                         // +0x36c
};
struct Creature {
    char pad0[0x70];
    Vec3f vel2;                          // +0x70
    char pad7c[0x630 - 0x7c];
    Vec3f dir, vel;                      // +0x630, +0x63c
    char pad648[0x66c - 0x648];
    F32 yaw;                             // +0x66c
    char pad670[0x67c - 0x670];
    S32 dismount;                        // +0x67c
};
struct RideHandle { char pad0[0x538]; GP(Creature) creature; };
struct Mount { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS3(h) virtual void SeatPos(Vec3f* out); virtual void SeatRot(Vec3f* out); };
struct State { GP(Player) player; char pad4[0xec]; GP(RideHandle) ride; };
extern "C" {
extern F32 lbl_80406F68, lbl_80406F88;   // pi, pi / 180
Mount* fn_8012A244(RideHandle*);         // the mount of a ride handle
void fn_8012A154(RideHandle*, float);
void fn_8017AFB4(State*);
float fn_8018C24C(float, float);         // atan2
}
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Unit(const Vec3f& a) { Vec3f v = a; float l = Self(v).Length(); Self(v) *= 1.0f / l; return v; }
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
// Riding update of a player component (s; *s = player, ride handle s+0xf0 with the ridden creature at handle+0x538):
// sibling of fn_80155AFC. The player takes the seat position and orientation from the mount (virtual slots 59, 60),
// the creature's velocity (+0x630) and its +0x70 vector; the heading follows the direction of travel or, without
// horizontal speed, the creature's own heading (+0x66c, degrees); fn_8017AFB4 runs while the creature's +0x67c is
// set. Finally the handle is ticked.
extern "C" void fn_8017AD04(State* s, float dt)
{
    if (s->ride->creature != 0) {
        fn_8012A244(s->ride)->SeatPos(&s->player->pos);
        fn_8012A244(s->ride)->SeatRot(&s->player->rot);
        s->player->vel = s->ride->creature->dir;
        s->player->vel2 = s->ride->creature->vel2;
        Vec3f d = s->ride->creature->dir;
        if (d.x != 0.0f || Self(d).z != 0.0f) {
            d = Unit(d);
            s->player->heading = Yaw(d);
        } else {
            s->player->heading = s->ride->creature->yaw * lbl_80406F88;
        }
        if (s->ride->creature->dismount != 0)
            fn_8017AFB4(s);
    }
    fn_8012A154(s->ride, dt);
}
