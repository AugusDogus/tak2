#include "port/types.h"
extern "C" { int fn_802DF580(void* a, void* p, void* buf); int fn_802DEF9C(void* a, void* p); void fn_802E1F10(void* b, int i, int x, int y, float f1, float f2, float f3, float f4); void fn_802E1FF8(void* b, int i, float f1, float f2); }
extern "C" int fn_802DF448(void* a, void* b, char* o) {
    char* p = o + 0x1d8;
    int i = 0;
    char* q = o + 0x290;
    char* r = o + 0x268;
    int n = 6;
    char buf[0x20];
    do {
        if (fn_802DF580(a, p, buf)) {
            int x = fn_802DEF9C(a, r);
            int y = fn_802DEF9C(a, q);
            fn_802E1F10(b, i, x, y, *(F32*)(p + 0x90), *(F32*)(p + 0x94), *(F32*)(p + 0xb8), *(F32*)(p + 0xbc));
            fn_802E1FF8(b, i, *(F32*)(p + 0xe0), *(F32*)(p + 0xe4));
            i++;
        }
        q += 0xe8; r += 0xe8; p += 0xe8;
    } while (--n);
    return 1;
}
