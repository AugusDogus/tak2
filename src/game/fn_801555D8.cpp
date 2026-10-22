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
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F68, lbl_80406F88;   // pi, pi / 180
char* fn_8012A244(void*);                // the mount of a ride handle
float fn_8018C24C(float, float);         // atan2
float fn_8018CF54(float);                // sqrt
}
struct Mount { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS3(h) virtual void SeatPos(Vec3f* out); virtual void SeatRot(F32* out); };
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Start of riding a mount (s; *s = player, ride handle s+0xf0): sibling of the per-frame update fn_80155AFC. The
// player takes the seat position and orientation, the mount's +0x83c vector as velocity, its +0x70 vector, and the
// heading of the mount's direction of travel (+0x830) or, without horizontal speed, the mount's own heading.
extern "C" void fn_801555D8(char* s)
{
    if (fn_8012A244(F(GP(void), s, 0xf0)) != 0) {
        ((Mount*)fn_8012A244(F(GP(void), s, 0xf0)))->SeatPos((Vec3f*)(F(GP(char), s, 0) + 0x34));
        ((Mount*)fn_8012A244(F(GP(void), s, 0xf0)))->SeatRot(&F(F32, F(GP(char), s, 0), 0x40));
        char* pl = F(GP(char), s, 0);
        char* m = fn_8012A244(F(GP(void), s, 0xf0));
        {
            U32 wx = F(U32, m, 0x83c), wz = F(U32, m, 0x844), wy = F(U32, m, 0x840);   // all three read before the stores, as the original
            F(U32, pl, 0x64) = wx;
            F(U32, pl, 0x6c) = wz;
            F(U32, pl, 0x68) = wy;
        }
        pl = F(GP(char), s, 0);
        m = fn_8012A244(F(GP(void), s, 0xf0));
        {
            U32 wx = F(U32, m, 0x70), wz = F(U32, m, 0x78), wy = F(U32, m, 0x74);   // all three read before the stores, as the original
            F(U32, pl, 0x70) = wx;
            F(U32, pl, 0x78) = wz;
            F(U32, pl, 0x74) = wy;
        }
        m = fn_8012A244(F(GP(void), s, 0xf0));
        float vx = F(F32, m, 0x830), vy = F(F32, m, 0x834), vz = F(F32, m, 0x838);
        if (!(vx == 0.0f) || !(vz == 0.0f)) {
            float inv = 1.0f / fn_8018CF54(Mulf(vx, vx) + Mulf(vy, vy) + Mulf(vz, vz));
            float nx = Mulf(vx, inv), nz = Mulf(vz, inv);
            float ang;
            if (nz == 0.0f) {
                if (nx == 0.0f)
                    ang = 0.0f;
                else if (!OLe(nx, 0.0f))
                    ang = lbl_80406F68 * 0.5f;
                else
                    ang = -lbl_80406F68 * 0.5f;
            } else {
                ang = fn_8018C24C(nx, nz);
            }
            F(F32, F(GP(char), s, 0), 0x36c) = ang;
        } else {
            m = fn_8012A244(F(GP(void), s, 0xf0));
            F(F32, F(GP(char), s, 0), 0x36c) = F(F32, m, 0x87c) * lbl_80406F88;
        }
    }
}
