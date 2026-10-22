#include "port/types.h"
extern "C" GP(char) lbl_80404EDC;
extern "C" GP(char) lbl_80404F64;
extern "C" char lbl_80360D98[];
extern "C" char lbl_80360DA0[];
extern "C" F32 lbl_80360DA8[];
extern "C" F32 lbl_80360DAC[];
extern "C" F32 lbl_80360DB0[];
extern "C" float fn_80182684(char*, int);
extern "C" void fn_801C09A4(char*, int, float, float);
extern "C" void fn_8005559C(char*, int, int, float);
extern "C" void fn_8006D5D8(char*, char*, int);
extern "C" void fn_8012BF38(char*);
extern "C" void fn_8012B63C(char* p) { char* o = PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8); float t = fn_80182684(o, 0x14); if (t < PORT_F(F32, PORT_F(GP(char), o, 0x1a8) + PORT_F(S32, o, 0x1c8) * 0xc, 8)) { fn_801C09A4(lbl_80360D98, 0, lbl_80360DA8[0], lbl_80360DAC[0]); fn_8005559C(lbl_80404EDC + 0x516c, 0xc, 1, lbl_80360DB0[0]); fn_8006D5D8(lbl_80404F64, lbl_80360DA0, 4); } else fn_8012BF38(p); }
