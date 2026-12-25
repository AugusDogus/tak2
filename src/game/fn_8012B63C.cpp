#include "port/types.h"
extern "C" GP(char) lbl_80404EDC;
extern "C" GP(char) lbl_80404F64;
extern "C" float fn_80182684(char*, int);
extern "C" int fn_801C09A4(const char*, int, float, float);
extern "C" void fn_8005559C(char*, int, int, float);
extern "C" void fn_8006D5D8(char*, const char*, int);
extern "C" void fn_8012BF38(char*);
extern "C" void fn_8012B63C(char* p) { char* o = PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8); float t = fn_80182684(o, 0x14); if (t < PORT_F(F32, PORT_F(GP(char), o, 0x1a8) + PORT_F(S32, o, 0x1c8) * 0xc, 8)) { fn_801C09A4("buzzer", 0, 1.0f, 0.0f); fn_8005559C(lbl_80404EDC + 0x516c, 0xc, 1, 2.0f); fn_8006D5D8(lbl_80404F64, "GENP010", 4); } else fn_8012BF38(p); }
