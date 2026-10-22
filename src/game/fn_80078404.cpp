#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Bit-flag value type (user copy ctor => results go through stack temporaries).
struct Flags {
    U32 v;
    Flags(unsigned x) : v(x) {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { return Flags(v | o.v); }
    Flags operator~() const { return Flags(~v); }
};
struct V3i { S32 x, y, z; };
struct Def { F32 r; char pad4[0x4c - 4]; GFN(void, init, (char*)); };
extern "C" {
extern F32 lbl_803D5280[];
extern S32 lbl_80404F7C;
extern const Flags lbl_80405BF8, lbl_80405C0C, lbl_80405C24;
void fn_80083D64(char*, void*, void*, void*);
void fn_80239CBC(int);
}
// Common actor setup: definition, timers, id, position, cleared state, type flags, definition init hook (owns its literals).
extern "C" void fn_80078404(char* o, void* a, void* b, Def* c, void* d, int e, V3i* f)
{
    fn_80083D64(o, a, b, d);
    F(Def*, o, 0x36c) = c;
    float t = lbl_803D5280[0];
    F(float, o, 0x364) = t;
    float v;
    if (c) v = t + c->r;
    else v = 0.0f;
    F(float, o, 0x360) = v;
    int id = lbl_80404F7C;
    F(float, o, 0x368) = 0.0f;
    if (id) {
        F(int, o, 0x374) = id;
        F(int, o, 0x28) = id;
        lbl_80404F7C = 0;
    } else {
        F(int, o, 0x374) = e;
        F(int, o, 0x28) = e;
    }
    F(int, o, 0x378) = 0;
    F(V3i, o, 0x34) = *f;
    F(V3i, o, 0x3b8) = F(V3i, o, 0x34);
    F(float, o, 0x3e0) = F(float, o, 0x3e8) = F(float, o, 0x3e4) = 0.0f;
    F(int, o, 0x3dc) = 0;
    F(float, o, 0x46c) = F(float, o, 0x474) = F(float, o, 0x470) = 0.0f;
    F(float, o, 0x428) = 0.0f;
    F(int, o, 0x454) = 1;
    F(int, o, 0x458) = 0;
    F(int, o, 0x3d8) = 1;
    F(float, o, 0x41c) = 0.0f;
    F(int, o, 0x420) = 0;
    F(int, o, 0x424) = 0;
    F(int, o, 0x45c) = 0;
    F(int, o, 0x460) = 0;
    F(int, o, 0x44c) = 0;
    F(int, o, 0x450) = 0;
    if (F(int, o, 0xa0)) fn_80239CBC(F(int, o, 0xa0));
    F(Flags, o, 0x14) = ~(lbl_80405C0C | lbl_80405BF8);
    int k = **F(GP(S32)*, o, 0x34c);
    if (k == -1 || k == 0x4c) F(Flags, o, 0x3d4) = lbl_80405C24 | lbl_80405C0C;
    else F(Flags, o, 0x3d4) = lbl_80405C24;
    F(Flags, o, 0x1c) = F(Flags, o, 0x3d4);
    if (F(Def*, o, 0x36c)->init) F(Def*, o, 0x36c)->init(o);
}
// ppcdiff-run: PPC_POKE=a1+0x34c=0x92600000,0x92600000=0x92610000,a4+0x4c=0,a1+0xa0=0,0x92610000=0xffffffff,0x80404F7C=5,a4+0=0x3f800000,a1+0x34c=0x92600000,0x92600000=0x92610000,a4+0x4c=0,a1+0xa0=0,0x92610000=0xffffffff,0x80404F7C=5,0x92700000=0x3f800000,0x9270004c=0 PPC_ARGS=a4=0x92700000,a6=9
// ppcdiff-run: PPC_POKE=a1+0x34c=0x92600000,0x92600000=0x92610000,a4+0x4c=0,a1+0xa0=0,0x92610000=0x4c,0x80404F7C=0,a1+0xa0=3,a1+0x34c=0x92600000,0x92600000=0x92610000,a4+0x4c=0,a1+0xa0=0,0x92610000=0x4c,0x80404F7C=0,a1+0xa0=3,0x9270004c=0 PPC_ARGS=a4=0x92700000,a6=9
// ppcdiff-run: PPC_POKE=a1+0x34c=0x92600000,0x92600000=0x92610000,a4+0x4c=0,a1+0xa0=0,0x92610000=7,0x80404F7C=0 PPC_ARGS=a4=0,a6=9
