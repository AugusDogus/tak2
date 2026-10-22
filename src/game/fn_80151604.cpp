#include "port/types.h"
extern "C" F32 lbl_803640C8[];
extern "C" char lbl_80360DEC[];
extern "C" float fn_8011518C(char*, char*, int);
extern "C" void fn_80151604(char* p) { char* o = PORT_F(GP(char), p, 0x130); if (!o) return; if (PORT_F(S32, p, 0x134) < 0) { PORT_F(F32, o, 0x45c) = PORT_F(F32, PORT_F(GP(char), PORT_F(GP(char), p, 0xf0), 0x128), 0x48); return; } float f = fn_8011518C(PORT_F(GP(char), p, 0), lbl_80360DEC, 0); float k = lbl_803640C8[0]; char* c = PORT_F(GP(char), PORT_F(GP(char), p, 0xf0), 0x128); f = f / PORT_F(F32, c, 0x4c); if (f > k) f = k; PORT_F(F32, PORT_F(GP(char), p, 0x130), 0x45c) = f * PORT_F(F32, c, 0x50); }
