#include "port/types.h"
extern "C" {
extern GP(char) lbl_8040594C;
void fn_802E8364(void* g, void* h);
}
// Releases the effect (+0x3f4).
extern "C" void fn_8020B644(char* o)
{
    if (PORT_F(S32, o, 0x3f4)) {
        if (lbl_8040594C) {
            fn_802E8364(lbl_8040594C, o + 0x3f4);
            PORT_F(S32, o, 0x3f4) = 0;
        }
    }
}
