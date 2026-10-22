#include "port/types.h"
extern "C" void fn_8026F9B8(char* o, int i)
{
    int off = i * 4;
    char* t = o + 0x16c;
    PORT_F(S32, o, 0x168) = *(S32*)(t + off);
}
