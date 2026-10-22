// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
struct O { F32 f0; F32 f4; char name[1]; };
extern "C" {
extern F32 lbl_80389F0C[];
extern char lbl_80389EE8[], lbl_80389EEC[], lbl_80389B58[], lbl_80389EF0[], lbl_80389EFC[];
int fn_80190C20(char* a, char* b);
}
extern "C" int fn_802DEF9C(int u, O* o)
{
    float k = lbl_80389F0C[0];
    if (__builtin_fabsf(o->f4) < k) return 0;
    if (__builtin_fabsf(o->f0) < k) return 0;
    char* s = o->name;
    if (fn_80190C20(s, lbl_80389EE8) == 0) return 1;
    if (fn_80190C20(s, lbl_80389EEC) == 0) return 2;
    if (fn_80190C20(s, lbl_80389B58) == 0) return 3;
    if (fn_80190C20(s, lbl_80389EF0) == 0) return 4;
    if (fn_80190C20(s, lbl_80389EFC) == 0) return 5;
    return 0;
}
