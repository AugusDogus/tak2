#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
extern "C" { extern U16 lbl_80405828; extern S32 lbl_804058E4; int fn_802BCDF0(int a, void* b, int c, int d); void fn_802BFDA8(int a, int b, int c, int d); void fn_802BFEB4(int a, int b, int c); void fn_802C00C0(int a, int b, int c); void fn_80323820(int a, int b); }
struct R { char b0c, pad; U16 h0e; char b10, b11, b12, b13, b14, b15; };
struct G { char pad[0x10]; S32 c10; char pad2[0xc]; S32 c20; };
extern "C" void fn_80298280(int id) {
    if (id != lbl_80405828) {
        lbl_80405828 = id;
        if (id) {
            char buf[0x10];
            *(char*)(buf + 4) = 1;
            *(char*)(buf + 0xd) = 0;
            *(U16*)(buf + 6) = id;
            *(char*)(buf + 8) = 3;
            int h = fn_802BCDF0(lbl_804058E4, buf, 0, 0);
            fn_802BFDA8(lbl_80405828, 0, 0, 0);
            fn_802BFEB4(lbl_80405828, 1, 0);
            fn_802C00C0(lbl_80405828, 0, 0);
            G* g = (G*)lbl_804058E4;
            if (g->c20 == 0) {
                if (g->c10 != h) {
                    fn_80323820(h, *(S32*)(h + 0xb14));
                    g->c10 = h;
                }
            }
        }
    }
}
