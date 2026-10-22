#include "port/types.h"
#include "math/vec.h"
struct UV { F32 u, v; void Set(float a, float b) { u = a; v = b; } };
struct Quad { F32 x, y, w, h; char pad10[8]; F32 sx, sy; S32 flip; };
// Screen quad for a parameter block: corners (x, y) .. (x + w*sx, y + h*sy) (w negated when
// flipped), scaled to 512x448 screen units at depth 0, with full-texture UVs (owns its literals).
extern "C" void fn_80064324(void* self, Quad* q, Vec3f* out, UV* uv)
{
    float w = q->w;
    if (q->flip) w = -w;
    float x0 = q->x;
    float x1 = w * q->sx + x0;
    float y0 = q->y;
    float y1 = q->h * q->sy + y0;
    x0 *= 0.001953125f;
    x1 *= 0.001953125f;
    y0 *= 0.0022321429569274187f;
    y1 *= 0.0022321429569274187f;
    out[0].Set(x0, y0, 0.0f);
    out[1].Set(x1, y0, 0.0f);
    out[2].Set(x1, y1, 0.0f);
    out[3].Set(x0, y1, 0.0f);
    uv[0].Set(0.0f, 0.0f);
    uv[1].Set(1.0f, 0.0f);
    uv[2].Set(1.0f, 1.0f);
    uv[3].Set(0.0f, 1.0f);
}
