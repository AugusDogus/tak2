#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8037D0F4[];
float CPath_GetLength(void* p);
void fn_801FEB30(void* o);
}
struct Tr { char d[0x14]; VS1(a) virtual Vec3f At(float t); };   // vptr at +0x14, slot 1
// Advances the phase (+0x1c) by the step of the track (+4), flags a change of the value at +0x64, and re-evaluates the position (+0x44) when the track (+0x10) is active.
extern "C" void fn_801FE910(char* o)
{
    int up = 0;
    if (PORT_F(F32, o, 0x1c) < lbl_8037D0F4[0]) {
        up = 1;
        float s = CPath_GetLength(PORT_F(char*, o, 4));
        PORT_F(F32, o, 0x1c) = PORT_F(F32, o, 0x1c) + s;
    } else {
        float s = CPath_GetLength(PORT_F(char*, o, 4));
        PORT_F(F32, o, 0x1c) = PORT_F(F32, o, 0x1c) - s;
    }
    if (PORT_F(F32, o, 0x64) != lbl_8037D0F4[0]) PORT_F(S32, o, 0x78) = 1;
    if (PORT_F(S32, o, 0x10)) {
        float t = PORT_F(F32, o, 0x1c);
        if (up) t = CPath_GetLength(PORT_F(char*, o, 4)) - PORT_F(F32, o, 0x1c);
        fn_801FEB30(o);
        PORT_F(F32, o, 0x1c) = t;
        if (up) PORT_F(F32, o, 0x1c) = CPath_GetLength(PORT_F(char*, o, 4)) - t;
        Tr* tr = PORT_F(Tr*, o, 4);
        PORT_F(Vec3f, o, 0x44) = tr->At(PORT_F(F32, o, 0x1c));
    }
}
