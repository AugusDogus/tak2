#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_8027342C(int n);
char* fn_8027345C(void);
int fn_802737C0(void* name, int a);
int fn_802735E8(void* n, int a, int b, int c, int d, int e, int f, S32* g);
}
// Finds the node whose name matches and queries it; returns the output value.
extern "C" int fn_80273E4C(int a, int b)
{
    int out;
    char* n = fn_8027342C(0xc);
    for (;;) {
        if (!n) return 0;
        if (fn_802737C0(n + 0x11, a)) {
            n = fn_8027345C();
            continue;
        }
        break;
    }
    fn_802735E8(n, 0xfffe, 0, 0, b, 0, 0, &out);
    return out;
}
