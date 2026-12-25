#include "port/types.h"
extern "C" {
extern GP(char) gGfxContext;               // renderer state
int fn_802B1C34(int);                    // render state entry value
void GXCallDisplayList(int, int);              // depth range
}
// Select one of three depth ranges from render state entries 2 (mode) and 1 (flag).
extern "C" void RenderState__ApplyCullMode(void)
{
    int m;
    switch (fn_802B1C34(2)) {
    case 0: {
        int x = fn_802B1C34(1);
        m = 2;
        if (!x) m = 1;
        break;
    }
    case 1: {
        int x = fn_802B1C34(1);
        m = 1;
        if (x) break;
        goto def;
    }
    case 2:
        m = 0;
        break;
    default:
    def:
        m = 2;
        break;
    }
    char* r = gGfxContext;
    switch (m) {
    case 1: GXCallDisplayList(*(S32*)(r + 0x44), *(S32*)(r + 0x48)); break;
    case 2: GXCallDisplayList(*(S32*)(r + 0x4c), *(S32*)(r + 0x50)); break;
    case 0:
    default: GXCallDisplayList(*(S32*)(r + 0x54), *(S32*)(r + 0x58)); break;
    }
}
