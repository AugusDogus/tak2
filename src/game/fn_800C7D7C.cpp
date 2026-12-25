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
void fn_800DA1F0(char*, Creature*);      // leave group
void fn_80206BE4(Creature*, float, float, int);
void fn_8020B644(Creature*);
int CActor_GetBoneMatrixAlt(Creature*, const char*); // bone index
void* fn_8023B9D0(Creature*, int);       // bone node
void fn_80252418(Creature*);
void* fn_80286054(const char*, Creature*, void*, float, float);   // attached effect
int fn_80287308(void*);
}
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
// Imp death blow-back: blown away from o+0x90c, leaves its group, flies off at 4.5 (4 up) without gravity carrying an effect on its
// head, and half a second later bursts (gravity back, sound, "NMOctoDie" effect) and is removed.
extern "C" void fn_800C7D7C(Creature* s)
{
    if (s->busy != 0) return;
    Vec3f v;
    switch (s->phase) {
    case 0:
        if (s->group != 0) fn_800DA1F0(s->group, s);
        s->until = lbl_803D527C[0] + 0.5f;
        v = s->Pos() - s->goal;
        NormFast(v);
        v = v * 4.5f;
        fn_80252418(s);
        s->fa30 = s->yaw;
        s->fa34 = 0.0f;
        s->fa28 = 1;
        s->fa24 = 1;
        SetY(v, 4.0f);
        s->gravity = 0.0f;
        fn_80206BE4(s, 0.0f, 0.35f, 0);
        CActor_StartAnimation(s, 0xc00, 1, 0, 0);
        fn_800B6808(s, 1);
        s->vel = v;
        v = Neg(v);
        s->trail[0] = fn_80286054("ImpDieBlowBack", s, fn_8023B9D0(s, CActor_GetBoneMatrixAlt(s, "head")), 0.0f, 0.0f);
        break;
    case 1:
        s->f500 = 0;
        s->model->f104 &= ~0x10000000;
        if (!(s->until >= lbl_803D527C[0])) {
            s->gravity = -9.81f;
            if (s->trail[0] != 0) fn_80287308(s->trail[0]);
            CActor_MarkForDeath(s, 0.0f);
            Sfx_Play3DAtPos("imp_explode", &s->pos, 0);
            ParticleEffect_Spawn("NMOctoDie", &s->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            v = s->pos;
            SetY(v, s->goal.y + 1.0f);
            fn_8020B644(s);
            fn_800D0928(s);
        }
        break;
    }
}
