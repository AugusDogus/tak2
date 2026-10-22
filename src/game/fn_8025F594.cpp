#include "port/types.h"
// Returns word i of the table at +0x10.
extern "C" int fn_8025F594(char* o, int i)
{
    int off = i * 4;
    char* t = o + 0x10;
    return *(S32*)(t + off);
}
