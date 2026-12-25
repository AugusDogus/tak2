#include "port/types.h"
extern "C" {
extern F32 lbl_8037CA48[];
float ts_PopFloat(void* o, int ch);
float sqrtf(float x);
void ts_PushFloat(void* o, int ch, float v);
}
// Moves a distance a from the channel point (b, c) towards the owner's block position (+0x3c, +0x34) and pushes the result (b, c unchanged when a is 0).
extern "C" void GetIntermediatePoint(char* o, int ch)
{
    float a = ts_PopFloat(o, ch);
    float b = ts_PopFloat(o, ch);
    float c = ts_PopFloat(o, ch);
    float k = 0.0f;
    if (a == k) {
        ts_PushFloat(o, ch, c);
        ts_PushFloat(o, ch, b);
    } else {
        char* g = PORT_F(char*, o, 0xc8);
        float dz = PORT_F(F32, g, 0x3c) - b;
        float dx = PORT_F(F32, g, 0x34) - c;
        float len = sqrtf(dx * dx + dz * dz);
        if (len == k) {
            dz = a;
            len = dz;
        }
        float t = a / len;
        dz *= t;
        ts_PushFloat(o, ch, dx * t + c);
        ts_PushFloat(o, ch, b + dz);
    }
}
