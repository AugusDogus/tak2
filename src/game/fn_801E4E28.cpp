#include "port/types.h"
extern "C" {
int fn_801B6534(void* a, void* b, int c, void* d, int e, int g, float f);
void CSimple_UpdateCollisionMask(void* o);
}
// Stores the float at +0x68 and starts the transition (+0x538) from the position/vector; returns the new state.
extern "C" int fn_801E4E28(char* o, int a, float f)
{
    char* v = o + 0x64;
    PORT_F(F32, v, 4) = f;
    fn_801B6534(o + 0x538, o + 0x34, a, v, 0, 0, PORT_F(F32, o, 0x534));
    PORT_F(S32, o, 0x51c) = PORT_F(S32, o, 0x538);
    CSimple_UpdateCollisionMask(o);
    return PORT_F(S32, o, 0x51c);
}
