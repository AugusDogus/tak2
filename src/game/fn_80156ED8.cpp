#include "port/types.h"
struct P8 { S32 a, b; };
extern "C" P8 lbl_80364478;
extern "C" P8 lbl_80364480;
extern "C" P8 lbl_80364488;
extern "C" char lbl_8036CF50[];
extern "C" char lbl_8036D058[];
extern "C" char lbl_8036D040[];
extern "C" void fn_80152D40(char*, int, char*);
extern "C" void fn_80154C30(char*, int, char*);
extern "C" char* fn_80156ED8(char* p, int a, char* b) { fn_80152D40(p, a, b); PORT_F(GP(char), p, 4) = lbl_8036CF50; fn_80154C30(p + 0xf4, a, p + 8); PORT_F(GP(char), p, 0x104) = lbl_8036D058; char* s = p + 0x104; PORT_F(P8, s, 8) = lbl_80364478; PORT_F(GP(char), s, 4) = p; PORT_F(GP(char), p, 0x114) = lbl_8036D040; s = p + 0x114; PORT_F(P8, s, 8) = lbl_80364480; PORT_F(GP(char), s, 4) = p; PORT_F(GP(char), p, 0x124) = lbl_8036D040; s = p + 0x124; PORT_F(P8, s, 8) = lbl_80364488; PORT_F(GP(char), s, 4) = p; return p; }
