#include "port/types.h"
struct LevelInfo { S32 x; GP(const char) name; char pad[0x2c]; };
struct World { char pad[4]; S32 level; };
struct Game { char pad[0x3a0]; GP(World) world; };
extern "C" LevelInfo lbl_80399440[];
extern "C" Game* fn_80066874(void);
extern "C" char* strcat(char*, const char*) asm("fn_80190CB4");
extern "C" char* strcpy(char*, const char*);
extern "C" int fn_802118E4(char*, char*);
extern "C" void fn_80101BD0(char* p)
{
    World* w = fn_80066874()->world;
    fn_80066874();
    const char* name = lbl_80399440[w->level].name;
    char buf[0x100];
    strcpy(buf, "worlds\\");
    strcat(buf, name);
    strcat(buf, "\\PlatCam");
    fn_802118E4(p, buf);
}
