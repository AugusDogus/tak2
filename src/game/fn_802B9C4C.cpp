// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct MatrixStackState {
    GP(S32) buf;
    GP(S32) top;
    GP(S32) projBase;
    GP(S32) projTop;
    S32 capacity;
    S32 depth;
} MatrixStackState;

void C_MTXPerspective(F32 *, float, float, float, float);
void MatrixStack__MultMatrix(F32 *);
extern MatrixStackState lbl_803DAF58[];
extern S32 lbl_804058D8;
extern S32 lbl_804060B8;

void MatrixStack__Perspective(float a, float b, float c, float d) {
    F32 m[16];
    F32 t[16];
    F32 *p;
    if (c == d) {
        return;
    }
    C_MTXPerspective(m, a, b, c, d);
    lbl_804060B8 = 0;
    lbl_803DAF58[lbl_804058D8].projTop[0] = 0;
    p = m;
    t[0] = p[0];
    t[1] = p[4];
    t[2] = p[8];
    t[3] = p[12];
    t[4] = p[1];
    t[5] = p[5];
    t[6] = p[9];
    t[7] = p[13];
    t[8] = p[2];
    t[9] = p[6];
    t[10] = p[10];
    t[11] = p[14];
    t[12] = p[3];
    t[13] = p[7];
    t[14] = p[11];
    t[15] = p[15];
    p[0] = t[0];
    p[1] = t[1];
    p[2] = t[2];
    p[3] = t[3];
    p[4] = t[4];
    p[5] = t[5];
    p[6] = t[6];
    p[7] = t[7];
    p[8] = t[8];
    p[9] = t[9];
    p[10] = t[10];
    p[11] = t[11];
    p[12] = t[12];
    p[13] = t[13];
    p[14] = t[14];
    p[15] = t[15];
    MatrixStack__MultMatrix(p);
}
}
