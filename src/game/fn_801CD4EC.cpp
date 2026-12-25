#include "port/types.h"
// Store v in slot i of the four-slot table at +0x40, then recompute the used count at +0x3c (index of the last non-empty slot + 1).
extern "C" void CameraLOD__SetCamera(char* o, int i, int v)
{
    S32* t = (S32*)(o + 0x40);
    *(S32*)((char*)t + (i << 2)) = v;
    PORT_F(S32, o, 0x3c) = 4;
    if (t[3] != 0) return;
    do {
        PORT_F(S32, o, 0x3c) = PORT_F(S32, o, 0x3c) - 1;
        if (PORT_F(S32, o, 0x3c) <= 0) return;
    } while (*(S32*)((char*)t + ((PORT_F(S32, o, 0x3c) - 1) << 2)) == 0);
}
