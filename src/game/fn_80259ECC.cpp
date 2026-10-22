// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
#include "game/vtab.h"
// Table lookup (64 entries from +0x1c) with range checks against the window (+0x10, +0x14, flag +0x18); out-of-window indices give the default (+4).
extern "C" int fn_80259ECC(char* o, int a, int b, int i)
{
    if (i < 0) {
        i = PORT_F(S32, o, 0xc);
        if (i < 0) return PORT_F(S32, o, 4);
    }
    if (PORT_F(S32, o, 0x18)) {
        if (i < PORT_F(S32, o, 0x14)) return PORT_F(S32, o, 4);
    } else {
        if (i >= PORT_F(S32, o, 0x14)) goto done;
    }
    if (i > PORT_F(S32, o, 0x10)) return PORT_F(S32, o, 4);
done:
    return PORT_F(S32, o + 0x1c, (i & 0x3f) << 2);
}
