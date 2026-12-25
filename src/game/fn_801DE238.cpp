#include "port/types.h"
extern "C" {
extern F32 lbl_8037C9E8[];
float ts_PopFloat(void* o, int ch);
float fn_801B6C00(float a, float b, float c);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes fn_801B6C00(default, channel float, owner's value +0x534).
extern "C" void Mover__BallisticYVelocityToReachHeight(char* o, int ch)
{
    float f = ts_PopFloat(o, ch);
    char* g = PORT_F(char*, o, 0xc8);
    ts_PushFloat(o, ch, fn_801B6C00(lbl_8037C9E8[0], f, PORT_F(F32, g, 0x534)));
}
