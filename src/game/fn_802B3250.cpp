#include "port/types.h"
struct Gfx { char pad[0x3c]; S32 frame; };
extern "C" {
extern Gfx lbl_803A9380;
void fn_802B7870(void);
void fn_8031FDDC(void);
}
// Begin a frame: count it.
extern "C" int fn_802B3250(void)
{
    fn_802B7870();
    lbl_803A9380.frame++;
    fn_8031FDDC();
    return 1;
}
