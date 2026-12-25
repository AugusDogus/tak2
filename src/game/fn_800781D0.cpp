#include "port/types.h"
// Bit-flag value type (user copy ctor => results go through stack temporaries).
struct Flags {
    U32 v;
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; }
    void operator|=(const Flags& o) { v |= o.v; }
};
struct Model { char pad0[0x10]; F32 radius; };
struct Def { char pad0[0x10]; F32 shadow; };
struct World { char pad0[0x1be8]; S32 shadowTex; };
struct Obj {
    char pad0[0x10];
    Flags flags;          // +0x10
    char pad1[0x1c];
    GP(char) vt30;        // +0x30
    char pos[0xc];        // +0x34
    char pad40[0x40];
    GP(char) model;       // +0x80
    char pad2[0x10c];
    GP(char) vt190;       // +0x190
    char pad3[0x1dc];
    S32 m370, m374, m378;
    char pad4[0x38];
    S32 shadow;           // +0x3b4
    char pad5[0xc];
    S32 m3c4;
    char pad6[0xc];
    S32 m3d4;
    char pad7[0x8c];
    S32 m464;
};
extern "C" {
extern const Flags lbl_80405BF8, lbl_80405BDC, lbl_80405BD8;
extern char lbl_803C5D9C[];
extern char lbl_8036A378[];
extern char lbl_8036A438[];
extern GP(char) lbl_8040594C;
extern GP(World) lbl_80404F64;
void* fn_80083D00(Obj*, char*);
void fn_80078404(Obj*, GP(Model)*, void*, Def*, void*, void*, void*);
int fn_802E82E0(char*, int, char*, char*, char*, int, int, float, float, float, float, float, float, float);
void fn_802E8454(char*, int, float);
}
// Constructor with a definition: as fn_8007811C, plus a ground shadow sized from the model when it has a radius (owns its literals).
extern "C" Obj* fn_800781D0(Obj* o, GP(Model)* a, void* b, Def* c, void* d, void* e, void* f)
{
    fn_80083D00(o, lbl_803C5D9C);
    o->vt190 = lbl_8036A378;
    o->vt30 = lbl_8036A438;
    o->m378 = 0;
    o->m3d4 = 0;
    o->flags |= lbl_80405BF8 | lbl_80405BDC | lbl_80405BD8;
    o->m370 = 0;
    o->m3c4 = 0;
    o->m464 = 0;
    fn_80078404(o, a, b, c, d, e, f);
    o->shadow = 0;
    if (c->shadow != 0.0f) {
        float r = (*a)->radius + (*a)->radius;
        o->shadow = fn_802E82E0(lbl_8040594C, lbl_80404F64->shadowTex, o->pos, (char*)o + 0x40,
            o->model + 0x8c, 0, 0, r, r, 5.0f, 20.0f, 25.0f, 0.0f, 0.06f);
        fn_802E8454(lbl_8040594C, o->shadow, 0.8f);
    }
    return o;
}
// ppcdiff-run: PPC_POKE=a4+0x10=0x3f800000,a2+0=0x92600000,0x92600010=0x40000000,0x80404F64=0x92400000 PPC_RET=fn_802E82E0=7 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a4+0x10=0,a2+0=0x92600000,0x92600010=0x40000000,0x80404F64=0x92400000
