#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
struct Clock { char pad[0x20]; F32 time; };
extern "C" {
extern Clock gTime;               // game clock
extern F32 lbl_803D527C[];               // game time
extern S32 lbl_80405F88;                 // random seed
int fn_800939CC(char*, int);
void fn_80093A50(void* self, Vec3f* target, int mode, float time);  // in a2=3   (move to)
void CEnemy_SetState(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_800B6A34(char*, int);
float RandRange(S32* seed, float lo, float hi);
void CMover_MoveForward(char*, float);           // set speed
int CActor_StartAnimation(char*, int, int, int, int);   // play animation
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);   // in a2=3
unsigned fn_802AFFB4(char*);             // animation frame
}
struct PtArr { GP(Vec3f) a[5]; };
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void AddY(Vec3f& v, float d) { v.y += d; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Angler "move over the target" state. Action 0 starts animation 0x400; action 1, until frame 60 of it, re-aims
// every 0.1 s at the point one unit above the target (o+0x908, in the target's frame) with a 4 second move and
// toggles a latch (o+0x944 / o+0x77c); action 5 advances the slot cursor (o+0xac0 over o+0xaac[5], to the next used
// slot) when it carries any, plays "NMAnglerFadeIn" 0.8 above itself and returns to state 1.
extern "C" void fn_800CB168(char* o)
{
    if (F(S32, o, 0x960) != 0) return;
    switch (F(S32, o, 0x934)) {
    case 0:
        F(S32, o, 0xa28) = 1;
        F(F32, o, 0xa34) = 0.0f;
        F(S32, o, 0xa24) = 1;
        F(S32, o, 0xa20) = 0;
        F(F32, o, 0xa30) = F(F32, o, 0x91c);
        CMover_MoveForward(o, 0.0f);
        CActor_StartAnimation(o, 0x400, 1, 0, 0);
        fn_800B6808(o, 1);
        F(F32, o, 0x968) = 0.0f;
        F(S32, o, 0x944) = 0;
        F(S32, o, 0x77c) = 0;
        F(F32, o, 0x948) = RandRange(&lbl_80405F88, 0.0f, 1.0f);
        F(S32, o, 0x960) = 1;
        F(F32, o, 0x964) = lbl_803D527C[0];
        break;
    case 1: {
        if (fn_802AFFB4(F(GP(char), o, 0x80) + 0x108) <= 0x3b) {
            Clock* clock = &gTime;
            if (!(clock->time <= F(F32, o, 0x968))) {
                F(S32, o, 0xa28) = 1;
                F(F32, o, 0xa34) = 0.0f;
                F(S32, o, 0xa24) = 1;
                F(F32, o, 0xa30) = F(F32, o, 0x91c);
                fn_800939CC(o, 0x4c);
                PORT_TEMP0(Vec3f, at);
                Zero(at);
                SetY(at, 1.0f);
                char* tg = F(GP(char), o, 0x908);
                at = at * *(Mtx33*)(tg + 0x40);
                at = at + *(Vec3f*)(tg + 0x34);
                fn_80093A50(o, &at, 0, 4.0f);
                F(F32, o, 0x968) = clock->time + 0.1f;
                if (F(S32, o, 0x944) != 0) {
                    F(S32, o, 0x77c) = 0;
                    F(S32, o, 0x944) = 0;
                } else {
                    F(S32, o, 0x77c) = 1;
                    F(S32, o, 0x944) = 1;
                }
            }
        } else {
            fn_800B6808(o, 5);
            F(S32, o, 0x960) = 1;
            F(F32, o, 0x964) = lbl_803D527C[0];
        }
        break;
    }
    case 5: {
        PORT_TEMP0(Vec3f, pos);
        pos = *(Vec3f*)(o + 0x34);
        AddY(pos, 0.8f);
        if (F(S32, o, 0x870) != 0) {
            do {
                if (++F(S32, o, 0xac0) > 4) F(S32, o, 0xac0) = 0;
            } while (((PtArr*)(o + 0xaac))->a[F(S32, o, 0xac0)] == 0);
        }
        fn_800B6A34(o, 4);
        ParticleEffect_Spawn("NMAnglerFadeIn", &pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        CEnemy_SetState(o, 1);
        break;
    }
    }
}
