#include "port/types.h"
#include "math/vec.h"
struct Creature {
    char p0[0x34];
    Vec3f pos;              // +0x34
    Mtx33 rot;              // +0x40
    Vec3f vel;              // +0x64
    char p2[0x830 - 0x70];
    F32 health;             // +0x830
    char p3[0x898 - 0x834];
    S32 grab;               // +0x898
    char p4[0x8dc - 0x89c];
    GP(char) effect;        // +0x8dc
    char p5[0x918 - 0x8e0];
    F32 dist;               // +0x918, to the attacker
    F32 yaw;                // +0x91c, toward the attacker
    char p6[0x934 - 0x920];
    S32 phase;              // +0x934
    char p7[0x948 - 0x938];
    F32 time;               // +0x948, next damage
    char p8[0x954 - 0x94c];
    Vec3f target;           // +0x954, place of the effect
    char p9[0x968 - 0x960];
    F32 until;              // +0x968
    char p10[0xa20 - 0x96c];
    S32 moveOn, aimOn, turnOn;       // +0xa20
    F32 speed, aimYaw, aimTurn;      // +0xa2c
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
};
struct Clock { char p0[0x20]; F32 now; char p24[0x20]; };
extern "C" {
extern Clock gTime;               // game clock
extern const float lbl_80406F68;         // pi
extern const float lbl_80406F70;         // pi / 2
extern S32 lbl_80405F88;                 // random seed
void CEnemy_SetState(Creature*, int);         // set state
void fn_800B6808(Creature*, int);         // set action
void fn_800B6A34(Creature*, int);
int Sfx_Play3D(const char*, Creature*, float, float, char*);   // sound on an object
float RandRange(S32* seed, float lo, float hi);               // random float
int CActor_StartAnimation(Creature*, int, int, int, int);   // play animation
int CActor_GetBoneMatrixAlt(Creature*, const char*);          // bone by name
Vec3f CActor_GetBonePos(Creature*, int);                // bone position
Vec3f fn_8023BE1C(Creature*, int, const Vec3f&);  // bone position with an offset
char* ParticleEmitter_Create(const char*, Vec3f*, int, Vec3f*, int, int, int, int, int);   // spawn an effect
int ParticleEmitter_Kill(char*);
}
static inline void SetZY(Vec3f& v, float z, float y) { v.x = 0.0f; v.z = z; v.y = y; }
static inline void SetUp(Vec3f& v, float y) { v.x = 0.0f; v.z = 0.0f; v.y = y; }
static inline void AddY(Vec3f& v, float y) { v.y += y; }
// Enemy "on fire" state, variant of fn_800D0100 for an enemy whose fire sits on a bone plus a body-space offset
// (0, 0.75, 0.1): 5 seconds of panic run at speed 3, losing 0.05 health every quarter second.
extern "C" void fn_800CE3F8(Creature* s)
{
    Vec3f d;
    switch (s->phase) {
    case 0:
        s->until = gTime.now + 5.0f;
        s->time = gTime.now + 0.25f;
        CActor_StartAnimation(s, 0x1300, 0, 0, 0);
        if (s->effect) ParticleEmitter_Kill(s->effect);
        s->target = CActor_GetBonePos(s, CActor_GetBoneMatrixAlt(s, "head"));
        AddY(s->target, 1.0f);
        SetUp(d, 2.0f);
        s->effect = ParticleEmitter_Create("NMEonFire", &s->target, 0, &d, 0, 0, 0, 0, -1);
        fn_800B6808(s, 1);
        break;
    case 1:
        SetZY(d, 0.1f, 0.75f);
        d = d * s->Rot();
        s->target = CActor_GetBonePos(s, CActor_GetBoneMatrixAlt(s, "head"));
        s->target += d;
        if (!(gTime.now <= s->until)) {
            fn_800B6808(s, 5);
            break;
        }
        if (!(gTime.now <= s->time)) {
            if (!(RandRange(&lbl_80405F88, 0.0f, 100.0f) >= 75.0f))
                Sfx_Play3D("warrior_on_fire_voice", s, 1.0f, 1.0f, 0);
            s->time = gTime.now + 0.25f;
            s->health -= 0.05f;
            if (!(s->health > 0.0f)) fn_800B6808(s, 5);
        }
        s->moveOn = 1;
        s->speed = 3.0f;
        s->aimOn = 1;
        if (!(s->dist >= 50.0f)) {
            s->aimYaw = s->yaw + lbl_80406F68;
            s->turnOn = 1;
            s->aimTurn = 0.5f;
        } else {
            s->turnOn = 0;
            s->aimYaw = lbl_80406F70;
            s->aimTurn = 0.6f;
        }
        break;
    case 5:
        s->moveOn = 0;
        s->aimTurn = 0.0f;
        s->speed = 0.0f;
        s->aimOn = 0;
        if (s->effect) {
            ParticleEmitter_Kill(s->effect);
            s->effect = 0;
        }
        if (!(s->health > 0.0f)) CEnemy_SetState(s, 5);
        else CEnemy_SetState(s, 2);
        break;
    }
}
