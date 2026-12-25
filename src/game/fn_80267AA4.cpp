#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_80267DC0(void* o, int a);
struct Ob { char d[0x54]; VS5(a) virtual void Go(); };   // vptr at +0x54, slot 5
// Runs the virtual and refreshes; a virtual whose caller reads the int result (PORT 2026-10-06).
extern "C" int Voice3D__Start(char* o)
{
    ((Ob*)o)->Go();
    return fn_80267DC0(o, 0);
}
