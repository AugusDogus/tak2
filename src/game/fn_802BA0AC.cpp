#include "port/types.h"
extern "C" {
extern const F32 lbl_80384948[];       // 0.0
extern const F32 lbl_8038494C[];       // 1.0
void GXSetViewport(float, float, float, float, float, float);   // GXSetViewport
void GXSetScissor(unsigned, unsigned, unsigned, unsigned);    // GXSetScissor
}
// Viewport (depth 0..1) and scissor to the rectangle (x, y, w, h).
// Unsigned: the original converts with the unsigned magic double (no xoris); a negative int became 4.29e9 there (2026-10-07).
extern "C" void fn_802BA0AC(unsigned x, unsigned y, unsigned w, unsigned h)
{
    GXSetViewport((float)x, (float)y, (float)w, (float)h, lbl_80384948[0], lbl_8038494C[0]);
    GXSetScissor(x, y, w, h);
}
