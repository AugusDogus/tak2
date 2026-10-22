// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=0x2a
// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=0x2f
// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=0x30
// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=0x2d
// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=0x33
// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=0x2b
// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=0x34
// ppcdiff-run: --sane PPC_POKE=a1+0x1fc=0x10
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
// Set up the tuning of a creature by its kind (object type +0x1fc - 0x2a, kept in +0x824): health +0x830 and the
// four ranges +0x834/+0x83c/+0x844/+0x84c (their squares go to +0x838/+0x840/+0x848/+0x850), the flags +0x860,
// +0x874, +0x87c; then the runtime fields are cleared.
extern "C" void fn_800D0554(char* s)
{
    S32 k = F(S32, s, 0x1fc) - 0x2a;
    F(S32, s, 0x824) = k;
    switch (k) {
    case 0:
        F(F32, s, 0x830) = 1.0f;
        F(F32, s, 0x834) = 10.0f;
        F(S32, s, 0x874) = 0;
        F(S32, s, 0x87c) = 1;
        F(F32, s, 0x84c) = 1.0f;
        F(S32, s, 0x860) = 0;
        break;
    case 5:
        F(F32, s, 0x830) = 1.0f;
        F(F32, s, 0x834) = 10.0f;
        F(S32, s, 0x87c) = 0;
        F(F32, s, 0x84c) = 1.0f;
        F(S32, s, 0x860) = 0;
        F(S32, s, 0x874) = 0;
        break;
    case 6:
        F(F32, s, 0x834) = 10.0f;
        F(F32, s, 0x844) = 4.0f;
        F(F32, s, 0x830) = 1.0f;
        F(S32, s, 0x87c) = 0;
        F(F32, s, 0x83c) = 1.0f;
        F(S32, s, 0x860) = 0;
        F(S32, s, 0x874) = 0;
        break;
    case 3:
        F(F32, s, 0x834) = 10.0f;
        F(F32, s, 0x844) = 4.0f;
        F(F32, s, 0x830) = 1.0f;
        F(S32, s, 0x87c) = 0;
        F(F32, s, 0x84c) = 2.0f;
        F(F32, s, 0x83c) = 1.0f;
        F(S32, s, 0x860) = 0;
        F(S32, s, 0x874) = 0;
        break;
    case 9:
        F(F32, s, 0x834) = 15.0f;
        F(F32, s, 0x83c) = 5.0f;
        F(F32, s, 0x84c) = 2.0f;
        F(F32, s, 0x830) = 2.4f;
        F(S32, s, 0x87c) = 0;
        F(S32, s, 0x860) = 0;
        F(S32, s, 0x874) = 0;
        break;
    default:
        F(F32, s, 0x834) = 10.0f;
        F(F32, s, 0x84c) = 2.0f;
        F(F32, s, 0x830) = 1.0f;
        F(S32, s, 0x87c) = 0;
        F(F32, s, 0x844) = 0.0f;
        F(S32, s, 0x860) = 0;
        F(S32, s, 0x874) = 0;
        F(F32, s, 0x83c) = 0.0f;
        break;
    }
    F(F32, s, 0x838) = F(F32, s, 0x834) * F(F32, s, 0x834);
    F(F32, s, 0x840) = F(F32, s, 0x83c) * F(F32, s, 0x83c);
    F(F32, s, 0x848) = F(F32, s, 0x844) * F(F32, s, 0x844);
    F(F32, s, 0x850) = F(F32, s, 0x84c) * F(F32, s, 0x84c);
    F(F32, s, 0x890) = 0.0f;
    F(S32, s, 0x870) = 0;
    F(F32, s, 0x854) = 1.0f;
    F(S32, s, 0x880) = 0;
    F(F32, s, 0x884) = 0.0f;
    F(F32, s, 0x888) = 0.0f;
    F(S32, s, 0x828) = 0;
    F(S32, s, 0x82c) = 0;
    F(S32, s, 0x85c) = 0;
    F(S32, s, 0x8dc) = 0;
    F(S32, s, 0x8e0) = 0;
    F(S32, s, 0x894) = 0;
    F(S32, s, 0x878) = 0;
    F(S32, s, 0x88c) = 0;
    F(S32, s, 0x898) = 0;
    F(S32, s, 0x858) = 0;
    F(S32, s, 0x868) = 0;
    F(S32, s, 0x86c) = 0;
    for (int i = 2; i >= 0; i--) F(S32, s, 0x89c + i * 4) = 0;
    for (int j = 4; j >= 0; j--) F(S32, s, 0x990 + j * 4) = 0;
    F(S32, s, 0xac0) = 0;
}
