#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void* fn_801BB8D8(unsigned n);
void* fn_802C0E68(void* p);
void fn_802C1028(void* o, int a, int b, int c);
}
extern "C" void fn_802C0C28(GP(void)* o, int a, int b, int c)
{
    void* m = fn_801BB8D8(0x8c);
    void* r = fn_802C0E68(m);
    *o = r;
    fn_802C1028(r, a, b, c);
}
