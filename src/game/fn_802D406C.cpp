#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F88;                 // degrees to radians
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
}
struct M4;
extern "C" int fn_8000FBA0(M4*, M4*);     // copy (out, in)
static inline void SinCos(float a, float& s, float& c)
{
    s = fn_8018D424(a);
    c = fn_8018D25C(a);
}
struct M4 {
    F32 m[4][4];
    M4() {}
    void SetRotZ(float a)
    {
        float s, c;
        SinCos(a, s, c);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // *this = a * b for affine matrices
    void Mul(const M4& a, const M4& b)
    {
        PORT_TEMP0(M4, t);
        float b00 = b.m[0][0];
        float b10 = b.m[1][0];
        float b20 = b.m[2][0];
        float b30 = b.m[3][0];
        float b01 = b.m[0][1];
        float b11 = b.m[1][1];
        float b21 = b.m[2][1];
        float b31 = b.m[3][1];
        float b02 = b.m[0][2];
        float b12 = b.m[1][2];
        float b22 = b.m[2][2];
        float b32 = b.m[3][2];
        float x, y, z;
        x = a.m[0][0];
        y = a.m[0][1];
        z = a.m[0][2];
        t.m[0][0] = x * b00 + y * b10 + z * b20;
        t.m[0][1] = x * b01 + y * b11 + z * b21;
        t.m[0][2] = x * b02 + y * b12 + z * b22;
        t.m[0][3] = 0.0f;
        x = a.m[1][0];
        y = a.m[1][1];
        z = a.m[1][2];
        t.m[1][0] = x * b00 + y * b10 + z * b20;
        t.m[1][1] = x * b01 + y * b11 + z * b21;
        t.m[1][2] = x * b02 + y * b12 + z * b22;
        t.m[1][3] = 0.0f;
        x = a.m[2][0];
        y = a.m[2][1];
        z = a.m[2][2];
        t.m[2][0] = x * b00 + y * b10 + z * b20;
        t.m[2][1] = x * b01 + y * b11 + z * b21;
        t.m[2][2] = x * b02 + y * b12 + z * b22;
        t.m[2][3] = 0.0f;
        x = a.m[3][0];
        y = a.m[3][1];
        z = a.m[3][2];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + b32;
        t.m[3][3] = 1.0f;
        fn_8000FBA0(this, &t);
    }
    void SetTranslate(float x, float y, float z)
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = x; m[3][1] = y; m[3][2] = z; m[3][3] = 1.0f;
    }
    // *this = *this * translate(x, y, z)
    void PostTranslate(float x, float y, float z)
    {
        PORT_TEMP0(M4, t);
        t.SetTranslate(x, y, z);
        Mul(*this, t);
    }
};

struct Widget {
    char pad[0x1c];
    S32 w, h;                            // +0x1c image size
    F32 x, y;                            // +0x24 position
    F32 sizeW, sizeH;                    // +0x2c (0 = image size)
    F32 scaleX, scaleY;                  // +0x34
    F32 pivotX, pivotY;                  // +0x3c fraction of the size
    F32 offX, offY;                      // +0x44
    F32 rot;                             // +0x4c degrees
};
static inline int Bits(float x)
{
    union { float f; int i; } u;
    u.f = x;
    return u.i;
}
// Widget::LocalMatrix: scale about the pivot, rotate about z, then translate to position + offset.
extern "C" void fn_802D406C(Widget* o, M4* out)
{
    float w = o->sizeW;
    float h = o->sizeH;
    if (Bits(w) == 0) w = (float)o->w;
    if (Bits(h) == 0) h = (float)o->h;
    out->m[0][0] = o->scaleX;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = o->scaleY;
    out->m[1][2] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = 1.0f;
    out->m[2][3] = 0.0f;
    out->m[3][0] = w * -o->pivotX * o->scaleX;
    out->m[3][1] = h * -o->pivotY * o->scaleY;
    out->m[3][2] = 0.0f;
    out->m[3][3] = 1.0f;
    if (Bits(o->rot) == 0) {
        out->m[3][0] += o->x + o->offX;
        out->m[3][1] += o->y + o->offY;
    } else {
        {
            M4 t;
            M4& r = t;
            r.SetRotZ(o->rot * lbl_80406F88);
            out->Mul(*out, r);
        }
        out->PostTranslate(o->x + o->offX, o->y + o->offY, 0.0f);
    }
}
