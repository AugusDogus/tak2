#include "port/types.h"
extern "C" GP(char) const lbl_80404F64;
extern "C" char lbl_803D5340[];
struct V3 { S32 x, y, z; };
extern "C" void fn_801CA6EC(char*, int, V3*, char*, int);
extern "C" void fn_8011167C(char* p, V3* v, float f) { PORT_F(S32, p, 0x62d0) = 1; PORT_F(V3, p, 0x6190) = *v; PORT_F(F32, p, 0x6280) = f; switch (PORT_F(S32, PORT_F(GP(char), lbl_80404F64, 0x3a0), 4)) { case 0xf: case 0x10: case 0x11: case 0x12: case 0x13: case 0x15: case 0x30: fn_801CA6EC(lbl_803D5340, 0x2005d, v, p, 0); } }
