#include "port/types.h"
extern "C" void fn_8015FEEC(char*);
extern "C" void fn_8015E160(char* p) { char* b = p + 8;
PORT_F(GP(char), b, 0xe4) = p + 0x120; PORT_F(GP(char), b, 0x30) = p + 0x130; PORT_F(GP(char), p, 8) = p + 0x140; PORT_F(GP(char), b, 0xc) = p + 0x140; PORT_F(GP(char), b, 4) = p + 0x150; PORT_F(GP(char), b, 0x10) = p + 0x150;
fn_8015FEEC(p); }
