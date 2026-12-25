#include "port/types.h"
extern "C" {
extern char lbl_80382E08[], lbl_80382B9C[];
int fn_8026C088(void* o, void* t, unsigned a, int b);
}
struct Reg {
    S32 f0, f4;
    GP(void) slots[32];
    S32 f88, f8c, f90, f94;
    GP(char) vt;
};
// Constructor: clears the 32 slots, sets the table pointer and the defaults; returns the object.
extern "C" Reg* fn_8026BEE0(Reg* o)
{
    o->vt = lbl_80382E08;
    o->f4 = 0;
    for (int i = 0; i < 32; i++) o->slots[i] = 0;
    o->f0 = 0;
    fn_8026C088(o, lbl_80382B9C, 0x80000000, 1);
    o->f88 = -1;
    o->f8c = 0;
    o->f90 = 0;
    o->f94 = 0;
    return o;
}
