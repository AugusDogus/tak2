#include "port/types.h"
struct O { S32 i0; S32 pad; S32 i8; char pad2[0x54]; GP(char) s60; GP(char) s64; S32 pad3; S32 arr[2]; };
extern "C" {
int fn_80190E70(const char*);
void fn_80190DEC(char*, const char*);
}
extern "C" int fn_801ACE54(O* o, const char* a, const char* name, int b)
{
    if ((unsigned)fn_80190E70(name) > 0x1f) return 0xb;
    fn_80190DEC(o->s60, a);
    fn_80190DEC(o->s64, name);
    S32* p = o->arr;
    do {
        *p = 0xd;
        p++;
    } while (p <= &o->arr[1]);
    o->i8 = b;
    o->i0 = 1;
    return 0;
}
