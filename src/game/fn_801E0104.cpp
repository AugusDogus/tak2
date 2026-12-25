// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
extern "C" {
extern F32 lbl_80406F6C;   // 2*pi
extern F32 lbl_80406F68;   // pi
float fn_802AB6B8(void* o, int ch);
float fn_8018C24C(float x, float z);
void fn_802AB5A4(void* o, int ch, float v);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
// Pushes the heading to the channel point relative to the owner's own heading (+0x2a4), wrapped into [-pi, pi] (0 when out of range).
extern "C" void fn_801E0104(char* o, int ch)
{
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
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
        r = fn_8018C24C(x, z);
    }
    fn_802AB5A4(o, ch, WrapPi(r - PORT_F(F32, g, 0x2a4)));
}
