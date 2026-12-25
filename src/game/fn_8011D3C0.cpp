#include "port/types.h"
struct R { S32 w[5]; };
extern "C" float fn_801150D0(char*, int);
extern "C" void UpdateCollision_8011D3C0(char* p, int k) { PORT_F(F32, p, 0x6c) = fn_801150D0(PORT_F(GP(char), p, 0x88), k); PORT_F(F32, p, 0x68) = fn_801150D0(PORT_F(GP(char), p, 0x88), k); PORT_F(F32, p, 0x5c) = fn_801150D0(PORT_F(GP(char), p, 0x88), k); float f = fn_801150D0(PORT_F(GP(char), p, 0x88), k); PORT_F(F32, p, 0x60) = f; PORT_F(F32, p, 0x64) = -f; PORT_F(R, p, 0x48) = PORT_F(R, p, 0x5c); }
