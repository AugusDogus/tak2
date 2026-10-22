#include "port/types.h"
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
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
void fn_800E67B0(char*, Vec3f*);         // seat position on a carrier
int fn_8012A234(char*);                  // riding a mount object
int fn_8012A23C(char*);                  // riding a carrier
char* fn_8012A244(void*);                // the mount
char* fn_8012A260(void* h);              // the carrier
float fn_8018C24C(float, float);         // atan2
void fn_8023BDC4(char*, int, float);
}
struct Mount { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS3(h) virtual void SeatPos(Vec3f* out); virtual void SeatRot(F32* out); };
static inline void Copy3(char* dst, int doff, char* src, int soff)
{
    U32 wx = F(U32, src, soff), wz = F(U32, src, soff + 8), wy = F(U32, src, soff + 4);
    F(U32, dst, doff) = wx;
    F(U32, dst, doff + 8) = wz;
    F(U32, dst, doff + 4) = wy;
}
// Rider placement of the player's ride component (s; *s = player, ride handle s+0xf0). On a mount the player takes
// its seat position and orientation, heading (mount+0x2a4), velocity and +0x70 vector. On a carrier the seat
// position comes from fn_800E67B0, orientation, velocity and +0x70 are copied, the heading follows the forward
// axis, and the player's lean animation is set from the carrier's +0x57c (1 - (v * 0.5 + 0.5)).
extern "C" void fn_80120E0C(char* s)
{
    if (fn_8012A234(F(GP(char), s, 0xf0)) != 0) {
        ((Mount*)fn_8012A244(F(GP(void), s, 0xf0)))->SeatPos((Vec3f*)(F(GP(char), s, 0) + 0x34));
        ((Mount*)fn_8012A244(F(GP(void), s, 0xf0)))->SeatRot(&F(F32, F(GP(char), s, 0), 0x40));
        float hd = F(F32, fn_8012A244(F(GP(void), s, 0xf0)), 0x2a4);
        F(F32, F(GP(char), s, 0), 0x36c) = hd;
        char* m = fn_8012A244(F(GP(void), s, 0xf0));
        Copy3(F(GP(char), s, 0), 0x64, m, 0x64);
        m = fn_8012A244(F(GP(void), s, 0xf0));
        Copy3(F(GP(char), s, 0), 0x70, m, 0x70);
    } else if (fn_8012A23C(F(GP(char), s, 0xf0)) != 0) {
        char* c = fn_8012A260(F(GP(void), s, 0xf0));
        fn_800E67B0(c, (Vec3f*)(F(GP(char), s, 0) + 0x34));
        char* pl = F(GP(char), s, 0);
        for (int i = 0; i < 9; i++)
            F(F32, pl, 0x40 + i * 4) = F(F32, c, 0x40 + i * 4);
        Copy3(F(GP(char), s, 0), 0x64, c, 0x64);
        Copy3(F(GP(char), s, 0), 0x70, c, 0x70);
        pl = F(GP(char), s, 0);
        float fx = F(F32, pl, 0x58), fz = F(F32, pl, 0x60);
        float ang;
        if (fz == 0.0f) {
            if (fx == 0.0f)
                ang = 0.0f;
            else if (!OLe(fx, 0.0f))
                ang = lbl_80406F68 * 0.5f;
            else
                ang = -lbl_80406F68 * 0.5f;
        } else {
            ang = fn_8018C24C(fx, fz);
        }
        F(F32, F(GP(char), s, 0), 0x36c) = ang;
        fn_8023BDC4(F(GP(char), s, 0), 0, 1.0f - (F(F32, c, 0x57c) * 0.5f + 0.5f));
    }
}
