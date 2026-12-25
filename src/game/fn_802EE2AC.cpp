#include "port/types.h"
#include "math/vec.h"
struct Color { U8 r, g, b, a; };
struct Uv {
    F32 u, v;
    Uv() {}
    void Set(float a, float b) { u = a; v = b; }
};
extern "C" {
extern Uv lbl_803E0330[];
int EffectHandle__ClearFrontPriority(int h);
int fn_8029F578(int h, int a, int layer, int flags, Vec3f* pos, Uv* uv, Color* col);
float sinf(float);   // sinf
float cosf(float);   // cosf
}
struct Sprite { S32 h; };
extern "C" void fn_802EE2AC(Sprite* o, float cx, float cy, float w, float asp, float ang, Color* col)
{
    EffectHandle__ClearFrontPriority(o->h);
    Vec3f q[4];
    Uv half;
    half.u = w * 0.5f;
    half.v = 0.5f * w * asp;
    q[0].Set(cx - half.u, cy - half.v, 0.0f);
    q[1].Set(cx + half.u, cy - half.v, 0.0f);
    q[2].Set(cx + half.u, cy + half.v, 0.0f);
    q[3].Set(cx - half.u, cy + half.v, 0.0f);
    Uv uv[4];
    Color c4[4];
    if (ang != 0.0f) {
        float s = sinf(ang);
        float c = cosf(ang);
        float a = s, b = c;
        // offset that keeps the centre (0.5, 0.5) of the texture in place
        s *= 0.5f;
        c *= 0.5f;
        float ox = s - c, oy = -(s + c);
        for (int k = 0; k < 4; k++) {
            const Uv& t = lbl_803E0330[k];
            uv[k].Set(b * t.u - a * t.v + ox + 0.5f, a * t.u + b * t.v + oy + 0.5f);
        }
        s = 0.0f;   // dead, but the mention after the loop keeps s and c apart from their copies
        c = 0.0f;
    }
    c4[0] = *col;
    c4[1] = *col;
    c4[2] = *col;
    c4[3] = *col;
    fn_8029F578(o->h, 0x45, 0x8000, 0x20, q, ang != 0.0f ? uv : 0, c4);
}
