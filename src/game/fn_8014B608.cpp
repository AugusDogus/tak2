#include "port/types.h"
extern "C" F32 lbl_80363B9C[];
extern "C" void fn_8014F670(char*, float);
extern "C" int fn_8011A730(char*);
extern "C" int fn_8011B0F8(char*, int, float);
extern "C" void fn_8014B608(char* p, float dt) { float s = PORT_F(F32, PORT_F(GP(char), p, 0xf0), 0xac) * dt; U32 f = PORT_F(U32, p, 0x23c); if (f & 2) PORT_F(F32, p, 0x244) = (s * PORT_F(F32, PORT_F(GP(char), p, 0x18c), 8) + PORT_F(F32, p, 0x244)) / (s + lbl_80363B9C[0]); else if (f & 1) PORT_F(F32, p, 0x244) = (s * PORT_F(F32, PORT_F(GP(char), p, 0x18c), 4) + PORT_F(F32, p, 0x244)) / (s + lbl_80363B9C[0]); else PORT_F(F32, p, 0x244) = PORT_F(F32, p, 0x244) / (s + lbl_80363B9C[0]); PORT_F(F32, p, 0x248) = PORT_F(F32, p, 0x248) - dt; PORT_F(F32, p, 0x108) = PORT_F(F32, p, 0x108) - dt; fn_8014F670(PORT_F(GP(char), p, 0xf0), dt); if (fn_8011A730(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8))) { char* g = PORT_F(GP(char), p, 0); fn_8011B0F8(PORT_F(GP(char), g, 0x5bf8), 0, PORT_F(F32, g, 0x2ec) * dt * (PORT_F(F32, p, 0x244) / PORT_F(F32, PORT_F(GP(char), p, 0x18c), 4))); } }
