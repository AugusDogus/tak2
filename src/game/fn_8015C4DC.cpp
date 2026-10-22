#include "port/types.h"
extern "C" char lbl_803D613C[];
extern "C" void fn_8008D7F0(char*, char*);
extern "C" void fn_80130734(char*);
extern "C" void fn_8015C4DC(char* p) { char* q = PORT_F(GP(char), p, 0x120); if (q) { PORT_F(S32, p, 0x120) = 0; fn_8008D7F0(q, lbl_803D613C); } fn_80130734(PORT_F(GP(char), p, 0xf0)); }
