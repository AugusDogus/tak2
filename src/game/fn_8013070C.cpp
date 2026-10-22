#include "port/types.h"
extern "C" void fn_80086FA8(int, char*);
extern "C" void fn_8013070C(char* p) { char* q = PORT_F(GP(char), p, 0); fn_80086FA8(PORT_F(S32, q, 0x64dc), q); }
