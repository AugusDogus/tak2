#include "port/types.h"
extern "C" void fn_8026F9CC(char* o, int i)
{
    int off = i * 4;
    char* t = o + 0x16c;
    int z = 0;
    *(S32*)(t + off) = z;
}
