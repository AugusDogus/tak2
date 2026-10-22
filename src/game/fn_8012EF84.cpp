#include "port/types.h"
extern "C" F32 lbl_80360F20[];
extern "C" F32 lbl_80360F24[];
extern "C" char lbl_80360F14[];
extern "C" int fn_802ABEEC(char*, int);
extern "C" int fn_8011A730(char*);
extern "C" float fn_80182684(char*, int);
extern "C" void fn_8011B9B8(char*, int, int, float);
extern "C" void fn_8011B814(char*, int, int);
extern "C" void fn_801187FC(char*, int, int, int, int, int);
extern "C" int fn_8011B0F8(char*, int, float);
extern "C" void fn_801C0BD0(char*, char*, int, float, float);
extern "C" void fn_8012EF84(char* p) { if ((S16)fn_802ABEEC(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0) == 0x6f00) return; if (!fn_8011A730(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8))) return; char* g = PORT_F(GP(char), p, 0); float k = PORT_F(F32, g, 0x31c); if (fn_80182684(PORT_F(GP(char), g, 0x5bf8), 0x14) < k) return; fn_8011B9B8(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8), 0x1c, 0, lbl_80360F20[0]); fn_8011B814(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8), 0x1c, 0); fn_801187FC(PORT_F(GP(char), p, 0), 0x6f00, 1, 1, 0, 1); g = PORT_F(GP(char), p, 0); fn_8011B0F8(PORT_F(GP(char), g, 0x5bf8), 0, PORT_F(F32, g, 0x31c)); fn_801C0BD0(lbl_80360F14, PORT_F(GP(char), p, 0), 0, lbl_80360F20[0], lbl_80360F24[0]); }
