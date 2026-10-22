#include "port/types.h"
#include "game/vtab.h"
// Lowers the limit at +0xc of the record (+0x160) to the value at +0x170 when smaller.
extern "C" void fn_80251C28(char* o)
{
    char* p = PORT_F(char*, o, 0x160);
    unsigned v = PORT_F(U32, o, 0x170);
    if (v < PORT_F(U32, p, 0xc)) PORT_F(U32, p, 0xc) = v;
}
