#include "port/types.h"
extern "C" {
extern GP(void) lbl_80404EA0;
extern char lbl_8034E3E8[];
void* fn_80273AA0(const char*, int, int);   // find resource
}

// Look up the resource named at 0x8034E3E8.
extern "C" void fn_8004F318(void) {
    lbl_80404EA0 = fn_80273AA0(lbl_8034E3E8, 0, 0);
}
