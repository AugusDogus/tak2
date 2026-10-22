// ppcdiff-run: PPC_ARGS=a2=3 PPC_POKE=a1+0x824=0,a1+0x924=0x3e01 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=a1+0x824=2,a1+0x924=0x3e02 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=a1+0x824=3,a1+0x924=0x3e04 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=a1+0x824=0xffffffff,a1+0x924=0x3e03 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=a1+0x824=1,a1+0x924=0x3e05 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=a1+0x824=1,a1+0x924=7 PPC_RET=fn_8009C264=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x824=1,a1+0x924=7
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x824=1,a1+0x924=7
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern S32 lbl_80405F88;                 // random seed
extern S32 lbl_80405BF8, lbl_80405C0C;   // collision flag bits
void fn_8009C0C4(void*, float);
char* fn_8009C264(int kind, void* arg, U32 w);     // spawn a debris piece
float fn_801CDFCC(S32* seed, float lo, float hi);
void fn_8020D210(F32*, Vec3f*, int, int, int);   // out a1=9 // in a2=3   (look-along matrix)
}
// Throws n debris pieces from a struck enemy (o): kind 0x14 for body types 0..2 (o+0x824), else 0x13. Each piece gets
// a random velocity in the frame looking along (position - hit origin o+0x90c), spread by the hit direction
// (o+0x924: 0x3e01 right, 0x3e02 left, 0x3e04 forward and high, otherwise forward), a random spin and the two
// collision bits lbl_80405BF8 | lbl_80405C0C.
extern "C" void fn_800D0A18(char* o, int n, void* arg)
{
    PORT_TEMP0(F32, M[9]);
    PORT_TEMP(Vec3f, d)(F(F32, o, 0x34) - F(F32, o, 0x90c), F(F32, o, 0x38) - F(F32, o, 0x910), F(F32, o, 0x3c) - F(F32, o, 0x914));
    fn_8020D210(M, &d, 2, 1, 1);
    int kind = 0x13;
    if (F(S32, o, 0x824) <= 2 && F(S32, o, 0x824) >= 0)
        kind = 0x14;
    if (n <= 0)
        return;
    do {
        float x, y, z;
        switch (F(S32, o, 0x924)) {
        case 0x3e01:
            x = fn_801CDFCC(&lbl_80405F88, 2.5f, 1.5f);
            z = fn_801CDFCC(&lbl_80405F88, 1.5f, 0.5f);
            y = 4.0f;
            break;
        case 0x3e02:
            x = fn_801CDFCC(&lbl_80405F88, -2.5f, -1.5f);
            z = fn_801CDFCC(&lbl_80405F88, 1.5f, 0.5f);
            y = 4.0f;
            break;
        case 0x3e04:
            x = fn_801CDFCC(&lbl_80405F88, -0.75f, 0.75f);
            z = fn_801CDFCC(&lbl_80405F88, 3.5f, 2.0f);
            y = 7.0f;
            break;
        default:
            x = fn_801CDFCC(&lbl_80405F88, -0.75f, 0.75f);
            z = fn_801CDFCC(&lbl_80405F88, 3.5f, 2.0f);
            y = 3.0f;
            break;
        }
        float vx = z * M[6] + (x * M[0] + y * M[3]);
        float vy = z * M[7] + (x * M[1] + y * M[4]);
        float vz = z * M[8] + (x * M[2] + y * M[5]);
        char* c = fn_8009C264(kind, arg, F(U32, o, 0x408));
        if (c != 0) {
            F(F32, c, 0x64) = vx;
            F(F32, c, 0x6c) = vz;
            F(F32, c, 0x68) = vy;
            F(F32, c, 0x5d0) = 1.0f;
            fn_8009C0C4(c, fn_801CDFCC(&lbl_80405F88, 3.0f, 4.0f));
            F(S32, c, 0x1c) = lbl_80405BF8 | lbl_80405C0C;
        }
    } while (--n != 0);
}
