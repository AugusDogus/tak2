// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1 PPC_RET=fn_802ABEEC=0x101 PPC_VRET=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1,0x92200000=0,0x92200004=0,0x92200008=0 PPC_RET=fn_802ABEEC=0x700 PPC_VRET=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1,0x92200000=0x40000000 PPC_RET=fn_802ABEEC=0x700 PPC_VRET=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1,0x92200000=0x40000000 PPC_RET=fn_802ABEEC=0x300 PPC_VRET=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0 PPC_RET=fn_802ABEEC=0x300
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0 PPC_RET=fn_802ABEEC=0x700
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0 PPC_RET=fn_802ABEEC=0x103
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0 PPC_RET=fn_802ABEEC=0x106
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0 PPC_RET=fn_802ABEEC=0x100
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0 PPC_RET=fn_802ABEEC=0x800
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern Vec3f lbl_803D613C;               // zero vector
extern char lbl_80360ED8[];              // prompt name
void fn_801150F4(char*, const char*, int, int);
void fn_801187FC(char*, int, int, int, int, int);   // start a move
int fn_802ABEEC(char*, int);             // current animation id
}
struct Mover { char pad[0x18]; VS2(a) virtual F32* Velocity(); };
static inline float Fabs(float x) { return __builtin_fabs(x); }
// Crouch input of a player ability block (s; owner at +0, state block +0xf0). On a surface (+0x2824): move
// 0x3000 when the owner stands still (its mover's velocity, squared, under 0.001) or plays animation 0x101, and
// from animation 0x700 after zeroing the owner's velocity (+0x64). Off a surface: move 0x3100 from animations
// 0x101..0x105, 0x300 and 0x700. The prompt lbl_80360ED8 is set in any case.
extern "C" void fn_8012E19C(char* s)
{
    S32 a = (S16)fn_802ABEEC(F(GP(char), F(GP(char), s, 0), 0x80), 0);
    bool still = false;
    if (F(S32, F(GP(char), s, 0xf0), 0x2824) != 0) {
        F32* v = ((Mover*)(F(GP(char), s, 0) + 0x1b0))->Velocity();
        if (OLt(Fabs(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]), 0.001f)) still = true;
    }
    if (still) {
        fn_801187FC(F(GP(char), s, 0), 0x3000, 0, 1, 0, 1);
    } else if (F(S32, F(GP(char), s, 0xf0), 0x2824) != 0) {
        if (a == 0x101) {
            fn_801187FC(F(GP(char), s, 0), 0x3000, 0, 1, 0, 1);
        } else if (a == 0x700) {
            F(Vec3f, F(GP(char), s, 0), 0x64) = lbl_803D613C;
            fn_801187FC(F(GP(char), s, 0), 0x3000, 0, 1, 0, 1);
        }
    } else if (a == 0x300 || (a >= 0x101 && a <= 0x105) || a == 0x700) {
        fn_801187FC(F(GP(char), s, 0), 0x3100, 0, 1, 0, 1);
    }
    fn_801150F4(F(GP(char), s, 0), lbl_80360ED8, 1, 0);
}
