#include "port/types.h"
struct Col { U8 r, g, b, a; };
struct O { char pad[0x34]; S32 p34; F32 f38; };
extern "C" {
int EffectHandle__SetFrontPriority(int);
int EffectHandle__ClearFrontPriority(int);
int fn_8029F578(int, int, int, int, void*, void*, Col*);
}
extern "C" void fn_802F3884(O* o, float a, float b) {
    if (a < 0.0f || !(b >= o->f38)) {
        EffectHandle__SetFrontPriority(o->p34);
        return;
    }
    Col c[4];
    c[0].r = 255; c[0].g = 255; c[0].b = 255;
    unsigned u = (unsigned)((b - o->f38) / (1.0f - o->f38) * 255.0f);
    c[0].a = u > 0xff ? 0xff : u;
    c[1] = c[0];
    c[2] = c[0];
    c[3] = c[0];
    EffectHandle__ClearFrontPriority(o->p34);
    fn_8029F578(o->p34, 0x46, 0x8000, 0x120, 0, 0, c);
}
