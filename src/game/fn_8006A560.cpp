#include "port/types.h"
extern "C" {
int fn_8027506C(int);
char* dblFindSection(int, char*, int, int);
extern char lbl_8034BD84[];
}
struct Cfg { char pad[0x10]; S32 lang; };
extern "C" Cfg gDataPath;
// Select the language and load resource 0x91.
extern "C" void fn_8006A560(void)
{
    fn_8027506C(gDataPath.lang);
    dblFindSection(0x91, lbl_8034BD84, gDataPath.lang, 0);
}
