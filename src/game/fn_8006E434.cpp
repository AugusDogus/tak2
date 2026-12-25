#include "port/types.h"
extern "C" {
struct Cfg { char pad[0x10]; S32 lang; };
extern Cfg gDataPath;
extern char lbl_80352318[];
extern char lbl_80352458[];
extern char lbl_80352470[];
extern char lbl_80352488[];
extern char lbl_803524A0[];
int LoadModelDBL(Cfg*, char*, int, int);
int dblLoad(char*, int, int);
}
// Load a group of resource files (config entries and .dbl banks).
extern "C" void fn_8006E434(void)
{
    LoadModelDBL(&gDataPath, lbl_80352458, 0, 0);
    LoadModelDBL(&gDataPath, lbl_80352470, 0, 0);
    LoadModelDBL(&gDataPath, lbl_80352488, 0, 0);
    LoadModelDBL(&gDataPath, lbl_803524A0, 0, 0);
    LoadModelDBL(&gDataPath, lbl_80352318, 0, 0);
}
