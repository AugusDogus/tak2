// ppcdiff-run: --sane PPC_RET=fn_800EA674=1
// ppcdiff-run: --sane PPC_RET=fn_800EA674=0
// ppcdiff-run: --sane PPC_RETSEQ=fn_800EA674=1/0/0/1 PPC_POKE=a1+0x7fc=0,a1+0x10a8=0
// ppcdiff-run: --sane PPC_RETSEQ=fn_800EA674=0/1/1/0 PPC_POKE=a1+0x195c=0,a1+0x2208=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void fn_800E53BC(char* p);               // clear the contact summary
void fn_800E53F0(char* p, int v);        // add a surface id to the summary
void fn_800E5484(char*);
void fn_800E62BC(char* o);
int fn_800EA674(char*);                  // wheel on the ground?
void fn_800ED734(char* w, float dt);     // wheel step
void fn_801AFC98(char*);
void fn_802935D0(void*);                 // effect on
void fn_80293654(void*);                 // effect off
}
// Per-frame step of a four-wheeled cart (s) over dt: base step, contact summary cleared, then each wheel (2 axles
// x 2 sides: +0x5cc + axle * 0x1160 + side * 0x8ac) is stepped; a grounded wheel adds its surface id (+0xc8) to
// the summary and switches its dust effect (+0x230) on, an airborne one switches it off. Then the two follow-up
// steps run and the cart's clock (+0x584) advances. (The original also sums the wheels' contact normals into an
// unused local.)
extern "C" void fn_800E5578(char* s, float dt)
{
    fn_801AFC98(s);
    fn_800E53BC(s);
    for (int axle = 0; axle <= 1; axle++) {
        for (int side = 0; side < 2; side++) {
            char* w = s + 0x5cc + axle * 0x1160 + side * 0x8ac;
            fn_800ED734(w, dt);
            if (fn_800EA674(w) != 0) {
                fn_800E53F0(s, F(S32, w, 0xc8));
                if (F(GP(void), w, 0x230) != 0) fn_802935D0(F(GP(void), w, 0x230));
            } else {
                if (F(GP(void), w, 0x230) != 0) fn_80293654(F(GP(void), w, 0x230));
            }
        }
    }
    fn_800E5484(s);
    fn_800E62BC(s);
    F(F32, s, 0x584) = F(F32, s, 0x584) + dt;
}
