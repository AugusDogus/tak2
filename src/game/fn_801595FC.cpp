#include "port/types.h"
extern "C" GP(char) lbl_80404F64;
extern "C" void fn_801187FC(char*, int, int, int, int, int);
extern "C" void fn_80131CCC(char*);
extern "C" void fn_801595FC(char* p) { char* q = PORT_F(GP(char), p, 0xf0); if (PORT_F(S32, q, 0x2824) && PORT_F(S32, q, 0x282c) == PORT_F(S32, lbl_80404F64, 0x38ec)) fn_801187FC(PORT_F(GP(char), p, 0), 0x4900, 0, 0, 0, 1); fn_80131CCC(PORT_F(GP(char), p, 0xf0)); }
