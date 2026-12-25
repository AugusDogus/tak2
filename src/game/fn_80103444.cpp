#include "port/types.h"
#include "math/vec.h"
struct Cam { char pad[0x88]; F32 time; };
struct Player { char pad[0x5bc4]; GP(Cam) cam; };
struct Ovr { char pad[0x10]; GP(Player) player; char p14[0xc]; Vec3f look, ofs; char p38[0x10]; Vec3f want; char p54[0x44]; Vec3f vel; };
extern "C" void fn_80103444(Ovr* p, Vec3f* v)
{
    Cam* cam = p->player->cam;
    p->want = *v;
    if (!(cam->time >= 0.1f)) p->ofs = p->want;
    else p->vel = (p->want - p->ofs) * (1.0f / cam->time);
}
