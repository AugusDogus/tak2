#include "port/types.h"
extern "C" char lbl_80360EA4[];
extern "C" int fn_802ABEEC(char*, int);
extern "C" void fn_801150F4(char*, char*, int, int);
extern "C" int fn_801187FC(char*, int, int, int, int, int);
extern "C" int fn_8012E33C(char* p) { fn_802ABEEC(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); fn_801150F4(PORT_F(GP(char), p, 0), lbl_80360EA4, 0x35, 0); if (PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824)) fn_801187FC(PORT_F(GP(char), p, 0), 0x6a00, 0, 1, 0, 1); else return fn_801187FC(PORT_F(GP(char), p, 0), 0x6a00, 0, 1, 0, 1); }
