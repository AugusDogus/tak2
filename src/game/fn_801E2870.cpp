#include "port/types.h"
extern "C" { extern F32 lbl_8037CB04[]; }
// Stores the new mode; when switching to 0 resets the axes (selected by the mask at +0x30 of the object at +0x4d8, all three when absent) to the constant.
extern "C" void fn_801E2870(char* o, int v)
{
    if (v == 0) {
        int m = 7;
        char* q = PORT_F(char*, o, 0x4d8);
        if (q) m = PORT_F(S32, q, 0x30);
        if (m & 1) PORT_F(F32, o, 0x64) = lbl_8037CB04[0];
        if (m & 2) PORT_F(F32, o, 0x68) = lbl_8037CB04[0];
        if (m & 4) PORT_F(F32, o, 0x6c) = lbl_8037CB04[0];
    }
    PORT_F(S32, o, 0x4b8) = v;
}
