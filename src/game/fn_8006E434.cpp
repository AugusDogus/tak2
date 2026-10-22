#include "port/types.h"
extern "C" {
struct Cfg { char pad[0x10]; S32 lang; };
extern Cfg lbl_803D53E4;
extern char lbl_80352318[];
extern char lbl_80352458[];
extern char lbl_80352470[];
extern char lbl_80352488[];
extern char lbl_803524A0[];
int fn_801CB92C(Cfg*, char*, int, int);
int fn_80273AA0(char*, int, int);
}
// Load a group of resource files (config entries and .dbl banks).
extern "C" void fn_8006E434(void)
{
    fn_801CB92C(&lbl_803D53E4, lbl_80352458, 0, 0);
    fn_801CB92C(&lbl_803D53E4, lbl_80352470, 0, 0);
    fn_801CB92C(&lbl_803D53E4, lbl_80352488, 0, 0);
    fn_801CB92C(&lbl_803D53E4, lbl_803524A0, 0, 0);
    fn_801CB92C(&lbl_803D53E4, lbl_80352318, 0, 0);
}
