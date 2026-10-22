#include "port/types.h"
extern "C" {
struct Cfg { char pad[0x10]; S32 lang; };
extern Cfg lbl_803D53E4;
extern char lbl_8035232C[];
extern char lbl_80352340[];
extern char lbl_80352368[];
extern char lbl_80352390[];
int fn_801CB92C(Cfg*, char*, int, int);
int fn_80273AA0(char*, int, int);
}
// Load a group of resource files (config entries and .dbl banks).
extern "C" void fn_8006E2B4(void)
{
    fn_801CB92C(&lbl_803D53E4, lbl_8035232C, 0, 0);
    fn_80273AA0(lbl_80352340, 0, 0);
    fn_80273AA0(lbl_80352368, 0, 0);
    fn_801CB92C(&lbl_803D53E4, lbl_80352390, 0, 0);
}
