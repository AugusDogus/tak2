#include "port/types.h"
extern "C" GP(char) lbl_80404EDC;
extern "C" F32 lbl_80361600[];
extern "C" void fn_8005559C(char*, int, float, int);
extern "C" int fn_8011B8B0(char*, int);
extern "C" void fn_80130740(char* p) { fn_8005559C(lbl_80404EDC + 0x516c, 0, lbl_80361600[0], 0); fn_8011B8B0(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8), 0); PORT_F(GP(char), p, 0x63c) = p + 0x988; }
