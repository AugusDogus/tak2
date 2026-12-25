#include "port/types.h"
struct O { S32 i0; S32 pad; S32 i8; char pad2[0x54]; GP(char) s60; GP(char) s64; S32 pad3; S32 arr[2]; };
extern "C" {
int strlen(const char*);
int strcpy(char*, const char*);
}
extern "C" int MemoryCard__Initialize(O* o, const char* a, const char* name, int b)
{
    if ((unsigned)strlen(name) > 0x1f) return 0xb;
    strcpy(o->s60, a);
    strcpy(o->s64, name);
    S32* p = o->arr;
    do {
        *p = 0xd;
        p++;
    } while (p <= &o->arr[1]);
    o->i8 = b;
    o->i0 = 1;
    return 0;
}
