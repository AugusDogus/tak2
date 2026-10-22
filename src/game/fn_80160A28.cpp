#include "port/types.h"
extern "C" void fn_801187FC(char*, int, int, int, int, int);
extern "C" void fn_800862D4(char*, int);
extern "C" void fn_80086358(char*, int);
extern "C" void fn_8011E288(char*, int);
extern "C" void fn_8011E6A8(char*, int);
extern "C" void fn_80160A28(char* p) { int four = 4; fn_801187FC(PORT_F(GP(char), p, 0), 0x1b00, 0, 0, 0, 1); PORT_F(S32, p, 0x1f8) = 0; fn_800862D4(PORT_F(GP(char), p, 0) + 0x5c4c, 0x34); char* q = PORT_F(GP(char), p, 0); fn_80086358(q + 0x5c4c, 0x34); PORT_F(S32, q + 0x5bfc, 0x3a4) = four; fn_8011E288(PORT_F(GP(char), p, 0) + 0x5bfc, 1); fn_8011E6A8(PORT_F(GP(char), p, 0) + 0x5bfc, 1); }
