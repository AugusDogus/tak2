#include "port/types.h"
extern "C" {
extern S32 gShadows;
float ts_PopFloat(void* o, int ch);
int fn_802E8418(int g, int h, float a, float b);
}
// Passes the two channel floats (second first) with a global and the owner's handle (+0x3f4) to fn_802E8418.
extern "C" int Simple__ShadowAlphaToTarget(char* o, int ch)
{
    float a = ts_PopFloat(o, ch);
    float b = ts_PopFloat(o, ch);
    return fn_802E8418(gShadows, PORT_F(S32, PORT_F(char*, o, 0xc8), 0x3f4), b, a);
}
