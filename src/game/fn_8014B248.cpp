#include "port/types.h"
#include "math/vec.h"
extern "C" float fn_8018D424(float);
extern "C" float fn_8018D25C(float);
extern "C" float fn_8018C46C(float);
extern "C" void fn_8014B248(char* p) { char* r = PORT_F(GP(char), p, 0x18c); PORT_F(F32, p, 0x22c) = PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0xac) * PORT_F(F32, r, 4); float c = PORT_F(F32, PORT_F(GP(char), p, 0x18c), 0xc) * fn_8018D424(PORT_F(F32, r, 0x10)); float s = fn_8018D25C(PORT_F(F32, PORT_F(GP(char), p, 0x18c), 0x10)); PORT_F(Vec3f, p, 0x230).Set(0.0f, c, PORT_F(F32, PORT_F(GP(char), p, 0x18c), 0xc) * s); PORT_F(F32, p, 0x258) = fn_8018C46C(-PORT_F(F32, p, 0x254) * PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0xac)); }
