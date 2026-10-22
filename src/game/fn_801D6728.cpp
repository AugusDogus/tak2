#include "port/types.h"
extern "C" int fn_8028AC10(void* o);
// Stores the result of fn_8028AC10 in the owner's block at +0xd8.
extern "C" void fn_801D6728(char* o)
{
    char* p = PORT_F(char*, o, 0xc8);
    PORT_F(S32, p, 0xd8) = fn_8028AC10(o);
}
