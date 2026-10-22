#include "port/types.h"
extern "C" char lbl_803D53E4[];
extern "C" char lbl_8035A228[];
extern "C" char* fn_801CB364(char*, char*, int, int);
extern "C" void fn_8009C20C(char* p) { char* r = fn_801CB364(lbl_803D53E4, lbl_8035A228, 0, 0); if (r) PORT_F(S32, PORT_F(GP(char), p, 0x80), 0x78) = PORT_F(S32, r, 0); }
