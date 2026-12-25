#include "port/types.h"
struct Gfx { char pad[0x3c]; S32 frame; };
extern "C" {
extern Gfx gScreenWidth;
void fn_802B7870(void);
void GXInvalidateVtxCache(void);
}
// Begin a frame: count it.
extern "C" int fn_802B3250(void)
{
    fn_802B7870();
    gScreenWidth.frame++;
    GXInvalidateVtxCache();
    return 1;
}
