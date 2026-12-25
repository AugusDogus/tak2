#include "port/types.h"
extern "C" F32 lbl_80365D8C[];
extern "C" void fn_8011507C(char*, int, int);
extern "C" void BoardJumpLaunch(char* p) { if (PORT_F(F32, p, 0xa00) < lbl_80365D8C[0]) { if (PORT_F(S32, p, 0x954)) fn_8011507C(PORT_F(GP(char), p, 0), 1, 0); else fn_8011507C(PORT_F(GP(char), p, 0), 0, 0); } }
