#include "port/types.h"
struct P8 { S32 a, b; };
extern "C" P8 lbl_80364240;
extern "C" P8 lbl_80364248;
extern "C" P8 lbl_80364250;
extern "C" char lbl_8036C848[];
extern "C" char lbl_8036C950[];
extern "C" char lbl_8036C938[];
extern "C" void fn_80152D40(char*, int, char*);
extern "C" char* fn_80156274(char* p, int a, char* b) { fn_80152D40(p, a, b); PORT_F(GP(char), p, 4) = lbl_8036C848; PORT_F(GP(char), p, 0xf4) = lbl_8036C950; char* s = p + 0xf4; PORT_F(P8, s, 8) = lbl_80364240; PORT_F(GP(char), s, 4) = p; PORT_F(GP(char), p, 0x104) = lbl_8036C938; s = p + 0x104; PORT_F(P8, s, 8) = lbl_80364248; PORT_F(GP(char), s, 4) = p; PORT_F(GP(char), p, 0x114) = lbl_8036C938; s = p + 0x114; PORT_F(P8, s, 8) = lbl_80364250; PORT_F(GP(char), s, 4) = p; return p; }
