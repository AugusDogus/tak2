// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=9,0x920000f0=0x92300000,0x92302824=0,0x920001a8=0,0x920001a4=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=9,0x920000f0=0x92300000,0x92302824=1,0x923027f8=0x3f800000,0x920001a0=0x77,0x92302828=0x77,0x920001a8=0,0x920001a4=1 PPC_RET=fn_80119BE8=1,fn_801169A4=1,fn_802ABEEC=0x5700 PPC_AFTER=fn_801169A4:a4+0=0x77
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=9,0x920000f0=0x92300000,0x92302824=1,0x923027f8=0x3f800000,0x920001a0=0x77,0x92302828=0x78,0x920001a8=1,0x920001a4=1 PPC_RET=fn_80119BE8=1,fn_801169A4=1,fn_802ABEEC=0x5701 PPC_AFTER=fn_801169A4:a4+0=0x77
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=9,0x920000f0=0x92300000,0x92302824=1,0x923027f8=0x3f800000,0x920001a0=0x76,0x92302828=0x77,0x920001a8=1,0x920001a4=0 PPC_RET=fn_80119BE8=1,fn_801169A4=1,fn_802ABEEC=0x5700 PPC_AFTER=fn_801169A4:a4+0=0x77
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=9,0x920000f0=0x92300000,0x92302824=1,0x923027f8=0x3f800000 PPC_RET=fn_80119BE8=1,fn_801169A4=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=9,0x920000f0=0x92300000,0x92302824=1,0x923027f8=0x3a83126f PPC_RET=fn_80119BE8=1,fn_801169A4=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=9,0x920000f0=0x92300000,0x92302824=1 PPC_RET=fn_80119BE8=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=9,0x920000f0=0x92300000,0x92302824=1 PPC_RET=fn_80119BE8=1,fn_801169A4=1 PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_80406F88;                 // degrees -> radians
extern char lbl_803C5D4C[];              // class id / mask
extern char lbl_8036495C[];              // prompt name
void fn_801150F4(char*, const char*, int, int);
int fn_801169A4(char*, void*, int, S32*, int, float, float, float);   // out a4=1   nearest object of a type / kind in a cone
void fn_801187FC(char*, int, int, int, int, int);
int fn_80119BE8(char*, int);
void fn_80136478(char*);
void fn_801550F8(char*, float);
void fn_80159F58(char* s);
int fn_802ABEEC(char*, int);             // current animation id
}
// Update of a player state (s; owner at +0, player state block at +0xf0): runs the weapon-change step and the
// timer at +0x110, and while the trail owner (+0x5bf8) is in mode 9: updates the target (fn_80159F58) and decides
// whether the interaction is possible (+0x19c): on a surface (+0x2824), button 5 held, moving (+0x27f8 above
// 0.01) and the object of kind 0xb0 found within 2.5 / 90 degrees is the tracked one (+0x1a0) but not the
// surface's own (+0x2828). The prompt lbl_8036495C follows +0x19c / +0x1a8, the two latches +0x1a4 / +0x1a8 drop when
// animation 0x5700 is over, and a possible interaction starts move 0x5700.
extern "C" void fn_80159730(char* s)
{
    fn_80136478(F(GP(char), s, 0xf0));
    fn_801550F8(s + 0x110, 1.0f);
    if (F(S32, F(GP(char), F(GP(char), s, 0), 0x5bf8), 0x1b8) != 9) return;
    fn_80159F58(s);
    S32 ok = 0;
    if (F(S32, F(GP(char), s, 0xf0), 0x2824) != 0 && fn_80119BE8(F(GP(char), F(GP(char), s, 0), 0x330), 5) != 0 &&
        !OLe(F(F32, F(GP(char), s, 0xf0), 0x27f8), 0.01f)) {
        PORT_TEMP0(S32, found);
        if (fn_801169A4(F(GP(char), s, 0), lbl_803C5D4C, 0xb0, &found, 0, 2.5f, lbl_80406F88 * 90.0f, 1.0f) != 0 &&
            found == F(S32, s, 0x1a0) && F(S32, F(GP(char), s, 0xf0), 0x2828) != found)
            ok = 1;
    }
    F(S32, s, 0x19c) = ok;
    fn_801150F4(F(GP(char), s, 0), lbl_8036495C, (F(S32, s, 0x19c) != 0 || F(S32, s, 0x1a8) != 0) ? 1 : 0, 0);
    if (F(S32, s, 0x1a4) != 0 && (S16)fn_802ABEEC(F(GP(char), F(GP(char), s, 0), 0x80), 0) != 0x5700) F(S32, s, 0x1a4) = 0;
    if (F(S32, s, 0x1a8) != 0 && (S16)fn_802ABEEC(F(GP(char), F(GP(char), s, 0), 0x80), 0) != 0x5700) F(S32, s, 0x1a8) = 0;
    if (F(S32, s, 0x19c) != 0) fn_801187FC(F(GP(char), s, 0), 0x5700, 0, 0, 0, 1);
}
