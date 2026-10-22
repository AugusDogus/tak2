#include "port/types.h"
struct P8 { S32 a, b; };
extern "C" P8 lbl_803661D4;
extern "C" P8 lbl_803661DC;
extern "C" P8 lbl_803661E4;
extern "C" P8 lbl_803661EC;
extern "C" char lbl_8036CAB0[];
extern "C" char lbl_8036CBC0[];
extern "C" char lbl_8036CBA8[];
extern "C" void fn_8013DBD8(char*, int, char*);
extern "C" char* fn_8017C568(char* p, int a, char* b) { fn_8013DBD8(p, a, b); PORT_F(GP(char), p, 4) = lbl_8036CAB0; PORT_F(GP(char), p, 0x110) = lbl_8036CBC0; char* s = p + 0x110; PORT_F(P8, s, 8) = lbl_803661D4; PORT_F(GP(char), s, 4) = p; PORT_F(GP(char), p, 0x120) = lbl_8036CBA8; s = p + 0x120; PORT_F(P8, s, 8) = lbl_803661DC; PORT_F(GP(char), s, 4) = p; PORT_F(GP(char), p, 0x130) = lbl_8036CBA8; s = p + 0x130; PORT_F(P8, s, 8) = lbl_803661E4; PORT_F(GP(char), s, 4) = p; PORT_F(GP(char), p, 0x140) = lbl_8036CBA8; s = p + 0x140; PORT_F(P8, s, 8) = lbl_803661EC; PORT_F(GP(char), s, 4) = p; return p; }
