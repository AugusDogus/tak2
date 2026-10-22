#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_802D3ED8(void* p, int a, int b, int c, int d);
extern "C" void fn_802D0E98(char* o, int i, int a, int b, int c, int d)
{
    int off = i * 0x540 + 0x6be0;
    char* p = o + off;
    fn_802D3ED8(p + 0x1ac, a, b, c, d);
    fn_802D3ED8(p + 0x348, a, b, c, d);
}
