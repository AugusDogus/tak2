#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Bit-flag value type (user copy ctor => results go through stack temporaries).
struct Flags {
    U32 v;
    Flags(unsigned x) : v(x) {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { return Flags(v | o.v); }
};
extern "C" {
extern const Flags lbl_80405BF8, lbl_80405BDC, lbl_80405BD8;
extern char lbl_803C5D9C[];
extern char lbl_8036A378[];
extern char lbl_8036A438[];
void fn_80083D00(char*, char*);
void fn_80078404(char*, int, int, int, int, int, int);
}
// Constructor: base with type id lbl_803C5D9C, both vtables, cleared links, type flags, then setup.
extern "C" char* fn_8007811C(char* o)
{
    fn_80083D00(o, lbl_803C5D9C);
    F(char*, o, 0x190) = lbl_8036A378;
    F(char*, o, 0x30) = lbl_8036A438;
    F(int, o, 0x378) = 0;
    F(int, o, 0x3d4) = 0;
    F(int, o, 0x464) = 0;
    F(Flags, o, 0x10) = F(Flags, o, 0x10) | (lbl_80405BF8 | lbl_80405BDC | lbl_80405BD8);
    F(int, o, 0x370) = 0;
    F(int, o, 0x3b4) = 0;
    fn_80078404(o, 0, 0, 0, 0, 0, 0);
    return o;
}
