#include "port/types.h"
extern "C" GP(char) lbl_80404F64;
extern "C" void fn_8016D364(char*);
extern "C" void fn_801D5E08(char*, int, int, int, int);
extern "C" void fn_8016C514(char* p, unsigned id, int b, int c) { if ((U16)id == 0x68) { fn_8016D364(p); fn_801D5E08(PORT_F(GP(char), lbl_80404F64, 0x38f4) + 0x1c, 1, id, b, c); } }
