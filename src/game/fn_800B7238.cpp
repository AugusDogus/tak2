// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x824=7,a1+0x830=0x3f800000
// ppcdiff-run: --sane PPC_POKE=a1+0x824=8,a1+0x830=0x3e000000
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a1+0x830=0x3f800000
// ppcdiff-run: --sane PPC_POKE=a1+0x824=9,a1+0x830=0x3e000000
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
struct Creature;
struct HitRecord {
    GP(Creature) by; S32 type; S32 m8, mc, m10; S32 strength; S32 kind;
    Vec3f pos; Vec3f dir; Vec3f from;
};
struct Creature {
    char p0[0x34]; Vec3f pos; Mtx33 rot;
    char p64[0x824 - 0x64]; S32 stance; char p828[8]; F32 health;      // +0x830
    char p834[0x908 - 0x834]; GP(Creature) target;
    char p90c[0xa38 - 0x90c]; HitRecord hit;
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
};
extern "C" {
void fn_800B65C8(Creature*, int);            // set state
void fn_800B6808(Creature*, int);            // set action
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Self-inflicted hit of the creature (s), e.g. from its own hazard: fills the hit record as a hazard hit of kind
// 0x55 and strength 0x10 by its target (+0x908) from one unit below its own position, direction straight up,
// takes 0.25 (stances 7 / 8) or 0.2 off +0x830 and goes to state 5 when that is used up, else to state 4 /
// action 0. (A point one unit behind the creature is also computed and not used.)
extern "C" void fn_800B7238(Creature* s)
{
    Vec3f behind;
    behind.Set(0.0f, 0.0f, -1.0f);
    behind = behind * s->Rot() + s->Pos();
    s->hit.type = 1;
    s->hit.m8 = 0;
    s->hit.mc = 1;
    s->hit.strength = 0x10;
    s->hit.kind = 0x55;
    s->hit.by = s->target;
    s->hit.pos = s->pos;
    Vec3f& hp = s->hit.pos;
    hp.y -= 1.0f;
    Zero(s->hit.dir);
    SetY(s->hit.dir, 1.0f);
    s->hit.from = s->pos;
    switch (s->stance) {
    case 7:
    case 8:
        s->health -= 0.25f;
        break;
    default:
        s->health -= 0.2f;
        break;
    }
    if (!(s->health > 0.0f)) {
        fn_800B65C8(s, 5);
    } else {
        fn_800B65C8(s, 4);
        fn_800B6808(s, 0);
    }
}
