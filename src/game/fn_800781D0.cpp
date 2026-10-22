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
extern GP(char) lbl_8040594C;
extern GP(char) lbl_80404F64;
void fn_80083D00(char*, char*);
void fn_80078404(char*, GP(char)*, void*, char*, void*, void*, void*);
int fn_802E82E0(char*, int, char*, char*, char*, int, int, float, float, float, float, float, float, float);
void fn_802E8454(char*, int, float);
}
// Constructor with a definition: as fn_8007811C, plus a ground shadow sized from the model when it has a radius (owns its literals).
extern "C" char* fn_800781D0(char* o, GP(char)* a, void* b, char* c, void* d, void* e, void* f)
{
    fn_80083D00(o, lbl_803C5D9C);
    F(char*, o, 0x190) = lbl_8036A378;
    F(char*, o, 0x30) = lbl_8036A438;
    F(int, o, 0x378) = 0;
    F(int, o, 0x3d4) = 0;
    F(Flags, o, 0x10) = F(Flags, o, 0x10) | (lbl_80405BF8 | lbl_80405BDC | lbl_80405BD8);
    F(int, o, 0x370) = 0;
    F(int, o, 0x3c4) = 0;
    F(int, o, 0x464) = 0;
    fn_80078404(o, a, b, c, d, e, f);
    F(int, o, 0x3b4) = 0;
    if (F(float, c, 0x10) != 0.0f) {
        float r = F(float, a[0], 0x10) + F(float, a[0], 0x10);
        F(int, o, 0x3b4) = fn_802E82E0(lbl_8040594C, F(int, lbl_80404F64, 0x1be8), o + 0x34, o + 0x40,
            F(char*, o, 0x80) + 0x8c, 0, 0, r, r, 5.0f, 20.0f, 25.0f, 0.0f, 0.06f);
        fn_802E8454(lbl_8040594C, F(int, o, 0x3b4), 0.8f);
    }
    return o;
}
// ppcdiff-run: PPC_POKE=a4+0x10=0x3f800000,a2+0=0x92600000,0x92600010=0x40000000,0x80404F64=0x92400000 PPC_RET=fn_802E82E0=7 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a4+0x10=0,a2+0=0x92600000,0x92600010=0x40000000,0x80404F64=0x92400000
