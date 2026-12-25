#include "math/plain_calls.h"
#include "port/types.h"
#include "math/vec.h"
extern "C" float sinf(float);
extern "C" float cosf(float);
extern "C" float expf(float);
extern "C" void fn_8014B248(char* p) { char* r = PORT_F(GP(char), p, 0x18c); PORT_F(F32, p, 0x22c) = PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0xac) * PORT_F(F32, r, 4); float c = PORT_F(F32, PORT_F(GP(char), p, 0x18c), 0xc) * sinf(PORT_F(F32, r, 0x10)); float s = cosf(PORT_F(F32, PORT_F(GP(char), p, 0x18c), 0x10)); PORT_F(Vec3f, p, 0x230).Set(0.0f, c, PORT_F(F32, PORT_F(GP(char), p, 0x18c), 0xc) * s); PORT_F(F32, p, 0x258) = expf(-PORT_F(F32, p, 0x254) * PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0xac)); }
