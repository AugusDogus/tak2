// ppcdiff-run: --sane
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_8034BB90[];              // ""
}
// Default tuning of a vehicle (c): dimensions, suspension and engine tables, two gear records (+0xbc.., +0xfc..)
// and the handling values at +0x12c..; names empty, ids -1. Returns c.
extern "C" char* fn_800E86E0(char* c)
{
    F(F32, c, 0x18) = 1.0f;
    F(F32, c, 0x4) = 2.8f;
    F(F32, c, 0xc) = 1.8f;
    F(F32, c, 0x8) = 1.8f;
    F(S32, c, 0x30) = -1;
    F(S32, c, 0x34) = -1;
    F(F32, c, 0x10) = 0.3f;
    F(F32, c, 0x14) = 1.3f;
    F(U8, c, 0x1c) = 0;
    F(F32, c, 0x38) = 0.5f;
    F(F32, c, 0x3c) = 0.0f;
    F(F32, c, 0x40) = 0.8f;
    F(F32, c, 0x44) = 0.0f;
    F(F32, c, 0x48) = 350.0f;
    F(F32, c, 0x50) = 740.0f;
    F(F32, c, 0x54) = 1730.0f;
    F(F32, c, 0x58) = 0.4f;
    F(F32, c, 0x5c) = 300.0f;
    F(F32, c, 0x4c) = 1200.0f;
    F(F32, c, 0x60) = 600.0f;
    F(F32, c, 0x68) = -0.1f;
    F(F32, c, 0x70) = 0.1f;
    F(S32, c, 0xbc) = -1;
    F(F32, c, 0x64) = 0.5f;
    F(F32, c, 0x80) = 50.0f;
    F(F32, c, 0x88) = 100.0f;
    F(F32, c, 0x6c) = 0.0f;
    F(F32, c, 0x74) = 100.0f;
    F(F32, c, 0x78) = 50.0f;
    F(F32, c, 0x7c) = 50.0f;
    F(F32, c, 0x84) = 100.0f;
    F(F32, c, 0x8c) = 1500.0f;
    F(F32, c, 0x90) = 1200.0f;
    F(F32, c, 0x94) = 1500.0f;
    F(F32, c, 0x98) = 1200.0f;
    F(F32, c, 0x9c) = -1.0f;
    F(F32, c, 0xa0) = 1000.0f;
    F(F32, c, 0xa4) = 0.0f;
    F(U8, c, 0xa8) = 0;
    F(F32, c, 0xc0) = 10.0f;
    F(F32, c, 0xc4) = 1500.0f;
    F(F32, c, 0xc8) = 1200.0f;
    F(F32, c, 0xcc) = 1500.0f;
    F(F32, c, 0xd0) = 1200.0f;
    F(F32, c, 0xd4) = 1500.0f;
    F(F32, c, 0xd8) = 1200.0f;
    F(F32, c, 0xdc) = -1.0f;
    F(U8, c, 0xe8) = 0;
    F(S32, c, 0xfc) = -1;
    F(F32, c, 0x100) = 10.0f;
    F(F32, c, 0x104) = 1500.0f;
    F(F32, c, 0x108) = 1200.0f;
    F(F32, c, 0xe0) = 1000.0f;
    F(F32, c, 0xe4) = 0.0f;
    F(F32, c, 0x10c) = 0.0f;
    F(F32, c, 0x114) = 0.0f;
    F(F32, c, 0x110) = 0.0f;
    F(U8, c, 0x118) = (U8)lbl_8034BB90[0];
    F(F32, c, 0x13c) = 1.25f;
    F(F32, c, 0x12c) = 0.3f;
    F(F32, c, 0x130) = 1.3f;
    F(F32, c, 0x134) = 2.0f;
    F(F32, c, 0x138) = 1000.0f;
    return c;
}
