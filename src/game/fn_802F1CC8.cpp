#include "port/types.h"
struct Color { U8 r, g, b, a; };
struct Vec3f {
    F32 x, y, z;
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};
struct Vec2f {
    F32 x, y;
    Vec2f() {}
    Vec2f(float ax, float ay) { x = ax; y = ay; }
    void Set(float ax, float ay) { x = ax; y = ay; }
    Vec2f operator*(float s) const { return Vec2f(x * s, y * s); }
    const Vec2f& Ref() const { return *this; }
};
struct Clock { U32 ms; S32 a, b, c; };
extern "C" {
extern Vec2f lbl_803E0350[];             // corners of the unit square
extern Clock lbl_803D5268;
int fn_8029F578(int, int, int, int, int, int, void*);
}
struct Glow {
    S32 tex;
    Vec2f half;
    F32 fc;
    S32 rotates, i14;
    F32 f18, f1c, alpha, f24, f28;
    F32 shown;                           // +0x2c displayed intensity, follows the target
    F32 threshold;
    S32 prim;
    Vec3f pos[4];
    Vec2f uv[4];
    Color col[4];
};
// Places the quad around (cx, cy), rotates its texture and fades towards the target intensity.
extern "C" void fn_802F1CC8(Glow* o, float cx, float cy, float s, float c, float scale, float target)
{
    Vec2f h;
    h = o->half * scale;
    o->pos[0].Set(cx - h.x, cy - h.Ref().y, 0.0f);
    o->pos[1].Set(cx + h.x, cy - h.Ref().y, 0.0f);
    o->pos[2].Set(cx + h.x, cy + h.Ref().y, 0.0f);
    o->pos[3].Set(cx - h.x, cy + h.Ref().y, 0.0f);
    if (o->rotates) {
        float du = c * 0.5f - s * 0.5f;
        float dv = -(c * 0.5f + s * 0.5f);
        for (int i = 0; i < 4; i++) {
            const Vec2f& t = lbl_803E0350[i];
            o->uv[i].Set((s * t.x - c * t.y) + du + 0.5f, (c * t.x + s * t.y) + dv + 0.5f);
        }
    }
    if (!(target >= o->threshold)) target = 0.0f;
    if (o->shown != target) {
        float d = target - o->shown;
        float step = (float)lbl_803D5268.ms * 0.001f;
        float r = d / step;
        if (!(r <= 7.0f)) d = step * 7.0f;
        else if (!(r >= -7.0f)) d = step * -7.0f;
        o->shown += d;
        o->col[0].a = o->col[1].a = o->col[2].a = o->col[3].a = (int)(o->shown * 255.0f);
    }
    fn_8029F578(o->prim, 0x44, 0x8000, 0x123, 0, 0, o->col);
}
