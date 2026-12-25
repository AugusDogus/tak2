#include "port/types.h"
struct LevelInfo { S32 id; GP(const char) name; char pad[0x2c]; };
extern "C" {
extern LevelInfo gLevels[];        // level table
int strcasecmp(const char*, const char*);   // strcmp
}

// Level id by name, -1 if unknown.
extern "C" int CGameMgr_FindLevel(void*, const char* name) {
    for (int i = 0; i <= 72; i++)
        if (!strcasecmp(gLevels[i].name, name)) return gLevels[i].id;
    return -1;
}
