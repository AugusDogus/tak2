// ppcdiff: vfill=2 vstk=0
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92100688=0x3f800000,0x92000154=0x3f000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92100688=0xbf800000,0x92000154=0x3f000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92100688=0x3e800000,0x92000154=0x3f000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92100688=0xbe800000,0x92000154=0x3f000000
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Block {
    char p0[0x688];
    F32 stick;
    char p68c[0x6c4 - 0x68c];
    F32 turn, turnMax, accel, accelMax;
    void SetTurn(float t, float m) { turn = t; turnMax = m; }
    void SetAccel(float t, float m) { accel = t; accelMax = m; }
};
struct Grip { F32 x, y; F32 r[3]; };   // rest not read here; the size follows the retail frame
struct Probe { char pad[4]; VS1(a) virtual void Get(Grip* out); };
struct Player { char p0[0x2d4]; F32 gravity; char p2d8[0x3ec - 0x2d8]; GP(Probe) grip; };
struct Ride {
    GP(Player) pl;
    char p4[0xec];
    GP(Block) blk;
    char pf4[0x130 - 0xf4];
    F32 f130, f134, f138, f13c, f140;
    char p144[0x10];
    F32 f154;
    char p158[0x28];
    F32 f180, f184, f188, f18c, f190, f194, f198, f19c, f1a0, f1a4, f1a8;
};
extern "C" void fn_80151F18(Block*);
// Drive and steering targets of a ride state (state block at +0xf0) from the stick (+0x688, with
// its magnitude a): the owner's probe +0x3ec gives the grip pair; the forward acceleration (+0x6cc) is
// grip * cubic(a) minus the slip term (1 - grip) * gravity * +0x130, at least the alternative +0x1a0 * second
// value + +0x140; +0x6d0 = +0x130. The turn (+0x6c4) is linear in the stick below the threshold +0x154 and a
// cubic of its magnitude (sign restored) above; +0x6c8 = +0x138. Then the block's limiter runs.
extern "C" void fn_8011F11C(Ride* s)
{
    float v = s->blk->stick;
    float a;
    int neg;
    if (!(v < 0.0f)) {
        a = v;
        neg = 0;
    } else {
        a = -v;
        neg = 1;
    }
    PORT_TEMP0(Grip, grip);
    s->pl->grip->Get(&grip);
    float acc = (s->f180 * a + s->f184) * a * a + s->f188;
    acc = grip.x * acc - (1.0f - grip.x) * s->pl->gravity * s->f130;
    float alt = s->f1a0 * grip.y + s->f140;
    if (alt > acc) acc = alt;
    s->blk->SetAccel(acc, s->f130);
    if (!(v > s->f154)) {
        s->blk->SetTurn(s->f18c * a * v + s->f1a8, s->f138);
    } else {
        float t = ((s->f190 * a + s->f194) * a + s->f198) * a + s->f19c + s->f1a8;
        if (neg) s->blk->SetTurn(-t, s->f138);
        else s->blk->SetTurn(t, s->f138);
    }
    fn_80151F18(s->blk);
}
