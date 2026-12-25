#include "port/types.h"
#include "math/vec.h"
struct Bar { F32 x, y, w, h; F32 lo, hi; S32 flip; F32 value; };
// Corners (in units of the 512 x 448 screen) and texture coordinates of a 16 unit high meter filled up to `value`.
extern "C" void fn_800F0B7C(char* self, Bar* s, Vec3f* c, Vec2f* uv) {
    float lo = s->lo, hi = s->hi;
    float t = s->value * (hi - lo) + lo;
    if (!(t >= lo)) t = lo;
    else if (!(t <= hi)) t = hi;
    float w = s->w * t;
    float h = 16.0f;
    float x0 = s->x;
    float x1;
    if (s->flip) x1 = x0 - w; else x1 = x0 + w;
    float y0 = h * 0.5f + s->y;
    float y1 = y0 + h;
    x0 *= 1.0f / 512.0f;
    x1 *= 1.0f / 512.0f;
    y0 *= 1.0f / 448.0f;
    y1 *= 1.0f / 448.0f;
    c[0].Set(x0, y0, 0.0f);
    c[1].Set(x1, y0, 0.0f);
    c[2].Set(x1, y1, 0.0f);
    c[3].Set(x0, y1, 0.0f);
    uv[0].x = 0.0f; uv[0].y = 0.0f;
    uv[1].x = t; uv[1].y = 0.0f;
    uv[2].x = t; uv[2].y = 1.0f;
    uv[3].x = 0.0f; uv[3].y = 1.0f;
}
