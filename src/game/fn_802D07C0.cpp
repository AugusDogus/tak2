#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_802D3ED8(void* p, int a, int b, int c, int d);
extern "C" void fn_802D07C0(char* o, int a, int b, int c, int d)
{
    fn_802D3ED8(o + 0x5c80, a, b, c, d);
    fn_802D3ED8(o + 0x6018, a, b, c, d);
    fn_802D3ED8(o + 0x61b4, a, b, c, d);
}
