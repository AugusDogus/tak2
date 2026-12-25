// ppcdiff-run: --sane PPC_POKE=a1+0x20=0x3f800000,a1+0x24=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x20=0x40000000,a1+0x24=0x3f800000
// ppcdiff-run: --sane PPC_POKE=a1+0x20=0x3f800000,a1+0x24=0x3f800000
// ppcdiff-run: --sane PPC_POKE=a1+0x20=0x3f800000,a1+0x24=0x3f800001
// ppcdiff-run: --sane PPC_POKE=a1+0x20=0x3f800000,a1+0x24=0xbf800000
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
struct LevelRow { S32 id; GP(char) dir; char pad8[0x20 - 8]; U32 flags; char pad24[0x34 - 0x24]; };
struct Level { S32 f0; S32 cur; };
struct World { char pad[0x3a0]; GP(Level) level; };
struct Options { char pad[0xf0]; S32 split; };
extern "C" LevelRow lbl_80399440[];
extern "C" GP(World) lbl_80404F64;
extern "C" GP(Options) lbl_80404EDC;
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
    U32 f = lbl_80399440[lbl_80404F64->level->cur].flags;
    bool r = false;
    if ((f & 0x10) || (o->split && (f & 0x40))) r = true;
    return r;
}
struct Hud {
    GP(void) textures;
    Marker m[3];
};
extern "C" void fn_800F0B7C(Hud* h, Marker* m, Vec3* verts, Vec2* uvs);    // out a3=12 a4=8
extern "C" void fn_8029F1D4(void*);                 // select the quad texture set
extern "C" void fn_8029F578(Quad*, int, int, int, Vec3*, Vec2*, int);      // in a5=12 a6=8   set a screen quad
extern "C" void fn_8029F8BC(Quad*, int);            // quad alpha
static inline float Abs(float x) { return __builtin_fabsf(x); }
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
// HUD meter animation of the first marker: the shown value moves towards the target by at most 0.1 per step; the
// backing quad is rebuilt and the three quads are opaque for a positive target, otherwise the backing is hidden and
// the others are half transparent.
extern "C" void fn_800F1444(Hud* h)
{
    fn_8029F1D4(h->textures);
    float d = h->m[0].value - h->m[0].shown;
    if (Abs(d) < 1e-7f) return;
    float step = Min(0.1f, Abs(d));
    if (!(d < 0.0f)) h->m[0].shown += step;
    else h->m[0].shown -= step;
    PORT_TEMP0(Vec3, verts[4]);
    PORT_TEMP0(Vec2, uvs[4]);
    fn_800F0B7C(h, &h->m[0], verts, uvs);
    fn_8029F578(h->m[0].back, 0x8000, 0x2000, 0x408, verts, uvs, 0);
    if (!(h->m[0].value <= 0.0f)) {
        fn_8029F8BC(h->m[0].back, 0xff);
        fn_8029F8BC(h->m[0].frame, 0xff);
        fn_8029F8BC(h->m[0].icon, 0xff);
    } else {
        fn_8029F8BC(h->m[0].back, 0);
        fn_8029F8BC(h->m[0].frame, 0x7f);
        fn_8029F8BC(h->m[0].icon, 0x7f);
    }
}
