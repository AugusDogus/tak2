#include "port/types.h"
#include "math/vec.h"
struct Creature {
    char p0[0x34];
    Vec3f pos;              // +0x34
    Mtx33 rot;              // +0x40
    char p1[0x830 - 0x64];
    F32 health;             // +0x830
    char p2[0x8dc - 0x834];
    GP(char) effect;        // +0x8dc
    char p3[0x918 - 0x8e0];
    F32 awayDist, awayYaw;  // +0x918
    char p4[0x934 - 0x920];
    S32 phase;              // +0x934
    char p5[0x948 - 0x938];
    F32 time;               // +0x948
    char p6[0x954 - 0x94c];
    Vec3f target;           // +0x954
    char p7[0x968 - 0x960];
    F32 endTime;            // +0x968
    char p8[0xa20 - 0x96c];
    S32 moveOn, turnOn, headingOn;       // +0xa20
    F32 speed, wantHeading, turnTime;    // +0xa2c
    const Mtx33& Rot() const { return rot; }
};
struct Clock { char p0[0x20]; F32 now; };
extern "C" {
extern Clock gTime;
extern const float lbl_80406F68;         // pi
extern const float lbl_80406F70;         // pi / 2
extern S32 lbl_80405F88;                 // random seed
void CEnemy_SetState(Creature*, int);         // set state
void fn_800B6808(Creature*, int);         // set action
int Sfx_Play3D(const char*, Creature*, float, float, int);   // sound on an object
float RandRange(S32* seed, float lo, float hi);
int CActor_StartAnimation(Creature*, int, int, int, int);   // play animation
int CActor_GetBoneMatrixAlt(Creature*, const char*);          // bone by name
Vec3f CActor_GetBonePos(Creature*, int);                // bone position
Vec3f fn_8023BE1C(Creature*, int, const Vec3f&);  // bone position with an offset
char* ParticleEmitter_Create(const char*, Vec3f*, int, Vec3f*, int, int, int, int, int);   // spawn an effect
int ParticleEmitter_Kill(char*);
}
static inline void SetYZ(Vec3f& v, float y, float z) { v.x = 0.0f; v.y = y; v.z = z; }
// Enemy "on fire" state (variant of fn_800CFCD0): animation 0x300, fire effect on the head with a fixed direction
// (0, 2, 1), 5 seconds, 0.1 health every quarter second with an occasional cry, speed 4, far distance 36.
extern "C" void fn_800CE054(Creature* s)
{
    Vec3f d;
    switch (s->phase) {
    case 0:
        s->endTime = gTime.now + 5.0f;
        s->time = gTime.now + 0.25f;
        CActor_StartAnimation(s, 0x300, 0, 0, 0);
        if (s->effect) ParticleEmitter_Kill(s->effect);
        s->target = CActor_GetBonePos(s, CActor_GetBoneMatrixAlt(s, "head"));
        SetYZ(d, 2.0f, 1.0f);
        s->effect = ParticleEmitter_Create("NMEonFire", &s->target, 0, &d, 0, 0, 0, 0, -1);
        fn_800B6808(s, 1);
        break;
    case 1:
        SetYZ(d, 0.0f, 0.1f);
        d = d * s->Rot();
        s->target = fn_8023BE1C(s, CActor_GetBoneMatrixAlt(s, "head"), d);
        if (gTime.now > s->endTime) {
            fn_800B6808(s, 5);
            break;
        }
        if (gTime.now > s->time) {
            if (RandRange(&lbl_80405F88, 0.0f, 100.0f) < 75.0f)
                Sfx_Play3D("woody_on_fire_voice", s, 1.0f, 1.0f, 0);
            s->time = gTime.now + 0.25f;
            s->health -= 0.1f;
            if (s->health <= 0.0f) fn_800B6808(s, 5);
        }
        s->speed = 4.0f;
        s->moveOn = 1;
        s->turnOn = 1;
        if (s->awayDist < 36.0f) {
            s->wantHeading = s->awayYaw + lbl_80406F68;
            s->headingOn = 1;
            s->turnTime = 0.25f;
        } else {
            s->headingOn = 0;
            s->wantHeading = lbl_80406F70;
            s->turnTime = 0.5f;
        }
        break;
    case 5:
        s->moveOn = 0;
        s->turnTime = 0.0f;
        s->speed = 0.0f;
        s->turnOn = 0;
        if (s->effect) {
            ParticleEmitter_Kill(s->effect);
            s->effect = 0;
        }
        if (s->health <= 0.0f) CEnemy_SetState(s, 5);
        else CEnemy_SetState(s, 2);
        break;
}
}
