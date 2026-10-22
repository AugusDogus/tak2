#include "port/types.h"
struct LevelInfo { S32 pad0; S32 level; char pad8[8]; U32 players; char pad14[4]; S32 split; S32 timer; };
struct Globals {
    char pad0[0x3c]; S32 ctrl; char pad40[0x3a0 - 0x40];
    GP(LevelInfo) info; char pad3a4[0x3d0 - 0x3a4];
    S32 view[2]; S32 split; GP(char) players[2];
};
extern "C" void fn_8010F108(char*, int);
// Store the control state and pass it on to every player.
extern "C" void fn_80066AC8(Globals* g, int v)
{
    g->ctrl = v;
    for (unsigned i = 0; i < g->info->players; i++)
        if (g->players[i]) fn_8010F108(g->players[i], v);
}
