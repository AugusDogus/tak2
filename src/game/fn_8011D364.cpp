#include "port/types.h"
extern "C" GP(char) lbl_80405780;
extern "C" int fn_80257444(char*, char*, int, int);
extern "C" void fn_8011D364(char* p) { if (PORT_F(S32, p, 4)) PORT_F(GP(char), p, 0x74) = p + 0x34; else PORT_F(GP(char), p, 0x74) = p + 0x48; PORT_F(S32, p, 0xa0) = fn_80257444(lbl_80405780, p + 0x8c, PORT_F(S32, p, 0xa0), 0x14); }
