#include "port/types.h"
extern "C" { int fn_80307FE8(char* d, int a, void* b, ...); int fn_802DF580(int a, void* p, void* out); int fn_802E0A08(void* a, char* b, void* c, int d, void* e); }
struct E { char c[4]; E() {} };
struct Arr { E e[6]; char d[0x34 * 6 - 24]; };
extern "C" int fn_802DF2E0(int a, void* b, char* o) {
    char sbuf[0x140];
    char* sp = sbuf;
    fn_80307FE8(sp, a, o + 0x68);
    Arr arr;
    char* out = (char*)&arr;
    int n = 0;
    char* p = o + 0x1d8;
    int cnt = 6;
    do {
        if (fn_802DF580(a, p, out)) { out += 0x34; n++; }
        p += 0xe8;
    } while (--cnt);
    *(S32*)(o + 0x748) = n;
    if (n && *(unsigned char*)(o + 0x158)) return fn_802E0A08(b, sp, o + 0x158, n, &arr);
    else return fn_802E0A08(b, sp, 0, 0, 0);
}
