#include "port/types.h"
extern "C" int Skeleton__GetBoneById(void* p, int);
// Queries the object at +0xc of the owner.
extern "C" int fn_8023B9D0(char* o, int pa4)
{
    return Skeleton__GetBoneById(PORT_F(char*, PORT_F(char*, o, 0x80), 0xc), pa4);
}
