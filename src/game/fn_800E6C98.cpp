#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=a1+0x2adc=0,0x80404F64=0x92100000,0x921003e4=2,0x921003a0=0x92200000,0x92200004=0x25 PPC_ARGS=a4=0x92300000
// ppcdiff-run: --sane PPC_POKE=a1+0x2adc=1,0x80404F64=0x92100000,0x921003e4=2,0x921003a0=0x92200000,0x92200004=0x25,0x92300000=0xc0000000 PPC_ARGS=a4=0x92300000
// ppcdiff-run: --sane PPC_POKE=a1+0x2adc=1,0x80404F64=0x92100000,0x921003e4=2,0x921003a0=0x92200000,0x92200004=0x25,0x92300000=0x40000000 PPC_ARGS=a4=0x92300000
// ppcdiff-run: --sane PPC_POKE=a1+0x2adc=1,0x80404F64=0x92100000,0x921003e4=2,0x921003a0=0x92200000,0x92200004=0x24
// ppcdiff-run: PPC_POKE=a1+0x2adc=2
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern GP(char) lbl_80404F64;
float fn_8018CF54(float);                // sqrt
}
struct Globals {
    char pad[0x3dc]; GP(char) players[2]; U32 count;
    char* Get(U32 i) { return i < count ? (char*)players[i] : 0; }
};
struct Pl {
    char pad[0x30];
    VS8(a) VS8(b) VS8(c) VS8(d) VS3(e)
    virtual int Hit(int a, int b, Vec3f* pos, int c, float f, Vec3f* dir, float g, int d, int e);
};
// A hit on an object owned by player +0x2adc is forwarded to that player's virtual slot 35 (returns 1 without an
// owner). In level 0x25 the object first records a launch: velocity = unit(dir) * 1000 * 5 at +0x2b1c, a vertical
// kick of -+250000 by the sign of pos->x at +0x2b28 and the hit position at +0x2b34.
extern "C" int fn_800E6C98(char* s, int a, int b, Vec3f* pos, int c, float f, Vec3f* dir, float g, int d, int e)
{
    if (F(U32, s, 0x2adc) > 1) return 1;
    if (F(S32, F(GP(char), lbl_80404F64, 0x3a0), 0x4) == 0x25) {
        float x = dir->x, y = dir->y, z = dir->z;
        float inv = 1.0f / fn_8018CF54(x * x + y * y + z * z);
        x *= inv; y *= inv; z *= inv;
        x *= 1000.0f; y *= 1000.0f; z *= 1000.0f;
        x *= 5.0f; y *= 5.0f; z *= 5.0f;
        F(F32, s, 0x2b1c) = x;
        F(F32, s, 0x2b20) = y;
        F(F32, s, 0x2b24) = z;
        float k;
        if (!OGe(pos->x, 0.0f)) k = 250000.0f; else k = -250000.0f;
        F(F32, s, 0x2b28) = 0.0f;
        F(F32, s, 0x2b30) = 0.0f;
        F(F32, s, 0x2b2c) = k;
        U32 px = F(U32, pos, 0), py = F(U32, pos, 4), pz = F(U32, pos, 8);
        F(U32, s, 0x2b34) = px;
        F(U32, s, 0x2b3c) = pz;
        F(U32, s, 0x2b38) = py;
    }
    Pl* p = (Pl*)((Globals*)lbl_80404F64)->Get(F(U32, s, 0x2adc));
    return p->Hit(a, b, pos, c, f, dir, g, d, e);
}
