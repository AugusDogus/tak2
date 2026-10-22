#include "port/types.h"
extern "C" void* memset(void*, int, int);
struct Settings { S32 w[0x1c]; S32 enabled; char tail[0x13c - 0x74]; };   // +0x70 enabled
extern "C" {
extern Settings lbl_803D6BE0;            // current settings
extern Settings lbl_803A8D54;            // defaults
extern char lbl_803D6B98[0x48];
}
// Reset the settings to the defaults, enable, clear the tail and the 0x48-byte block.
extern "C" void* fn_8029901C(void)
{
    lbl_803D6BE0 = lbl_803A8D54;
    lbl_803D6BE0.enabled = 1;
    memset(lbl_803D6BE0.tail, 0, 0xc8);
    return memset(lbl_803D6B98, 0, 0x48);
}
