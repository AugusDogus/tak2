#include "port/types.h"
extern "C" int fn_802AF19C(void* p, int a, int b);
// Returns whether the lookup succeeds (arguments swapped).
extern "C" int CActor_GetBoneMatrix(char* o, int a, int b)
{
    return fn_802AF19C(PORT_F(char*, PORT_F(char*, o, 0x80), 0xc), b, a) != 0;
}
