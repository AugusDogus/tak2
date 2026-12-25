#include "port/types.h"
extern "C" {
struct Cfg { char pad[0x10]; S32 lang; };
extern Cfg gDataPath;
extern char lbl_80352390[];
extern char lbl_803523A0[];
extern char lbl_803523B0[];
extern char lbl_803523D8[];
int LoadModelDBL(Cfg*, char*, int, int);
int dblLoad(char*, int, int);
}
// Load a group of resource files (config entries and .dbl banks).
extern "C" void fn_8006E334(void)
{
    LoadModelDBL(&gDataPath, lbl_803523A0, 0, 0);
    dblLoad(lbl_803523B0, 0, 0);
    dblLoad(lbl_803523D8, 0, 0);
    LoadModelDBL(&gDataPath, lbl_80352390, 0, 0);
}
