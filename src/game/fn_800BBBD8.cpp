#include "math/vec.h"
struct Npc {
    char p0[0x34 - 0x0];
    Vec3f pos;
    Mtx33 rot;
    Vec3f vel;
    char p70[0x24c - 0x70];
    S32 f24c;
    S32 f250;
    char p254[0x32c - 0x254];
    S32 f32c;
    char p330[0x534 - 0x330];
    F32 f534;
    char p538[0x7e4 - 0x538];
    S32 f7e4;
    char p7e8[0x838 - 0x7e8];
    F32 range;
    char p83c[0x848 - 0x83c];
    F32 f848;
    char p84c[0x8dc - 0x84c];
    GP(void) trail;
    char p8e0[0x8e8 - 0x8e0];
    S32 sound;
    S32 sound2;
    char p8f0[0x908 - 0x8f0];
    GP(Npc) target;
    Vec3f targetPos;
    F32 dist;
    F32 targetYaw;
    F32 targetTurn;
    char p924[0x934 - 0x924];
    S32 phase;
    char p938[0x944 - 0x938];
    S32 drop;
    char p948[0x960 - 0x948];
    S32 busy;
    F32 busyStart;
    char p968[0xa20 - 0x968];
    S32 fa20;
    S32 fa24;
    S32 fa28;
    F32 fa2c;
    F32 fa30;
    F32 fa34;
    char pa38[0xa90 - 0xa38];
    Vec3f home;
};
extern "C" {
extern F32 lbl_80406F88;               // pi / 180
extern F32 lbl_803D527C[];             // game time
void CEnemy_SetState(Npc*, int);            // set state
void fn_800B6808(Npc*, int);           // set action
int fn_800D6CE4(Npc*);
float fn_800D6CFC(Npc*);
int fn_800D6D10(Npc*, float, float, float);
int fn_800D6D30(Npc*, float, float, float);
int fn_800D6D68(Npc*, float);
int fn_800D7AF4(Npc*, float, float, float, float);
void fn_8010F408(Npc*, Vec3f*, float);  // in a2=3
void fn_8010F474(Npc*, Vec3f*, float);  // in a2=3
int Sfx_Play3D(const char*, Npc*, float, float, S32*);
void SfxLoop_Stop(S32*);
int fn_801E4CF0(Npc*, float);
void CMover_MoveForward(Npc*, float);
void CSimple_UpdateCollisionMask(Npc*);
int CActor_StartAnimation(Npc*, int, int, int, int);   // play animation
void* ParticleEmitter_Create(const char* name, Vec3f* pos, void*, int, int, int, int, int, int);
}
static inline Mtx33& Rot(Npc* s) { return s->rot; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetX(Vec3f& v, float a) { v.x = a; }
static inline void SetY(Vec3f& v, float a) { v.y = a; }
static inline float Y(const Vec3f& v) { return v.y; }
// Flying enemy "swoop" state. Action 0: start (trail effect, two loop sounds, take-off animation). 3: climb, then once
// drop the carried target (+0x908) behind and above the start point. 1: fly at the target, dive when close, give up
// when far. 5: land.
extern "C" void fn_800BBBD8(Npc* s)
{
    if (s->busy != 0) return;
    s->fa30 = s->targetYaw;
    s->fa28 = 1;
    switch (s->phase) {
    case 0:
        s->fa20 = 0;
        s->fa24 = 0;
        s->drop = 0;
        s->fa2c = 0.0f;
        s->fa34 = 0.0f;
        if (s->trail == 0) {
            s->trail = ParticleEmitter_Create("OctoHover", &s->pos, 0, 0, 0, 0, 0, 0, -1);
            SfxLoop_Stop(&s->sound);
            Sfx_Play3D("octopus_rumble_loop", s, 0.0f, 0.0f, &s->sound);
            SfxLoop_Stop(&s->sound2);
            Sfx_Play3D("octopus_spin_loop", s, 0.0f, 0.0f, &s->sound2);
        }
        CActor_StartAnimation(s, 0xb00, 0, 0, 0);
        s->f250 = 1;
        s->f24c = 1;
        CSimple_UpdateCollisionMask(s);
        fn_800B6808(s, 3);
        s->busy = 1;
        s->busyStart = lbl_803D527C[0];
        break;
    case 3:
        if (fn_800D6D68(s, 0.5f) != 0) {
            fn_800D7AF4(s, 0.9f, 2.0f, 0.9f, 0.2f);
            fn_801E4CF0(s, 0.15f);
            fn_800B6808(s, 1);
            s->f24c = 0;
        } else if (s->drop != 0) {
            s->drop = 0;
            PORT_TEMP0(Vec3f, p);
            Zero(p);
            SetX(p, -8.0f);
            SetY(p, 1.0f);
            p = p * Rot(s);
            Npc* t = s->target;
            p = p + s->targetPos;
            fn_8010F408(t, &p, Y(p) + 1.0f);
            fn_8010F474(t, &p, 0.75f);
            if (t->f32c == 0xb) t->f32c = 0xc;
        }
        break;
    case 1:
        if (s->f7e4 == 0) fn_800D6CE4(s);
        if (!(s->dist <= s->range + 25.0f)) {
            CActor_StartAnimation(s, 0xd00, 0, 0, 0);
            fn_800B6808(s, 5);
            s->busy = 1;
            s->busyStart = lbl_803D527C[0];
        } else if (!(s->dist <= s->f848 - 25.0f)) {
            s->fa34 = 0.1f;
            if (!(__builtin_fabsf(s->targetTurn) >= lbl_80406F88 * 90.0f)) fn_800D6D10(s, 3.0f, 0.1f, fn_800D6CFC(s));
            else fn_800D6D30(s, 1.0f, 0.5f, fn_800D6CFC(s));
            if (!(s->vel.y <= 0.1f)) s->f534 = -9.0f;
        } else {
            CEnemy_SetState(s, 7);
        }
        break;
    case 5:
        s->fa20 = 0;
        s->f534 = -9.0f;
        CMover_MoveForward(s, 0.0f);
        s->home = s->pos;
        CEnemy_SetState(s, 1);
        break;
    }
}
