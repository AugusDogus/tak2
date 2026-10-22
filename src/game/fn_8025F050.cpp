#include "port/types.h"
#include "game/vtab.h"
struct Ob { char d[0x60]; VS8(a) VS8(b) virtual void Go(); };   // vptr at +0x60, slot 16
// Calls the virtual; returns 1.
extern "C" int fn_8025F050(char* o)
{
    ((Ob*)o)->Go();
    return 1;
}
