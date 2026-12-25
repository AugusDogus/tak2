#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Flags {
    U32 v;
    Flags(unsigned x) : v(x) {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; }
    void operator|=(const Flags& o) { v |= o.v; }
};
extern "C" {
extern const Flags lbl_80405C00, lbl_80405BD8;
extern GP(char) lbl_80404EDC;
extern char lbl_8034F4F0[];
extern char lbl_80354F74[];
int fn_802ABAD4(char*, int, char*);
int fn_80055060(char*, char*, char*, int, int, int);
void fn_80054EBC(char*, char*, char*, int, int);
}
struct LevelInfo { S32 pad0; S32 world; };
struct Globals { char pad0[0x3a0]; GP(LevelInfo) info; };
extern "C" Globals* lbl_80404F64;
// Pickup setup: kind 1 gets the collectable flags; kind 3 (unless scripted) registers its record for this world.
extern "C" void fn_80086EB4(char* o)
{
    switch (F(int, o, 0x4ec)) {
    case 3: {
        int r = fn_802ABAD4(F(char*, o, 0x80), 3, lbl_80354F74);
        int has = 1;
        if (!r) has = 0;
        if (!has) {
            char* name = F(char*, F(char*, o, 0x80), 0x94) + 0x20;
            if (!fn_80055060(lbl_80404EDC + 0x15c, lbl_8034F4F0, name, lbl_80404F64->info->world, 0, 7))
                fn_80054EBC(lbl_80404EDC + 0x15c, lbl_8034F4F0, F(char*, F(char*, o, 0x80), 0x94) + 0x20, lbl_80404F64->info->world, 0);
        }
        break;
    }
    case 1:
        F(Flags, o, 0x10) |= lbl_80405C00 | lbl_80405BD8;
        break;
    }
}
// ppcdiff-sweep: poke=a1+0x4ec PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=3 PPC_RET=fn_802ABAD4=0,fn_80055060=0
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=3,a1+0x4ec=3 PPC_RET=fn_802ABAD4=0,fn_80055060=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=3,a1+0x4ec=3 PPC_RET=fn_802ABAD4=5
