#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_802D24E4(void* p, int a, int b, int c, int d, int e);
extern "C" void fn_802CC9C4(char* o, int a, int b, int c)
{
    fn_802D24E4(o + 0x1b0, b, c, 0, 1, 1);
    fn_802D24E4(o + 0x2f20, b, c + 9, 0, 1, 1);
}
