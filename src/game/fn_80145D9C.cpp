#include "port/types.h"
extern "C" void fn_80145D9C(char* p) { char* q = PORT_F(GP(char), PORT_F(GP(char), p, 0xc), 0x7c); if (q && PORT_F(S32, q, 0x60c)) PORT_F(S32, p, 8) = 1; }
