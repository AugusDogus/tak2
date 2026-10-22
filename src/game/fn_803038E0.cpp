// ppcdiff-run: PPC_POKE=0x804060DC=0x92100000,0x92100008=1
// ppcdiff-run: PPC_POKE=0x804060DC=0x92100000,0x92100008=2
// ppcdiff-run: PPC_POKE=0x804060DC=0x92100000,0x92100008=0 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern F32 lbl_803D5FB8[16];             // view matrix (3 rows + translation, 4 floats each)
extern F32 lbl_803E74EC[16];             // inverse of (m * view), kept for the effect renderer
extern GP(char) lbl_804060DC;
void fn_8000FBA0(F32*, F32*);            // out a1=16 // in a2=16   (affine inverse)
void fn_803040DC(void*, void*, F32*, float);    // in a3=16
}
// Prepares an effect draw: P = m * view (affine), its inverse goes to lbl_803E74EC, and unless the renderer is in a
// mode above 1 (lbl_804060DC+8) the draw itself is fn_803040DC with the same arguments.
extern "C" void fn_803038E0(void* a, void* b, F32* m, float f)
{
    const F32* V = lbl_803D5FB8;
    PORT_TEMP0(F32, P[16]);
    PORT_TEMP0(F32, Inv[16]);
    for (int i = 0; i < 3; i++) {
        const F32* r = m + i * 4;
        P[i * 4 + 0] = r[2] * V[8] + (r[0] * V[0] + r[1] * V[4]);
        P[i * 4 + 1] = r[2] * V[9] + (r[0] * V[1] + r[1] * V[5]);
        P[i * 4 + 2] = r[2] * V[10] + (r[0] * V[2] + r[1] * V[6]);
        P[i * 4 + 3] = 0.0f;
    }
    P[12] = m[14] * V[8] + (m[12] * V[0] + m[13] * V[4]) + V[12];
    P[13] = m[14] * V[9] + (m[12] * V[1] + m[13] * V[5]) + V[13];
    P[14] = m[14] * V[10] + (m[12] * V[2] + m[13] * V[6]) + V[14];
    P[15] = 1.0f;
    fn_8000FBA0(Inv, P);
    for (int k = 0; k < 16; k++)
        lbl_803E74EC[k] = Inv[k];
    if (!(F(S32, lbl_804060DC, 8) > 1))
        fn_803040DC(a, b, m, f);
}
