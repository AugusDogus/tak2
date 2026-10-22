#include "port/types.h"
extern "C" F32 lbl_80360DB4[];
extern "C" F32 lbl_80360DB8[];
extern "C" F32 lbl_80360DBC[];
extern "C" const char lbl_80360D98[];
extern "C" char lbl_80360DA0[];
extern "C" GP(char) lbl_80404EDC;
extern "C" GP(char) lbl_80404F64;
extern "C" float fn_80182684(char*, int);
extern "C" void fn_801C09A4(const char*, int, float, float);
extern "C" void fn_8005559C(char*, int, int, float);
extern "C" void fn_8006D5D8(char*, char*, int);
extern "C" void fn_8012BF34(char*);
extern "C" void fn_8012B6F4(char* p) { float k = lbl_80360DB4[0]; if (fn_80182684(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8), 0x14) < k) { fn_801C09A4(lbl_80360D98, 0, k, lbl_80360DB8[0]); fn_8005559C(lbl_80404EDC + 0x516c, 0xc, 1, lbl_80360DBC[0]); fn_8006D5D8(lbl_80404F64, lbl_80360DA0, 4); } else fn_8012BF34(p); }
