// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int fn_801C211C(void*, char*, char*);
int fn_801C2EC4(void*, char*, char*, void*, int, int, int);
int fn_801C3164(void*, char*, char*, void*, int, int, int, int);
void fn_801C2AE0(float, void*, char*, char*, void*, int, int, int, int);
void fn_801C239C(void*, char*);
int fn_801C1D78(void*, char*);
int fn_802F34BC(void*, void*, int);
extern GP(void) lbl_804056A0;
extern S32 lbl_80405958;
extern char lbl_803A9718[];
}
extern "C" int fn_802F2170(void *arg0, char *file, void *arg2, int arg3) {
    char *name = "flare";
    fn_801C211C(lbl_804056A0, name, file);
    fn_801C2EC4(lbl_804056A0, name, "enabled", (char*)arg0 + 16, 0, -1, 0);
    fn_801C3164(lbl_804056A0, name, "Source", (char*)arg0 + 20, 0, 0, -1, 0);
    fn_801C2AE0(1.0f, lbl_804056A0, name, "blindCone", (char*)arg0 + 56, 0, 0, -1, 0);
    if (file != 0 && file[0] != '\0') {
        fn_801C239C(lbl_804056A0, name);
        fn_801C1D78(lbl_804056A0, name);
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
