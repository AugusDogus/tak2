#include "port/types.h"
struct O {
    F32 f0, f4, f8, fc, f10, f14;
    char pad[0x68 - 0x18];
    S32 i68;
    char pad2[0x88 - 0x6c];
    S32 i88;
    char sub8c[4];
};
extern "C" {
extern F32 lbl_80384854[];
extern F32 lbl_80384858[];
extern F32 lbl_8038485C[];
extern F32 lbl_80384860[];
extern F32 lbl_80384864[];
extern F32 lbl_80384868[];
void fn_802C1404(char*);
void* memset(void*, int, unsigned);
void fn_802B6F70(O*, int);
}
extern "C" O* View__InitOffscreen(O* o) {
    fn_802C1404(o->sub8c);
    memset(o, 0, 0x278);
    if (o->fc != lbl_80384854[0]) { o->fc = lbl_80384854[0]; o->i88 = 1; o->i68 = 1; }
    if (o->f8 != lbl_80384858[0]) { o->f8 = lbl_80384858[0]; o->i88 = 1; o->i68 = 1; }
    if (o->f0 != lbl_8038485C[0]) { o->f0 = lbl_8038485C[0]; o->i88 = 1; o->i68 = 1; }
    if (o->f4 != lbl_80384860[0]) { o->f4 = lbl_80384860[0]; o->i88 = 1; o->i68 = 1; }
    if (o->f10 != lbl_80384864[0]) { o->f10 = lbl_80384864[0]; o->i88 = 1; }
    if (o->f14 != lbl_80384868[0]) { o->f14 = lbl_80384868[0]; o->i88 = 1; }
    fn_802B6F70(o, 1);
    return o;
}
