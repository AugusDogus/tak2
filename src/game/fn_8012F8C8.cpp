#include "port/types.h"
extern "C" char lbl_80360F4C[];
extern "C" void fn_801195CC(char*);
extern "C" void fn_801150F4(char*, char*, int, int);
extern "C" void fn_8012F8C8(char* p) { fn_801195CC(PORT_F(GP(char), p, 0)); fn_801150F4(PORT_F(GP(char), p, 0), lbl_80360F4C, 1, 0); }
