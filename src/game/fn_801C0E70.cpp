#include "port/types.h"
extern "C" {
void* fn_801C0F24(void*);
void fn_80264AB4(void*, GP(void)*);
void fn_8026A5CC(void*, int);            // release
}
// Release a parameter handle (through its program when it has one) and clear it.
extern "C" void fn_801C0E70(GP(void)* ph)
{
    if (*ph) {
        void* p = fn_801C0F24(*ph);
        if (p) fn_80264AB4(p, ph);
        else if (*ph) fn_8026A5CC(*ph, 3);
        *ph = 0;
    }
}
