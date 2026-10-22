#include "port/types.h"
extern "C" {
extern GP(char) lbl_8040572C;              // camera
void fn_802154A0(void*);
}

// Script: fn_802154A0(camera).
extern "C" void fn_80017104(void) { fn_802154A0(lbl_8040572C); }
