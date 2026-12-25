// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x10
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x40,0x80404EDC=0x92300000,0x923000f0=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x40,0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0,0x80404EDC=0x92300000,0x923000f0=1,a1+0x20=0x3f000000,a1+0x24=0x3f800000,a1+0x23c=0x3f000000,a1+0x240=0x3f000000,a1+0x458=0x3f800000,a1+0x45c=0x3f7d70a4
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0,0x80404EDC=0x92300000,0x923000f0=1,a1+0x20=0x3f000000,a1+0x24=0xbf800000,a1+0x23c=0x3f000000,a1+0x240=0,a1+0x458=0x3f800000,a1+0x45c=0x3f8147ae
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
// Per-frame update of the player markers (three, or two in split-screen levels): the shown value moves towards its
// target by at most 0.1; while it moves the backing quad is rebuilt, and the three quads are opaque for a positive
// target or 0 / 0x7f / 0x7f otherwise.
extern "C" void fn_800F1588(Hud* h)
{
    int n = 3;
    if (TwoMarkers(lbl_80404EDC)) n = 2;
    fn_8029F1D4(h->textures);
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
