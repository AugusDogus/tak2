#include "port/types.h"
extern "C" {
extern F32 lbl_80406F6C;   // 2*pi
extern F32 lbl_80406F68;   // pi
float ts_PopFloat(void* o, int ch);
float atan2f(float x, float z);
void ts_PushFloat(void* o, int ch, float v);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
// Pushes the heading to the channel point relative to the owner's own heading (+0x2a4), wrapped into [-pi, pi] (0 when out of range).
extern "C" void GetDeltaYAngleToTarget(char* o, int ch)
{
    float a = ts_PopFloat(o, ch);
    float b = ts_PopFloat(o, ch);
    char* g = PORT_F(char*, o, 0xc8);
    float z = a - PORT_F(F32, g, 0x3c);
    float x = b - PORT_F(F32, g, 0x34);
    float r;
    if (z == 0.0f) {
        if (x == 0.0f) {
            r = 0.0f;
        } else if (!(x <= 0.0f)) {
            r = lbl_80406F68 * 0.5f;
        } else {
            r = -lbl_80406F68 * 0.5f;
        }
    } else {
        r = atan2f(x, z);
    }
    ts_PushFloat(o, ch, WrapPi(r - PORT_F(F32, g, 0x2a4)));
}
