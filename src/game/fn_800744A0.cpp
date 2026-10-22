#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404EDC;
extern char lbl_80350930[];
extern char lbl_80351BE4[];
int fn_80054FD4(char*, char*);
int fn_8010F17C(char*);
int fn_8013D230(int);
int fn_800F3060(void);
}
struct Globals { char pad0[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
extern "C" Globals* lbl_80404F64;
// Whether the game may be saved now (no boss fight, no blocking player state, nothing pending).
extern "C" int fn_800744A0(void)
{
    int mode4 = 0;
    int hurt = 0;
    int mode2 = 0;
    char* p = lbl_80404F64->Get(0);
    if (p) {
        hurt = F(int, p, 0x210) > 2;
        mode4 = F(int, p, 0x32c) == 4;
        mode2 = F(int, p, 0x32c) == 2;
    }
    char* m = lbl_80404EDC;
    char* q = F(char*, m, 0x54a0);
    if (F(unsigned, q, 0x4c) & 0x800) return 0;
    int busy = 1;
    if (F(int, q, 0x50) == 0) busy = 0;
    if (busy) return 0;
    if (fn_80054FD4(m + 0x15c, lbl_80350930)) return 0;
    if (fn_80054FD4(lbl_80404EDC + 0x15c, lbl_80351BE4)) return 0;
    if (mode2) return 0;
    if (hurt) return 0;
    if (mode4 && F(int, lbl_80404EDC, 0x118) != 9) return 0;
    if (p) {
        if (!fn_8010F17C(p)) return 0;
        if (F(int, p, 0x32c) == 11 && fn_8013D230(F(int, p, 0x438)) == 2) return 0;
    }
    return fn_800F3060() == 0;
}
