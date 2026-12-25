#include "port/types.h"
extern "C" {
extern F32 lbl_80406F68;   // pi
float ts_PopFloat(void* o, int ch);
float atan2f(float x, float z);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the heading from the owner's block position (+0x3c, +0x34) to the channel point (first = z, second = x).
extern "C" void GetYAngleToTarget(char* o, int ch)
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
    ts_PushFloat(o, ch, r);
}
