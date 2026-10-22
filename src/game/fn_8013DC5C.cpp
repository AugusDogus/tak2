#include "port/types.h"
extern "C" F32 lbl_80361AA4[];
extern "C" void fn_8010F194(char*, char*);
extern "C" void fn_80140B64(char*, char*);
extern "C" void fn_80140BC0(char*, char*);
extern "C" void fn_8013DC5C(char* p) { fn_8010F194(PORT_F(GP(char), p, 0), p + 8); char* q = PORT_F(GP(char), p, 0xf0); fn_80140B64(q + 0x128, q + 0x130); q = PORT_F(GP(char), p, 0xf0); fn_80140BC0(q + 0x128, q + 0x568); PORT_F(F32, p, 0x10c) = lbl_80361AA4[0]; }
