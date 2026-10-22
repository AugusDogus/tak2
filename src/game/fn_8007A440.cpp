#include "port/types.h"
extern "C" {
extern char lbl_803D5340[];
void fn_801CA6EC(char*, int, void*, void*, int);
}
// Post message 0x100ca about this object.
extern "C" void fn_8007A440(void* o)
{
    fn_801CA6EC(lbl_803D5340, 0x100ca, o, o, 0);
}
