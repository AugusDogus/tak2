#include "port/types.h"
struct Vec { F32 x, y, z; void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
extern "C" void fn_80177E74(char*, int, float);
extern "C" void BoardWallSplatRepel(char* p) {
    char* r = p + 0xa5c;
    ((Vec*)(PORT_F(GP(char), p, 0) + 0x64))->Zero();
    ((Vec*)(p + 0xbec))->Zero();
    fn_80177E74(r, 0, 0.0f);
    fn_80177E74(r, 1, 0.0f);
    fn_80177E74(r, 2, 0.0f);
    PORT_F(S32, p, 0x944) = 0;
    PORT_F(F32, p, 0xbec) = -2.0f;
}
