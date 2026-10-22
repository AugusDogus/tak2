#include "port/types.h"
extern "C" {
extern const F32 lbl_8037A208[];       // 255
void fn_802B5854(void*, void*, unsigned char*);
}
struct V3 { F32 x, y, z; };
// Colour from a float RGB vector (0..1) as opaque RGBA bytes.
extern "C" void fn_801BDAC0(void* a, void* b, const V3* c)
{
    float k = lbl_8037A208[0];
    unsigned char rgba[4];
    rgba[3] = 0xff;
    rgba[0] = (int)(c->x * k);
    rgba[1] = (int)(c->y * k);
    rgba[2] = (int)(c->z * k);
    fn_802B5854(a, b, rgba);
}
