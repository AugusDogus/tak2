#include "port/types.h"
struct Mtx44 { F32 m[4][4]; };
struct Widget {
    char pad[0x1c];
    S32 w, h;                            // +0x1c image size
    F32 x, y;                          // +0x24 position
    F32 sizeW, sizeH;                  // +0x2c (0 = image size)
    F32 scaleX, scaleY;                // +0x34
    F32 pivotX, pivotY;                // +0x3c fraction of the size
    F32 offX, offY;                    // +0x44
    F32 rot;                           // +0x4c degrees
};
extern "C" {
extern F32 lbl_80406F88;               // degrees to radians
extern float lbl_803853C8[], lbl_803853CC[];   // 0.0f, 1.0f
float fn_8018D424(float);                // sin
float fn_8018D25C(float);                // cos
Mtx44* fn_8000FBA0(Mtx44*, const Mtx44*);   // copy
}
static inline int IsZeroBits(float f) { return *(S32*)&f == 0; }
// out = a * b for affine matrices (column 3 = 0, 0, 0, 1).
static inline void MulAffine(Mtx44& r, const Mtx44& a, const Mtx44& b)
{
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            float v = a.m[i][0] * b.m[0][j] + a.m[i][1] * b.m[1][j] + a.m[i][2] * b.m[2][j];
            if (i == 3) v += b.m[3][j];
            r.m[i][j] = v;
        }
        r.m[i][3] = i == 3 ? 1.0f : 0.0f;
    }
}
// Widget::LocalMatrix: scale about the pivot, rotate about z, then translate to position + offset.
extern "C" void fn_802D406C(Widget* g, Mtx44* out)
{
    float sw = g->sizeW;
    float sh = g->sizeH;
    if (IsZeroBits(sw)) sw = (float)g->w;
    if (IsZeroBits(sh)) sh = (float)g->h;
    Mtx44& o = *out;
    o.m[0][0] = g->scaleX;
    o.m[0][1] = 0.0f; o.m[0][2] = 0.0f; o.m[0][3] = 0.0f;
    o.m[1][0] = 0.0f; o.m[1][1] = g->scaleY; o.m[1][2] = 0.0f; o.m[1][3] = 0.0f;
    o.m[2][0] = 0.0f; o.m[2][1] = 0.0f; o.m[2][2] = 1.0f; o.m[2][3] = 0.0f;
    float tx = sw * -g->pivotX * g->scaleX;
    o.m[3][0] = tx;
    float ty = sh * -g->pivotY * g->scaleY;
    o.m[3][2] = 0.0f;
    o.m[3][3] = 1.0f;
    o.m[3][1] = ty;
    if (IsZeroBits(g->rot)) {
        o.m[3][0] = tx + (g->x + g->offX);
        o.m[3][1] = ty + (g->y + g->offY);
        return;
    }
    float a = g->rot * lbl_80406F88;
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    Mtx44 t;
    for (int i = 0; i < 4; i++) {
        t.m[i][0] = o.m[i][0] * c + o.m[i][1] * -s;
        t.m[i][1] = o.m[i][0] * s + o.m[i][1] * c;
        t.m[i][2] = o.m[i][2];
        t.m[i][3] = i == 3 ? 1.0f : 0.0f;
    }
    fn_8000FBA0(out, &t);
    Mtx44 T;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) T.m[i][j] = i == j ? lbl_803853CC[0] : lbl_803853C8[0];   // multiplied out in full
    T.m[3][0] = g->x + g->offX;
    T.m[3][1] = g->y + g->offY;
    MulAffine(t, o, T);
    fn_8000FBA0(out, &t);
}
