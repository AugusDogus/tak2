#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern GP(char) gGame;                 // front-end state (+0x516c fader)
extern F32 lbl_803D527C[];                    // game clock
extern char gEvents[];
int CAvatar_StartAnimation(char*, int, int, int, int, int);   // start a move
int CActor_StartAnimation(char*, int, int, int, int);        // play animation
void CGameMgr_ShowHint(char*, int, float, int);           // fade
void CEventDispatcher_Send(char*, int, int, char*, char*);    // send event
int Sfx_Play3DAtPos(const char*, char*, int);          // sound at position
}

struct Fader { void Go(int, int, float) asm("CGameMgr_ShowHint"); };
struct FrontEnd { char pad[0x516c]; Fader fader; };
#define FE() ((FrontEnd*)gGame)
static inline void Fade(int a, float t) { CGameMgr_ShowHint(gGame + 0x516c, a, t, 0); }

struct Cut { char pad[0x174]; F32 next; };

// Cutscene step: state 0 starts the move/animation and fades (state 2); state 7 sends the event, plays the sound and
// fades back (state 8). +0x174 is the next step time.
extern "C" void fn_80163DAC(char* o) {
    if (F(S32, o, 0x150) == 0) {
        F(S32, o, 0x150) = 2;
        F(F32, o, 0x174) = lbl_803D527C[0] + 0.5f;
        CAvatar_StartAnimation(F(GP(char), o, 0), 0x5e00, 0, 0, 0, 1);
        CActor_StartAnimation(F(GP(char), o, 0x154), 0x200, 0, 0, 0);
        FE()->fader.Go(0, 0, 0.0f);
        FE()->fader.Go(0x17, 0, 3.0f);
    }
    if (F(S32, o, 0x150) == 7) {
        char* t = F(GP(char), o, 0x164);
        char* p = 0;
        char* a = F(GP(char), o, 0x154);
        if (t) p = t + 0x194;
        CEventDispatcher_Send(gEvents, 0x200b8, 0, a, p);
        Sfx_Play3DAtPos("flea_bite", F(GP(char), o, 0x154) + 0x34, 0);
        F(S32, o, 0x150) = 8;
        ((Cut*)o)->next = lbl_803D527C[0] + 1.0f;
        Fade(0, 0.0f);
    }
}
