#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)

// Default tuning parameters (0xac bytes).
extern "C" void fn_80169070(char* p) {
    F(F32, p, 0x0) = 14.0f;
    F(S32, p, 0x4) = 1;
    F(S32, p, 0x8) = 0;
    F(F32, p, 0xc) = 2.0f;
    F(F32, p, 0x10) = 2.0f;
    F(F32, p, 0x14) = 1.0f;
    F(F32, p, 0x18) = 0.4f;
    F(F32, p, 0x1c) = 0.6f;
    F(F32, p, 0x20) = 0.0015f;
    F(F32, p, 0x24) = 0.9f;
    F(F32, p, 0x28) = 2.0f;
    F(F32, p, 0x2c) = 2.0f;
    F(F32, p, 0x30) = 0.33337f;
    F(F32, p, 0x34) = 5.0f;
    F(F32, p, 0x38) = 0.0f;
    F(F32, p, 0x3c) = 0.75f;
    F(F32, p, 0x40) = 0.0f;
    F(F32, p, 0x44) = 5.0f;
    F(F32, p, 0x48) = 0.0f;
    F(F32, p, 0x4c) = 0.1f;
    F(F32, p, 0x50) = 0.2f;
    F(F32, p, 0x54) = 0.2f;
    F(F32, p, 0x58) = 20.0f;
    F(F32, p, 0x5c) = 3.0f;
    F(F32, p, 0x60) = 10.0f;
    F(F32, p, 0x64) = 1.0f;
    F(F32, p, 0x68) = 0.0f;
    F(F32, p, 0x6c) = 0.0f;
    F(F32, p, 0x70) = 0.0f;
    F(F32, p, 0x74) = 0.0f;
    F(F32, p, 0x78) = 0.0f;
    F(F32, p, 0x7c) = 0.2f;
    F(F32, p, 0x80) = 0.2f;
    F(F32, p, 0x84) = 0.2f;
    F(F32, p, 0x88) = 0.2f;
    F(F32, p, 0x8c) = 0.2f;
    F(F32, p, 0x90) = 0.2f;
    F(F32, p, 0x98) = 5.0f;
    F(F32, p, 0x9c) = 10.0f;
    F(F32, p, 0x94) = 0.2f;
    F(F32, p, 0xa0) = 1.0f;
    F(F32, p, 0xa4) = 0.0f;
    F(F32, p, 0xa8) = 0.05f;
}
