#include "port/types.h"
extern "C" int fn_802AF19C(void* p, unsigned char* out, int a);
// Returns the byte produced by the lookup.
extern "C" unsigned char CActor_GetBoneMatrixAlt(char* o, int a)
{
    unsigned char t;
    fn_802AF19C(PORT_F(char*, PORT_F(char*, o, 0x80), 0xc), &t, a);
    return t;
}
