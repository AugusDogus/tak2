#include "port/types.h"
extern "C" void fn_800B6A34(char*, int);
extern "C" void fn_800B65C8(char*, int);
extern "C" int fn_800B75CC(char* p)
{
    switch (PORT_F(S32, p, 0x824)) {
    case 0: case 2: case 5: fn_800B65C8(p, 0x1e); return 1;
    case 3: if (PORT_F(S32, p, 0x898) != 4) { fn_800B6A34(p, 0); fn_800B65C8(p, 0x1e); } return 1;
    case 9: if (PORT_F(S32, p, 0x898) != 2) { fn_800B6A34(p, 0); fn_800B65C8(p, 0x1e); } return 1;
    case 4: case 7: case 8: return 1; default: return 0;
    }
    return 1;
}
// ppcdiff-run: PPC_POKE=a1+0x824=0,a1+0x898=2
// ppcdiff-run: PPC_POKE=a1+0x824=0,a1+0x898=4
// ppcdiff-run: PPC_POKE=a1+0x824=0,a1+0x898=0
// ppcdiff-run: PPC_POKE=a1+0x824=1,a1+0x898=2
// ppcdiff-run: PPC_POKE=a1+0x824=1,a1+0x898=4
// ppcdiff-run: PPC_POKE=a1+0x824=1,a1+0x898=0
// ppcdiff-run: PPC_POKE=a1+0x824=2,a1+0x898=2
// ppcdiff-run: PPC_POKE=a1+0x824=2,a1+0x898=4
// ppcdiff-run: PPC_POKE=a1+0x824=2,a1+0x898=0
// ppcdiff-run: PPC_POKE=a1+0x824=3,a1+0x898=2
// ppcdiff-run: PPC_POKE=a1+0x824=3,a1+0x898=4
// ppcdiff-run: PPC_POKE=a1+0x824=3,a1+0x898=0
// ppcdiff-run: PPC_POKE=a1+0x824=4,a1+0x898=2
// ppcdiff-run: PPC_POKE=a1+0x824=4,a1+0x898=4
// ppcdiff-run: PPC_POKE=a1+0x824=4,a1+0x898=0
// ppcdiff-run: PPC_POKE=a1+0x824=5,a1+0x898=2
// ppcdiff-run: PPC_POKE=a1+0x824=5,a1+0x898=4
// ppcdiff-run: PPC_POKE=a1+0x824=5,a1+0x898=0
// ppcdiff-run: PPC_POKE=a1+0x824=6,a1+0x898=2
// ppcdiff-run: PPC_POKE=a1+0x824=6,a1+0x898=4
// ppcdiff-run: PPC_POKE=a1+0x824=6,a1+0x898=0
// ppcdiff-run: PPC_POKE=a1+0x824=7,a1+0x898=2
// ppcdiff-run: PPC_POKE=a1+0x824=7,a1+0x898=4
// ppcdiff-run: PPC_POKE=a1+0x824=7,a1+0x898=0
// ppcdiff-run: PPC_POKE=a1+0x824=8,a1+0x898=2
// ppcdiff-run: PPC_POKE=a1+0x824=8,a1+0x898=4
// ppcdiff-run: PPC_POKE=a1+0x824=8,a1+0x898=0
// ppcdiff-run: PPC_POKE=a1+0x824=9,a1+0x898=2
// ppcdiff-run: PPC_POKE=a1+0x824=9,a1+0x898=4
// ppcdiff-run: PPC_POKE=a1+0x824=9,a1+0x898=0
// ppcdiff-run: PPC_POKE=a1+0x824=10,a1+0x898=2
// ppcdiff-run: PPC_POKE=a1+0x824=10,a1+0x898=4
// ppcdiff-run: PPC_POKE=a1+0x824=10,a1+0x898=0
