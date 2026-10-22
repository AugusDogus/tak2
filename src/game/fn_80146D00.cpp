#include "port/types.h"
extern "C" F32 lbl_803633A8[];
extern "C" int fn_80146D00(char* p, int k) { switch (k) { case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 15: case 16: case 17: case 18: case 19: case 20: case 22: PORT_F(F32, p, 0x20c) = lbl_803633A8[0]; PORT_F(S32, p, 0xf8) = 1; PORT_F(S32, p, 0xf4) = k; return 1; case 21: PORT_F(S32, p, 0xf4) = k; PORT_F(S32, p, 0xf8) = 1; return 1; case 14: PORT_F(S32, p, 0xf4) = 0; PORT_F(S32, p, 0xf8) = 0; return 1; } return 0; }
