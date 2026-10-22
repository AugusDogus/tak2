#include "port/types.h"
struct LevelInfo { S32 pad0; S32 level; char pad8[8]; U32 players; char pad14[4]; S32 split; S32 timer; };
struct Globals {
    char pad0[0x3c]; S32 ctrl; char pad40[0x3a0 - 0x40];
    GP(LevelInfo) info; char pad3a4[0x3d0 - 0x3a4];
    S32 view[2]; S32 split; GP(char) players[2];
};
extern "C" int fn_8010F17C(char*);
// True if any player reports fn_8010F17C.
extern "C" int fn_80066B3C(Globals* g)
{
    int r = 0;
    for (unsigned i = 0; i < g->info->players; i++)
        if (g->players[i] && fn_8010F17C(g->players[i])) r = 1;
    return r;
}
