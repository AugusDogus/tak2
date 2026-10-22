#include "port/types.h"
struct Cfg { char pad[0x10]; S32 lang; };
extern "C" {
extern Cfg lbl_803D53E4;
extern char lbl_803525A4[];
extern char lbl_803525B4[];
extern char lbl_803525D8[];
extern char lbl_803525FC[];
int fn_801CB92C(Cfg*, char*, int, int);
int fn_80273AA0(char*, int, int);
}
// Load a group of resource files (config entries and .dbl banks).
extern "C" void fn_8006E5EC(void)
{
    fn_801CB92C(&lbl_803D53E4, lbl_803525A4, 0, 0);
    fn_80273AA0(lbl_803525B4, 0, 0);
    fn_80273AA0(lbl_803525D8, 0, 0);
    fn_80273AA0(lbl_803525FC, 0, 0);
}
