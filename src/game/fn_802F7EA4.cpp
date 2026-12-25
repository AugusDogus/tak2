#include "port/types.h"
extern "C" {
extern GP(void) gConsole;
extern char lbl_8038A654[];
extern char lbl_8038A65C[];
extern char lbl_8038A660[];
extern char lbl_8038A66C[];
extern char lbl_8038A670[];
extern char lbl_8038A678[];
extern char lbl_8038A688[];
extern F32 lbl_8038A690[];
int sprintf(char*, ...);
int VarBool__Create(void*, int, char*, F32*, int, int, int);
int fn_801C3164(void*, int, char*, F32*, int, int, int, int);
int CConsole_BindFloat(float, void*, int, char*, F32*, int, int, int, int);
}
extern "C" int WorldLighting__RegisterLightVariables(int unused, int a, unsigned i, F32* out) {
    char buf[0x100];
    if (i <= 4) {
        int n = i + 1;
        sprintf(buf, lbl_8038A654, n, lbl_8038A65C);
        VarBool__Create(gConsole, a, buf, out, 0, -1, 0);
        sprintf(buf, lbl_8038A654, n, lbl_8038A660);
        VarBool__Create(gConsole, a, buf, out + 1, 0, -1, 0);
        sprintf(buf, lbl_8038A654, n, lbl_8038A66C);
        fn_801C3164(gConsole, a, buf, out + 2, 0, 0, -1, 0);
        sprintf(buf, lbl_8038A654, n, lbl_8038A670);
        fn_801C3164(gConsole, a, buf, out + 5, 0, 0, -1, 0);
        sprintf(buf, lbl_8038A654, n, lbl_8038A678);
        CConsole_BindFloat(lbl_8038A690[0], gConsole, a, buf, out + 8, 0, 0, -1, 0);
        sprintf(buf, lbl_8038A654, n, lbl_8038A688);
        CConsole_BindFloat(lbl_8038A690[0], gConsole, a, buf, out + 9, 0, 0, -1, 0);
    }
}
