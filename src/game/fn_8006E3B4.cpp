#include "port/types.h"
extern "C" {
struct Cfg { char pad[0x10]; S32 lang; };
extern Cfg gDataPath;
extern char lbl_80352390[];
extern char lbl_80352400[];
extern char lbl_80352410[];
extern char lbl_80352434[];
int LoadModelDBL(Cfg*, char*, int, int);
int dblLoad(char*, int, int);
}
// Load a group of resource files (config entries and .dbl banks).
extern "C" void fn_8006E3B4(void)
{
    LoadModelDBL(&gDataPath, lbl_80352400, 0, 0);
    dblLoad(lbl_80352410, 0, 0);
    dblLoad(lbl_80352434, 0, 0);
    LoadModelDBL(&gDataPath, lbl_80352390, 0, 0);
}
