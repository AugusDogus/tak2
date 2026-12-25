#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_80273AA0=0 PPC_FEWVALS=2
struct Arr { GP(void) data; S32 count, cap; };
struct Mgr {
    char pad[0x2a0]; S32 t66[20]; S32 t65[20]; S32 t64[20]; S32 t6a[20]; S32 t6c[20];
    char pad430[0x480 - 0x430]; S32 slot[20]; S32 state[20]; char pad520[0x20];
    GP(Arr) arr[5]; S32 size[5]; char pad568[0x60c - 0x568];
};
extern "C" {
extern Mgr lbl_803D62B4;
int fn_80273AA0(int, int, int);
int fn_80274F60(int, const char*, int, int);
void fn_8028CDF8(int, int, int, Arr*);
}
// size[i] = smallest power of two above the element count, 0 for an empty array
#define FIT(i) \
    if (lbl_803D62B4.arr[i]->count == 0) { \
        lbl_803D62B4.size[i] = 0; \
    } else { \
        lbl_803D62B4.size[i] = 1; \
        while (lbl_803D62B4.size[i] <= lbl_803D62B4.arr[i]->count) lbl_803D62B4.size[i] *= 2; \
    }
extern "C" int fn_8028C864(int id)
{
    int k;
    for (k = 0; k < 20; k++)
        if (lbl_803D62B4.slot[k] == 0) break;
    if (k == 20) return 0;
    int h = fn_80273AA0(id, 0, 0);
    if (!h) return 0;
    for (int j = 0; j < 20; j++)
        if (lbl_803D62B4.slot[j] == h) return h;
    lbl_803D62B4.slot[k] = h;
    lbl_803D62B4.state[k] = fn_80274F60(0x82, "1000", h, 0);
    lbl_803D62B4.t66[k] = fn_80274F60(0x66, "1000", h, 0);
    lbl_803D62B4.t64[k] = fn_80274F60(0x64, "1000", h, 0);
    lbl_803D62B4.t65[k] = fn_80274F60(0x65, "1000", h, 0);
    lbl_803D62B4.t6a[k] = fn_80274F60(0x6a, "1000", h, 0);
    lbl_803D62B4.t6c[k] = fn_80274F60(0x6c, "1000", h, 0);
    fn_8028CDF8(h, k, 0x88, lbl_803D62B4.arr[0]);
    fn_8028CDF8(h, k, 0x85, lbl_803D62B4.arr[1]);
    fn_8028CDF8(h, k, 0x84, lbl_803D62B4.arr[2]);
    fn_8028CDF8(h, k, 0x8a, lbl_803D62B4.arr[3]);
    fn_8028CDF8(h, k, 0x8b, lbl_803D62B4.arr[4]);
    FIT(0)
    FIT(1)
    FIT(2)
    FIT(3)
    FIT(4)
    return h;
}
