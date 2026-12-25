#include "port/types.h"
struct Color { unsigned char r, g, b, a; };
extern "C" {
extern const F32 lbl_80384994[];               // 255.0
float fn_802B1F78(int);                  // bits as float
void GXSetTevKColor(int, Color);            // channel material colour
void fn_802B20C0(int, int);              // set render state entry
}
// Render state 0x1a: white material colour on channel 1 with alpha = value * 255.
extern "C" void RenderState__SetKonstAlpha1(int v)
{
    Color c;
    c.r = 0xff;
    c.g = 0xff;
    c.b = 0xff;
    c.a = (int)(fn_802B1F78(v) * lbl_80384994[0]);
    GXSetTevKColor(1, c);
    fn_802B20C0(0x1a, v);
}
