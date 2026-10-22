#include "port/types.h"
extern "C" void fn_80187EE8(char* p, float a, float b, float c, float d, float e) { PORT_F(F32, p, 0x40) = e; float aa = a * a; float bb = b * b; PORT_F(F32, p, 0xc) = aa; PORT_F(F32, p, 0x18) = bb;
PORT_F(F32, p, 0x10) = c * c - aa; PORT_F(F32, p, 0x14) = c * a; PORT_F(F32, p, 0x1c) = d * d - bb; PORT_F(F32, p, 0x20) = d * b;
}
