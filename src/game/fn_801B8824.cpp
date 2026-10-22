#include "game/sysglob.h"
extern "C" { void fn_801BCA60(); void fn_801BC6C0(); void fn_801BBEBC(); void fn_801B7B54(); void fn_8030C5F4(int); }
extern "C" void fn_801B8824() {
    lbl_803A6924.magic = 0x12345678;
    fn_801BCA60();
    fn_801BC6C0();
    fn_801BBEBC();
    fn_801B7B54();
    if (lbl_803A6924.base) { fn_8030C5F4(lbl_803A6924.base); lbl_803A6924.base = 0; }
    lbl_803A6924.heap = 0;
}
