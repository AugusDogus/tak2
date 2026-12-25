#include "port/types.h"
struct Mtx44 { F32 m[4][4]; };
struct MStack { S32 x0; GP(Mtx44) top; S32 x8; GP(S32) aux; S32 x10; S32 depth; };   // 0x18
extern "C" {
extern MStack lbl_803DAF58[];
extern S32 lbl_804058D8;                 // current stack
extern S32 lbl_804060B8;
void C_MTXOrtho(Mtx44*, float, float, float, float, float, float);   // C_MTXOrtho(m, t, b, l, r, n, f)
void MatrixStack__MultMatrix(Mtx44*);                // multiply current matrix
}
// Orthographic projection (left, right, bottom, top, near, far) onto the current matrix.
extern "C" void MatrixStack__Ortho(float l, float r, float b, float t, float n, float f)
{
    Mtx44 m;
    C_MTXOrtho(&m, b, t, l, r, n, f);
    lbl_804060B8 = 1;
    *lbl_803DAF58[lbl_804058D8].aux = 1;
    Mtx44* p = &m;
    Mtx44 tr;
    tr.m[0][0] = p->m[0][0];
    tr.m[0][1] = p->m[1][0];
    tr.m[0][2] = p->m[2][0];
    tr.m[0][3] = p->m[3][0];
    tr.m[1][0] = p->m[0][1];
    tr.m[1][1] = p->m[1][1];
    tr.m[1][2] = p->m[2][1];
    tr.m[1][3] = p->m[3][1];
    tr.m[2][0] = p->m[0][2];
    tr.m[2][1] = p->m[1][2];
    tr.m[2][2] = p->m[2][2];
    tr.m[2][3] = p->m[3][2];
    tr.m[3][0] = p->m[0][3];
    tr.m[3][1] = p->m[1][3];
    tr.m[3][2] = p->m[2][3];
    tr.m[3][3] = p->m[3][3];
    p->m[0][0] = tr.m[0][0];
    p->m[0][1] = tr.m[0][1];
    p->m[0][2] = tr.m[0][2];
    p->m[0][3] = tr.m[0][3];
    p->m[1][0] = tr.m[1][0];
    p->m[1][1] = tr.m[1][1];
    p->m[1][2] = tr.m[1][2];
    p->m[1][3] = tr.m[1][3];
    p->m[2][0] = tr.m[2][0];
    p->m[2][1] = tr.m[2][1];
    p->m[2][2] = tr.m[2][2];
    p->m[2][3] = tr.m[2][3];
    p->m[3][0] = tr.m[3][0];
    p->m[3][1] = tr.m[3][1];
    p->m[3][2] = tr.m[3][2];
    p->m[3][3] = tr.m[3][3];
    MatrixStack__MultMatrix(p);
}
