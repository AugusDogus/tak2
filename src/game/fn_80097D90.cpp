// ppcdiff-run: PPC_POKE=0x8040505C=0x92600000 PPC_RETF=fn_802AB6B8=0.5
// ppcdiff-run: PPC_POKE=0x8040505C=0x92600000 PPC_RETF=fn_802AB6B8=-1.0
// ppcdiff-run: PPC_POKE=0x8040505C=0x92600000 PPC_RETF=fn_802AB6B8=2.0
// ppcdiff-run: PPC_POKE=0x8040505C=0x92600000 PPC_RETF=fn_802AB6B8=0.25
// ppcdiff-run: PPC_POKE=0x8040505C=0x92600000 PPC_RETF=fn_802AB6B8=1.0
// ppcdiff-run: PPC_POKE=0x8040505C=0
#include "port/types.h"
#include "math/vec.h"
struct Gauge;
extern "C" {
extern F32 lbl_803D527C[];               // game time
extern GP(Gauge) lbl_8040505C;           // the gauge
float fn_802AB6B8(void*, void*);         // script value (0..1)
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
void fn_8029F578(int, int, U16, int, Vec3f*, Vec2f*, U8*);   // set sprite quad; in a5=12 a6=8
}
static inline void SetRotZ(Mtx33& r, float a)
{
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    r.m[0] = c;
    r.m[1] = s;
    r.m[2] = 0.0f;
    r.m[3] = -s;
    r.m[4] = c;
    r.m[5] = 0.0f;
    r.m[6] = 0.0f;
    r.m[7] = 0.0f;
    r.m[8] = 1.0f;
}
static inline float Clamp(float v, float lo, float hi)
{
    if (!(v >= lo)) v = lo;
    else if (!(v <= hi)) v = hi;
    return v;
}
static inline Vec3f& At(Vec3f* v, int i) { return v[i]; }
struct Gauge {
    F32 x, y, w, h;
    F32 speed, amp;      // 0x10
    F32 lo, hi;          // 0x18
    Vec3f pivot;         // 0x20
    S32 tex;             // 0x2c
    S32 quads[2];        // 0x30
    // Rectangle in 512 x 448 pixels to a quad turned about the pivot; the left side starts at u = flip.
    void MakeQuad(const Mtx33& m, Vec3f* v, Vec2f* uv, float x, float y, float w, float h, float flip)
    {
        float x0 = x * 0.001953125f;
        float x1 = (x + w) * 0.001953125f;
        float y0 = (h * flip + y) * 0.0022321429569274187f;
        float y1 = (y + h) * 0.0022321429569274187f;
        At(v, 0).Set(x0, y0, 0.0f);
        At(v, 1).Set(x1, y0, 0.0f);
        At(v, 2).Set(x1, y1, 0.0f);
        At(v, 3).Set(x0, y1, 0.0f);
        F32* t = &uv->x;
        t[0] = flip; t[1] = 0.0f;
        t[2] = flip; t[3] = 1.0f;
        t[4] = 1.0f; t[5] = 1.0f;
        t[6] = 1.0f; t[7] = 0.0f;
        for (int i = 0; i < 4; i++) v[i] = (v[i] - pivot) * m + pivot;
    }
    void Draw(float v)
    {
        PORT_TEMP0(Vec3f, verts[4]);
        PORT_TEMP0(Vec2f, uvs[4]);
        PORT_TEMP0(Mtx33, rot);
        float fill = Clamp(v * (hi - lo) + lo, lo, hi);
        SetRotZ(rot, fn_8018D424(lbl_803D527C[0] * speed) * amp);
        MakeQuad(rot, verts, uvs, x, y, w, h, 0.0f);
        fn_8029F578(quads[0], 0x8000, 0x1ffe, 0x108, verts, uvs, 0);
        MakeQuad(rot, verts, uvs, x, y, w, h, fill);
        fn_8029F578(quads[1], 0x8000, 0x1fff, 0x108, verts, uvs, 0);
    }
};
// Script command: draw the swinging gauge. The value (0..1) is mapped to the fill range; the frame quad and the fill quad
// (its left edge and u start at the fill level) swing about the pivot by sin(time * speed) * amp.
extern "C" void fn_80097D90(void* a, void* b)
{
    float v = Clamp(fn_802AB6B8(a, b), 0.0f, 1.0f);
    Gauge* g = lbl_8040505C;
    if (g) g->Draw(v);
}
