#include "port/types.h"
struct Cfg { char pad[0x10]; S32 lang; };
extern "C" {
extern Cfg gDataPath;
extern char lbl_803525A4[];
extern char lbl_803525B4[];
extern char lbl_803525D8[];
extern char lbl_803525FC[];
int LoadModelDBL(Cfg*, char*, int, int);
int dblLoad(char*, int, int);
}
// Load a group of resource files (config entries and .dbl banks).
extern "C" void fn_8006E5EC(void)
{
    LoadModelDBL(&gDataPath, lbl_803525A4, 0, 0);
    dblLoad(lbl_803525B4, 0, 0);
    dblLoad(lbl_803525D8, 0, 0);
    dblLoad(lbl_803525FC, 0, 0);
}
