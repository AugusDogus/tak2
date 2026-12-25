#include "port/types.h"
#include "math/vec.h"
struct Model { char p0[2]; U16 flags; char p4[0x100]; U32 f104; char p108[4]; };
struct Player { char p0[0x80]; GP(Model) model; char p84[0x6364 - 0x84]; S32 grabbed; char p6368[0x1cc]; F32 speedX, speedZ; };
struct Hit { GP(char) from; char p4[0x18]; Vec3f pos; char p28[0x1c]; };
struct Creature {
    char p0[0x28]; S32 f28; char p2c[8];
    Vec3f pos; Mtx33 rot; Vec3f vel;              // +0x34
    char p70[0x10]; GP(Model) model;              // +0x80
    char p84[0x24c - 0x84]; S32 f24c, f250;
    char p254[0x374 - 0x254]; S32 f374, f378;
    char p37c[0x500 - 0x37c]; S32 f500;
    char p504[0x534 - 0x504]; F32 gravity;        // +0x534
    char p538[0x58c - 0x538]; F32 f58c;
    char p590[0x890 - 0x590]; F32 until;          // +0x890
    S32 pieces; char p898[4]; GP(Creature) piece[5];   // +0x894
    char p8b0[0x8dc - 0x8b0]; GP(void) effect;    // +0x8dc
    char p8e0[8]; S32 sound, sound2;              // +0x8e8
    char p8f0[0x904 - 0x8f0]; S32 holding; GP(Player) target; Vec3f goal;   // +0x904
    char p918[4]; F32 yaw; char p920[0xc]; S32 prevState, f930, phase;      // +0x91c
    char p938[0x948 - 0x938]; F32 f948;
    char p94c[0x960 - 0x94c]; S32 busy; F32 since;     // +0x960
    char p968[0xc]; U32 flags; char p978[0x18]; GP(void) trail[5];   // +0x974, +0x990
    char p9a4[0xa24 - 0x9a4]; S32 fa24, fa28; F32 fa2c, fa30, fa34;
    Hit hit; GP(char) group; char pa80[4]; Vec3f home;   // +0xa38, +0xa7c, +0xa84
    const Vec3f& Pos() const { return pos; }
};
extern "C" {
extern F32 lbl_803D527C[];               // game time
void fn_800B6808(Creature*, int);        // set action
int fn_800D0928(Creature*);
int Sfx_Play3DAtPos(const char*, const Vec3f*, int);   // sound at position
void CActor_MarkForDeath(Creature*, float);
int CActor_StartAnimation(Creature*, int, int, int, int);   // play animation
int ParticleEffect_Spawn(const char*, const Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
int fn_801C0BA4(const char*, Creature*, S32*);
void SfxLoop_Stop(S32*);                   // stop a sound handle
void CSimple_UpdateCollisionMask(Creature*);
int fn_80287308(void*);
int ParticleEmitter_Kill(void*);
}
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void AddY(Vec3f& v, float d) { v.y += d; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Puffer knocked off the player (o+0x908): releases the player (speed scales back to 1, grab cleared), then is
// thrown 6 away from the hit (o+0xa54) with 11 up under gravity -15; lands into action 5. Flag 2 of o+0x974 bursts it
// at once instead. Once thrown it is removed when it falls 25 below o+0xa88.
extern "C" void fn_800C6F60(Creature* s)
{
    if (s->busy != 0) {
        if (!(s->pos.y >= s->home.y - 25.0f)) CActor_MarkForDeath(s, 0.0f);
        return;
    }
    Vec3f v;
    switch (s->phase) {
    case 0:
        if (s->effect != 0) ParticleEmitter_Kill(s->effect);
        s->target->speedX = 1.0f;
        s->target->speedZ = 1.0f;
        if (s->holding != 0) {
            s->target->grabbed = 0;
            s->holding = 0;
        }
        s->f250 = 1;
        s->f24c = 1;
        CSimple_UpdateCollisionMask(s);
        s->f948 = s->Pos().y;
        if (s->trail[0] != 0) fn_80287308(s->trail[0]);
        if (s->flags & 2) {
            fn_800D0928(s);
            Sfx_Play3DAtPos("puffer_explode", &s->pos, 0);
            ParticleEffect_Spawn("NMOctoDie", &s->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            CActor_MarkForDeath(s, 0.0f);
        } else {
            s->gravity = -15.0f;
            v = s->Pos() - s->hit.pos;
            NormFast(v);
            v = v * 6.0f;
            SetY(v, 11.0f);
            AddY(s->pos, 0.5f);
            s->fa28 = 0;
            s->fa24 = 1;
            s->fa30 = 0.0f;
            s->fa34 = 0.0f;
            CActor_StartAnimation(s, 0x600, 1, 0, 0);
            SfxLoop_Stop(&s->sound);
            fn_801C0BA4("puffer_dead_spin_loop", s, &s->sound);
            fn_800B6808(s, 1);
            s->vel = v;
            s->busy = 1;
            s->since = lbl_803D527C[0];
        }
        break;
    case 1:
        SfxLoop_Stop(&s->sound);
        s->gravity = -9.81f;
        Zero(v);
        s->vel = v;
        s->f374 = 0;
        s->f28 = 0;
        s->f378 = 0;
        fn_800B6808(s, 5);
        break;
    case 5:
        break;
    }
}
