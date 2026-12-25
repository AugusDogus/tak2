// ppcdiff-run: --sane PPC_CMPVALS=1 PPC_POKE=a1+0x798=1
// ppcdiff-run: --sane PPC_POKE=a1+0x798=1,a1+0x7a4=0x3f800000,a1+0x79c=1,a1+0x7a8=0 PPC_RET=fn_80092678=0
// ppcdiff-run: --sane PPC_POKE=a1+0x798=1,a1+0x7a4=0x3f800000,a1+0x79c=1,a1+0x7a8=0 PPC_RET=fn_80092678=1
// ppcdiff-run: --sane PPC_POKE=a1+0x798=1,a1+0x7a4=0x3f800000,a1+0x79c=1,a1+0x7a8=1
// ppcdiff-run: --sane PPC_POKE=a1+0x798=1,a1+0x7a4=0x358637bd,a1+0x79c=0,a1+0x7a8=0,0x803D5278=0x3c888889 PPC_RET=fn_80092678=0
// ppcdiff-run: --sane PPC_POKE=a1+0x798=1,a1+0x7a4=0xbf800000,a1+0x79c=0
// ppcdiff-run: --sane PPC_POKE=a1+0x798=0
// ppcdiff: vfill=0 vstk=0
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Actor;
struct Clock { F32 dt; F32 rest[3]; };
extern "C" {
extern Clock lbl_803D5278;               // frame time
extern S32 lbl_8040594C;
int fn_80092678(Actor* p);
int fn_801C0A78(const char*, Vec3f*, char*, int);   // play a sound at a position
void fn_8020679C(Actor*, Vec3f*);         // set scale
int fn_80206B40(Actor*, Vec3f*, float, float, int);   // scale to, over time
void fn_8020B34C(Actor*);
void fn_802523D0(Actor*);
int fn_8028D774(const char* name, Vec3f* pos, int, int, int, float, float, int, float, float, int, int, int, int);   // spawn effect
int fn_802E8418(int, char*, float, float);
}
struct ActorBase { char pad[0x30]; VS8(a) VS3(b) virtual void Show(S32 on); };
struct Actor : ActorBase {
    Vec3f pos;                  // 0x34
    char p40[0x3f4 - 0x40];
    GP(char) light;             // 0x3f4
    char p3f8[0x694 - 0x3f8];
    char sound[0x32];           // 0x694
    char effect[0x75c - 0x6c6]; // 0x6c6
    S32 f75c;
    char p760[0x798 - 0x760];
    S32 armed;                  // 0x798
    S32 pending;                // 0x79c
    F32 delay;                  // 0x7a0
    F32 timer;                  // 0x7a4
    S32 blocked;                // 0x7a8
    S32 f7ac;
    S32 f7b0;
};
static inline void Approach(F32& v, float target, float step)
{
    if (v > target) {
        v -= step;
        if (v < target) v = target;
    } else if (v < target) {
        v += step;
        if (v > target) v = target;
    }
}
// Respawn timer of a collectible actor (s), only while armed (+0x798): the delay +0x7a4 counts down to 0 and then
// sets the pending flag +0x79c. A pending respawn waits while blocked (+0x7a8 or fn_80092678), then: flags
// (+0x79c = 0, +0x7b0 = 1, +0x75c = 0), virtual 11 with 0, two resets, a pop-in from scale 0.001 to 1 over 1.5 s,
// fn_802E8418 on +0x3f4, the effect named at +0x6c6 and the sound named at +0x694 at the actor's position.
extern "C" void fn_80092420(Actor* s)
{
    if (!s->armed) return;
    if (s->timer > 0.0f) {
        Approach(s->timer, 0.0f, lbl_803D5278.dt);
        if (s->timer == 0.0f) s->pending = 1;
    }
    if (s->pending && !s->blocked && !fn_80092678(s)) {
        s->pending = 0;
        s->f7b0 = 1;
        s->f75c = 0;
        s->Show(0);
        fn_802523D0(s);
        fn_8020B34C(s);
        PORT_TEMP0(Vec3f, v);
        v.Set(0.001f, 0.001f, 0.001f);
        fn_8020679C(s, &v);
        v.Set(1.0f, 1.0f, 1.0f);
        fn_80206B40(s, &v, 1.5f, 0.0f, 0);
        fn_802E8418(lbl_8040594C, s->light, 1.0f, 2.5f);
        fn_8028D774(s->effect, &s->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        fn_801C0A78(s->sound, &s->pos, 0, 0);
    }
}
