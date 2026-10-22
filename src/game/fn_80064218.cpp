#include "port/types.h"
#include "math/vec.h"
struct UV { F32 u, v; void Set(float a, float b) { u = a; v = b; } };
struct Quad { F32 x, y, w, h, lo, hi, sx, sy; S32 flip; F32 t; };
// Screen quad for a meter: fill v = lo + (hi - lo) * t clamped to [lo, hi]; width w*v*sx (negated
// when flipped), 16*sy high centred 8 below y; UVs cut at v (owns its literals).
extern "C" void fn_80064218(void* self, Quad* q, Vec3f* out, UV* uv)
{
    float lo = q->lo;
    float hi = q->hi;
    float v = q->t * (hi - lo) + lo;
    if (!(v >= lo))
        v = lo;
    else if (!(v <= hi))
        v = hi;
    float w = q->w * v;
    if (q->flip) w = -w;
    float x0 = q->x;
    float x1 = w * q->sx + x0;
    float hgt = 16.0f;
    float y0 = hgt * 0.5f + q->y;
    float y1 = hgt * q->sy + y0;
    x0 *= 0.001953125f;
    x1 *= 0.001953125f;
    y0 *= 0.0022321429569274187f;
    y1 *= 0.0022321429569274187f;
    out[0].Set(x0, y0, 0.0f);
    out[1].Set(x1, y0, 0.0f);
    out[2].Set(x1, y1, 0.0f);
    out[3].Set(x0, y1, 0.0f);
    uv[0].Set(0.0f, 0.0f);
    uv[1].Set(v, 0.0f);
    uv[2].Set(v, 1.0f);
    uv[3].Set(0.0f, 1.0f);
}
