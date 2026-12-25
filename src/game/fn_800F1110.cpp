// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x10
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x40,0x80404EDC=0x92300000,0x923000f0=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x40,0x80404EDC=0x92300000,0x923000f0=0
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0,0x80404EDC=0x92300000,0x923000f0=1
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
extern "C" void fn_800F0C84(Hud* h, Marker* m, Vec3* verts, Vec2* uvs);    // out a3=12 a4=8
extern "C" void fn_800F0D40(Hud* h, Marker* m, Vec3* verts, Vec2* uvs);    // out a3=12 a4=8
extern "C" int fn_800F0F1C(int);                    // texture of marker i
extern "C" void fn_8029F1D4(void*);                 // select the quad texture set
extern "C" Quad* fn_8029F2E4(int, int, int, int, Vec3*, Vec2*, int, int);   // in a5=12 a6=8   create a screen quad
extern "C" void fn_8029F8BC(Quad*, int);            // quad alpha
// Build the screen quads of the player markers: three markers, or two when the level is split-screen. Each marker
// gets a backing quad, a frame quad and an icon quad (icon texture by marker index and mode), with alphas 0, 0x7f, 0x7f.
extern "C" void fn_800F1110(Hud* h)
{
    int n = 3;
    if (TwoMarkers(lbl_80404EDC)) n = 2;
    fn_8029F1D4(h->textures);
    for (int i = 0; i < n; i++) {
        int tex = 0;
        switch (i) {
        case 0:
            tex = fn_800F0F1C(0);
            break;
        case 1:
            if (n == 2) tex = fn_800F0F1C(1);
            else tex = 3;
            break;
        case 2:
            tex = 2;
            break;
        }
        PORT_TEMP0(Vec3, verts[4]);
        PORT_TEMP0(Vec2, uvs[4]);
        fn_800F0B7C(h, &h->m[i], verts, uvs);
        h->m[i].back = fn_8029F2E4(1, 0x8000, 0x2000, 0x408, verts, uvs, 0, -1);
        fn_800F0C84(h, &h->m[i], verts, uvs);
        h->m[i].frame = fn_8029F2E4(0, 0x8000, 0x2001, 0x408, verts, uvs, 0, -1);
        fn_800F0D40(h, &h->m[i], verts, uvs);
        h->m[i].icon = fn_8029F2E4(tex, 0x8000, 0x2002, 0x408, verts, uvs, 0, -1);
        fn_8029F8BC(h->m[i].back, 0);
        fn_8029F8BC(h->m[i].frame, 0x7f);
        fn_8029F8BC(h->m[i].icon, 0x7f);
    }
}
