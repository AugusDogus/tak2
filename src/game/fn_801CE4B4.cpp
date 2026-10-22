#include "port/types.h"
extern "C" {
int fn_801CE3A8(void* t, const char* name, int len);
void fn_80191044(void* d, const void* s, int n);   // memcpy
}
struct StrBase {
    S32 count;
    virtual const char* Get(int i);
};
// Copy a table entry into buf (size bytes): the entry equal to buf when it exists (returns its index), else entry idx, falling back to entry 0.
extern "C" int fn_801CE4B4(StrBase* t, char* buf, int idx, int size)
{
    int r = fn_801CE3A8(t, buf, size - 1);
    if (r >= 0) return r;
    const char* s;
    if (idx >= 0 && idx < t->count) {
        s = t->Get(idx);
        if (!s) idx = -1;
    }
    if (idx < 0 || idx >= t->count) {
        idx = 0;
        s = t->Get(0);
    }
    if (s == 0) {
        buf[0] = 0;
    } else {
        fn_80191044(buf, s, size - 1);
        buf[size - 1] = 0;
    }
    return idx;
}
