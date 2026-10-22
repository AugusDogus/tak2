#include "port/types.h"
#include "game/vtab.h"
extern "C" void* memset(void* p, int c, unsigned n);
// Clears the 0x54-byte record; returns it.
extern "C" char* fn_802776E0(char* o)
{
    memset(o, 0, 0x54);
    return o;
}
