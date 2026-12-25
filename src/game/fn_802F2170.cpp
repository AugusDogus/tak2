// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int fn_801C211C(void*, char*, char*);
int VarBool__Create(void*, char*, char*, void*, int, int, int);
int fn_801C3164(void*, char*, char*, void*, int, int, int, int);
int CConsole_BindFloat(float, void*, char*, char*, void*, int, int, int, int);
int CConsole_ExecVarFile(void*, char*);
int fn_801C1D78(void*, char*);
int fn_802F34BC(void*, void*, int);
extern GP(void) gConsole;
extern S32 lbl_80405958;
extern char lbl_803A9718[];
}
extern "C" int LensFlare__ExecuteScript(void *arg0, char *file, void *arg2, int arg3) {
    char *name = "flare";
    fn_801C211C(gConsole, name, file);
    VarBool__Create(gConsole, name, "enabled", (char*)arg0 + 16, 0, -1, 0);
    fn_801C3164(gConsole, name, "Source", (char*)arg0 + 20, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, name, "blindCone", (char*)arg0 + 56, 0, 0, -1, 0);
    if (file != 0 && file[0] != '\0') {
        CConsole_ExecVarFile(gConsole, name);
        fn_801C1D78(gConsole, name);
    }
    if (PORT_F(S32, arg0, 16) == 0) {
        return 1;
    }
    if (arg2 == 0) {
        arg3 = lbl_80405958;
        arg2 = lbl_803A9718;
    }
    return fn_802F34BC(arg0, arg2, arg3);
}
