#include "port/types.h"
extern "C" char* fn_8028AC10(void);
// Script: stores the address returned by fn_8028AC10 in the owner's block at +0xd8.
extern "C" void Actor__SetBaseAmbientLight(char* o)
{
    char* p = PORT_F(GP(char), o, 0xc8);
    PORT_F(GP(char), p, 0xd8) = fn_8028AC10();
}
