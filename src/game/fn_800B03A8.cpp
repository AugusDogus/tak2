// ppcdiff-run: --sane PPC_POKE=a1+0x60=0
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x60=0x3f800000,a1+0x5c=0x3e800000,a1+0x3c=0x3f000000,a1+0x40=0x3f400000,a1+0x38=0x40000000,a1+0x54=0x3f000000,a1+0x64=0x3f800000,a1+0x68=0x3f000000
// ppcdiff-run: --sane PPC_POKE=a1+0x60=0x3f800000,a1+0x5c=0x3f666666,a1+0x3c=0x3f000000,a1+0x40=0x3f400000,a1+0x38=0x40000000,a1+0x54=0x3e000000,a1+0x64=0x41200000,a1+0x68=0x3f000000
// ppcdiff-run: --sane PPC_POKE=a1+0x60=0x3f800000,a1+0x5c=0x3f200000,a1+0x3c=0x3f000000,a1+0x40=0x3f400000,a1+0x38=0x40000000,a1+0x54=0x40800000,a1+0x64=0x3f800000,a1+0x68=0x3f000000
// ppcdiff-run: --sane PPC_POKE=a1+0x60=0x3f800000,a1+0x5c=0x3f200000,a1+0x3c=0x3f000000,a1+0x40=0x3f400000,a1+0x38=0x40000000,a1+0x54=0,a1+0x64=0x3f800000,a1+0x68=0x3f000000
// ppcdiff-run: --sane PPC_POKE=a1+0x60=0x3f800000,a1+0x5c=0x3f200000,a1+0x3c=0x3f000000,a1+0x40=0x3f400000,a1+0x38=0x40000000,a1+0x54=0x3f000000,a1+0x64=0,a1+0x68=0
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
extern "C" float fn_8018CF54(float);                // sqrt
struct Vec2 {
    F32 x, y;
    float Dot(const Vec2& o) const { return x * o.x + y * o.y; }
    float LenSq() const { return x * x + y * y; }
    float Length() const { return fn_8018CF54(LenSq()); }
    void Scale(float k) { x *= k; y *= k; }
    void Normalize() { Scale(1.0f / Length()); }
};
struct Motion { Vec2 pos, vel; };
struct Seesaw {
    char p0[0x38];
    F32 maxSpeed, lowLoad, highLoad;
    char p44[0x54 - 0x44];
    F32 limit, limitSq, load, active;
    Motion want;
    char p74[0x80 - 0x74];
    Motion cur;
    char p90[0xb8 - 0x90];
    U32 flags;
};
// Speed limit of a seesaw-like prop (s) by its load (+0x5c; skipped while +0x60 is 0): the wanted 2-D velocity
// (+0x64..+0x70) is taken over (+0x80..+0x8c); the limit +0x54 is +0x38 times a factor that ramps up to 1 at
// load +0x3c and falls off again above +0x40. When the limit grew, the velocity keeps its share of the limit
// (rescaled by new / old). Flag 0x20000000 of +0xb8 is set when the speed exceeds 5/6 of the limit (+0x58 holds
// that threshold squared).
extern "C" void fn_800B03A8(Seesaw* s)
{
    s->cur.pos = s->want.pos;
    s->cur.vel = s->want.vel;
    if (s->active == 0.0f) return;
    float f = 1.0f;
    float old = s->limit;
    if (!(s->load >= s->lowLoad)) f = s->load / s->lowLoad;
    else if (!(s->load <= s->highLoad)) f = 1.0f - (s->load - s->highLoad) / (1.0f - s->highLoad);
    s->limit = f * s->maxSpeed;
    float m2 = s->cur.pos.LenSq();
    if (!(old >= s->limit) && old != 0.0f && m2 != 0.0f) {
        float target = s->limit * (fn_8018CF54(m2) / old);
        s->cur.pos.Normalize();
        s->cur.pos.Scale(target);
        m2 = s->cur.pos.LenSq();
    }
    s->limitSq = s->limit * s->limit * 0.6944444179534912f;
    if (!(m2 <= s->limitSq)) s->flags |= 0x20000000;
}
