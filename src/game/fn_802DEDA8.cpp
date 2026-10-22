#include "port/types.h"
extern "C" {
extern char lbl_80389EC0[];
extern char lbl_80389EC8[];
extern char lbl_80389ECC[];
extern F32 lbl_80389ED4[];
extern GP(void) lbl_804056A0;
void* fn_802DEF14(void*, int, char*, void*);
void fn_801C2AE0(void*, int, void*, F32*, int, int, int, int, float);
void fn_801C307C(void*, int, void*, F32*, int, int, int, int);
}
extern "C" void fn_802DEDA8(void* a, int b, int c, F32* d) {
    int tmp[16];
    fn_801C2AE0(lbl_804056A0, b, fn_802DEF14(a, c, lbl_80389EC0, tmp), d, 0, 0, -1, 0, lbl_80389ED4[0]);
    fn_801C2AE0(lbl_804056A0, b, fn_802DEF14(a, c, lbl_80389EC8, tmp), d + 1, 0, 0, -1, 0, lbl_80389ED4[0]);
    fn_801C307C(lbl_804056A0, b, fn_802DEF14(a, c, lbl_80389ECC, tmp), d + 2, 0x1f, 0, -1, 0);
}
