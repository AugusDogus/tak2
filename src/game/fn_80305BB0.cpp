#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct M4 { F32 m[4][4]; };
struct View { char p0[0x10]; M4 mtx; };
struct Pause { char p0[8]; U32 flags; };
struct Level { char p0[0x138]; F32 height; };
struct Box { char p0[4]; F32 lo; char p8[8]; F32 hi; };
struct Wave {                                                        // 0x60 bytes
    char p0[0x58]; F32 rate, phase;
    void Step(float dt)
    {
        if (rate == 0.0f) return;
        phase += 1.0f / rate * dt;
        if (phase < 0.0f) {
            phase = -phase;
            rate = -rate;
        } else if (phase > 1.0f) {
            phase = 2.0f - phase;
            rate = -rate;
        }
    }
};
struct WaveList { GP(Wave) items; S32 count; };
struct LayerBase {
    VS5(a)
    virtual void Bind(View*);
    virtual Box* Range();
};
struct Layer : LayerBase {
    char p4[0x3c];
    GP(Level) level;
    GP(View) view;
    char p48[4];
    M4 toLocal;
    char p8c[0x98];
    Vec3f scale;
    char p130[0x18];
    F32 time;
    char p14c[0x8c];
    WaveList waves;
    Vec3f origin;
    char p1ec[0x214];
    S32 simulate;
};
extern "C" {
extern GP(Pause) gSplashes;            // pause flags at +8
void fn_802FC868(Layer* o, float dt);
}
static inline Vec3f Rotate(const Vec3f& v, const M4& M)
{
    return Vec3f(v.x * M.m[0][0] + v.y * M.m[0][1] + v.z * M.m[0][2],
                 v.x * M.m[1][0] + v.y * M.m[1][1] + v.z * M.m[1][2],
                 v.x * M.m[2][0] + v.y * M.m[2][1] + v.z * M.m[2][2]);
}
// Returns the result by value as well; the unused copy is in the retail code.
static inline Vec3f TransformTo(Vec3f& d, const Vec3f& v, const M4& M)
{
    d.Set(v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0] + M.m[3][0],
          v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1] + M.m[3][1],
          v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2] + M.m[3][2]);
    return d;
}
static inline Vec3f Pos(const M4& M) { return Vec3f(M.m[3][0], M.m[3][1], M.m[3][2]); }
static inline void Negate(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
// Scrolling surface layer update for one view (cam = view matrix): the eye position (minus the view translation
// through the view rotation) is taken into the layer's frame and stored, scaled in x and z, as the scroll origin; time
// advances; the layer's height range is set to its level +-1; then the per-wave phases bounce between 0 and 1.
// Nothing happens while paused.
extern "C" void fn_80305BB0(Layer* o, float dt, M4* cam)
{
    if (gSplashes->flags & 1) return;
    Vec3f t;
    t = Pos(*cam);
    Vec3f eye = Rotate(t, *cam);
    Negate(eye);
    Vec3f at;
    at = Pos(o->view->mtx);
    TransformTo(o->origin, eye, o->toLocal);
    Vec3f& origin = o->origin;
    origin.x *= o->scale.x;
    origin.z *= o->scale.z;
    o->time += dt;
    o->Range()->lo = o->level->height - 1.0f;
    o->Range()->hi = o->level->height + 1.0f;
    o->Bind(o->view);
    if (o->simulate) fn_802FC868(o, dt);
    Wave* w = o->waves.items;
    for (int i = 0; i < o->waves.count; i++, w++)
        w->Step(dt);
}
