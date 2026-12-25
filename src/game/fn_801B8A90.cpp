#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
struct R8 { S32 a, b; R8() { a = 0; } };
struct R84 { char pad[0x80]; S32 f; };
inline void* operator new[](unsigned, void* p) { return p; }
extern "C" {
extern S32 lbl_8040560C; extern GP(R8) lbl_80405610; extern GP(R84) lbl_80405614; extern S32 lbl_80405618; extern S32 lbl_80405624;
void* fn_801BA0CC(int, int); int fn_801B7C34();
}
extern "C" void fn_801B8A90(int n) {
    lbl_8040560C = n;
    if (!n) {
        lbl_80405610 = 0;
    } else {
        void* mem = fn_801BA0CC(n * 8, 8);
        lbl_80405610 = new (mem) R8[lbl_8040560C];
    }
    int cnt = fn_801B7C34();
    lbl_80405618 = cnt;
    if (!cnt) {
        lbl_80405614 = 0;
    } else {
        R84* b = (R84*)fn_801BA0CC(cnt * 0x84, 8);
        lbl_80405614 = b;
        for (int i = 0; i < lbl_80405618; i++) b[i].f = 0;
    }
    lbl_80405624 = 0;
}
