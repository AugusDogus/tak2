#include "port/types.h"
extern "C" { void fn_802C1760(char* buf, int a, int n, void* out, S32* px); int fn_801C9088(int a, void* b, char* c, int d, int e, int f); }
struct T { char d[12]; T() {} };
extern "C" int Contact__GetPlaneEx(int a, int b, int c, int d) {
    if (!a) return 0;
    T out[20];
    char buf[0x10];
    int x;
    fn_802C1760(buf, a, 0x14, out, &x);
    return fn_801C9088(x, out, buf, b, c, d) == 3;
}
