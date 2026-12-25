#include "port/types.h"
#include "math/vec.h"
struct Cam { char pad[0x88]; F32 time; };
struct Player { char pad[0x5bc4]; GP(Cam) cam; };
struct Ovr { char pad[0x10]; GP(Player) player; char p14[0xc]; Vec3f look, ofs; char p38[4]; Vec3f wantLook; char p48[0x5c]; Vec3f lookVel; };
extern "C" void fn_80103520(Ovr* p, Vec3f* v)
{
    Cam* cam = p->player->cam;
    p->wantLook = *v;
    if (!(cam->time >= 0.1f)) p->look = p->wantLook;
    else p->lookVel = (p->wantLook - p->look) * (1.0f / cam->time);
}
