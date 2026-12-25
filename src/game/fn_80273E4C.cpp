#include "port/types.h"
extern "C" {
char* fn_8027342C(int n);
char* fn_8027345C(void);
int fn_802737C0(void* name, int a);
int Database__FindObjectByType(void* n, int a, int b, int c, int d, int e, int f, S32* g);
}

extern "C" int fn_80273E4C(int a, int b)
{
    S32 out;
    char* n = fn_8027342C(0xc);
    while (n && fn_802737C0(n + 0x11, a)) n = fn_8027345C();
    if (n) {
        Database__FindObjectByType(n, 0xfffe, 0, 0, b, 0, 0, &out);
        return out;
    }
    return 0;
}
