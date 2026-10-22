// ppcdiff-run: --sane PPC_POKE=a1+0x894=0
// ppcdiff-run: --sane PPC_POKE=a1+0x894=0xffffffff
// ppcdiff-run: --sane PPC_POKE=a1+0x894=1
// ppcdiff-run: --sane PPC_POKE=a1+0x894=3 PPC_RETF=fn_801CDFCC=1.5
// ppcdiff-run: PPC_POKE=a1+0x894=2 PPC_FEWVALS=3
// ppcdiff-plain: off the carried count +0x894 is random
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern S32 lbl_80405F88;                 // random seed
float fn_801CDFCC(S32* seed, float lo, float hi);   // random float in a range
void fn_8023B8C8(char*, int, int, int, int);   // play animation
void fn_80287308(void* p);
void fn_802B01AC(char*, float);
}
// Throws the last creature a carrier (s) holds (count +0x894, carried creatures +0x89c, their tethers +0x990):
// the tether is released and cleared, the creature plays animation 0x1600 with full blend, takes the carrier's
// orientation (+0x40) and is launched with the local velocity (random -3..3, 3, -2) turned into world space.
extern "C" void fn_800D3024(char* s)
{
    S32 n = F(S32, s, 0x894);
    if (n <= 0) return;
    n--;
    F(S32, s, 0x894) = n;
    fn_80287308(F(GP(void), s, 0x990 + n * 4));
    F(GP(void), s, 0x990 + F(S32, s, 0x894) * 4) = 0;
    char* c = F(GP(char), s, 0x89c + F(S32, s, 0x894) * 4);
    fn_8023B8C8(c, 0x1600, 1, 0, 0);
    fn_802B01AC(F(GP(char), c, 0x80) + 0x108, 1.0f);
    F32* m = (F32*)(c + 0x40);
    for (int i = 0; i < 9; i++) m[i] = F(F32, s, 0x40 + i * 4);
    float vx = fn_801CDFCC(&lbl_80405F88, -3.0f, 3.0f);
    float vy = 3.0f, vz = -2.0f;
    float rx = vz * m[6] + (vx * m[0] + vy * m[3]);
    float ry = vz * m[7] + (vx * m[1] + vy * m[4]);
    float rz = vz * m[8] + (vx * m[2] + vy * m[5]);
    F(F32, c, 0x64) = rx;
    F(F32, c, 0x6c) = rz;
    F(F32, c, 0x68) = ry;
}
