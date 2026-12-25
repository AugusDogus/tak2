#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_803D527C[];             // game time
extern char gEvents[];              // message hub
void CEnemy_TurnToward(char*, Vec3f*);         // in a2=3
void CEnemy_SetState(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void CEventDispatcher_SendTo(void*, int, void*, void*, void*);
void CMover_MoveForward(char*, float);
void fn_8023B16C(char* o, Vec3f* pos, Vec3f* e);
int CActor_StartAnimation(char*, int, int, int, int);   // play animation
void fn_802523D0(void*);
void fn_80252418(char*);
}
struct PtArr {
    GP(Vec3f) a[5];
    GP(Vec3f)& operator[](int i) { return a[i]; }
};
// Phase step of a creature's hop between perches (not while busy; a perch-bound creature, +0x86c, without perches,
// +0x870, returns to state 1). Phase 0 picks the next of its five perch points (+0xaac, cursor +0xac0, skipping
// empty ones), faces it and plays 0xb00 (action 1, busy). Phase 1 stops, tells its rider (+0x8f0, message
// 0x20148), snaps to the saved pose (+0x978 / +0x2a0) and plays 0xb00 again (action 5, busy). Phase 5 returns to
// the saved state (+0x944).
extern "C" void fn_800CC7F8(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    if (F(S32, s, 0x86c) != 0 && F(S32, s, 0x870) == 0) {
        CEnemy_SetState(s, 1);
        return;
    }
    switch (F(S32, s, 0x934)) {
    case 0:
        fn_80252418(s);
        if (F(S32, s, 0x870) != 0) {
            do {
                if (++F(S32, s, 0xac0) > 4) F(S32, s, 0xac0) = 0;
            } while ((*(PtArr*)(s + 0xaac))[F(S32, s, 0xac0)] == 0);
            Vec3f p = *(*(PtArr*)(s + 0xaac))[F(S32, s, 0xac0)];
            CEnemy_TurnToward(s, &p);
        }
        CActor_StartAnimation(s, 0xb00, 1, 0, 0);
        fn_800B6808(s, 1);
        F(S32, s, 0x960) = 1;
        F(F32, s, 0x964) = lbl_803D527C[0];
        break;
    case 1:
        F(S32, s, 0xa20) = 0;
        CMover_MoveForward(s, 0.0f);
        if (F(GP(char), s, 0x8f0) != 0) CEventDispatcher_SendTo(gEvents, 0x20148, 0, s, F(GP(char), s, 0x8f0));
        fn_8023B16C(s, (Vec3f*)(s + 0x978), (Vec3f*)(s + 0x2a0));
        CActor_StartAnimation(s, 0xb00, 1, 0, 0);
        fn_800B6808(s, 5);
        F(S32, s, 0x960) = 1;
        F(F32, s, 0x964) = lbl_803D527C[0];
        break;
    case 5:
        fn_802523D0(s);
        CEnemy_SetState(s, F(S32, s, 0x944));
        break;
    }
}
