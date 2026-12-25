#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Pair { S32 a, b; };
struct Raw8 { S32 a, b; Raw8() {} };
struct Raw14 { char d[0x14]; Raw14() {} };
struct Raw6758 { char d[0x6758]; Raw6758(char* save) asm("fn_8010AC24"); };
extern "C" {
extern GP(char) lbl_8039A314[];
extern char lbl_8034EF58[];
extern char lbl_8034F32C[];
extern char gDataPath[];
extern char lbl_803C57EC[];
extern char* const gGame;
extern char* const gCameraMgr;
extern char* const gActorMgr;
char* strcat(char*, const char*);
int strcasecmp(const char*, const char*);
int LoadContext__PushPath(char*, char*);
Pair* fn_80053F38(char*);
Pair* fn_801CB364(char*, char*, int, int);
char* fn_8011992C(void*);
char* fn_80053F68(int);
void fn_8011994C(char*, char*, int, int);
int fn_8010B368(char*, char*, char*, Pair*, int, char*, int, char*, char*);
int fn_8011B9B8(char*, int, int, float);
int CPersistentData_GetInt(char*, char*);
void fn_801198E4(char*, int);
void fn_80111894(char*, Vec3f*, float);
void fn_8011873C(char*, Vec3f, float);
int LoadContext__PopPath(char*);
void Cast__AddProtagonist(char*, char*);
}
struct WorldDef { char pad[0x2c]; S32 voice; char pad30[4]; };
extern "C" WorldDef gLevels[];
struct LevelInfo { S32 pad0; S32 world; };
struct Globals { char pad0[0x3a0]; GP(LevelInfo) info; int World() { return info->world; } };
extern "C" Globals* gWorld;
struct Game {
    char pad0[0x20]; char ctl[0x54 - 0x20]; Vec3f pos[2]; F32 rot[2];
    char pad74[0x3a0 - 0x74]; GP(LevelInfo) info; char pad3a4[0x3dc - 0x3a4];
    GP(char) players[2]; S32 count; char pad3e8[0x3f0 - 0x3e8]; GP(Pair) ids[2]; S32 nids;
};
// Create player `idx` (character table lbl_8039A314) from the "players\\dave" config section (owns its literals).
extern "C" int fn_8006A754(Game* g, int idx, int arg)
{
    char sect[0x100];
    char model[0x80];
    char* ch = lbl_8039A314[idx];
    __builtin_strcpy(sect, "players\\");
    strcat(sect, lbl_8034EF58);
    LoadContext__PushPath(gDataPath, sect);
    model[0] = 0;
    strcat(model, ch);
    Pair id;
    if (strcasecmp(model, lbl_8034EF58) == 0) id = *fn_80053F38(gGame);
    else id = *fn_801CB364(gDataPath, model, 0, 0);
    g->ids[g->nids] = (Pair*)new Raw8;
    *g->ids[g->nids] = id;
    char* c = fn_8011992C(new Raw14);
    fn_8011994C(c, fn_80053F68(g->count), 1, 1);
    g->players[g->count] = (char*)new Raw6758(lbl_803C57EC + g->count * 0x224);
    fn_8010B368(g->players[g->count], model, sect, &id, arg, c, g->count, g->ctl, gCameraMgr + g->count * 0xe0);
    if (gWorld->World() == 0x22) {
        fn_8011B9B8(F(char*, g->players[g->count], 0x5bf8), 11, 0, 1.0f);
        F(int, F(char*, g->players[g->count], 0x5bf8), 0x208) = 11;
    }
    if (CPersistentData_GetInt(gGame + 0x15c, lbl_8034F32C) ||
        (gWorld->World() > 4 && gWorld->World() <= 0x17) ||
        gWorld->World() == 0x2c || gWorld->World() == 0x32 || gWorld->World() == 0x33)
        fn_8011B9B8(F(char*, g->players[g->count], 0x5bf8), 6, 0, 1.0f);
    fn_801198E4(g->players[g->count], gLevels[g->info->world].voice);
    fn_80111894(g->players[g->count], &g->pos[g->count], g->rot[g->count]);
    fn_8011873C(g->players[g->count], g->pos[g->count], g->rot[g->count]);
    LoadContext__PopPath(gDataPath);
    F(int, g->players[g->count], 0x88) = 1;
    Cast__AddProtagonist(gActorMgr, g->players[g->count]);
    g->nids++;
    g->count++;
    return 1;
}
