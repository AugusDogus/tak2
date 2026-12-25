#include "math/vec.h"
struct Npc {
    char p0[0x28 - 0x0];
    S32 f28;
    char p2c[0x34 - 0x2c];
    Vec3f pos;
    char p40[0x374 - 0x40];
    S32 f374;
    S32 f378;
    char p37c[0x838 - 0x37c];
    F32 range;
    char p83c[0x870 - 0x83c];
    S32 f870;
    char p874[0x898 - 0x874];
    S32 carry;
    char p89c[0x8e8 - 0x89c];
    S32 sound;
    char p8ec[0x918 - 0x8ec];
    F32 dist;
    char p91c[0x934 - 0x91c];
    S32 phase;
    char p938[0x944 - 0x938];
    S32 drop;
    F32 volume;
    char p94c[0x960 - 0x94c];
    S32 busy;
    char p964[0x978 - 0x964];
    Vec3f f978;
    char p984[0xaac - 0x984];
    GP(Vec3f) way[5];
    S32 wayIndex;
};
extern "C" {
void CEnemy_TurnToward(Npc*, Vec3f*);         // in a2=3
void CEnemy_SetState(Npc*, int);            // set state
void fn_800B6808(Npc*, int);           // set action
void fn_800B6A34(Npc*, int);
int fn_800D34A0(Npc*);
int fn_800D43A8(Npc*, float);
int Sfx_Play3D(const char*, Npc*, float, float, S32*);
void SfxLoop_Stop(S32*);
void fn_801E8C54(Npc*, float);
int CActor_StartAnimation(Npc*, int, int, int, int);   // play animation
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);   // in a2=3
}
// Variant of fn_800B9FE4 (appear state of another creature kind): phase 0 with mode 4 starts a looping sound
// (volume 1, +0x948 = 1) and calls for help below 5 neighbours; phase 1 only waits for the timer +0x918 to drop
// under +0x838 before the effect / state change.
extern "C" void fn_800BA818(Npc* s)
{
    if (s->busy != 0) return;
    if (s->carry != 0) {
        switch (s->phase) {
        case 0:
            if (s->carry == 4) {
                SfxLoop_Stop(&s->sound);
                Sfx_Play3D("spiderAngler_glow_loop", s, 1.0f, 0.0f, &s->sound);
                s->volume = 1.0f;
                if (s->f870 != 0) {
                    PORT_TEMP0(Vec3f, p);
                    p = *s->way[s->wayIndex];
                    CEnemy_TurnToward(s, &p);
                    s->pos = s->f978;
                    fn_801E8C54(s, 0.0f);
                }
                if (fn_800D43A8(s, 6.0f) <= 4) fn_800D34A0(s);
                s->f374 = 0;
                s->f28 = 0;
                s->f378 = 0;
                CActor_StartAnimation(s, 0x100, 0, 0, 0);
                fn_800B6808(s, 1);
            }
            break;
        case 1:
            if (!(s->dist >= s->range)) {
                if (s->carry == 4) {
                    SfxLoop_Stop(&s->sound);
                    PORT_TEMP0(Vec3f, p);
                    Vec3f& q = p;
                    p = s->pos;
                    q.y += 0.8f;
                    fn_800B6A34(s, 0);
                    ParticleEffect_Spawn("NMAnglerFadeIn", &p, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
                    CEnemy_SetState(s, 0x10);
                } else {
                    CEnemy_SetState(s, 7);
                }
            }
            break;
        case 2:
            break;
        }
    } else {
        switch (s->phase) {
        case 0:
            CActor_StartAnimation(s, 0x100, 0, 0, 0);
            fn_800B6808(s, 1);
            break;
        case 1:
            if (!(s->dist >= s->range)) CEnemy_SetState(s, 2);
            break;
        case 2:
            break;
        }
    }
}
