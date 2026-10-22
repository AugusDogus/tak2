#include "port/types.h"
struct State { S32 dirty; S32 value; S32 locked; };
extern "C" State lbl_803DAA44[31];       // render state entries
// Mark entry i dirty unless it is locked.
extern "C" void fn_802B1C0C(int i)
{
    State* s = &lbl_803DAA44[i];
    if (!s->locked) s->dirty = 1;
}
