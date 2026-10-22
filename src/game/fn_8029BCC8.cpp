#include "port/types.h"
#include "game/vtab.h"
struct S { char a[4]; GP(char) arr[33]; S32 cnt; };
extern "C" {
extern S lbl_803D6B0C;
void* memset(void* p, int c, unsigned n);
}
extern "C" void fn_8029BCC8(char* o)
{
    S* s = &lbl_803D6B0C;
    s->arr[s->cnt++] = o;
    memset(o + 0x34c, 0, 0x5c);
}
