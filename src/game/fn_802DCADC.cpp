#include "port/types.h"
extern "C" { void fn_802DD8BC(void* a, void* b); int fn_802DDA0C(void* a, int b, int c, void* d); char* fn_802DDAD0(void* a, void* b, int c); int fn_8029AEA0(void* p, int a, int b); int strncpy(void* d, const char* s, int n); int Water__AddSurface(void* a, void* b); }
struct E { char c[4]; E() {} };
struct B { E e[6]; char d[0x738]; };
extern "C" int fn_802DCADC(void* a, int b, int c) {
    B buf;
    fn_802DD8BC(a, &buf);
    if (!fn_802DDA0C(a, b, c, &buf)) return 0;
    char* x = fn_802DDAD0(a, &buf, 0);
    if (!x) return 0;
    fn_8029AEA0(*(GP(void)*)(x + 0x8c), 0, 0);
    strncpy(*(GP(char)*)(x + 0xcc) + 0x20, (const char*)c, 0x20);   // c: a string address
    return Water__AddSurface(a, x);
}
