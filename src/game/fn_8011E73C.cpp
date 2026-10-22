#include "port/types.h"
extern "C" char lbl_8036B3A0[];
extern "C" char lbl_80345D08[];
extern "C" char* fn_8011E73C(char* p, int v) { PORT_F(GP(char), p, 4) = lbl_8036B3A0; PORT_F(GP(char), p, 0x10) = lbl_80345D08;
PORT_F(S32, p, 0) = v; PORT_F(S32, p, 0xc) = v; PORT_F(S32, p, 8) = 0;
return p; }
