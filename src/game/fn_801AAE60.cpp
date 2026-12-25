#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
// A button of the pad record is a pair {held last frame, held now}: just pressed = {0, 1}.
static inline bool Pressed(char* pad, int off)
{
    return F(S32, pad, off) == 0 && F(S32, pad, off + 4) == 1;
}
// Whether any of the pad's 17 buttons was just pressed.
extern "C" int Controller__IsAnyButtonReleased(char* pad)
{
    int any = 0;
    if (Pressed(pad, 0x30)
        || Pressed(pad, 0x28)
        || Pressed(pad, 0x30)
        || Pressed(pad, 0x38)
        || Pressed(pad, 0x40)
        || Pressed(pad, 0x68)
        || Pressed(pad, 0x70)
        || Pressed(pad, 0x50)
        || Pressed(pad, 0x60)
        || Pressed(pad, 0x48)
        || Pressed(pad, 0x58)
        || Pressed(pad, 0x8)
        || Pressed(pad, 0x10)
        || Pressed(pad, 0x18)
        || Pressed(pad, 0x20)
        || Pressed(pad, 0x78)
        || Pressed(pad, 0x80)
        || Pressed(pad, 0x90))
        any = 1;
    return any;
}
