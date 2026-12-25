#include "port/types.h"
struct Mtx44 { F32 m[4][4]; };
extern "C" {
extern const float lbl_80384920[], lbl_80384924[];   // 1.0f, 0.0f
void MatrixStack__MultMatrix(Mtx44*);                // multiply current matrix
}
static inline void Identity(Mtx44* p)
{
    float one = lbl_80384920[0];
    float zero = lbl_80384924[0];
    p->m[0][0] = one; p->m[0][1] = zero; p->m[0][2] = zero; p->m[0][3] = zero;
    p->m[1][0] = zero; p->m[1][1] = one; p->m[1][2] = zero; p->m[1][3] = zero;
    p->m[2][0] = zero; p->m[2][1] = zero; p->m[2][2] = one; p->m[2][3] = zero;
    p->m[3][0] = zero; p->m[3][1] = zero; p->m[3][2] = zero; p->m[3][3] = one;
}
// Multiply the current matrix by a translation.
extern "C" void MatrixStack__Translate(float x, float y, float z)
{
    Mtx44 m;
    Identity(&m);
    m.m[3][0] = x;
    m.m[3][1] = y;
    m.m[3][2] = z;
    MatrixStack__MultMatrix(&m);
}
