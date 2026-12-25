#include "port/types.h"
struct V3 { S32 x, y, z; };
struct Game { char pad[0x3a0]; GP(char) level; };
struct O { char pad[0x6190]; V3 pos; char pad2[0x6280 - 0x619c]; F32 f; char pad3[0x62d0 - 0x6284]; S32 on; };
extern "C" GP(Game) lbl_80404F64;
extern "C" char lbl_803D5340[];
extern "C" void fn_801CA6EC(char*, int, V3*, O*, int);
extern "C" void fn_8011167C(O* p, V3* v, float f) { p->on = 1; p->pos = *v; p->f = f; switch (PORT_F(S32, lbl_80404F64->level, 4)) { case 0xf: case 0x10: case 0x11: case 0x12: case 0x13: case 0x15: case 0x30: fn_801CA6EC(lbl_803D5340, 0x2005d, v, p, 0); } }
