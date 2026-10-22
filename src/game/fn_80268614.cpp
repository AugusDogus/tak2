#include "port/types.h"
#include "game/vtab.h"
struct Ob { char d[0x54]; VS5(a) virtual void Go(); };   // vptr at +0x54, slot 5
// Runs the virtual; returns 1.
extern "C" int fn_80268614(char* o)
{
    ((Ob*)o)->Go();
    return 1;
}
