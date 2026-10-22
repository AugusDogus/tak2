#include "game/sysglob.h"
extern "C" {
extern int lbl_804055B0;
int fn_801B86DC(); void fn_801B77A4(unsigned char, int); void fn_801B8620(int);
int fn_801AC524(int); void fn_801B7AA8(int, int, int); void fn_801B8A90(int);
void fn_801BBC24(int); void fn_801BC648(); void fn_801BC7EC(int);
}
extern "C" int fn_801B8628() {
    if (lbl_803A6924.magic == (int)0x87654321) return 1;
    lbl_803A6924.magic = 0x87654321;
    if (!fn_801B86DC()) return 0;
    fn_801B77A4(lbl_803A6924.f20[0], 1);
    fn_801B8620(lbl_803A6924.f24);
    int a = lbl_803A6924.f2c;
    int b = lbl_803A6924.f28;
    fn_801B7AA8(a, b, fn_801AC524(lbl_804055B0));
    fn_801B8A90(lbl_803A6924.f28);
    fn_801BBC24(lbl_803A6924.f30);
    fn_801BC648();
    fn_801BC7EC(lbl_803A6924.f34);
    return 1;
}
