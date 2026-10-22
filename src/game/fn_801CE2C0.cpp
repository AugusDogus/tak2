#include "port/types.h"
extern "C" void fn_80191044(void* d, const void* s, int n);   // memcpy
struct StrEntry { GP(char) s; S32 pad; };
struct StrTab { S32 count; char vp[4]; GP(StrEntry) items; };
// Append a copy of the first len bytes of s; returns 0 when allocation failed.
extern "C" int fn_801CE2C0(StrTab* t, const char* s, int len)
{
    int r;
    t->items[t->count].s = new char[len + 1];
    if (t->items[t->count].s) {
        fn_80191044(t->items[t->count].s, s, len);
        t->items[t->count].s[len] = 0;
        t->items[t->count].pad = 0;
        t->count++;
        r = 1;
    } else
        r = 0;
    return r;
}
