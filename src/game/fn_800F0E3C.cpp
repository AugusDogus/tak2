#include "port/types.h"
#include "math/vec.h"
struct Glyphs { F32 x, y, width, height; };
// Corners (in units of the 512 x 448 screen) and texture coordinates of the n-th 32 unit wide cell of a meter.
extern "C" void fn_800F0E3C(char* self, Glyphs* s, Vec3f* c, Vec2f* uv, int n)
{
    float x = (float)n * 32.0f + s->x;
    float right = x + 32.0f;
    float y = s->height + s->y;
    float bottom = y + s->height;
    float left = x * (1.0f / 512.0f);
    right *= 1.0f / 512.0f;
    float top = y * (1.0f / 448.0f);
    bottom *= 1.0f / 448.0f;
    c[0].Set(left, top, 0.0f);
    c[1].Set(right, top, 0.0f);
    c[2].Set(right, bottom, 0.0f);
    c[3].Set(left, bottom, 0.0f);
    uv[0].x = 0.0f; uv[0].y = 0.0f;
    uv[1].x = 1.0f; uv[1].y = 0.0f;
    uv[2].x = 1.0f; uv[2].y = 1.0f;
    uv[3].x = 0.0f; uv[3].y = 1.0f;
}
