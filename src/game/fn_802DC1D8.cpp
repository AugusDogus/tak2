#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_802D2124(void* p, int a);
extern "C" void fn_802DC1D8(char* o, int a)
{
    fn_802D2124(o + 0x670, 2);
    fn_802D2124(o + 0x4d4, 2);
    fn_802D2124(o + 0x338, 2);
    fn_802D2124(o + 0x19c, 2);
    fn_802D2124(o, a);
}
