#include "port/types.h"
extern "C" {
extern F32 lbl_8037C98C[], lbl_8037C990[], lbl_8037C994[];
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2*pi
float fn_802AB6B8(void* o, int ch);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the channel angle relative to the owner's heading (+0x2a4 of its block), 0 when out of range (|a| > 1000), wrapped into [-pi, pi].
extern "C" void fn_801DA5FC(char* o, int ch)
{
    float a = fn_802AB6B8(o, ch) - PORT_F(F32, PORT_F(char*, o, 0xc8), 0x2a4);
    if (a > lbl_8037C98C[0] || a < lbl_8037C990[0]) a = lbl_8037C994[0];
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    fn_802AB5A4(o, ch, a);
}
