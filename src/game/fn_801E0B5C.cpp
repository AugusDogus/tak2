#include "port/types.h"
extern "C" {
extern F32 lbl_8037CA58[], lbl_8037CA5C[], lbl_8037CA60[];
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2*pi
float ts_PopFloat(void* o, int ch);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the angle difference (second - first channel angle) wrapped into [-pi, pi] (the default when it is out of range).
extern "C" void Math__AngleDelta(char* o, int ch)
{
    float b0 = ts_PopFloat(o, ch);
    float a = ts_PopFloat(o, ch) - b0;
    if (a > lbl_8037CA58[0] || a < lbl_8037CA5C[0]) a = lbl_8037CA60[0];
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    ts_PushFloat(o, ch, a);
}
