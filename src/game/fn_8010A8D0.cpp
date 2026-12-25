// ppcdiff-run: --sane PPC_POKE=a2+0xc=1
// ppcdiff-run: --sane PPC_POKE=a2+0xc=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a2+0xc=3 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a2+0xc=4 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a2+0xc=5
// ppcdiff-run: --sane PPC_POKE=a2+0xc=2
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000000=0x92200000,0x9210000c=1,0x92100010=0x41200000,0x92100004=0x40000000,0x92200038=0x40400000,0x922002d4=0x41200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000000=0x92200000,0x9210000c=3,0x92100010=0x40000000,0x92100004=0x40a00000,0x92200038=0x40400000,0x922002d4=0x41200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000000=0x92200000,0x9210000c=4,0x92100010=0x40000000,0x92100004=0x40a00000,0x92200038=0x40400000,0x922002d4=0x41200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000000=0x92200000,0x9210000c=4,0x92100010=0x40000000,0x92100004=0x40000000,0x92200038=0x40400000,0x922002d4=0x41200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000000=0x92200000,0x9210000c=2,0x92100010=0xc0000000,0x92100004=0x40000000,0x92200038=0x40400000,0x922002d4=0x41200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000000=0x92200000,0x9210000c=1,0x92100010=0x3f800000,0x92100004=0x42c80000,0x92200038=0x40400000,0x922002d4=0x41200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000000=0x92200000,0x9210000c=1,0x92100010=0,0x92100004=0x40400000,0x92200038=0x40400000,0x922002d4=0x41200000
#include "port/types.h"
#include "math/vec.h"
struct Player { char pad[0x34]; Vec3f pos; char p40[0x24]; Vec3f vel; char p70[0x264]; F32 gravity; };
struct Target { Vec3f pos; S32 kind; F32 value; S32 next; };
struct State { GP(Player) o; char pad[0x16c]; S32 f170; };
extern "C" int fn_8010AA88(State*, Target*, float);
static inline float Inv(float t) { if (!IsZero(t, 1.0f)) return 1.0f / t; return 0.0f; }
// Launches the player on a ballistic jump to the target t: the launch speed is the value itself (kind 1) or
// sqrt(2 g h) for an apex height h (the value, raised by the target's height above the player for kind 3, and
// for kinds 4 / 5 when the target is higher). The horizontal velocity covers the distance in the flight time.
// Returns 0 when there is no solution.
extern "C" int fn_8010A8D0(State* s, Target* t)
{
    float vy;
    if (t->kind == 1) {
        vy = t->value;
    } else {
        float h = t->value;
        if (t->kind == 3 || ((t->kind == 4 || t->kind == 5) && !(t->pos.y <= s->o->pos.y)))
            h += t->pos.y - s->o->pos.y;
        if (h < 0.0f) return 0;
        vy = fn_8018CF54(2.0f * s->o->gravity * h);
    }
    float disc = vy * vy + 2.0f * s->o->gravity * (s->o->pos.y - t->pos.y);
    if (!(disc >= 0.0f)) return 0;
    float inv = (vy + fn_8018CF54(disc)) / s->o->gravity; if (!IsZero(inv, 1.0f)) inv = 1.0f / inv; else inv = 0.0f;
    s->o->vel.Set(inv * (t->pos.x - s->o->pos.x), vy, inv * (t->pos.z - s->o->pos.z));
    fn_8010AA88(s, t, 1000.0f);
    s->f170 = t->next;
    return 1;
}
