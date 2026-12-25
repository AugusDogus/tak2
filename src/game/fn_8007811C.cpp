#include "port/types.h"
// Bit-flag value type (user copy ctor => results go through stack temporaries).
struct Flags {
    U32 v;
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; }
    void operator|=(const Flags& o) { v |= o.v; }
};
struct Obj {
    char pad0[0x10];
    Flags flags;          // +0x10
    char pad1[0x1c];
    GP(char) vt30;        // +0x30
    char pad2[0x15c];
    GP(char) vt190;       // +0x190
    char pad3[0x1dc];
    S32 m370, m374, m378;
    char pad4[0x38];
    S32 m3b4;
    char pad5[0xc];
    S32 m3c4;
    char pad6[0xc];
    S32 m3d4;
    char pad7[0x8c];
    S32 m464;
};
extern "C" {
extern const Flags lbl_80405BF8, lbl_80405BDC, lbl_80405BD8;
extern char kClass_Missile[];
extern char lbl_8036A378[];
extern char CMissile__vtable[];
void* fn_80083D00(Obj*, char*);
void fn_80078404(Obj*, int, int, int, int, int, int);
}
// Constructor: base with type id kClass_Missile, both vtables, cleared links, type flags, then setup.
extern "C" Obj* CMissile__ctor(Obj* o)
{
    fn_80083D00(o, kClass_Missile);
    o->vt190 = lbl_8036A378;
    o->vt30 = CMissile__vtable;
    o->m378 = 0;
    o->m3d4 = 0;
    o->flags |= lbl_80405BF8 | lbl_80405BDC | lbl_80405BD8;
    o->m370 = 0;
    o->m3b4 = 0;
    o->m464 = 0;
    fn_80078404(o, 0, 0, 0, 0, 0, 0);
    return o;
}
