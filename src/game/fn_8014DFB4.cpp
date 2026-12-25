#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Probe { char pad[4]; VS1(a) virtual void Get(void* out); };
struct Drag { S32 f0; F32 down, up; };
struct Player {
    char p0[0x34]; Vec3f pos; char p40[0x18]; Vec3f vel; char p64[0x23c]; GP(Drag) drag; char p2a4[0x120];
    GP(Probe) floor; GP(Probe) ceiling; GP(Probe) inWater; GP(Probe) surface;
};
struct Config { F32 minDepth, minDiveDepth; };
struct Swim { GP(Player) pl; GP(char) vt; GP(Config) cfg; char pc[0x570]; S32 diving; };
// "Can dive" test of the swim state. In water: refused when the owner (height, vertical speed scaled by its up / down
// factor) is about to leave the surface, or when the water is shallower than the config depth; a ceiling above the
// surface gives 1, otherwise the dive flag is returned. Out of water the dive flag is returned while the ceiling is
// less than 20 above the owner, else 0.
extern "C" S32 fn_8014DFB4(Swim* s)
{
    PORT_TEMP0(S32, inWater);
    s->pl->inWater->Get(&inWater);
    if (inWater) {
        PORT_TEMP0(F32, surf);
        s->pl->surface->Get(&surf);
        float vy = s->pl->vel.y;
        if (vy > 0.0f) vy *= s->pl->drag->up;
        else vy *= s->pl->drag->down;
        if (s->pl->pos.y + vy > surf) return 0;
        PORT_TEMP0(F32, floor);
        s->pl->floor->Get(&floor);
        float depth = surf - floor;
        if (depth < (s->diving ? s->cfg->minDiveDepth : s->cfg->minDepth)) return 0;
        PORT_TEMP0(F32, ceil);
        s->pl->ceiling->Get(&ceil);
        if (ceil > surf) return 1;
    } else {
        PORT_TEMP0(F32, ceil);
        s->pl->ceiling->Get(&ceil);
        if (!(ceil < s->pl->pos.y + 20.0f)) return 0;
    }
    return s->diving;
}
