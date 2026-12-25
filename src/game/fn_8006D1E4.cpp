#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gSound;
extern GP(char) gCameraMgr;
extern char lbl_80351EC0[];
extern char lbl_8035217C[];
extern char lbl_80352188[];
extern char lbl_80352198[];
extern char lbl_803521A0[];
extern const F32 lbl_803521A8[];
int strcpy(char*, const char*);
int strcasecmp(const char*, const char*);
int sprintf(char*, const char*, ...);
int Sfx_Init3D(char*, int, int);
int fn_801C0F74(void);
int fn_8025C888(char*, char*, int);
int fn_8025C378(char*, char*, int, int);
int fn_8025D1F4(char*, char*, char*);
char* fn_802640DC(int);
int Audio__PushLevelScope(char*, char*);
}
struct WorldDef { S32 id; GP(char) name; char pad8[0x34 - 8]; };
extern "C" WorldDef gLevels[];
struct LevelInfo { S32 pad0; S32 world; char pad8[8]; S32 players; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; };
// Sound environment for the level: "<initial>\\<world>" bank, AI and plant sound sets, listeners per view.
extern "C" int fn_8006D1E4(Game* g)
{
    char path[0x80];
    char name[0x80];
    strcpy(name, gLevels[g->info->world].name);
    if (strcasecmp(name, lbl_80351EC0)) sprintf(path, lbl_8035217C, name, name);
    Sfx_Init3D(path, 0x19, 0x10);
    char* l = gSound;
    fn_8025C888(l, lbl_80352188, fn_801C0F74());
    fn_8025C378(gSound, lbl_80352198, 4, 3);
    int h = fn_8025D1F4(gSound, lbl_803521A0, lbl_80352198);
    F(int, g, 0x38a4) = h;
    char* c = fn_802640DC(h);
    char* v = gCameraMgr;
    F(float, c, 8) = lbl_803521A8[0];
    Audio__PushLevelScope(gSound, v);
    if (g->info->players == 2) Audio__PushLevelScope(gSound, gCameraMgr + 0xe0);
    return 1;
}
