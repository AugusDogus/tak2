#include "port/types.h"
struct Table { U16 count, flags; GP(void) items[1]; };
static inline U32 Swap32(U32 v)
{
    U32 r;
    char* s = (char*)&v;
    char* d = (char*)&r;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    return r;
}
static inline char* Bytes(U16& v) { return (char*)&v; }
static inline void Swap(U16& x)
{
    U16 v = x;
    U16 r;
    char* s = Bytes(v);
    char* d = Bytes(r);
    d[0] = s[1];
    d[1] = s[0];
    x = r;
}
// Byte-swap the header of a loaded table and turn the offsets of a pointer table into addresses.
extern "C" void fn_80275A68(Table* t)
{
    Swap(t->count);
    Swap(t->flags);
    if (t->flags & 1) {
        t->flags |= 4;
        for (U16 i = 0; i < t->count; i++)
            t->items[i] = (char*)t + Swap32((U32)t->items[i]);
    }
}
