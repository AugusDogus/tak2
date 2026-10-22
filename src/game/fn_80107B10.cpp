#include "port/types.h"
extern "C" char* fn_8026C034(void);
extern "C" void fn_80190DEC(char*, char*);
extern "C" unsigned fn_8026C1CC(char*, char*);
extern "C" void fn_8026C61C(char*, int, unsigned);
extern "C" void fn_80107B10(char* p) { char buf[0x68]; char* r = fn_8026C034(); fn_80190DEC(buf + 1, PORT_F(GP(char), p, 8)); buf[0] = 'A'; unsigned a = fn_8026C1CC(r, buf); buf[0] = 'B'; unsigned b = fn_8026C1CC(r, buf); unsigned c = fn_8026C1CC(r, PORT_F(GP(char), p, 8)); fn_8026C61C(r, 1, a | b | c); }
