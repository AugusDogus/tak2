#include "port/types.h"
struct Cfg { char pad[0x10]; S32 lang; };
extern "C" {
extern Cfg lbl_803D53E4;
extern char lbl_80352318[];
extern char lbl_803524B8[];
extern char lbl_803524D0[];
extern char lbl_803524E8[];
extern char lbl_80352500[];
extern char lbl_80352518[];
extern char lbl_80352534[];
extern char lbl_80352550[];
extern char lbl_8035256C[];
extern char lbl_80352588[];
int fn_801CB92C(Cfg*, char*, int, int);
int fn_80273AA0(char*, int, int);
}
// Load a group of resource files (config entries and .dbl banks).
extern "C" void fn_8006E4D4(void)
{
    fn_801CB92C(&lbl_803D53E4, lbl_803524B8, 0, 0);
    fn_801CB92C(&lbl_803D53E4, lbl_803524D0, 0, 0);
    fn_801CB92C(&lbl_803D53E4, lbl_803524E8, 0, 0);
    fn_801CB92C(&lbl_803D53E4, lbl_80352500, 0, 0);
    fn_801CB92C(&lbl_803D53E4, lbl_80352518, 0, 0);
    fn_801CB92C(&lbl_803D53E4, lbl_80352534, 0, 0);
    fn_801CB92C(&lbl_803D53E4, lbl_80352550, 0, 0);
    fn_801CB92C(&lbl_803D53E4, lbl_8035256C, 0, 0);
    fn_801CB92C(&lbl_803D53E4, lbl_80352588, 0, 0);
    fn_801CB92C(&lbl_803D53E4, lbl_80352318, 0, 0);
}
