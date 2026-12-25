// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct {
    char pad[0x1C0];
    S32 w1C0;
    char pad1C4[4];
    GP(void) p1C8;
    S8 b1CC;
    char pad1CD[3];
    S32 w1D0;
} G;
extern GP(G) lbl_80406068;
int fn_8026FD28(void *, void *, int);
int fn_80270DF8(void *, void *, int, int);
int fn_8027144C(void *, void *, int);

int fn_80271FC4(void *sphere, void *aabb, signed char *out, int mode, int flag) {
    int cl;
    int result;
    if (flag != 0) {
        lbl_80406068->b1CC = 1;
        lbl_80406068->w1D0 = 0;
        lbl_80406068->p1C8 = (void *)((char *)lbl_80406068 + 0x1A8);
    } else {
        lbl_80406068->b1CC = flag;
        lbl_80406068->p1C8 = (void *)((char *)lbl_80406068 + 0x190);
        lbl_80406068->w1D0 = lbl_80406068->w1C0;
    }
    if (fn_8026FD28(lbl_80406068->p1C8, aabb, 0) == 0) {
        return 0;
    }
    if (out != 0) {
        *out = 0;
    }
    cl = fn_80270DF8(lbl_80406068, sphere, 0, mode);
    if (cl == 0) {
        return 0;
    }
    result = 1;
    if (cl != 1) {
        result = fn_8027144C(lbl_80406068, aabb, 0);
    }
    return result;
}
}
