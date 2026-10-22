#include "port/types.h"
extern "C" int fn_802AF3BC(void* p, int, int);
// Queries the object at +0xc of the owner.
extern "C" int fn_8023BCA4(char* o, int pa4, int pa5)
{
    return fn_802AF3BC(PORT_F(char*, PORT_F(char*, o, 0x80), 0xc), pa4, pa5);
}
