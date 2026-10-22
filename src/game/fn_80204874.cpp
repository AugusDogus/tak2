// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000264=1 PPC_RETF=fn_801E1E30=0.0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000264=1 PPC_RETF=fn_801E1E30=3.0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000264=1 PPC_RETF=fn_801E1E30=7.0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000264=1 PPC_RETF=fn_801E1E30=20.0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000264=1 PPC_RETF=fn_801E1E30=40.0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000264=1 PPC_RETF=fn_801E1E30=60.0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000264=1 PPC_RETF=fn_801E1E30=339000000000000000000000000000000000000.0
#include "port/types.h"
extern "C" {
extern char lbl_803D55F4[];
extern char lbl_8037D4A8[], lbl_8037D9BC[];
extern F32 lbl_8037D9D0[], lbl_8037D9D4[], lbl_8037D9D8[], lbl_8037D9DC[], lbl_8037D9E0[], lbl_8037D9E4[];
void fn_801E1DF8(void* g, int a, int b);
void fn_801E1DFC(void* g);
void fn_801E1E00(void* g, const char* s);
float fn_801E1E30(void* g, const char* a, const char* b);
}
// Reads a float from the cursor and maps it through the threshold ladder to the mode at +0x3f0 (unchanged for the two sentinel values).
extern "C" void fn_80204874(char* o)
{
    if (PORT_F(S32, o, 0x264)) {
        fn_801E1DF8(lbl_803D55F4, PORT_F(S32, o, 0x1b4), PORT_F(S32, o, 0x1b0));
        fn_801E1DFC(lbl_803D55F4);
        fn_801E1E00(lbl_803D55F4, lbl_8037D4A8);
        float f = fn_801E1E30(lbl_803D55F4, lbl_8037D9BC, lbl_8037D9BC);
        if (f == lbl_8037D9D0[0]) return;
        if (f == lbl_8037D9D4[0]) return;
        int m;
        if (!(f > lbl_8037D9D8[0])) m = 0;
        else if (!(f > lbl_8037D9DC[0])) m = 1;
        else if (!(f > lbl_8037D9E0[0])) m = 2;
        else {
            m = 5;
            if (!(f > lbl_8037D9E4[0])) m = 3;
        }
        PORT_F(S32, o, 0x3f0) = m;
    }
}
