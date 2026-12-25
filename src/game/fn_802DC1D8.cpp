#include "port/types.h"
#include "game/vtab.h"
extern "C" void CMenuItem_dtor(void* p, int a);
extern "C" void fn_802DC1D8(char* o, int a)
{
    CMenuItem_dtor(o + 0x670, 2);
    CMenuItem_dtor(o + 0x4d4, 2);
    CMenuItem_dtor(o + 0x338, 2);
    CMenuItem_dtor(o + 0x19c, 2);
    CMenuItem_dtor(o, a);
}
