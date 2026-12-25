#include "port/types.h"
extern "C" char* strcpy(char*, const char*);
struct LevelRow { S32 id; GP(char) dir; char pad[0x2c]; };
struct Level { S32 f0; S32 cur; };
struct World { char pad[0x3a0]; GP(Level) level; };
struct FollowCam { char pad[0xb8]; S32 noCollide; };
extern "C" LevelRow lbl_80399440[];
extern "C" GP(char) lbl_80405780;
extern "C" World* fn_80066874(void);
extern "C" char* fn_80190CB4(char*, const char*);
extern "C" int fn_800FC5E4(FollowCam*, const char*);
extern "C" int fn_801CE3A8(GP(char), const char*, int);
extern "C" void fn_800FC714(FollowCam* p) {
    char buf[256];
    Level* l = fn_80066874()->level;
    fn_80066874();
    const char* dir = lbl_80399440[l->cur].dir;
    strcpy(buf, "worlds\\");
    fn_80190CB4(buf, dir);
    fn_80190CB4(buf, "\\FollowCam");
    if (!fn_800FC5E4(p, buf)) fn_800FC5E4(p, "FollowCam");
    p->noCollide = fn_801CE3A8(lbl_80405780, "CamNoCollide", -1);
}
