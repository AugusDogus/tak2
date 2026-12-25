#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x918=0x42c80000,a1+0x894=5,a1+0x920=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x918=0x42c80000,a1+0x894=5,a1+0x920=0x40490fdb PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x918=0x41300000,a1+0x894=5,a1+0x920=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x918=0x41300000,a1+0x894=5,a1+0x920=0x40490fdb PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x918=0x40e00000,a1+0x894=5,a1+0x920=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x918=0x40e00000,a1+0x894=5,a1+0x920=0x40490fdb PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x918=0x40000000,a1+0x894=5,a1+0x920=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x918=0x40000000,a1+0x894=5,a1+0x920=0x40490fdb PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x918=0x41300000,a1+0x894=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x7e4=1,a1+0x848=0x41200000,a1+0x840=0x40a00000,a1+0x7e4=0,a1+0x918=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=3,a1+0x944=1,a1+0x908=0x92600000,0x9260032c=0xb PPC_RET=fn_800D6D68=0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=3,a1+0x944=1,a1+0x908=0x92600000,0x9260032c=0x3 PPC_RET=fn_800D6D68=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=3,a1+0x944=0 PPC_RET=fn_800D6D68=0
#include "math/vec.h"
struct AnimState { char p0[0xa]; S16 id; };
struct AnimCtl { char p0[0xf0]; GP(AnimState) st; };
struct Mount { char p0[0x1b8]; S32 f1b8; };
struct Npc {
    char p0[0x28]; S32 f28;
    char p2c[8]; Vec3f pos;
    Mtx33 rot; Vec3f vel;
    char p70[0x10]; GP(AnimCtl) model;
    char p84[0x210 - 0x84]; S32 f210; char p214[0x24c - 0x214]; S32 f24c; S32 f250; char p254[0x2a4 - 0x254]; F32 yaw;
    char p2a8[0x32c - 0x2a8]; S32 f32c; char p330[0x374 - 0x330]; S32 f374; S32 f378;
    char p37c[0x534 - 0x37c]; F32 f534;
    char p538[0x77c - 0x538]; S32 damage; char p780[0x7e4 - 0x780]; S32 f7e4;
    char p7e8[0x824 - 0x7e8]; S32 stance; char p828[0x10]; F32 range;
    char p83c[4]; F32 nearRange;
    char p844[4]; F32 f848; char p84c[4]; F32 reach;
    char p854[0x868 - 0x854]; S32 f868; S32 f86c; S32 f870;
    char p874[0xc]; S32 armed;
    char p884[4]; F32 stopDist;
    char p88c[8]; S32 helpers; S32 carry; GP(Npc) helper[5];
    char p8b0[0x8dc - 0x8b0]; GP(void) effect;
    char p8e0[8]; S32 sound; S32 sound2;
    char p8f0[0x908 - 0x8f0]; GP(Npc) target; Vec3f targetPos; F32 dist;
    F32 targetYaw; F32 turn2; char p924[4]; S32 state;
    char p92c[8]; S32 phase;
    char p938[0xc]; S32 drop; F32 volume; GP(Npc) recruit;
    char p950[0x10]; S32 busy; F32 busyStart;
    F32 timeout; char p96c[0xc]; Vec3f aim; F32 aimYaw; F32 turn; F32 aimDistSq;
    char p990[0xa20 - 0x990]; S32 fa20;
    S32 fa24; S32 fa28; F32 fa2c; F32 fa30; F32 fa34;
    char pa38[0xa7c - 0xa38]; GP(void) group;
    char pa80[4]; Vec3f home; Vec3f startPos;
    char pa9c[0x10]; GP(Vec3f) way[5]; S32 wayIndex;
    char pac4[0x5bf8 - 0xac4]; GP(Mount) mount; char p5bfc[0x6364 - 0x5bfc]; S32 f6364;
};
extern "C" {
extern F32 lbl_80406F88;               // pi / 180
extern F32 lbl_803D527C[];             // game time
void fn_800B65C8(Npc*, int);            // set state
void fn_800B6808(Npc*, int);           // set action
void fn_801E8AE8(Npc*, float);
int fn_800D6CE4(Npc*);
float fn_800D6CFC(Npc*);
int fn_800D6D10(Npc*, float, float, float);
void fn_800B5FAC(Npc*);
int fn_800D6D68(Npc*, float);
void fn_800D7150(Npc*);
int fn_800D7AF4(Npc*, float, float, float, float);
void fn_8010F408(Npc*, Vec3f*, float);  // in a2=3
void fn_8010F474(Npc*, Vec3f*, float);  // in a2=3
int fn_801C0BD0(const char*, Npc*, float, float, S32*);
void fn_801C0E70(S32*);
int fn_801E4CF0(Npc*, float);
void fn_8020B34C(Npc*);
int fn_800D6D30(Npc*, float, float, float);
int fn_800D6D54(Npc*, float, float);
int fn_80294BF0(void*);
void* fn_80293088(const char* name, Vec3f* pos, void*, Vec3f*, int, int, int, int, int);
int fn_8023B8C8(Npc*, int, int, int, int);   // play animation
}
static inline Mtx33& Rot(Npc* s) { return s->rot; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetX(Vec3f& v, float a) { v.x = a; }
static inline void SetY(Vec3f& v, float a) { v.y = a; }
static inline float Y(const Vec3f& v) { return v.y; }
// Thrown-object state machine (p+0x934: 0 launch, 1 fly, 3 hold, 5 burst); sets p+0x960 when it is done.
extern "C" void fn_800BD594(Npc* s)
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
        if (s->effect == 0) {
            s->effect = fn_80293088("OctoHover", &s->pos, 0, 0, 0, 0, 0, 0, -1);
            fn_801C0E70(&s->sound);
            fn_801C0BD0("spawner_rumble_loop", s, 0.0f, 0.0f, &s->sound);
            fn_801C0E70(&s->sound2);
            fn_801C0BD0("spawner_spin_loop", s, 0.0f, 0.0f, &s->sound2);
        }
        fn_8023B8C8(s, 0xa00, 0, 0, 0);
        s->f250 = 1;
        s->f24c = 1;
        fn_8020B34C(s);
        fn_800B6808(s, 3);
        s->busy = 1;
        s->busyStart = lbl_803D527C[0];
        break;
    case 3:
        if (fn_800D6D68(s, 0.5f) != 0) {
            fn_800D7AF4(s, 0.9f, 1.5f, 0.9f, 0.2f);
            fn_801E4CF0(s, 0.1f);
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
        if (!(s->dist <= s->f848 + 50.0f)) {
            fn_800B6808(s, 5);
        } else if (!(s->dist <= s->f848)) {
            fn_800D7150(s);
            if (s->helpers <= 2) {
                fn_800B6808(s, 5);
                return;
            }
            s->fa34 = 0.2f;
            if (!(__builtin_fabsf(s->turn2) >= lbl_80406F88 * 90.0f)) fn_800D6D10(s, 3.0f, 0.1f, fn_800D6CFC(s));
            else fn_800D6D30(s, 1.0f, 0.5f, fn_800D6CFC(s));
        } else if (!(s->dist <= s->nearRange)) {
            if (!(__builtin_fabsf(s->turn2) >= lbl_80406F88 * 90.0f)) fn_800D6D10(s, 2.0f, 0.1f, fn_800D6CFC(s));
            else fn_800D6D30(s, 1.0f, 0.75f, fn_800D6CFC(s));
            fn_800D6D54(s, 0.75f, 4.0f);
        } else if (!(s->dist <= s->reach)) {
            if (!(__builtin_fabsf(s->turn2) >= lbl_80406F88 * 90.0f)) fn_800D6D10(s, 6.0f, 0.05f, fn_800D6CFC(s));
            else fn_800D6D30(s, 3.0f, 0.75f, fn_800D6CFC(s));
            fn_800D6D54(s, 0.75f, 6.0f);
        } else if (!(__builtin_fabsf(s->turn2) <= lbl_80406F88 * 45.0f)) {
            fn_800D6D10(s, 6.0f, 0.5f, fn_800D6CFC(s));
            s->fa34 = 0.25f;
        } else {
            fn_800B65C8(s, 3);
        }
        if (!(s->vel.y <= 0.1f)) s->f534 = -9.0f;
        break;
    case 5:
        fn_800D7AF4(s, 0.9f, 1.0f, 0.9f, 0.45f);
        s->fa20 = 0;
        s->fa24 = 0;
        s->f534 = -9.0f;
        fn_801E8AE8(s, 0.0f);
        fn_801C0E70(&s->sound);
        fn_801C0E70(&s->sound2);
        if (s->effect != 0) {
            fn_80294BF0(s->effect);
            s->effect = 0;
        }
        s->startPos = s->pos;
        fn_800B5FAC(s);
        fn_8023B8C8(s, 0xc00, 0, 0, 0);
        fn_800B65C8(s, 2);
        s->busy = 1;
        s->busyStart = lbl_803D527C[0];
        break;
    }
}
