#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0xfffffff0,a3=0x80000000
extern "C" {
extern const F32 lbl_80384948[];       // 0.0
extern const F32 lbl_8038494C[];       // 1.0
void fn_80323BD8(float, float, float, float, float, float);   // GXSetViewport
void fn_80323C20(unsigned, unsigned, unsigned, unsigned);    // GXSetScissor
}
// Viewport (depth 0..1) and scissor to the rectangle (x, y, w, h).
// Unsigned: the original converts with the unsigned magic double (no xoris); a negative int became 4.29e9 there (2026-10-07).
extern "C" void fn_802BA0AC(unsigned x, unsigned y, unsigned w, unsigned h)
{
    fn_80323BD8((float)x, (float)y, (float)w, (float)h, lbl_80384948[0], lbl_8038494C[0]);
    fn_80323C20(x, y, w, h);
}
