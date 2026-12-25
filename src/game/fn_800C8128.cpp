#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Model { char p0[2]; U16 flags; char p4[0x100]; U32 f104; char p108[4]; };
struct Slots { char pad[0x30]; VS8(a) VS3(b) virtual void S11(int); VS5(c) virtual void S17(); VS2(d) virtual void S20(); };   // virtuals of Creature and Player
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
    void SetVel(const Vec3f& v) { vel = v; }
};
extern "C" {
extern F32 lbl_803D527C[];               // game time
void fn_800B6808(Creature*, int);        // set action
int fn_800D0928(Creature*);
int Sfx_Play3DAtPos(const char*, const Vec3f*, int);   // sound at position
void CActor_MarkForDeath(Creature*, float);
int CActor_StartAnimation(Creature*, int, int, int, int);   // play animation
int ParticleEffect_Spawn(const char*, const Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
extern char lbl_80405F88[4];             // random number state
float RandRange(char*, float, float);
int fn_80287308(void*);
void fn_802B01AC(char*, float);
int fn_800D8010(char*, int);
int fn_800DA568(char*, int, int);
void fn_800D16B4(Creature*, float);
void fn_800D2E30(Creature*, float);
int CActor_GetBoneMatrixAlt(Creature*, const char*); // bone index
Vec3f CActor_GetBonePos(Creature*, int);       // bone position
void fn_80252418(Creature*);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
static inline void CopyMtx(Mtx33& d, const Mtx33& s)
{
    d.m[0] = s.m[0]; d.m[1] = s.m[1]; d.m[2] = s.m[2]; d.m[3] = s.m[3]; d.m[4] = s.m[4];
    d.m[5] = s.m[5]; d.m[6] = s.m[6]; d.m[7] = s.m[7]; d.m[8] = s.m[8];
}
// Breakable prop state machine (p+0x934: 0 break, 1 burst, 5 done): releases the child pieces
// (p+0x894 count, list +0x89c), spawns the burst effects and hands over to the cleanup.
extern "C" void fn_800C8128(Creature* s)
{
    if (s->busy != 0) return;
    PORT_TEMP0(Vec3f, v);
    switch (s->phase) {
    case 0:
        if (s->pieces > 0) {
            for (int i = 0; i < 5; i++) {
                if (s->trail[i] != 0) {
                    fn_80287308(s->trail[i]);
                    s->trail[i] = 0;
                }
            }
            do {
                Creature* c = s->piece[--s->pieces];
                CActor_StartAnimation(c, 0x1600, 1, 0, 0);
                fn_802B01AC(c->model->p108, 1.0f);
                CopyMtx(c->rot, s->rot);
                Vec3f d;
                Zero(d);
                SetY(d, 3.0f);
                SetZ(d, -3.0f);
                d.x = RandRange(lbl_80405F88, -3.0f, 3.0f);
                d = d * c->rot;
                c->SetVel(d);
            } while (s->pieces > 0);
        }
        s->fa30 = s->yaw;
        s->fa34 = 0.0f;
        s->fa28 = 1;
        s->fa24 = 1;
        fn_800B6808(s, 1);
        s->until = lbl_803D527C[0] + 2.0f;
        break;
    case 1:
        ((Slots*)s)->S11(1);
        v = CActor_GetBonePos(s, CActor_GetBoneMatrixAlt(s, "spine1"));
        ParticleEffect_Spawn("BeavChew", &v, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        v = CActor_GetBonePos(s, CActor_GetBoneMatrixAlt(s, "head"));
        ParticleEffect_Spawn("BeavChew", &v, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        v = CActor_GetBonePos(s, CActor_GetBoneMatrixAlt(s, "handright"));
        ParticleEffect_Spawn("BeavChew", &v, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        v = CActor_GetBonePos(s, CActor_GetBoneMatrixAlt(s, "handleft"));
        ParticleEffect_Spawn("BeavChew", &v, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        Sfx_Play3DAtPos("warrior_explode", &s->pos, 0);
        fn_800D0928(s);
        fn_800D16B4(s, 1.0f);
        fn_80252418(s);
        Zero(v);
        s->vel = v;
        if (!(s->f58c <= 0.1f)) s->pos = s->home;
        fn_800B6808(s, 5);
        break;
    case 5:
        if (!(s->until >= lbl_803D527C[0])) {
            if (s->group != 0) {
                int a = fn_800D8010(s->group, 2);
                if (a - fn_800DA568(s->group, 5, 2) > 0) break;
            }
            fn_800D2E30(s, 1.0f);
            CActor_MarkForDeath(s, 0.0f);
        }
        break;
    }
}
