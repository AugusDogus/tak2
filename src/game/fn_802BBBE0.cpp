#include "port/types.h"
struct Color { unsigned char r, g, b, a; };
struct Gfx { char pad[0x10]; F32 nearZ, farZ; };
extern "C" {
extern const F32 lbl_8038499C[];       // 0.0f
extern const F32 lbl_803849A0[];
extern S32 lbl_803A9654[4];              // fog types
extern Gfx gScreenWidth;
int fn_802B1C34(int);                    // render state value
float fn_802B1F78(int);                  // state value as float
void fn_802B209C(Color*, unsigned);      // unpack colour  // out a1=1
void GXSetFog(int, float, float, float, float, Color);   // GXSetFog
}
// Apply the fog render states.
extern "C" void RenderState__ApplyFog(void)
{
    float start, end, nearZ, farZ;
    nearZ = farZ = start = end = lbl_8038499C[0];
    int type;
    unsigned mode;
    if (fn_802B1C34(9) == 1 && (mode = fn_802B1C34(10)) <= 3) {
        type = lbl_803A9654[mode];
        start = fn_802B1F78(fn_802B1C34(0xc));
        end = fn_802B1F78(fn_802B1C34(0xd));
        nearZ = gScreenWidth.nearZ;
        if (fn_802B1C34(0x10) == 1) farZ = lbl_803849A0[0];
        else farZ = gScreenWidth.farZ;
    } else {
        type = 0;
    }
    Color c;
    fn_802B209C(&c, fn_802B1C34(0xb));
    Color col;
    col.r = c.r;
    col.g = c.g;
    col.b = c.b;
    col.a = 0xff;
    GXSetFog(type, start, end, nearZ, farZ, col);
}
