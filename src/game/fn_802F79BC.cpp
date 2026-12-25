#include "port/types.h"
extern "C" {
extern GP(void) gConsole;
int fn_801C211C(void*, char*, char*);
int fn_801C3164(void*, char*, const char*, char*, int, int, int, int);
int CConsole_BindFloat(float, void*, char*, const char*, char*, int, int, int, int);
int CConsole_ExecVarFile(void*, char*);
int fn_801C1D78(void*, char*);
int WorldLighting__RegisterLightVariables(char*, char*, int, char*);
extern char lbl_8038A5DC[], lbl_8038A5E8[], lbl_8038A5F4[], lbl_8038A5FC[], lbl_8038A608[], lbl_8038A614[], lbl_8038A61C[], lbl_8038A628[], lbl_8038A634[], lbl_8038A640[];
}
extern "C" int fn_802F79BC(char* o, char* a, char* b) {
    fn_801C211C(gConsole, b, a);
    fn_801C3164(gConsole, b, lbl_8038A5DC, o, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, b, lbl_8038A5E8, o + 0xc, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, b, lbl_8038A5F4, o + 0x10, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, b, lbl_8038A5FC, o + 0x14, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, b, lbl_8038A608, o + 0x18, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, b, lbl_8038A614, o + 0x1c, 0, 0, -1, 0);
    fn_801C3164(gConsole, b, lbl_8038A61C, o + 0x20, 0, 0, -1, 0);
    fn_801C3164(gConsole, b, lbl_8038A628, o + 0x2c, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, b, lbl_8038A634, o + 0x38, 0, 0, -1, 0);
    fn_801C3164(gConsole, b, lbl_8038A640, o + 0x3c, 0, 0, -1, 0);
    for (int i = 0; i < 5; i++) WorldLighting__RegisterLightVariables(o, b, i, o + 0x48 + i * 0x28);
    CConsole_ExecVarFile(gConsole, b);
    fn_801C1D78(gConsole, b);
    return 1;
}
