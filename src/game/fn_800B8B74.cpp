#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern float lbl_803D527C[];             // game time
extern const float lbl_8035C02C[], lbl_8035C030[];   // 2, 0
void CEnemy_SetState(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void CActor_StartAnimation(char*, int, int, int, int);   // play animation
}
// Phase step of a creature's fall-into-water state. Phase 0 sets a 2 s timer and, by stance: 3 plays 0x300 and
// 8 / 9 play 0x600 (action 1); 0 dies (state 5) with +0xac4 cleared and flag 2 of +0x974 set; 2 / 5 just die.
// Phase 1, after the timer and once +0x500 is set: clears +0xac4 and +0x24c, stops and returns to state 1.
// Phase 5 returns to state 1.
extern "C" void fn_800B8B74(char* s)
{
    int id;
    switch (F(S32, s, 0x934)) {
    case 0:
        F(F32, s, 0x968) = lbl_803D527C[0] + lbl_8035C02C[0];
        switch (F(S32, s, 0x824)) {
        case 3:
            id = 0x300;
            goto play;
        case 8:
            id = 0x600;
            goto play;
        case 9:
            id = 0x600;
        play:
            CActor_StartAnimation(s, id, 1, 0, 0);
            fn_800B6808(s, 1);
            break;
        case 0:
            F(S32, s, 0xac4) = 0;
            CEnemy_SetState(s, 5);
            F(U32, s, 0x974) |= 2;
            break;
        case 2:
        case 5:
            CEnemy_SetState(s, 5);
            break;
        }
        break;
    case 1:
        if (lbl_803D527C[0] > F(F32, s, 0x968) && F(S32, s, 0x500) != 0) {
            F(S32, s, 0x24c) = 0;
            F(S32, s, 0xac4) = 0;
            F(Vec3f, s, 0x64) = Vec3f(lbl_8035C030[0], lbl_8035C030[0], lbl_8035C030[0]);
            CEnemy_SetState(s, 1);
        }
        break;
    case 5:
        CEnemy_SetState(s, 1);
        break;
    }
}
