#include "port/types.h"
extern "C" { extern char lbl_803780A5[]; }   // the C library's _ctype_ + 1
static inline int Lower(int c) { if (*(char*)(c + (unsigned)lbl_803780A5) & 1) c += 0x20; return c; }
extern "C" int fn_802D64E0(const signed char* a, const unsigned char* b)
{
    if (a == (const signed char*)b) return 0;
    if (a && !b) return *a;
    if (b && !a) return -(signed char)*b;
    int i = 0;
    int cb;
    while (Lower(a[i]) == Lower((signed char)(cb = b[i]))) {
        if (a[i] == 0) return 0;
        i++;
    }
    return (signed char)b[i] - a[i];
}
