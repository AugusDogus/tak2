#include "port/types.h"
struct Flags {
    U32 v;
    Flags(unsigned x) : v(x) {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; }
    Flags operator&(const Flags& o) const { Flags r(*this); r.v &= o.v; return r; }
    void operator|=(const Flags& o) { v |= o.v; }
};
extern "C" {
extern Flags lbl_80405BDC, kLayer1FBFFFFF, kLayer00400000, kLayer10000000;
void CSimple_UpdateCollisionMask(char*);
void fn_801E3D78(char*, int);
}
struct Obj {
    char pad0[0x10]; Flags f10; char pad14[0x114]; S32 f128; char pad12c[0x250]; Flags f37c;
    void SetKind(Flags f) { f37c = f & (kLayer1FBFFFFF | kLayer00400000); CSimple_UpdateCollisionMask((char*)this); }
};
extern "C" void fn_80092600(Obj* p)
{
    p->f128 = 0;
    p->f10 |= lbl_80405BDC;
    p->SetKind(kLayer10000000);
    fn_801E3D78((char*)p, 0);
}
