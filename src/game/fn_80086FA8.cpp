#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404EDC;
extern char lbl_8034F4F0[];
extern char lbl_8034FF7C[];
void fn_80054EBC(char*, char*, char*, int, int);
void fn_8005EA18(char*, char*);
void fn_80055000(char*, char*, int);
void fn_80252418(char*);
void fn_800872A0(char*);
}
struct LevelInfo { S32 pad0; S32 world; };
struct Globals { char pad0[0x3a0]; GP(LevelInfo) info; char pad3a4[0x388c - 0x3a4]; GP(char) hud; };
extern "C" Globals* lbl_80404F64;
// Collect the pickup according to its kind (+0x4ec): mark collected, record it per world (kind 3,
// with the HUD), set its setting (kind 6), or start its effect (kind 4).
extern "C" void fn_80086FA8(char* o)
{
    switch (F(int, o, 0x4ec)) {
    case 4:
        fn_800872A0(o);
        F(int, o, 0x534) = 1;
        break;
    case 1:
        F(int, o, 0x534) = 1;
        break;
    case 3:
        fn_80054EBC(lbl_80404EDC + 0x15c, lbl_8034F4F0, F(char*, F(char*, o, 0x80), 0x94) + 0x20, lbl_80404F64->info->world, 4);
        fn_8005EA18(lbl_80404F64->hud, o);
        break;
    case 6:
        fn_80055000(lbl_80404EDC + 0x15c, lbl_8034FF7C, F(int, o, 0x4f0));
        fn_80252418(o);
        break;
    case 2:   // empty: 2 and 7 have labels, they shape the compare tree
    case 7:
        break;
    }
}
// ppcdiff-sweep: poke=a1+0x4ec PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=3 PPC_SEEDSTUB=1
