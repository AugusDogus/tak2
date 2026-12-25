#include "port/types.h"
struct Color { unsigned char r, g, b, a; };
extern "C" {
extern const F32 lbl_80384998[];               // 255.0
float fn_802B1F78(int);                  // bits as float
void GXSetTevKColor(int, Color);            // channel material colour
void fn_802B20C0(int, int);              // set render state entry
}
// Render state 0x1e: white material colour on channel 0 with alpha = value * 255.
extern "C" void RenderState__SetKonstAlpha0(int v)
{
    Color c;
    c.r = 0xff;
    c.g = 0xff;
    c.b = 0xff;
    c.a = (int)(fn_802B1F78(v) * lbl_80384998[0]);
    GXSetTevKColor(0, c);
    fn_802B20C0(0x1e, v);
}
