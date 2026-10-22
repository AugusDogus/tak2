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
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F68, lbl_80406F88;   // pi, pi / 180
void fn_8012A154(void*, float);
char* fn_8012A244(void*);                // the mount of a ride handle
void fn_8017AFB4(char* s);
float fn_8018C24C(float, float);         // atan2
float fn_8018CF54(float);                // sqrt
}
struct Mount { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS3(h) virtual void SeatPos(Vec3f* out); virtual void SeatRot(F32* out); };
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Riding update of a player component (s; *s = player, ride handle s+0xf0 with the ridden creature at handle+0x538):
// sibling of fn_80155AFC. The player takes the seat position and orientation from the mount (virtual slots 59, 60),
// the creature's velocity (+0x630) and its +0x70 vector; the heading follows the direction of travel or, without
// horizontal speed, the creature's own heading (+0x66c, degrees); fn_8017AFB4 runs while the creature's +0x67c is
// set. Finally the handle is ticked.
extern "C" void fn_8017AD04(char* s, float dt)
{
    if (F(GP(char), F(GP(char), s, 0xf0), 0x538) != 0) {
        ((Mount*)fn_8012A244(F(GP(void), s, 0xf0)))->SeatPos((Vec3f*)(F(GP(char), s, 0) + 0x34));
        ((Mount*)fn_8012A244(F(GP(void), s, 0xf0)))->SeatRot(&F(F32, F(GP(char), s, 0), 0x40));
        char* pl = F(GP(char), s, 0);
        char* m = F(GP(char), F(GP(char), s, 0xf0), 0x538);
        {
            U32 wx = F(U32, m, 0x630), wz = F(U32, m, 0x638), wy = F(U32, m, 0x634);   // all three read before the stores, as the original
            F(U32, pl, 0x64) = wx;
            F(U32, pl, 0x6c) = wz;
            F(U32, pl, 0x68) = wy;
        }
        pl = F(GP(char), s, 0);
        m = F(GP(char), F(GP(char), s, 0xf0), 0x538);
        {
            U32 wx = F(U32, m, 0x70), wz = F(U32, m, 0x78), wy = F(U32, m, 0x74);   // all three read before the stores, as the original
            F(U32, pl, 0x70) = wx;
            F(U32, pl, 0x78) = wz;
            F(U32, pl, 0x74) = wy;
        }
        char* h = F(GP(char), s, 0xf0);
        m = F(GP(char), h, 0x538);
        float vx = F(F32, m, 0x630), vy = F(F32, m, 0x634), vz = F(F32, m, 0x638);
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
            F(F32, F(GP(char), s, 0), 0x36c) = F(F32, F(GP(char), h, 0x538), 0x66c) * lbl_80406F88;
        }
        if (F(S32, F(GP(char), F(GP(char), s, 0xf0), 0x538), 0x67c) != 0)
            fn_8017AFB4(s);
    }
    fn_8012A154(F(GP(void), s, 0xf0), dt);
}
