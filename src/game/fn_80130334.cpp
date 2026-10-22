// ppcdiff: vfill=1 vstk=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=2
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=8
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x15
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x26
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x27
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct Pmf { U32 w[2]; };                // a g++ 2.95 pointer to member (delta/index, function)
extern "C" {
extern char* lbl_80404F64;
extern Pmf lbl_803615A0, lbl_803615A8, lbl_803615B0, lbl_803615B8, lbl_803615C0;   // probe methods
extern char lbl_803615C8[], lbl_803615D4[];     // bone names
void fn_80109420(char*);
void fn_801294E4(char* p);
void fn_8012AA54(char* p);
void fn_8013E604(char* p);
void fn_8013EA90(char* a0, char* a1);
void fn_801411A0(char* p);
void fn_80151334(char* p);
void fn_801590F4(char* s);
void fn_8015AA0C(char* p);
void fn_8015AEFC(char*);
void fn_8015C918(char*);
void fn_8015E160(char*);
void fn_80160970(char*);
void fn_8017C644(char* p);
void fn_8023B958(void*, const char*, U8*);      // bone index by name
}
struct Probe { char pad[4]; virtual void Set(S32* v); };
static inline char* Bind(char* s, int off, const Pmf* m)
{
    char* slot = s + off;
    F(GP(char), slot, 8) = s;
    F(U32, slot, 0xc) = m->w[0];
    F(U32, slot, 0x10) = m->w[1];
    return slot;
}
// Start-up of a player's weapon/ability block (s; *s = player): five probe objects (s+0x29c4, +0x2a1c, +0x2a34,
// +0x2a4c, +0x2a64) are bound to their methods and installed in the player (+0x3c0, +0x3bc, +0x3c4, +0x3c8,
// +0x3e0; the last is switched on); the thirteen ability components are initialised; the block's own state is
// cleared (+0x27e4 = 3) and, except in levels 2, 8, 0x15, 0x26, 0x27, the two hand bone indices are looked up.
extern "C" void fn_80130334(char* s)
{
    F(GP(char), F(GP(char), s, 0), 0x3c0) = Bind(s, 0x29c4, &lbl_803615A0);
    F(GP(char), F(GP(char), s, 0), 0x3bc) = Bind(s, 0x2a1c, &lbl_803615A8);
    F(GP(char), F(GP(char), s, 0), 0x3c4) = Bind(s, 0x2a34, &lbl_803615B0);
    F(GP(char), F(GP(char), s, 0), 0x3c8) = Bind(s, 0x2a4c, &lbl_803615B8);
    F(GP(char), F(GP(char), s, 0), 0x3e0) = Bind(s, 0x2a64, &lbl_803615C0);
    {
        PORT_TEMP0(S32, on);
        on = 1;
        F(GP(Probe), F(GP(char), s, 0), 0x3e0)->Set(&on);
    }
    fn_8013EA90(s + 0x128, F(GP(char), s, 0) + 0x22c);
    fn_8012AA54(s + 0x640);
    fn_801411A0(s + 0x988);
    fn_8015AEFC(s + 0xac8);
    fn_80151334(s + 0xf9c);
    fn_80109420(s + 0x1204);
    fn_801294E4(s + 0x137c);
    fn_8013E604(s + 0x14d0);
    fn_80160970(s + 0x1608);
    fn_801590F4(s + 0x183c);
    fn_8015AA0C(s + 0x1a58);
    fn_8015E160(s + 0x1be4);
    fn_8015C918(s + 0x1de4);
    fn_8017C644(s + 0x2634);
    F(S32, s, 0x27f4) = 0;
    F(S32, s, 0x2960) = 0;
    F(S32, s, 0x2968) = 0;
    F(S32, s, 0x27e4) = 3;
    F(F32, s, 0x27f8) = 0.0f;
    F(F32, s, 0x27f0) = 0.0f;
    S32 lvl = F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4);
    if (lvl != 2 && lvl != 8 && lvl != 0x15 && lvl != 0x26 && lvl != 0x27) {
        fn_8023B958(F(GP(void), s, 0), lbl_803615C8, (U8*)(s + 0x28e0));
        fn_8023B958(F(GP(void), s, 0), lbl_803615D4, (U8*)(s + 0x28e1));
    }
    F(S32, s, 0x2980) = 0;
    F(F32, s, 0x2804) = 0.0f;
    F(F32, s, 0x28d8) = 0.0f;
}
