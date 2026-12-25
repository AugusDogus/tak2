#include "port/types.h"
extern "C" char* strcpy(char*, const char*);
struct LevelRow { S32 id; GP(char) dir; char pad[0x2c]; };
struct Level { S32 f0; S32 cur; };
struct World { char pad[0x3a0]; GP(Level) level; };
struct FollowCam { char pad[0xb8]; S32 noCollide; };
extern "C" LevelRow gLevels[];
extern "C" GP(char) gSurfaces;
extern "C" World* fn_80066874(void);
extern "C" char* strcat(char*, const char*);
extern "C" int fn_800FC5E4(FollowCam*, const char*);
extern "C" int CSurfaceTable_FindType(GP(char), const char*, int);
extern "C" void fn_800FC714(FollowCam* p) {
    char buf[256];
    Level* l = fn_80066874()->level;
    fn_80066874();
    const char* dir = gLevels[l->cur].dir;
    strcpy(buf, "worlds\\");
    strcat(buf, dir);
    strcat(buf, "\\FollowCam");
    if (!fn_800FC5E4(p, buf)) fn_800FC5E4(p, "FollowCam");
    p->noCollide = CSurfaceTable_FindType(gSurfaces, "CamNoCollide", -1);
}
