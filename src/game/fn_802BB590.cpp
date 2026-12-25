#include "port/types.h"
extern "C" {
extern GP(char) lbl_803D6A44[];             // fog settings
extern const F32 lbl_80384990[];       // 10000.0
void fn_802BA2C4(int);
void MatrixStack__LoadIdentity(void);
void MatrixStack__Perspective(float, float, float, float);
void fn_802B20C0(int, int);              // set render state entry
void RenderState__ApplyFog(void);
}
// Fog on/off (render state 0x10): apply the fog range with the far value from the settings or 10000.
extern "C" void RenderState__SetFogRange(int on)
{
    char* o = lbl_803D6A44[0];
    if (!o) return;
    F32* p;
    float k;
    if (on) {
        F32* q = (F32*)(o + 0xc);
        k = q[1];
        p = q;
    } else {
        p = (F32*)(o + 0xc);
        k = lbl_80384990[0];
    }
    fn_802BA2C4(0);
    MatrixStack__LoadIdentity();
    MatrixStack__Perspective(p[2], p[3], *(F32*)(o + 0xc), k);
    fn_802BA2C4(1);
    fn_802B20C0(0x10, on);
    RenderState__ApplyFog();
}
