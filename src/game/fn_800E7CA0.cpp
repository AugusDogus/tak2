// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Voice { char pad[0xc]; VS1(a) virtual void Event(const char* name); };
struct Thrown {
    char p0[0x34];
    Vec3f pos;          // 0x34
    Mtx33 rot;          // 0x40
    Vec3f vel;          // 0x64
    char p70[0xa8 - 0x70];
    GP(Voice) voice;    // 0xa8
};
extern "C" {
void fn_800E7E38(Thrown*, Vec3f, Vec3f, Mtx33, const char*, const char*, float, float, float, float, float, float);   // spawn debris
void fn_8023AF58(void*, float);          // fade out over a time
}
// Breaks the thrown object (s): it disappears at once, its velocity (+0x64) is cut to a thousandth, debris is
// spawned at its position with that velocity and its orientation (+0x40), and its voice (+0xa8) gets the break
// event.
extern "C" void fn_800E7CA0(Thrown* s)
{
    fn_8023AF58(s, 0.0f);
    s->vel *= 0.001f;
    fn_800E7E38(s, s->pos, s->vel, s->rot, "TRK_EXPLODE", "TRK_PART_SMOKE", 0.5f, 1.0f, 1.0f, 2.0f, 1.0f, 1.0f);
    s->voice->Event("cata_boom");
}
