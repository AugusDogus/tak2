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
        if (f == 3.39e38f) return;
        if (f == 0.0f) return;
        if (!(f > 5.0f)) PORT_F(S32, o, 0x3f0) = 0;
        else if (!(f > 10.0f)) PORT_F(S32, o, 0x3f0) = 1;
        else if (!(f > 25.0f)) PORT_F(S32, o, 0x3f0) = 2;
        else if (!(f > 51.0f)) PORT_F(S32, o, 0x3f0) = 3;
        else PORT_F(S32, o, 0x3f0) = 5;
    }
}
