#include "port/types.h"
extern "C" GP(char) lbl_80404EDC;
extern "C" GP(char) lbl_80404F64;
extern "C" float fn_80182684(char*, int);
extern "C" int fn_801C09A4(const char*, int, float, float);
extern "C" void fn_8005559C(char*, int, int, float);
extern "C" void fn_8006D5D8(char*, const char*, int);
extern "C" void fn_8012BF34(char*);
extern "C" void fn_8012B6F4(char* p) { float k = 1.0f; if (fn_80182684(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x5bf8), 0x14) < k) { fn_801C09A4("buzzer", 0, k, 0.0f); fn_8005559C(lbl_80404EDC + 0x516c, 0xc, 1, 2.0f); fn_8006D5D8(lbl_80404F64, "GENP010", 4); } else fn_8012BF34(p); }
