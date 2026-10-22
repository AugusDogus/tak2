#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Pair { S32 a, b; };
struct Raw8 { S32 a, b; Raw8() {} };
struct Raw14 { char d[0x14]; Raw14() {} };
struct Raw6758 { char d[0x6758]; Raw6758() {} };
extern "C" {
extern GP(char) lbl_8039A314[];
extern char lbl_8034EF58[];
extern char lbl_8034F32C[];
extern char lbl_803D53E4[];
extern char lbl_803C57EC[];
extern char* const lbl_80404EDC;
extern char* const lbl_8040572C;
extern char* const lbl_80405778;
char* fn_80190CB4(char*, const char*);
int fn_80190C20(const char*, const char*);
void fn_801CB1A8(char*, char*);
Pair* fn_80053F38(char*);
Pair* fn_801CB364(char*, char*, int, int);
char* fn_8011992C(void*);
char* fn_80053F68(int);
void fn_8011994C(char*, char*, int, int);
char* fn_8010AC24(void*, char*);
void fn_8010B368(char*, char*, char*, Pair*, int, char*, int, char*, char*);
void fn_8011B9B8(char*, int, int, float);
int fn_80054FD4(char*, char*);
void fn_801198E4(char*, int);
void fn_80111894(char*, Vec3f*, float);
void fn_8011873C(char*, Vec3f, float);
void fn_801CB284(char*);
void fn_80253E3C(char*, char*);
}
struct WorldDef { char pad[0x2c]; S32 voice; char pad30[4]; };
extern "C" WorldDef lbl_80399440[];
struct LevelInfo { S32 pad0; S32 world; };
struct Globals { char pad0[0x3a0]; GP(LevelInfo) info; };
extern "C" Globals* lbl_80404F64;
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
    fn_80190CB4(sect, lbl_8034EF58);
    fn_801CB1A8(lbl_803D53E4, sect);
    model[0] = 0;
    fn_80190CB4(model, ch);
    Pair* r;
    if (fn_80190C20(model, lbl_8034EF58) == 0) r = fn_80053F38(lbl_80404EDC);
    else r = fn_801CB364(lbl_803D53E4, model, 0, 0);
    Pair id = *r;
    g->ids[g->nids] = (Pair*)new Raw8;
    *g->ids[g->nids] = id;
    char* c = fn_8011992C(new Raw14);
    fn_8011994C(c, fn_80053F68(g->count), 1, 1);
    g->players[g->count] = fn_8010AC24(new Raw6758, lbl_803C57EC + g->count * 0x224);
    fn_8010B368(g->players[g->count], model, sect, &id, arg, c, g->count, g->ctl, lbl_8040572C + g->count * 0xe0);
    if (lbl_80404F64->info->world == 0x22) {
        fn_8011B9B8(F(char*, g->players[g->count], 0x5bf8), 11, 0, 1.0f);
        F(int, F(char*, g->players[g->count], 0x5bf8), 0x208) = 11;
    }
    if (fn_80054FD4(lbl_80404EDC + 0x15c, lbl_8034F32C) ||
        (lbl_80404F64->info->world > 4 && lbl_80404F64->info->world <= 0x17) ||
        lbl_80404F64->info->world == 0x2c || lbl_80404F64->info->world == 0x32 || lbl_80404F64->info->world == 0x33)
        fn_8011B9B8(F(char*, g->players[g->count], 0x5bf8), 6, 0, 1.0f);
    fn_801198E4(g->players[g->count], lbl_80399440[g->info->world].voice);
    fn_80111894(g->players[g->count], &g->pos[g->count], g->rot[g->count]);
    fn_8011873C(g->players[g->count], g->pos[g->count], g->rot[g->count]);
    fn_801CB284(lbl_803D53E4);
    F(int, g->players[g->count], 0x88) = 1;
    fn_80253E3C(lbl_80405778, g->players[g->count]);
    g->nids++;
    g->count++;
    return 1;
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x925003a0=0x92410000,0x925003e4=0,0x925003f8=0,0x8039A314=0x92420000,0x92420000=0x41424300,0x92410004=0x22 PPC_RET=fn_80054FD4=0,fn_80190C20=1,fn_801CB364=0x92430000,fn_80053F38=0x92440000,fn_8010AC24=0x92450000,fn_8011992C=0x92460000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x925003a0=0x92410000,0x925003e4=0,0x925003f8=0,0x8039A314=0x92420000,0x92420000=0x41424300,0x92410004=7 PPC_RET=fn_80054FD4=0,fn_80190C20=1,fn_801CB364=0x92430000,fn_80053F38=0x92440000,fn_8010AC24=0x92450000,fn_8011992C=0x92460000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x925003a0=0x92410000,0x925003e4=0,0x925003f8=0,0x8039A314=0x92420000,0x92420000=0x41424300,0x92410004=0x2c PPC_RET=fn_80054FD4=0,fn_80190C20=1,fn_801CB364=0x92430000,fn_80053F38=0x92440000,fn_8010AC24=0x92450000,fn_8011992C=0x92460000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x925003a0=0x92410000,0x925003e4=0,0x925003f8=0,0x8039A314=0x92420000,0x92420000=0x41424300,0x92410004=0x32 PPC_RET=fn_80054FD4=0,fn_80190C20=1,fn_801CB364=0x92430000,fn_80053F38=0x92440000,fn_8010AC24=0x92450000,fn_8011992C=0x92460000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x925003a0=0x92410000,0x925003e4=0,0x925003f8=0,0x8039A314=0x92420000,0x92420000=0x41424300,0x92410004=0x33 PPC_RET=fn_80054FD4=0,fn_80190C20=1,fn_801CB364=0x92430000,fn_80053F38=0x92440000,fn_8010AC24=0x92450000,fn_8011992C=0x92460000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x925003a0=0x92410000,0x925003e4=0,0x925003f8=0,0x8039A314=0x92420000,0x92420000=0x41424300,0x92410004=2 PPC_RET=fn_80054FD4=0,fn_80190C20=1,fn_801CB364=0x92430000,fn_80053F38=0x92440000,fn_8010AC24=0x92450000,fn_8011992C=0x92460000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x925003a0=0x92410000,0x925003e4=0,0x925003f8=0,0x8039A314=0x92420000,0x92420000=0x41424300,0x92410004=0x17 PPC_RET=fn_80054FD4=0,fn_80190C20=1,fn_801CB364=0x92430000,fn_80053F38=0x92440000,fn_8010AC24=0x92450000,fn_8011992C=0x92460000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x925003a0=0x92410000,0x925003e4=0,0x925003f8=0,0x8039A314=0x92420000,0x92420000=0x41424300,0x92410004=0x18 PPC_RET=fn_80054FD4=0,fn_80190C20=1,fn_801CB364=0x92430000,fn_80053F38=0x92440000,fn_8010AC24=0x92450000,fn_8011992C=0x92460000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0 PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92410000,0x925003a0=0x92410000,0x925003e4=0,0x925003f8=0,0x8039A314=0x92420000,0x92420000=0x41424300,0x92410004=2 PPC_RET=fn_80054FD4=1,fn_80190C20=0,fn_801CB364=0x92430000,fn_80053F38=0x92440000,fn_8010AC24=0x92450000,fn_8011992C=0x92460000
