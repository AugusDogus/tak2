#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_802105E0(void* p);
struct Ob { char d[0xc]; VS5(a) virtual void Reset(int v); };   // vptr at +0xc, slot 5
// Stores the value at +0x10, resets through the virtual and refreshes the member at +0x9c.
extern "C" void fn_80210F9C(char* o, int v)
{
    PORT_F(S32, o, 0x10) = v;
    ((Ob*)o)->Reset(0);
    fn_802105E0(o + 0x9c);
}
