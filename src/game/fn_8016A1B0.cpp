#include "port/types.h"
extern "C" F32 lbl_80365684[];
extern "C" F32 lbl_80365688[];
extern "C" F32 lbl_8036568C[];
extern "C" void fn_80168178(char*);
extern "C" int fn_8011A730(char*);
extern "C" int fn_8011B0F8(char*, int, float);
extern "C" void fn_8016A104(char*);
extern "C" void fn_8016A084(char*, float);
extern "C" void fn_8016AA0C(char*);
extern "C" void fn_8016AA50(char*);
extern "C" void fn_8016A1B0(char* p) { fn_80168178(p); if (__builtin_fabsf(PORT_F(F32, PORT_F(GP(char), PORT_F(GP(char), p, 0xf0), 0x34c), 0x98)) < lbl_80365684[0]) return; if (fn_8011A730(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8)) && fn_8011B0F8(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8), 0, PORT_F(F32, PORT_F(GP(char), PORT_F(GP(char), p, 0xf0), 0x34c), 0x98))) { fn_8016A104(p); fn_8016A084(p, lbl_80365688[0]); PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x58) = 1; fn_8016AA0C(p + 0xf4); } else { fn_8016A084(p, lbl_8036568C[0]); PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x58) = 0; fn_8016AA50(p + 0xf4); fn_8016AA50(p + 0xfc); } }
