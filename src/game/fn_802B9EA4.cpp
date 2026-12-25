#include "port/types.h"
extern "C" {
extern S32 gScreenWidth[];
extern const F32 lbl_80384930[];
extern const F32 lbl_80384934[];
void GXSetViewport(float, float, float, float, float, float);
void GXSetScissor(unsigned, unsigned, unsigned, unsigned);
}
extern "C" void fn_802B9EA4(F32* v)
{
    float w = (float)gScreenWidth[0];
    float h = (float)gScreenWidth[1];
    GXSetViewport(v[0] * w, v[1] * h, v[2] * w, v[3] * h, lbl_80384930[0], lbl_80384934[0]);
    GXSetScissor((unsigned)(v[0] * w), (unsigned)(v[1] * h), (unsigned)(v[2] * w), (unsigned)(v[3] * h));
}
