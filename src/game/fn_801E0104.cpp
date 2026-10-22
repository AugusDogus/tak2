// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
extern "C" {
extern F32 lbl_8037CA30[], lbl_8037CA34[];
extern F32 lbl_8037CA38[], lbl_8037CA3C[];
extern F32 lbl_80406F6C;   // 2*pi
extern F32 lbl_80406F68;   // pi
float fn_802AB6B8(void* o, int ch);
float fn_8018C24C(float x, float z);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the heading to the channel point relative to the owner's own heading (+0x2a4), wrapped into [-pi, pi] (0 when out of range).
extern "C" void fn_801E0104(char* o, int ch)
{
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    char* g = PORT_F(char*, o, 0xc8);
    float z = a - PORT_F(F32, g, 0x3c);
    float x = b - PORT_F(F32, g, 0x34);
    float k = lbl_8037CA30[0];
    float r;
    if (z == k) {
        if (x == k) r = k;
        else if (x <= k) r = -lbl_80406F68 * lbl_8037CA34[0];
        else r = lbl_80406F68 * lbl_8037CA34[0];
    } else {
        r = fn_8018C24C(x, z);
    }
    r = r - PORT_F(F32, g, 0x2a4);
    if (r > lbl_8037CA38[0] || r < lbl_8037CA3C[0]) r = lbl_8037CA30[0];
    while (r < -lbl_80406F68) r += lbl_80406F6C;
    while (r > lbl_80406F68) r -= lbl_80406F6C;
    fn_802AB5A4(o, ch, r);
}
