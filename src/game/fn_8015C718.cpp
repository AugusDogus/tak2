#include "port/types.h"
extern "C" F32 lbl_80364B10[];
extern "C" void fn_801187FC(char*, int, int, int, int, int);
extern "C" void fn_8023B8C8(char*, int, int, int, int);
extern "C" void fn_80130734(char*);
extern "C" void fn_8015C718(char* p) { if (PORT_F(S32, p, 0x120)) { fn_801187FC(PORT_F(GP(char), p, 0), 0x6600, 0, 0, 0, 1); fn_8023B8C8(PORT_F(GP(char), p, 0x120), 0x400, 0, 0, 0); PORT_F(F32, p, 0x4cc) = lbl_80364B10[0]; } else fn_80130734(PORT_F(GP(char), p, 0xf0)); }
