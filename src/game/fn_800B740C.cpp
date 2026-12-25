#include "port/types.h"
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_RET=fn_800B6218=0 PPC_POKE=a1+0x824=0,a1+0x534=0xc61c4000,a1+0x928=0x10
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_RET=fn_800B6218=0 PPC_POKE=a1+0x824=0,a1+0x534=0xc61c4000,a1+0x928=0x14
extern "C" int fn_800B6218(char*);
extern "C" void fn_800B65C8(char*, int);
extern "C" int fn_800B740C(char* p)
{
    if (fn_800B6218(p)) return 1;
    switch (PORT_F(S32, p, 0x824)) {
    case 0:
        if (PORT_F(F32, p, 0x534) >= 0.0f || PORT_F(S32, p, 0x928) == 0x10 || PORT_F(S32, p, 0x928) == 0x11) return 1;
    case 5:
        fn_800B65C8(p, 0xe);
        return 1;
    case 7:
    case 8:
        return 1;
    case 1:
        PORT_F(S32, p, 0x86c) = 0;
        return 1;
    default:
        return 0;
    }
}
// ppcdiff-run: PPC_RET=fn_800B6218=0 PPC_POKE=a1+0x824=0,a1+0x534=0x3f000000,a1+0x928=0x10
// ppcdiff-run: PPC_RET=fn_800B6218=0 PPC_POKE=a1+0x824=1,a1+0x534=0x3f000000,a1+0x928=0x10
// ppcdiff-run: PPC_RET=fn_800B6218=0 PPC_POKE=a1+0x824=5,a1+0x534=0x3f000000,a1+0x928=0x10
// ppcdiff-run: PPC_RET=fn_800B6218=0 PPC_POKE=a1+0x824=7,a1+0x534=0x3f000000,a1+0x928=0x10
// ppcdiff-run: PPC_RET=fn_800B6218=0 PPC_POKE=a1+0x824=9,a1+0x534=0x3f000000,a1+0x928=0x10
// ppcdiff-run: PPC_RET=fn_800B6218=0 PPC_POKE=a1+0x824=0,a1+0x534=0xbf800000,a1+0x928=0x11
// ppcdiff-run: PPC_RET=fn_800B6218=0 PPC_POKE=a1+0x824=0,a1+0x534=0xbf800000,a1+0x928=0x3
// ppcdiff-run: PPC_RET=fn_800B6218=0 PPC_POKE=a1+0x824=0,a1+0x534=0x7f000000,a1+0x928=0x3
