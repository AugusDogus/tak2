#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80405788;
extern GP(char) lbl_8040572C;
extern char lbl_80351EC0[];
extern char lbl_8035217C[];
extern char lbl_80352188[];
extern char lbl_80352198[];
extern char lbl_803521A0[];
extern const F32 lbl_803521A8[];
int fn_80190DEC(char*, const char*);
int fn_80190C20(const char*, const char*);
int fn_8018E650(char*, const char*, ...);
int fn_801C060C(char*, int, int);
int fn_801C0F74(void);
int fn_8025C888(char*, char*, int);
int fn_8025C378(char*, char*, int, int);
int fn_8025D1F4(char*, char*, char*);
char* fn_802640DC(int);
int fn_8025BD14(char*, char*);
}
struct WorldDef { S32 id; GP(char) name; char pad8[0x34 - 8]; };
extern "C" WorldDef lbl_80399440[];
struct LevelInfo { S32 pad0; S32 world; char pad8[8]; S32 players; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; };
// Sound environment for the level: "<initial>\\<world>" bank, AI and plant sound sets, listeners per view.
extern "C" int fn_8006D1E4(Game* g)
{
    char path[0x80];
    char name[0x80];
    fn_80190DEC(name, lbl_80399440[g->info->world].name);
    if (fn_80190C20(name, lbl_80351EC0)) fn_8018E650(path, lbl_8035217C, name, name);
    fn_801C060C(path, 0x19, 0x10);
    char* l = lbl_80405788;
    fn_8025C888(l, lbl_80352188, fn_801C0F74());
    fn_8025C378(lbl_80405788, lbl_80352198, 4, 3);
    int h = fn_8025D1F4(lbl_80405788, lbl_803521A0, lbl_80352198);
    F(int, g, 0x38a4) = h;
    char* c = fn_802640DC(h);
    char* v = lbl_8040572C;
    F(float, c, 8) = lbl_803521A8[0];
    fn_8025BD14(lbl_80405788, v);
    if (g->info->players == 2) fn_8025BD14(lbl_80405788, lbl_8040572C + 0xe0);
    return 1;
}
