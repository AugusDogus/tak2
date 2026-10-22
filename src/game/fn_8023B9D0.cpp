#include "port/types.h"
extern "C" int fn_802AD9D8(void* p, int);
// Queries the object at +0xc of the owner.
extern "C" int fn_8023B9D0(char* o, int pa4)
{
    return fn_802AD9D8(PORT_F(char*, PORT_F(char*, o, 0x80), 0xc), pa4);
}
