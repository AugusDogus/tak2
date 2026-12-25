// ppcdiff-run: PPC_FEWVALS=2
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void fn_8029BDBC(void*, int);
int fn_80271F2C(int, int);
extern S32 lbl_80406010;

// Draws a scene node and its children, unless the node is hidden (bit 30) or culled.
void fn_8028201C(void* node) {
    int flags = PORT_F(S32, node, 0x14);
    if (((flags ^ 0x40000000) & 0x40000000) == 0) return;
    lbl_80406010 = 1;
    switch (flags & 3) {
    case 0:
        fn_8029BDBC(node, flags);
        break;
    case 1:
        lbl_80406010 = fn_80271F2C(PORT_F(S32, node, 0), ((unsigned)flags >> 29) & 1);
        break;
    case 2:
    case 3:
        break;
    }
    if (lbl_80406010 == 0) return;
    for (void* c = PORT_F(GP(void), node, 4); c != 0; c = PORT_F(GP(void), c, 8)) fn_8028201C(c);
}
}
