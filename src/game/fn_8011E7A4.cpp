#include "port/types.h"
struct P8 { S32 a, b; };
extern "C" P8 lbl_8036054C; extern "C" P8 lbl_80360554; extern "C" P8 lbl_8036055C;
extern "C" char lbl_8036C490[]; extern "C" char lbl_8036C598[]; extern "C" char lbl_8036C580[];
extern "C" F32 lbl_80360564[]; extern "C" F32 lbl_80360568[]; extern "C" F32 lbl_8036056C[]; extern "C" F32 lbl_80360570[];
extern "C" const F32 lbl_80406F74;
extern "C" void fn_80152D40(char*, int, char*);
extern "C" char* fn_8011E7A4(char* p, int a, char* b) { fn_80152D40(p, a, b); PORT_F(GP(char), p, 4) = lbl_8036C490; PORT_F(GP(char), p, 0xf4) = lbl_8036C598; char* s = p + 0xf4; PORT_F(P8, s, 8) = lbl_8036054C; PORT_F(GP(char), s, 4) = p; PORT_F(GP(char), p, 0x104) = lbl_8036C580; s = p + 0x104; PORT_F(P8, s, 8) = lbl_80360554; PORT_F(GP(char), s, 4) = p; PORT_F(GP(char), p, 0x114) = lbl_8036C580; s = p + 0x114; PORT_F(P8, s, 8) = lbl_8036055C; PORT_F(GP(char), s, 4) = p; float g = lbl_80406F74; PORT_F(F32, p, 0x168) = lbl_80360568[0]; PORT_F(F32, p, 0x170) = g * lbl_8036056C[0]; PORT_F(F32, p, 0x174) = lbl_80360570[0]; PORT_F(F32, p, 0x178) = g; PORT_F(F32, p, 0x17c) = lbl_80360564[0]; PORT_F(F32, p, 0x164) = lbl_80360564[0]; PORT_F(F32, p, 0x16c) = g; return p; }
