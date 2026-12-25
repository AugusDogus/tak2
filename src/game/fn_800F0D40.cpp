#include "port/types.h"
#include "math/vec.h"
struct Bar { F32 x, y, w, h; F32 f10, f14; S32 flip; F32 f1c; };
extern "C" void fn_800F0D40(char* self, Bar* s, Vec3f* c, Vec2f* uv) {
    float x = s->x;
    float w = 32.0f;
    float x0;
    if (s->flip) x0 = x + (w * 0.75f - s->w);
    else x0 = x + (s->w - w * 0.75f);
    float x1;
    if (s->flip) x1 = x0 - w; else x1 = x0 + w;
    float y = s->y;
    float y2 = y + s->h;
    x0 *= 1.0f / 512.0f;
    x1 *= 1.0f / 512.0f;
    y *= 1.0f / 448.0f;
    y2 *= 1.0f / 448.0f;
    c[0].Set(x0, y, 0.0f);
    c[1].Set(x1, y, 0.0f);
    c[2].Set(x1, y2, 0.0f);
    c[3].Set(x0, y2, 0.0f);
    uv[0].x = 0.0f; uv[0].y = 0.0f;
    uv[1].x = 1.0f; uv[1].y = 0.0f;
    uv[2].x = 1.0f; uv[2].y = 1.0f;
    uv[3].x = 0.0f; uv[3].y = 1.0f;
}
