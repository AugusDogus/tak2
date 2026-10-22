#include "port/types.h"
#include "game/vtab.h"
// Sets the top flag (0x40000000) in the word at +0x10.
extern "C" void fn_8027534C(char* p)
{
    if (p) PORT_F(U32, p, 0x10) = PORT_F(U32, p, 0x10) | 0x40000000;
}
