#include "port/types.h"
extern "C" GP(char) lbl_80404F64;
extern "C" S32 lbl_80404E08;
extern "C" int fn_8011551C(char* p) { switch (PORT_F(S32, PORT_F(GP(char), lbl_80404F64, 0x3a0), 4)) { case 0xd: case 0xe: case 0xf: case 0x10: case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x30: return PORT_F(U8, p, 0x632a); case 0x17: if (!lbl_80404E08) return PORT_F(U8, p, 0x632a); } return PORT_F(U8, p, 0x6324); }
