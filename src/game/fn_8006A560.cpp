#include "port/types.h"
extern "C" {
void fn_8027506C(int);
char* fn_80274F60(int, char*, int, int);
extern char lbl_8034BD84[];
}
struct Cfg { char pad[0x10]; S32 lang; };
extern "C" Cfg lbl_803D53E4;
// Select the language and load resource 0x91.
extern "C" void fn_8006A560(void)
{
    fn_8027506C(lbl_803D53E4.lang);
    fn_80274F60(0x91, lbl_8034BD84, lbl_803D53E4.lang, 0);
}
