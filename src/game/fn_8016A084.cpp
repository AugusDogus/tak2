#include "port/types.h"
extern "C" char lbl_8036565C[];
extern "C" void fn_8011512C(char*, char*, int, float);
extern "C" int fn_802ABEEC(char*, int);
extern "C" void fn_802B01AC(char*, float);
extern "C" void fn_8016A084(char* p, float f) { fn_8011512C(PORT_F(GP(char), p, 0), lbl_8036565C, 0, f); short s = fn_802ABEEC(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); if (s == 0x4e00 || s == 0x4f00) fn_802B01AC(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80) + 0x108, f); }
// ppcdiff-run: PPC_RET=fn_802ABEEC=0x4e00
