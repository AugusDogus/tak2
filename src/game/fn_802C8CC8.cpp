#include "port/types.h"
#include "game/vtab.h"
extern "C" void CMenuItem_SetColor(void* p, float a, float b, float c, float d);
extern "C" void fn_802C8CC8(char* o, float a, float b, float c, float d)
{
    char* p = o + 0x4e4;
    unsigned i = 0;
    do {
        CMenuItem_SetColor(p, a, b, c, d);
        i++;
        p += 0x540;
    } while (i <= 11);
}
