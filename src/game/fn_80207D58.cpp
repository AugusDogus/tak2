#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
extern "C" { int fn_80190E70(const char* s); void fn_80191044(void* d, const char* s, int n); extern S32 lbl_8037D498[]; extern char lbl_803D55A8[]; extern S32 lbl_80405780; int fn_801CE4B4(int a, char* b, int c, int d); int fn_80257444(int a, char* b, int c, int d); }
struct O { char pad[0x200]; S32 c200; };
extern "C" char* fn_80207D58(O* o, const char* s, int a) {
    if (fn_80190E70(s) != 0) fn_80191044(lbl_803D55A8, s, 0x40);
    else {
        ((S32*)lbl_803D55A8)[0] = lbl_8037D498[0];
        ((S32*)lbl_803D55A8)[1] = lbl_8037D498[1];
    }
    lbl_803D55A8[0x3f] = 0;
    int r;
    if (a) r = fn_801CE4B4(lbl_80405780, lbl_803D55A8, -1, 0x40);
    else r = fn_80257444(lbl_80405780, lbl_803D55A8, -1, 0x40);
    o->c200 = r;
    return lbl_803D55A8;
}
