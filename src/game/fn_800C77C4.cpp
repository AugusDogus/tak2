// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=1,a1+0x92c=1,0x92110000=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=0,a1+0x92c=1,0x92110000=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=1,a1+0x92c=1,0x92110000=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=0,a1+0x92c=0x10,0x92110000=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=1,a1+0x92c=1,0x92110000=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=2,a1+0x92c=1,0x92110000=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=0,a1+0x92c=0x10,0x92110000=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=0,a1+0x92c=1,0x92110000=0
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=0,a1+0x92c=1,0x92110000=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=2,a1+0x92c=0x10,0x92110000=0
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=0,a1+0x92c=0x10,0x92110000=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=1,a1+0x92c=0x10,0x92110000=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=1,a1+0x934=2,a1+0x92c=0x10,0x92110000=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=0,a1+0x92c=0x10,0x92110000=0
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=2,a1+0x92c=1,0x92110000=0
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=1,a1+0x934=0,a1+0x92c=1,0x92110000=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=1,a1+0x934=1,a1+0x92c=1,0x92110000=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=1,a1+0x934=2,a1+0x92c=1,0x92110000=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=2,a1+0x92c=0x10,0x92110000=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=1,a1+0x934=2,a1+0x92c=0x10,0x92110000=1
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
};
extern "C" {
extern F32 lbl_803D527C[];               // game time
void fn_800B6808(Creature*, int);        // set action
void fn_800D0928(Creature*);
int fn_801C0BFC(const char*, const Vec3f*, int);   // sound at position
void fn_8023AF58(Creature*, float);
int fn_8023B8C8(Creature*, int, int, int, int);   // play animation
int fn_8028D774(const char*, const Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
struct Globals { char p0[0x38dc]; S32 f38dc; };
extern Globals* lbl_80404F64;            // game globals
void fn_8010F108(Player*, int);
}
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline void AddY(Vec3f& v, float d) { v.y += d; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Enemy death launch (sibling of fn_800C7A70 / fn_800C7D7C): thrown away from the point p+0x90c with unit horizontal
// speed and 6 up, animation 0x900; an enemy dying in state 0x10 while holding the player (p+0x908, model flag 1)
// releases them. In the next phase it bursts (sound, "NMOctoDie" effect) and is removed.
extern "C" void fn_800C77C4(Creature* s)
{
    if (s->busy != 0) return;
    Vec3f v;
    switch (s->phase) {
    case 0:
        s->until = lbl_803D527C[0] + 3.0f;
        v = s->Pos() - s->goal;
        NormFast(v);
        SetY(v, 6.0f);
        s->vel = v;
        fn_8023B8C8(s, 0x900, 1, 0, 0);
        fn_800B6808(s, 1);
        if (s->prevState == 0x10) {
            Player* held = s->target;
            if (held->model->flags & 1) {
                lbl_80404F64->f38dc = 0;
                fn_8010F108(held, 1);
                ((Slots*)held)->S11(0);
            }
        }
        s->busy = 1;
        s->since = lbl_803D527C[0];
        break;
    case 1:
        fn_8023AF58(s, 0.0f);
        v = s->pos;
        AddY(v, 1.0f);
        fn_800D0928(s);
        fn_801C0BFC("bamboo_gate_smash", &s->pos, 0);
        fn_8028D774("NMOctoDie", &s->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        break;
    }
}
