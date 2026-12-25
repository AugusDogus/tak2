#include "port/types.h"
struct AnimState { char p0[0xa]; S16 id; };
struct AnimCtl { char p0[0xf0]; GP(AnimState) st; };
struct Npc {
    char p0[0x80]; GP(AnimCtl) model;
    char p84[0x7e4 - 0x84]; S32 f7e4;
    char p7e8[0x838 - 0x7e8]; F32 range;
    char p83c[0x880 - 0x83c]; S32 armed;
    char p884[4]; F32 stopDist;
    char p88c[0x898 - 0x88c]; S32 carry;
    char p89c[0x918 - 0x89c]; F32 dist;
    char p91c[0x934 - 0x91c]; S32 phase;
    char p938[0x960 - 0x938]; S32 busy; F32 busyStart;
    char p968[0xa20 - 0x968]; S32 fa20;
    char pa24[8]; F32 fa2c;
    int Anim() { return model->st->id; }
};
extern "C" {
extern float lbl_803D527C[];             // game time
void CEnemy_SetState(Npc*, int);            // set state
void fn_800B6808(Npc*, int);            // set action
int fn_800D5BC8(Npc*, float);
void fn_800D6B70(Npc*);
int fn_800D7AF4(Npc*, float, float, float, float);
void CMover_MoveForward(Npc*, float);
int CActor_StartAnimation(Npc*, int, int, int, int);   // play animation
void ts_SetVarInt(void*, int, const char*, int);   // show / hide a model part
}
static inline int B(int f) { int v = 0; if (f) v = 1; return v; }
extern "C" void fn_800B9BF4(Npc* s)
{
    if (s->busy != 0) return;
    switch (s->phase) {
    case 0:
        s->f7e4 = 0;
        ts_SetVarInt(s->model, 0, "doWander", B(s->armed));
        if (s->armed != 0) fn_800D6B70(s);
        fn_800D7AF4(s, 0.9f, 1.0f, 0.9f, 0.55f);
        CActor_StartAnimation(s, 0x100, 1, 0, 0);
        fn_800B6808(s, 1);
        break;
    case 1:
        if (!(s->dist >= s->range)) CEnemy_SetState(s, 2);
        else if (s->Anim() == 0x101) fn_800B6808(s, 3);
        break;
    case 3:
        if (!(s->dist >= s->range)) {
            s->fa20 = 0;
            s->fa2c = 0.0f;
            CEnemy_SetState(s, 2);
        } else if (s->Anim() == 0x102) {
            fn_800B6808(s, 0);
        } else if (fn_800D5BC8(s, s->stopDist + 0.2f) != 0) {
            s->fa20 = 0;
            CMover_MoveForward(s, 0.0f);
            fn_800B6808(s, 0);
            CActor_StartAnimation(s, 0x600, 1, 0, 0);
            s->busy = 1;
            s->busyStart = lbl_803D527C[0];
        }
        break;
    }
}
