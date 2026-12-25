#include "port/types.h"
struct LevelRow { S32 id; GP(char) dir; char pad8[0x20 - 8]; U32 flags; char pad24[0x34 - 0x24]; };
struct Level { S32 f0; S32 cur; };
struct World { char pad[0x3a0]; GP(Level) level; };
struct Options { char pad[0xf0]; S32 split; };
extern "C" LevelRow gLevels[];
extern "C" GP(World) gWorld;
extern "C" GP(Options) gGame;
struct Quad;
struct Vec3 { F32 x, y, z; Vec3() {} };
struct Vec2 { F32 x, y; Vec2() {} };
struct Marker {
    F32 x, y, w, h, u, v;
    S32 flip;
    F32 shown, value;
    GP(Quad) back;
    GP(Quad) frame;
    GP(Quad) icon;
    char label[0x1ec];
};
static inline bool TwoMarkers(Options* o) {
    U32 f = gLevels[gWorld->level->cur].flags;
    bool r = false;
    if ((f & 0x10) || (o->split && (f & 0x40))) r = true;
    return r;
}
struct Hud {
    GP(void) textures;
    Marker m[3];
};
extern "C" void fn_800F0B7C(Hud* h, Marker* m, Vec3* verts, Vec2* uvs);    // out a3=12 a4=8
extern "C" int EffectHandle__SelectTextureSet(void*);                 // select the quad texture set
extern "C" int fn_8029F578(Quad*, int, int, int, Vec3*, Vec2*, int);      // in a5=12 a6=8   set a screen quad
extern "C" int fn_8029F8BC(Quad*, int);            // quad alpha
static inline float Abs(float x) { return __builtin_fabsf(x); }
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
// Per-frame update of the player markers (three, or two in split-screen levels): the shown value moves towards its
// target by at most 0.1; while it moves the backing quad is rebuilt, and the three quads are opaque for a positive
// target or 0 / 0x7f / 0x7f otherwise.
extern "C" void fn_800F1588(Hud* h)
{
    int n = 3;
    if (TwoMarkers(gGame)) n = 2;
    EffectHandle__SelectTextureSet(h->textures);
    for (int i = 0; i < n; i++) {
        float d = h->m[i].value - h->m[i].shown;
        if (Abs(d) < 1e-7f) continue;
        float step = Min(0.1f, Abs(d));
        if (!(d < 0.0f)) h->m[i].shown += step;
        else h->m[i].shown -= step;
        PORT_TEMP0(Vec3, verts[4]);
        PORT_TEMP0(Vec2, uvs[4]);
        fn_800F0B7C(h, &h->m[i], verts, uvs);
        fn_8029F578(h->m[i].back, 0x8000, 0x2000, 0x408, verts, uvs, 0);
        if (!(h->m[i].value <= 0.0f)) {
            fn_8029F8BC(h->m[i].back, 0xff);
            fn_8029F8BC(h->m[i].frame, 0xff);
            fn_8029F8BC(h->m[i].icon, 0xff);
        } else {
            fn_8029F8BC(h->m[i].back, 0);
            fn_8029F8BC(h->m[i].frame, 0x7f);
            fn_8029F8BC(h->m[i].icon, 0x7f);
        }
    }
}
