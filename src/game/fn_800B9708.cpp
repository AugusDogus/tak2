#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern float lbl_803D527C[];             // game time
extern char lbl_8035C0BC[];              // model part name
void CEnemy_SetState(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
int fn_800D5BC8(char*, float);
void fn_800D6B70(char*);
void CMover_MoveForward(char*, float);
int CActor_StartAnimation(char*, int, int, int, int);   // play animation
void ts_SetVarInt(void*, int, const char*, int);   // show / hide a model part
}
// Phase step of a creature's alert state, stance 0 variant of fn_800B9A40 (twin of fn_800B98A4): animations
// 0x1b01 / 0x1b02, blocked restart 0x800.
static inline int B(int f) { int v = 0; if (f) v = 1; return v; }
extern "C" void fn_800B9708(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    switch (F(S32, s, 0x934)) {
    case 0:
        ts_SetVarInt(F(GP(void), s, 0x80), 0, lbl_8035C0BC, B(F(S32, s, 0x880)));
        if (F(S32, s, 0x880) != 0) fn_800D6B70(s);
        CActor_StartAnimation(s, 0x100, 1, 0, 0);
        fn_800B6808(s, 1);
        break;
    case 1:
        if (F(F32, s, 0x918) < F(F32, s, 0x838)) CEnemy_SetState(s, 2);
        else if (F(S16, F(GP(char), F(GP(char), s, 0x80), 0xf0), 0xa) == 0x1b01) fn_800B6808(s, 3);
        break;
    case 3:
        if (!(F(F32, s, 0x918) >= F(F32, s, 0x838))) {
            CEnemy_SetState(s, 2);
        } else if (F(S16, F(GP(char), F(GP(char), s, 0x80), 0xf0), 0xa) == 0x1b02) {
            fn_800B6808(s, 0);
        } else if (fn_800D5BC8(s, F(F32, s, 0x888)) != 0) {
            F(S32, s, 0xa20) = 0;
            CMover_MoveForward(s, 0.0f);
            fn_800B6808(s, 0);
            CActor_StartAnimation(s, 0x800, 1, 0, 0);
            F(S32, s, 0x960) = 1;
            F(F32, s, 0x964) = lbl_803D527C[0];
        }
        break;
    }
}
