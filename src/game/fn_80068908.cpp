#include "port/types.h"
struct WorldDef { S32 id; GP(char) name; char pad[0x34 - 8]; };
struct LevelInfo { S32 pad0; S32 world; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; };
extern "C" WorldDef gLevels[];
// Name of the current world.
extern "C" char* CWorld_GetLevelDir(Game* g)
{
    return gLevels[g->info->world].name;
}
