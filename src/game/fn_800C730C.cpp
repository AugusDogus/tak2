// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=2
// ppcdiff-run: --sane PPC_POKE=a1+0x960=1
#include "port/types.h"
#include "math/vec.h"
struct Clock { char p0[0x20]; F32 time; };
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
void fn_800B6808(Creature*, int);        // set action
void fn_800D0928(Creature*);
int fn_801C0BFC(const char*, const Vec3f*, int);   // sound at position
void fn_8023AF58(Creature*, float);
int fn_8023B8C8(Creature*, int, int, int, int);   // play animation
int fn_8028D774(const char*, const Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
extern Clock lbl_803D525C;               // game clock
}
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline void AddY(Vec3f& v, float d) { v.y += d; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Twin of fn_800C7568 with an upward hop.
// Phase step of a creature's knock-back (not while busy). Phase 0: a 3 s timer (+0x890), the velocity becomes the
// unit direction away from the point +0x90c with the vertical part set to 6 (a hop), animation 0x700, action 1, busy since now. Phase 1: the
// animation is frozen (fn_8023AF58 with 0), fn_800D0928 runs, and a sound and an effect are made at the position.
extern "C" void fn_800C730C(Creature* s)
{
    if (s->busy != 0) return;
    Vec3f v;
    switch (s->phase) {
    case 0: {
        Clock* clock = &lbl_803D525C;
        s->until = clock->time + 3.0f;
        v = s->Pos() - s->goal;
        NormFast(v);
        SetY(v, 6.0f);
        s->vel = v;
        fn_8023B8C8(s, 0x700, 1, 0, 0);
        fn_800B6808(s, 1);
        s->busy = 1;
        s->since = clock->time;
        break;
    }
    case 1:
        fn_8023AF58(s, 0.0f);
        v = s->pos;
        AddY(v, 1.0f);
        fn_800D0928(s);
        fn_801C0BFC("spiderAngler_explode", &s->pos, 0);
        fn_8028D774("NMOctoDie", &s->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        break;
    }
}
