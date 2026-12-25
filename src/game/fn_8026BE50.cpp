// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
extern "C" { extern char lbl_803780A5[]; }   // the C library's _ctype_ + 1
static inline int Lower(int c) { if (*(char*)(c + (unsigned)lbl_803780A5) & 1) c += 0x20; return c; }
// Case-insensitive prefix comparison (stops at either end): 0 when equal so far, else difference of the first mismatching bytes.
extern "C" int fn_8026BE50(const char* a, const char* b)
{
    while (*a && *b) {
        if (Lower(*a) != Lower(*b)) return *b - *a;
        a++;
        b++;
    }
    return 0;
}
