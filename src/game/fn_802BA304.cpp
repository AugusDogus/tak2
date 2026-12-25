// ppcdiff-run: PPC_RET=fn_8020E088=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void fn_802BA698(void*, void*);
int fn_802B217C(void);
void fn_80323890(F32*, int);
void GXLoadPosMtxImm(F32*, int);
int fn_8020E088(F32*, F32*);
void GXLoadNrmMtxImm(F32*, int);
void GXLoadTexMtxImm(F32*, int, int);
extern S32 lbl_803A95CC[];
extern S32 lbl_803DAF58[];
extern GP(F32) lbl_803DAF74[];
extern GP(F32) lbl_803DAF8C[];
extern S32 lbl_804058D8;
extern S32 lbl_804060B8;
}
// Load the top of the current matrix stack into GX: projection, position + normal (inverse
// transpose), or texture matrix.
extern "C" void fn_802BA304(void) {
    F32 gx[12];
    F32 a[16];
    F32 b[16];
    int mode = lbl_804058D8;
    if (mode == 0) {
        S32 *p = lbl_803DAF58;
        F32 *src;
        p = (S32*)((char*)p + 4);
        src = PORT_F(GP(F32), p, mode);
        a[0] = src[0];
        a[1] = src[1];
        a[2] = src[2];
        a[3] = src[3];
        a[4] = src[4];
        a[5] = src[5];
        a[6] = src[6];
        a[7] = src[7];
        a[8] = src[8];
        a[9] = src[9];
        a[10] = src[10];
        a[11] = src[11];
        a[12] = src[12];
        a[13] = src[13];
        a[14] = src[14];
        a[15] = src[15];
        b[0] = a[0];
        b[1] = a[4];
        b[2] = a[8];
        b[3] = a[12];
        b[4] = a[1];
        b[5] = a[5];
        b[6] = a[9];
        b[7] = a[13];
        b[8] = a[2];
        b[9] = a[6];
        b[10] = a[10];
        b[11] = a[14];
        b[12] = a[3];
        b[13] = a[7];
        b[14] = a[11];
        b[15] = a[15];
        a[0] = b[0];
        a[1] = b[1];
        a[2] = b[2];
        a[3] = b[3];
        a[4] = b[4];
        a[5] = b[5];
        a[6] = b[6];
        a[7] = b[7];
        a[8] = b[8];
        a[9] = b[9];
        a[10] = b[10];
        a[11] = b[11];
        a[12] = b[12];
        a[13] = b[13];
        a[14] = b[14];
        a[15] = b[15];
        fn_80323890(a, lbl_804060B8);
    } else if (mode == 1) {
        F32 *src = lbl_803DAF74[0];
        a[0] = src[0];
        a[1] = src[1];
        a[2] = src[2];
        a[3] = src[3];
        a[4] = src[4];
        a[5] = src[5];
        a[6] = src[6];
        a[7] = src[7];
        a[8] = src[8];
        a[9] = src[9];
        a[10] = src[10];
        a[11] = src[11];
        a[12] = src[12];
        a[13] = src[13];
        a[14] = src[14];
        a[15] = src[15];
        fn_802BA698(a, gx);
        GXLoadPosMtxImm(gx, 0);
        if (fn_8020E088(a, b) != 0) {
        a[0] = b[0];
        a[1] = b[1];
        a[2] = b[2];
        a[3] = b[3];
        a[4] = b[4];
        a[5] = b[5];
        a[6] = b[6];
        a[7] = b[7];
        a[8] = b[8];
        a[9] = b[9];
        a[10] = b[10];
        a[11] = b[11];
        a[12] = b[12];
        a[13] = b[13];
        a[14] = b[14];
        a[15] = b[15];
        }
        b[0] = a[0];
        b[1] = a[4];
        b[2] = a[8];
        b[3] = a[12];
        b[4] = a[1];
        b[5] = a[5];
        b[6] = a[9];
        b[7] = a[13];
        b[8] = a[2];
        b[9] = a[6];
        b[10] = a[10];
        b[11] = a[14];
        b[12] = a[3];
        b[13] = a[7];
        b[14] = a[11];
        b[15] = a[15];
        a[0] = b[0];
        a[1] = b[1];
        a[2] = b[2];
        a[3] = b[3];
        a[4] = b[4];
        a[5] = b[5];
        a[6] = b[6];
        a[7] = b[7];
        a[8] = b[8];
        a[9] = b[9];
        a[10] = b[10];
        a[11] = b[11];
        a[12] = b[12];
        a[13] = b[13];
        a[14] = b[14];
        a[15] = b[15];
        fn_802BA698(a, gx);
        GXLoadNrmMtxImm(gx, 0);
    } else if (mode == 2) {
        fn_802BA698(lbl_803DAF8C[0], gx);
        GXLoadTexMtxImm(gx, lbl_803A95CC[fn_802B217C()], 0);
    }
}
