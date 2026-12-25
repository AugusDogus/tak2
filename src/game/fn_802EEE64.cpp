#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a3=0xffff
// ppcdiff-run: PPC_ARGS=a3=0x0000
// ppcdiff-run: PPC_ARGS=a3=0x0410
// ppcdiff-run: PPC_ARGS=a3=0xfbe0
// ppcdiff-run: PPC_ARGS=a3=0x841f
// ppcdiff-run: PPC_CMPVALS=1
struct Color3 { U8 r, g, b; };
struct Color { U8 r, g, b, a; };
struct Inst { char pad[0xf0]; Color shade[4]; };
static inline int Clamp(int v, int lo, int hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
extern "C" void fn_802EEE64(void* o, Inst* inst, unsigned v)
{
    Color3 hi = { 0xa0, 0xa0, 0xa0 };
    Color3 lo = { 0x3c, 0x3c, 0x3c };
    int b = (v & 0x1f) << 3; int g = (v >> 3) & 0xfc; int r = (v >> 8) & 0xf8;
    Color col;
    if (g > 0x7f) { col.r = Clamp(hi.r + b, 0, 255); col.g = Clamp(hi.g + g, 0, 255); col.b = Clamp(hi.b + r, 0, 255); } else { col.r = Clamp(lo.r + b, 0, 255); col.g = Clamp(lo.g + g, 0, 255); col.b = Clamp(lo.b + r, 0, 255); }
    col.a = 255;
    inst->shade[0] = col; inst->shade[1] = col; inst->shade[2] = col; inst->shade[3] = col;
}
