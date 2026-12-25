#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x918=0x4a000000,a1+0x91c=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x918=0,a1+0x91c=0x4a000000
#include "math/vec.h"
struct Creature {
    char p0[0x34];
    Vec3f pos;              // +0x34
    Mtx33 rot;              // +0x40
    Vec3f vel;              // +0x64
    char p2[0x534 - 0x70];
    F32 gravity;            // +0x534
    char p3[0x830 - 0x538];
    F32 health;             // +0x830
    char p4[0x8dc - 0x834];
    GP(char) effect;        // +0x8dc
    char p5[0x90c - 0x8e0];
    Vec3f attacker;         // +0x90c
    F32 f918;
    char p6[0x934 - 0x91c];
    S32 phase;              // +0x934
    char p7[0x948 - 0x938];
    F32 time;               // +0x948
    char p8[0x954 - 0x94c];
    Vec3f target;           // +0x954
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
};
extern "C" {
extern F32 lbl_803D527C[];               // game time
void fn_800B65C8(Creature*, int);         // set state
void fn_800B6808(Creature*, int);         // set action
int fn_8023B8C8(Creature*, int, int, int, int);   // play animation
int fn_8023B99C(Creature*, const char*);          // bone by name
Vec3f fn_8023BE98(Creature*, int);                // bone position
Vec3f fn_8023BE1C(Creature*, int, const Vec3f&);  // bone position with an offset
char* fn_80293088(const char*, Vec3f*, int, Vec3f*, int, int, int, int, int);   // spawn an effect
int fn_80294BF0(char*);
}
static inline void SetYZ(Vec3f& v, float y, float z) { v.x = 0.0f; v.y = y; v.z = z; }
static inline void AddY(Vec3f& v, float y) { v.y += y; }
// State machine of a burning, thrown creature: 0 launch (effect at the pelvis, thrown away from the attacker),
// 1 fly (loses health every half second), 5 finished.
extern "C" void fn_800CF808(Creature* s)
{
    if (s->f918 > 1000000.0f) {
        fn_800B65C8(s, 5);
        return;
    }
    Vec3f d;
    switch (s->phase) {
    case 0:
        s->time = lbl_803D527C[0] + 0.25f;
        fn_8023B8C8(s, 0x300, 1, 0, 0);
        if (s->effect) fn_80294BF0(s->effect);
        s->target = fn_8023BE98(s, fn_8023B99C(s, "pelvis"));
        SetYZ(d, 2.0f, 1.0f);
        d = d * s->Rot();
        s->effect = fn_80293088("BurningHappy", &s->target, 0, &d, 0, 0, 0, 0, -1);
        d = s->Pos() - s->attacker;
        AddY(d, 1.0f);
        d.Normalize();
        d *= 9.0f;
        s->vel = d;
        s->gravity = -2.0f;
        fn_800B6808(s, 1);
        break;
    case 1:
        SetYZ(d, 0.0f, 0.1f);
        d = d * s->Rot();
        s->target = fn_8023BE1C(s, fn_8023B99C(s, "pelvis"), d);
        if (s->health <= 0.0f) {
            fn_800B6808(s, 5);
        } else if (lbl_803D527C[0] > s->time) {
            s->time = lbl_803D527C[0] + 0.5f;
            s->health -= 0.1f;
            if (!(s->health > 0.0f)) fn_800B6808(s, 5);
        }
        break;
    case 5:
        if (s->effect) {
            fn_80294BF0(s->effect);
            s->effect = 0;
        }
        fn_800B65C8(s, 5);
        break;
    }
}
