// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x2000
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0
#include "port/types.h"
#include "math/vec.h"
struct Level { char pad0[0x20]; U32 flags; char pad24[0x10]; };
struct LevelRef { S32 f0; S32 index; };
struct Game { char pad0[0x3a0]; GP(LevelRef) level; };
struct Divider {
    F32 x, y, w, h;
    GP(void) quad;           // +0x10
    GP(char) vt;             // +0x14
};
struct UV { F32 u, v; UV() {} void Set(float a, float b) { u = a; v = b; } };
extern "C" {
extern Game* lbl_80404F64;
extern Level lbl_80399440[];             // level table, flags at +0x20
extern char lbl_8036A170[];              // vtable
extern S32 lbl_80406444;                 // divider texture
void fn_8029F1D4(S32);
void* fn_8029F2E4(S32, int, int, int, Vec3f*, UV*, int, int);   // create a screen quad
void fn_8029F8BC(void*, int);            // quad alpha
}
static inline int SplitVertical() { return (lbl_80399440[lbl_80404F64->level->index].flags >> 13) & 1; }
// Constructor of the split-screen divider (o): a bar 0.12 wide across the middle of the screen, vertical when the
// level has flag 0x2000 and horizontal otherwise (centre/size kept in +0..+0xc), drawn as one textured quad
// (+0x10) with alpha 0. Returns o.
extern "C" Divider* fn_800F3078(Divider* o)
{
    o->vt = lbl_8036A170;
    PORT_TEMP0(Vec3f, verts[4]);
    PORT_TEMP0(UV, uvs[4]);
    if (SplitVertical()) {
        o->quad = 0;
        float c = 0.5f;
        float w = 0.12f;
        float hi = c + w * 0.5f;
        float lo = c - w * 0.5f;
        float zero = 0.0f;
        float one = 1.0f;
        o->h = 1.0f;
        verts[0].Set(hi, zero, 0.0f);
        verts[1].Set(hi, one, 0.0f);
        verts[2].Set(lo, one, 0.0f);
        verts[3].Set(lo, zero, 0.0f);
        o->x = 0.5f;
        o->y = 0.0f;
        o->w = w;
    } else {
        float c = 0.5f;
        float w = 0.12f;
        float hi = c + w * 0.5f;
        float lo = c - w * 0.5f;
        float zero = 0.0f;
        float one = 1.0f;
        verts[0].Set(zero, lo, 0.0f);
        verts[1].Set(one, lo, 0.0f);
        verts[2].Set(one, hi, 0.0f);
        verts[3].Set(zero, hi, 0.0f);
        o->quad = 0;
        o->x = 0.0f;
        o->y = 0.5f;
        o->w = 1.0f;
        o->h = w;
    }
    fn_8029F1D4(lbl_80406444);
    uvs[0].Set(0.0f, 0.0f);
    uvs[1].Set(1.0f, 0.0f);
    uvs[2].Set(1.0f, 1.0f);
    uvs[3].Set(0.0f, 1.0f);
    o->quad = fn_8029F2E4(0x15, 0x8000, 0x2001, 0x408, verts, uvs, 0, -1);
    fn_8029F8BC(o->quad, 0);
    return o;
}
