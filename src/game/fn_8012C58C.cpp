#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
int fn_80119790(char*, int);                              // player flag
void fn_80119780(void*, int);                             // clear player flag
int fn_8010F17C(char*);                                   // player may use the bola
void CActor_SetAnimScriptVarInt(char*, const char*, int, int);           // show / hide a prompt
int AvatarGetScriptVarInt(char*, const char*, int);                 // prompt state
int ts_GetCurrentScript(char*, int);                              // model property
int CAvatar_StartAnimation(char*, int, int, int, int, int);         // set the move mode
extern S32 lbl_803D5298[];                                // bolas unlocked
extern const char lbl_8035FAA4[];                         // "bolaState"
extern const char lbl_8035FAB0[];                         // "bolaMode"
}
// Owns .rodata 0x80360E10-0x80360E14 (0): the literal is used only here.
// Bola prompt update for the player (+0): with flag 1 set it is just cleared; without bolas (or when the player may
// not use them) both prompts are hidden, likewise while the shown health (+0x21c) is 0; otherwise the model property
// 0 is touched and, when bolaMode reads 2 with bolaState in 1..3, the move modes 0x4303 and 0x402 are set.
extern "C" void fn_8012C58C(char* c)
{
    if (fn_80119790(F(GP(char), c, 0), 1)) {
        fn_80119780(F(GP(char), c, 0), 1);
        return;
    }
    if (lbl_803D5298[0] == 0 || fn_8010F17C(F(GP(char), c, 0)) == 0) {
        CActor_SetAnimScriptVarInt(F(GP(char), c, 0), lbl_8035FAA4, 0, 1);
        CActor_SetAnimScriptVarInt(F(GP(char), c, 0), lbl_8035FAB0, 0, 1);
        return;
    }
    char* pl = F(GP(char), c, 0);
    if (F(F32, pl, 0x21c) == 0.0f) {
        CActor_SetAnimScriptVarInt(pl, lbl_8035FAA4, 0, 1);
        CActor_SetAnimScriptVarInt(F(GP(char), c, 0), lbl_8035FAB0, 0, 1);
        return;
    }
    ts_GetCurrentScript(F(GP(char), pl, 0x80), 0);
    int state = AvatarGetScriptVarInt(F(GP(char), c, 0), lbl_8035FAA4, 1);
    if (AvatarGetScriptVarInt(F(GP(char), c, 0), lbl_8035FAB0, 1) == 2 && state != 0 && state >= 0 && state <= 3) {
        CAvatar_StartAnimation(F(GP(char), c, 0), 0x4303, 1, 1, 0, 1);
        CAvatar_StartAnimation(F(GP(char), c, 0), 0x402, 1, 1, 1, 1);
    }
}
