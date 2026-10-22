#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_802D3ED8(void* p, int a, int b, int c, int d);
extern "C" void fn_802C8E84(char* o, int a, int b, int c, int d)
{
    char* p = o + 0x4e4;
    unsigned i = 0;
    do {
        fn_802D3ED8(p, a, b, c, d);
        i++;
        p += 0x540;
    } while (i <= 11);
}
