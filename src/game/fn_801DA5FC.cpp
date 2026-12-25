#include "port/types.h"
extern "C" {
extern F32 lbl_8037C98C[], lbl_8037C990[], lbl_8037C994[];
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2*pi
float ts_PopFloat(void* o, int ch);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the channel angle relative to the owner's heading (+0x2a4 of its block), 0 when out of range (|a| > 1000), wrapped into [-pi, pi].
extern "C" void Simple__GetDeltaYAngle(char* o, int ch)
{
    float a = ts_PopFloat(o, ch) - PORT_F(F32, PORT_F(char*, o, 0xc8), 0x2a4);
    if (a > lbl_8037C98C[0] || a < lbl_8037C990[0]) a = lbl_8037C994[0];
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    ts_PushFloat(o, ch, a);
}
