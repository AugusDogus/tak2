// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct {
    char pad[4];
    U8 b4;
    U8 pad5;
    U16 id;
    U8 b8;
    char pad2[4];
    U8 b13;
    char pad3[248 - 14];
} AcquireArgs;
typedef struct {
    char pad[16];
    GP(void) field16;
    char pad2[32 - 20];
    S32 field32;
} TexCache;
extern U16 lbl_80405828;
extern GP(TexCache) lbl_804058E4;
void *fn_802BCDF0(void *cache, void *args, int a, int b);
void fn_802BFDA8(int id, int a, int b, int c);
void fn_802BFEB4(int id, int a, int b);
void fn_802C00C0(int id, int a, int b);
void fn_80323820(int a, int b);
}
extern "C" void fn_80298280(unsigned int id) {
    AcquireArgs args;
    TexCache *cache;
    void *mat;
    int v0 = 0;
    if (id == lbl_80405828) {
        return;
    }
    lbl_80405828 = id;
    if (id == 0) {
        return;
    }
    args.b4 = 1;
    args.b13 = v0;
    args.id = id;
    args.b8 = 3;
    mat = fn_802BCDF0(lbl_804058E4, &args, 0, 0);
    fn_802BFDA8(lbl_80405828, 0, 0, 0);
    fn_802BFEB4(lbl_80405828, 1, 0);
    fn_802C00C0(lbl_80405828, 0, 0);
    cache = lbl_804058E4;
    if (cache->field32 != 0) {
        return;
    }
    if (cache->field16 == mat) {
        return;
    }
    fn_80323820((int)mat, PORT_F(S32, mat, 2836));
    cache->field16 = mat;
}
