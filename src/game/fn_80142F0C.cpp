// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x1c PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x1b PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x1c,a1+0x94=0x41200000,a1+0x98=0x3f800000,a1+0x9c=0x3f800000 PPC_ARGS=f1=0.5
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x1c,a1+0x94=0xc1200000,a1+0x98=0x3f800000,a1+0x9c=0xbf800000 PPC_ARGS=f1=0.5
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x1c,a1+0x94=0x459c4000,a1+0x98=0x3f800000,a1+0x9c=0 PPC_ARGS=f1=0.5
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x1c,a1+0x94=0xc59c4000,a1+0x98=0x3f800000,a1+0x9c=0 PPC_ARGS=f1=0.5
// ppcdiff-run: --sane PPC_ARGS=a1=0x92200000,f1=0.5 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=3,0x92200000=0x92300000,0x92300370=0x41200000,0x92200098=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92200000,f1=0.5 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=3,0x92200000=0x92300000,0x92300370=0xc1200000,0x92200098=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92200000,f1=0.5 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=3,0x92200000=0x92300000,0x92300370=0x459c4000,0x92200098=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92200000,f1=0.5 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=3,0x92200000=0x92300000,0x92300370=0xc59c4000,0x92200098=0x3f800000
#include "port/types.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
}
struct Owner { char p0[0x36c]; F32 yaw, yaw0; };
struct Follower { GP(Owner) o; char p4[0x90]; F32 heading, turn, speed; char pa0[8]; S32 held; };
struct Level { S32 f0, id; };
struct Game { char p0[0x3a0]; GP(Level) level; int World() { return level->id; } };
extern "C" {
extern GP(Game) lbl_80404F64;
void fn_80143278(Follower* s, float t);  // step along the path
void fn_8014344C(Follower* s, float t);  // step back along the path
void fn_80144698(Follower*);
}
// An angle limited to +-1000 (else 0) and wrapped into -pi..pi.
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
// Step of the path follower (s; owner at +0) over dt: the owner's heading +0x36c turns at the rate +0x98 (from
// the follower's own heading +0x94 in level 0x1c, else from the owner's +0x370), wrapped; +0xa8 is cleared, the
// follower advances or backs up along its path by the sign of its speed +0x9c, and fn_80144698 applies the result.
extern "C" void fn_80142F0C(Follower* s, float dt)
{
    if (lbl_80404F64->World() == 0x1c) s->o->yaw = WrapPi(s->heading + s->turn * dt);
    else s->o->yaw = WrapPi(s->o->yaw0 + s->turn * dt);
    s->held = 0;
    if (s->speed > 0.0f) fn_8014344C(s, dt);
    else if (s->speed < 0.0f) fn_80143278(s, dt);
    fn_80144698(s);
}
