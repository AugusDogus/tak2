#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=15,0x9200032c=2,0x92000414=0x92500000,0x9250282c=8,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=20,0x9200032c=2,0x92000414=0x92500000,0x9250282c=7,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=15,0x9200032c=2,0x92000414=0x92500000,0x9250282c=3,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=7,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0 PPC_RET=fn_802AB650=0,fn_80083270=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=7,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0x92600000 PPC_RET=fn_802AB650=0,fn_80083270=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=7,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0x92600000 PPC_RET=fn_802AB650=0,fn_80083270=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=3,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0 PPC_RET=fn_802AB650=0,fn_80083270=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=8,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0 PPC_RET=fn_802AB650=1,fn_80083270=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=7,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0 PPC_RET=fn_802AB650=1,fn_80083270=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=9,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0 PPC_RET=fn_802AB650=2,fn_80083270=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=7,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0 PPC_RET=fn_802AB650=2,fn_80083270=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=7,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0 PPC_RET=fn_802AB650=3,fn_80083270=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=3,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0,0x92006188=0,0x9200618c=0 PPC_RET=fn_802AB650=0
// ppcdiff: vfill=1 vstk=0
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern GP(char) lbl_80404F64;
int fn_80083270(char* o, Vec3f* p);      // in a2=3
void fn_8028741C(char*, int);
int fn_802AB650(void*, int);
}
struct Probe { char pad[4]; VS1(a) virtual void Get(S32* out); };
static inline char* Chan(char* pl, int ch) { return F(GP(char), F(GP(char), pl, 0x80) + 0xf0, ch * 4); }
static inline S32 Kind(char* pl) { return F(S32, F(GP(char), pl, 0x40c + F(S32, pl, 0x32c) * 4), 0x282c); }
// Decide whether animation channel `ch` of a player may loop (+0x14 of the channel): cleared first; in levels 0xf
// and 0x14 it is allowed when the +0x3bc probe is on and the current state's kind is the game's +0x38ec or
// +0x38e0; elsewhere by the channel's blend slot (fn_802AB650): slot 0 for kind +0x38e0 unless the water test
// (fn_80083270 at the player's position) says 1 (when not allowed the two effects +0x6188/+0x618c are stopped),
// slot 1 for kind +0x38ec, slot 2 for kind +0x38f0.
extern "C" void fn_80116218(char* pl, int ch)
{
    F(S32, Chan(pl, ch), 0x14) = 0;
    int slot = fn_802AB650(F(GP(void), pl, 0x80), ch);
    char* g = lbl_80404F64;
    S32 lvl = F(S32, F(GP(char), g, 0x3a0), 4);
    if (lvl == 0xf || lvl == 0x14) {
        PORT_TEMP0(S32, on);
        F(GP(Probe), pl, 0x3bc)->Get(&on);
        if (on == 0) return;
        g = lbl_80404F64;
        S32 k = Kind(pl);
        if (k == F(S32, g, 0x38ec) || k == F(S32, g, 0x38e0)) F(S32, Chan(pl, ch), 0x14) = 1;
        return;
    }
    switch (slot) {
    case 0:
        if (Kind(pl) == F(S32, g, 0x38e0)) {
            bool wet = false;
            if (F(GP(char), g, 0x2c) != 0) {
                PORT_TEMP0(Vec3f, p);
                p.x = F(F32, pl, 0x34); p.y = F(F32, pl, 0x38); p.z = F(F32, pl, 0x3c);
                if (fn_80083270(F(GP(char), g, 0x2c), &p) == 1) wet = true;
            }
            if (!wet) F(S32, Chan(pl, ch), 0x14) = 1;
        }
        if (F(S32, Chan(pl, ch), 0x14) == 0) {
            if (F(GP(char), pl, 0x6188) != 0) fn_8028741C(F(GP(char), pl, 0x6188), 0);
            if (F(GP(char), pl, 0x618c) != 0) fn_8028741C(F(GP(char), pl, 0x618c), 0);
        }
        break;
    case 1:
        if (Kind(pl) == F(S32, g, 0x38ec)) F(S32, Chan(pl, ch), 0x14) = 1;
        break;
    case 2:
        if (Kind(pl) == F(S32, g, 0x38f0)) F(S32, Chan(pl, ch), 0x14) = 1;
        break;
    }
}
