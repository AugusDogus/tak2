#include "port/types.h"
// Keeps the low 24 bits of the word at +0x108.
extern "C" void fn_8020BE38(char* o)
{
    PORT_F(U32, o, 0x108) &= 0xffffff;
}
