// ppcdiff: vfill=2 vstk=0
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92100688=0x3f800000,0x92000154=0x3f000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92100688=0xbf800000,0x92000154=0x3f000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92100688=0x3e800000,0x92000154=0x3f000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92100688=0xbe800000,0x92000154=0x3f000000
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
void fn_80151F18(char*);
}
struct Probe { char pad[4]; VS1(a) virtual void Get(void* out); };
// Drive and steering targets of a ride state (s; owner at +0, state block at +0xf0) from the stick (+0x688, with
// its magnitude a): the owner's probe +0x3ec gives the grip pair; the forward acceleration (+0x6cc) is
// grip * cubic(a) minus the slip term (1 - grip) * gravity * +0x130, at least the alternative +0x1a0 * second
// value + +0x140; +0x6d0 = +0x130. The turn (+0x6c4) is linear in the stick below the threshold +0x154 and a
// cubic of its magnitude (sign restored) above; +0x6c8 = +0x138. Then the block's limiter runs.
extern "C" void fn_8011F11C(char* s)
{
    char* b = F(GP(char), s, 0xf0);
    float v = F(F32, b, 0x688);
    float a;
    S32 neg;
    if (OLt(v, 0.0f)) {
        a = -v;
        neg = 1;
    } else {
        a = v;
        neg = 0;
    }
    PORT_TEMP0(F32, grip[2]);
    F(GP(Probe), F(GP(char), s, 0), 0x3ec)->Get(grip);
    float g = F(F32, F(GP(char), s, 0), 0x2d4);
    float slip = (1.0f - grip[0]) * g * F(F32, s, 0x130);
    float poly = ((F(F32, s, 0x180) * a + F(F32, s, 0x184)) * a) * a + F(F32, s, 0x188);
    float acc = grip[0] * poly - slip;
    float alt = F(F32, s, 0x1a0) * grip[1] + F(F32, s, 0x140);
    if (!OLe(alt, acc)) acc = alt;
    b = F(GP(char), s, 0xf0);
    F(F32, b, 0x6d0) = F(F32, s, 0x130);
    F(F32, b, 0x6cc) = acc;
    float turn;
    if (!OGt(v, F(F32, s, 0x154))) {
        turn = F(F32, s, 0x18c) * a * v + F(F32, s, 0x1a8);
    } else {
        float t = ((F(F32, s, 0x190) * a + F(F32, s, 0x194)) * a + F(F32, s, 0x198)) * a + F(F32, s, 0x19c);
        turn = t + F(F32, s, 0x1a8);
        if (neg != 0) turn = -turn;
    }
    b = F(GP(char), s, 0xf0);
    F(F32, b, 0x6c4) = turn;
    F(F32, b, 0x6c8) = F(F32, s, 0x138);
    fn_80151F18(F(GP(char), s, 0xf0));
}
