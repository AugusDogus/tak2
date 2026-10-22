#include "port/types.h"
struct LevelInfo { char pad[0x20]; S32 state; };
struct Game { char pad[0x28]; S32 done; char pad2c[0x3a0 - 0x2c]; GP(LevelInfo) info; char pad3a4[0x38ac - 0x3a4]; S32 quit; };
// Enter level state 7 and request exit.
extern "C" void fn_80070A64(Game* g)
{
    g->info->state = 7;
    g->quit = 1;
    g->done = 1;
}
