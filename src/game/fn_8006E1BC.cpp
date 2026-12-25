#include "port/types.h"
extern "C" {
struct Cfg { char pad[0x10]; S32 lang; };
extern Cfg gDataPath;
extern char lbl_8035225C[];
extern char lbl_8035226C[];
extern char lbl_80352290[];
extern char lbl_803522B4[];
extern char lbl_803522C8[];
extern char lbl_803522DC[];
extern char lbl_803522F0[];
extern char lbl_80352304[];
extern char lbl_80352318[];
int LoadModelDBL(Cfg*, char*, int, int);
int dblLoad(char*, int, int);
}
// Load a group of resource files (config entries and .dbl banks).
extern "C" void fn_8006E1BC(void)
{
    LoadModelDBL(&gDataPath, lbl_8035225C, 0, 0);
    dblLoad(lbl_8035226C, 0, 0);
    dblLoad(lbl_80352290, 0, 0);
    LoadModelDBL(&gDataPath, lbl_803522B4, 0, 0);
    LoadModelDBL(&gDataPath, lbl_803522C8, 0, 0);
    LoadModelDBL(&gDataPath, lbl_803522DC, 0, 0);
    LoadModelDBL(&gDataPath, lbl_803522F0, 0, 0);
    LoadModelDBL(&gDataPath, lbl_80352304, 0, 0);
    LoadModelDBL(&gDataPath, lbl_80352318, 0, 0);
}
