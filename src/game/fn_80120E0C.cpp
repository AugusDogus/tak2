// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0x3f800000,0x92200060=0 PPC_RET=fn_8012A234=1,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0x3f800000,0x92200060=0x3f800000 PPC_RET=fn_8012A234=1,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0xbf800000,0x92200060=0x3f800000 PPC_RET=fn_8012A234=1,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0,0x92200060=0 PPC_RET=fn_8012A234=0,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0xbf800000,0x92200060=0x3f800000 PPC_RET=fn_8012A234=1,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0x3f800000,0x92200060=0 PPC_RET=fn_8012A234=0,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0xbf800000,0x92200060=0 PPC_RET=fn_8012A234=0,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0,0x92200060=0x3f800000 PPC_RET=fn_8012A234=0,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0xbf800000,0x92200060=0x3f800000 PPC_RET=fn_8012A234=0,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0xbf800000,0x92200060=0 PPC_RET=fn_8012A234=0,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0x3f800000,0x92200060=0 PPC_RET=fn_8012A234=1,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0,0x92200060=0x3f800000 PPC_RET=fn_8012A234=1,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0x3f800000,0x92200060=0 PPC_RET=fn_8012A234=1,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0x3f800000,0x92200060=0x3f800000 PPC_RET=fn_8012A234=1,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0xbf800000,0x92200060=0 PPC_RET=fn_8012A234=0,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0x3f800000,0x92200060=0x3f800000 PPC_RET=fn_8012A234=0,fn_8012A23C=0,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0,0x92200060=0x3f800000 PPC_RET=fn_8012A234=1,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0x3f800000,0x92200060=0x3f800000 PPC_RET=fn_8012A234=1,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0,0x92200060=0 PPC_RET=fn_8012A234=1,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0=0x92400000,a1+0xf0=0x92500000,0x92200058=0xbf800000,0x92200060=0x3f800000 PPC_RET=fn_8012A234=0,fn_8012A23C=1,fn_8012A244=0x92100000,fn_8012A260=0x92200000 PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct M3 {
    F32 m[9];
    M3& operator=(const M3& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
    Vec3f Dir() const { return Vec3f(m[6], m[7], m[8]); }
};
struct MountBase {
    char pad[0x30];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS3(h)
    virtual void SeatPos(Vec3f* out);
    virtual void SeatRot(M3* out);
};
struct Mount : MountBase {
    Vec3f pos; M3 rot; Vec3f m64, m70; char pad7c[0x228]; F32 heading;
};
struct Body { char pad[0x34]; Vec3f pos; M3 rot; Vec3f m64, m70; char pad7c[0x2f0]; F32 heading; };
struct Carrier : Body { char pad370[0x20c]; F32 lean; };
struct Handle;
struct Ride { GP(Body) pl; char pad4[0xec]; GP(Handle) h; };
extern "C" {
extern F32 lbl_80406F68;                 // pi
void fn_800E67B0(Carrier*, Vec3f*);       // seat position on a carrier
int fn_8012A234(Handle*);                // riding a mount object
int fn_8012A23C(Handle*);                // riding a carrier
Mount* fn_8012A244(Handle*);             // the mount
Carrier* fn_8012A260(Handle*);           // the carrier
float fn_8018C24C(float, float);         // atan2
void fn_8023BDC4(Body*, int, float);
}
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
// Rider placement of the player's ride component (s; *s = player, ride handle s+0xf0). On a mount the player takes
// its seat position and orientation, heading (mount+0x2a4), velocity and +0x70 vector. On a carrier the seat
// position comes from fn_800E67B0, orientation, velocity and +0x70 are copied, the heading follows the forward
// axis, and the player's lean animation is set from the carrier's +0x57c (1 - (v * 0.5 + 0.5)).
extern "C" void fn_80120E0C(Ride* s)
{
    if (fn_8012A234(s->h)) {
        fn_8012A244(s->h)->SeatPos(&s->pl->pos);
        fn_8012A244(s->h)->SeatRot(&s->pl->rot);
        s->pl->heading = fn_8012A244(s->h)->heading;
        s->pl->m64 = fn_8012A244(s->h)->m64;
        s->pl->m70 = fn_8012A244(s->h)->m70;
    } else if (fn_8012A23C(s->h)) {
        Carrier* c = fn_8012A260(s->h);
        fn_800E67B0(c, &s->pl->pos);
        s->pl->rot = c->rot;
        s->pl->m64 = c->m64;
        s->pl->m70 = c->m70;
        Vec3f d;
        d = s->pl->rot.Dir();
        s->pl->heading = Yaw(d);
        fn_8023BDC4(s->pl, 0, 1.0f - (c->lean * 0.5f + 0.5f));
    }
}
