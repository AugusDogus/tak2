#include "port/types.h"
struct WorldDef { S32 id; GP(char) name; char pad[0x34 - 8]; };
struct LevelInfo { S32 pad0; S32 world; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; };
extern "C" WorldDef lbl_80399440[];
// Name of the current world.
extern "C" char* fn_80068908(Game* g)
{
    return lbl_80399440[g->info->world].name;
}
